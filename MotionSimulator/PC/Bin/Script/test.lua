-- Proc_GetStep(n), Proc_SetStep(n) 함수를 사용하여 시퀜스제어 시 스텝 순서값을 가지며
-- C++ 상위에서 공유된다. 반드시 본 함수를 사용 할 필요 없으며 변수를 사용하여 프로그램 할 수있지만
-- C++ 상위에서는 그 값을 알수없다. 디버깅 시 스텝값을 알기 위해서는 전용함수를 사용 해야한다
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

-- 퍼지지 진공이이 OFF된 후 퍼지노즐에에 뭍은 용액이 충분히 떨어질 수 있도록 5초의 시간을 더 준다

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
	-- C++에서서 제공해줘야야 하는 함수
	-- 디스펜서부에서 새 보드를 요청한다
	return 0
end

function Dispenser_IsReadyBoard()
	-- C++에서서 제공해줘야야 하는 함수
	-- 디스펜서부에서 작업을 완료하여 보낼 보드가 있다.
	return 0
end

-- UpStream Process
if Proc_GetStep(snSMEMAU) == 0 then
	SMEMA_SetMachineReady(0)
	Proc_SetStep(snSMEMAU,1)
elseif Proc_GetStep(snSMEMAU) == 1 then
	if Dispenser_IsRequestBoard() == 1 then	-- Dispenser 에서 보드요청을 하였는가?
		if SMEMA_GetBoardAvailable() == 1 or IO_GetInputStatus(INP_BOARD_CHECK_INRAIL) == 1 then	--상위 장비에서 보드가 준비되었거나 제품이 이미 진입 중 이다
			SMEMA_SetMachineReady(1)	-- Board를 보내라
			Proc_SetTimer(3,5000)		-- 5초의 시간동안 보드가 오기를 기다린다.
			Proc_SetStep(snSMEMAU,2)
		end
	end
elseif Proc_GetStep(snSMEMAU) == 2 then
	if Proc_IsTimeOver(3) == 1 then	-- 5초내에 보드가 들어오지 않으면 보드요청을 해제 하고 처음으로 돌아간다
		SMEMA_SetMachineReady(0)
		Proc_SetStep(snSMEMAU,0)
	elseif IO_GetInputStatus(INP_BOARD_CHECK_INRAIL) == 1 then --제품진입이 확인 되면 보드요청을 해제하고 제품 진입 성공을 알린 후 처음으로 돌아간다
		SMEMA_SetMachineReady(0)
		-- 제품진입성공
		Proc_SetStep(snSMEMAU,0)
	end
end



-- DownStream Process
if Proc_GetStep(snSMEMAD) == 0 then
	SMEMA_SetBoardAvailable(0)
	Proc_SetStep(snSMEMAD,1)
elseif Proc_GetStep(snSMEMAD) == 1 then
	if Dispenser_IsReadyBoard() == 1 then	-- Dispenser 작업을 완료한 보드가 있는가?
		SMEMA_SetBoardAvailable(1)	-- Board가 준비되었다
		Proc_SetStep(snSMEMAD,2)
	end
elseif Proc_GetStep(snSMEMAD) == 2 then
	if SMEMA_GetMachineReady() == 1 then
		--보드를 보내라
		Proc_SetTimer(4,5000)
		Proc_SetStep(snSMEMAD,3)
	end
elseif Proc_GetStep(snSMEMAD) == 3 then
	if Proc_IsTimeOver(4) == 1 then	-- 5초동안 하위장비에서 보드를 받지 못하면
		SMEMA_SetBoardAvailable(0)
		Proc_SetStep(snSMEMAD,0)
		--Proc_SetMessage(10)	--에러메세지 발생
	elseif SMEMA_GetMachineReady() == 0 then --하위장비에서보트를받았나?
		SMEMA_SetBoardAvailable(0)
		Proc_SetStep(snSMEMAD,0)
	end
end





----------------------------------------
-- 스테이션블록에 보드 진입 후 조건설정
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


-- 출력 Y011부터 Y021까지 순차적으로 왔다 갔다 하면서 점멸한다 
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

-- 디스펜서에 보드를 넘기기 전단계에서 보드를 받는 시퀜스
-- 본 함수는 별도의 파일로 스크립트를 처리하고 한번 로드된 후 필요 할 때마다 함수를 C++로 부터 호출된다.
-- C++ 상위에서 EVENT_ReceiveDevice 함수 존재 여부를 확인 하고 존재 한다면 호출한다.
-- return 0:대기중,처리중  1:보드를 받아 디스펜서부에 보냈음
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
		if Proc_IsTimeOver(7) == 1 then	-- 5초 동안 보드가 도착하지 않으면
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

-- 무한루프로 동작하지 않도록 하려면 아래 명령호출
--endscript()
