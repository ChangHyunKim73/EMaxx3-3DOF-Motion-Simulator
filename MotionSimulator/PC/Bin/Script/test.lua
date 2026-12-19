-- Proc_GetStep(n) and Proc_SetStep(n) hold the step number of each sequence and
-- share it with the C++ host. Plain variables also work, but then
-- the host cannot see the value. Use these functions to see the step while debugging
snDispenser = 0	-- Dispenser Process step number
snGripper = 1	-- Gripper Process step number
snPurge = 2		-- Purge vacuum delay step number
OUT_PURGE_VACUUM_ON = 10

if Proc_GetStep(snDispenser) == 0 then
	-- Step 0
	Proc_SetTimer(0,150)
	Proc_SetStep(snDispenser,1)
elseif Proc_GetStep(snDispenser) == 1 then
	-- Step 1
	if Proc_IsTimeOver(0) == 1 then
		if IO_GetOutputStatus(27) == 0 then
			IO_SetOutput(27,1)
		else
			IO_SetOutput(27,0)
		end
        Proc_SetStateInteger(1,Proc_GetStateInteger(1) + 1)
		Proc_SetStep(snDispenser,0)
	end
end

-- After the purge vacuum turns OFF, wait 5 more seconds so the fluid on the purge nozzle can drip off

if Proc_GetStep(snPurge) == 0 then
	if IO_GetOutputStatus(OUT_PURGE_VACUUM_ON) == 1 then
		Proc_SetStep(snPurge,1)
	end
elseif Proc_GetStep(snPurge) == 1 then
	if IO_GetOutputStatus(OUT_PURGE_VACUUM_ON) == 0 then
		IO_SetOutput(OUT_PURGE_VACUUM_ON,1)
		Proc_SetTimer(2,5000)
		Proc_SetStep(snPurge,2)
	end
elseif Proc_GetStep(snPurge) == 2 then
	if Proc_IsTimeOver(2) == 1 then
		IO_SetOutput(OUT_PURGE_VACUUM_ON,0)
		Proc_SetStep(snPurge,0)
	end
    Proc_SetStateInteger(2,Proc_GetStateInteger(2) + 1)
end



------------------------------------------------
--   SMEMA Interface in Lua
------------------------------------------------
INP_BOARD_CHECK_INRAIL = 10
INP_SMEMA_BOARD_AVAILABLE = 11
INP_SMEMA_MACHINE_READY = 12
OUT_SMEMA_BOARD_AVAILABLE = 11
OUT_SMEMA_MACHINE_READY = 12

snSMEMAU = 3		-- SMEMA Upstream step number
snSMEMAD = 4		-- SMEMA Downstream step number

function SMEMA_SetMachineReady(Value)
	IO_SetOutput(OUT_SMEMA_MACHINE_READY,Value)
end

function SMEMA_GetBoardAvailable()
	return IO_GetInputStatus(INP_SMEMA_BOARD_AVAILABLE)
end

function SMEMA_SetBoardAvailable(Value)
	IO_SetOutput(OUT_SMEMA_BOARD_AVAILABLE,Value)
end

function SMEMA_GetMachineReady()
	return IO_GetInputStatus(INP_SMEMA_MACHINE_READY)
end

function Dispenser_IsRequestBoard()
	-- Must be provided by the C++ host
	-- The dispenser requests a new board
	return 0
end

function Dispenser_IsReadyBoard()
	-- Must be provided by the C++ host
	-- The dispenser has a finished board to send
	return 0
end

-- UpStream Process
if Proc_GetStep(snSMEMAU) == 0 then
	SMEMA_SetMachineReady(0)
	Proc_SetStep(snSMEMAU,1)
elseif Proc_GetStep(snSMEMAU) == 1 then
	if Dispenser_IsRequestBoard() == 1 then	-- Has the dispenser requested a board?
		if SMEMA_GetBoardAvailable() == 1 or IO_GetInputStatus(INP_BOARD_CHECK_INRAIL) == 1 then	-- Upstream machine has a board ready, or a board is already entering
			SMEMA_SetMachineReady(1)	-- Request the board
			Proc_SetTimer(3,5000)		-- Wait up to 5 s for the board to arrive
			Proc_SetStep(snSMEMAU,2)
		end
	end
elseif Proc_GetStep(snSMEMAU) == 2 then
	if Proc_IsTimeOver(3) == 1 then	-- No board within 5 s: cancel the request and start over
		SMEMA_SetMachineReady(0)
		Proc_SetStep(snSMEMAU,0)
	elseif IO_GetInputStatus(INP_BOARD_CHECK_INRAIL) == 1 then -- Board entry detected: cancel the request, report success and start over
		SMEMA_SetMachineReady(0)
		-- Board entered successfully
		Proc_SetStep(snSMEMAU,0)
	end
end



-- DownStream Process
if Proc_GetStep(snSMEMAD) == 0 then
	SMEMA_SetBoardAvailable(0)
	Proc_SetStep(snSMEMAD,1)
elseif Proc_GetStep(snSMEMAD) == 1 then
	if Dispenser_IsReadyBoard() == 1 then	-- Does the dispenser have a finished board?
		SMEMA_SetBoardAvailable(1)	-- Board is available
		Proc_SetStep(snSMEMAD,2)
	end
elseif Proc_GetStep(snSMEMAD) == 2 then
	if SMEMA_GetMachineReady() == 1 then
		-- Send the board
		Proc_SetTimer(4,5000)
		Proc_SetStep(snSMEMAD,3)
	end
elseif Proc_GetStep(snSMEMAD) == 3 then
	if Proc_IsTimeOver(4) == 1 then	-- Downstream machine did not take the board within 5 s
		SMEMA_SetBoardAvailable(0)
		Proc_SetStep(snSMEMAD,0)
		--Proc_SetMessage(10)	-- raise an error message
	elseif SMEMA_GetMachineReady() == 0 then -- Did the downstream machine take the board?
		SMEMA_SetBoardAvailable(0)
		Proc_SetStep(snSMEMAD,0)
	end
end





----------------------------------------
-- Set conditions after a board enters the station block
----------------------------------------
INP_UNIT_EXIST1 = 8
INP_UNIT_EXIST2 = 9
INP_UNIT_EXIST3 = 30
INP_UNIT_EXIST4 = 31
INP_BOARD_ARRIVED = 14

snBoardC = 5

if Proc_GetStep(snBoardC) == 0 then
	if Proc_GetRunMode() == 1 and IO_GetInputStatus(INP_BOARD_ARRIVED) == 1 then
		Proc_SetTimer(5,500)
		Proc_SetStep(snBoardC,1)
	end
elseif Proc_GetStep(snBoardC) == 1 then
	if Proc_IsTimeOver(5) == 1 then
		Dispenser_Info_SetUnitSelect(0,0,0,0,IO_GetInputStatus(INP_UNIT_EXIST1))
		Dispenser_Info_SetUnitSelect(0,0,0,1,IO_GetInputStatus(INP_UNIT_EXIST2))
		Dispenser_Info_SetUnitSelect(0,0,1,0,IO_GetInputStatus(INP_UNIT_EXIST3))
		Dispenser_Info_SetUnitSelect(0,0,1,1,IO_GetInputStatus(INP_UNIT_EXIST4))
		Proc_SetStep(snBoardC,2)
	end
elseif Proc_GetStep(snBoardC) == 2 then
	if IO_GetInputStatus(INP_BOARD_ARRIVED) == 0 then
		Proc_SetTimer(5,2000)
		Proc_SetStep(snBoardC,3)
	end
elseif Proc_GetStep(snBoardC) == 3 then
	if IO_GetInputStatus(INP_BOARD_ARRIVED) == 1 then
		Proc_SetStep(snBoardC,2)
	elseif Proc_IsTimeOver(5) == 1 then
		Proc_SetStep(snBoardC,0)
	end
end


-- Blink outputs Y011 to Y021 one after another, back and forth
snLED = 6
if Proc_GetStep(snLED) == 0 then
	Proc_SetTimer(6,500)
	Proc_SetStep(snLED,1)
elseif Proc_GetStep(snLED) == 1 then
	if Proc_IsTimeOver(6) == 1 then
		LEDNo = Proc_GetStateInteger(0)
		IO_SetOutput(11 + LEDNo,0)
		LEDNo = LEDNo + 1
		Proc_SetStateInteger(0,LEDNo)
		IO_SetOutput(11 + LEDNo,1)
		Proc_SetTimer(6,100)
		if LEDNo > 10 then 
			Proc_SetStep(snLED,2)
		end
	end
elseif Proc_GetStep(snLED) == 2 then
	if Proc_IsTimeOver(6) == 1 then
		LEDNo = Proc_GetStateInteger(0)
		IO_SetOutput(11 + LEDNo,0)
		LEDNo = LEDNo - 1
		Proc_SetStateInteger(0,LEDNo)
		IO_SetOutput(11 + LEDNo,1)
		Proc_SetTimer(6,200)
		if LEDNo == 0 then 
			Proc_SetStep(snLED,1)
		end
	end
end

-- Sequence that receives a board before it is handed to the dispenser
-- This function lives in its own script file; once loaded, the C++ host calls it whenever needed.
-- The C++ host checks whether EVENT_ReceiveDevice exists and calls it if it does.
-- return 0: waiting or in progress, 1: board received and passed to the dispenser
INP_BOARD_CHECK_STATION = 11
OUT_CONVEYOR_MOTOR = 10

snStepConv = 7
function EVENT_ReceiveDevice()
	if Proc_GetStep(snStepConv) == 0 then
		if Proc_GetRunMode() == 1 and IO_GetIinputStatus(INP_BOARD_CHECK_INRAIL) == 1 then
			IO_SetOutput(OUT_CONVEYOR_MOTOR,1)
			Proc_SetTimer(7,5000)
			Proc_SetStep(snStepConv,1)
		end
	elseif Proc_GetStep(snStepConv) == 1 then
		if Proc_IsTimeOver(7) == 1 then	-- Board did not arrive within 5 s
			IO_SetOutput(OUT_CONVEYOR_MOTOR,0)
			Proc_SetMessage(10)	-- Conveyor feeding error
			Proc_SetStep(snStepConv,0)
			return 2
		elseif IO_GetInputStatus(INP_BOARD_ARRIVED) == 1 then
			Proc_SetTimer(8,500)
			Proc_SetStep(snStepConv,2)
		end
	elseif Proc_GetStep(snStepConv) == 2 then
		if IO_GetInputStatus(INP_BOARD_ARRIVED) == 0 then
			Proc_SetStep(snStepConv,1)
		elseif Proc_IsTimeOver(8) == 1 then
			IO_SetOutput(OUT_CONVEYOR_MOTOR,0)
			return 1
		end
	end
	return 0
end

-- Call the command below to stop the script from running in an endless loop
--endscript()
