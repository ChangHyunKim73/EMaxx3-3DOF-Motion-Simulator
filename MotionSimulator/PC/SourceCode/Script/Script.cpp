// Script.cpp: implementation of the CCScript class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Script.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

int CCScript::m_HandleCount = 0;
CCScript*	CCScript::m_pScripts[50] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
//int	CCScript::m_ProcStep[50] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int	CCScript::m_ProcState_integer[50] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
double CCScript::m_ProcState_double[50] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
//CCScript::_PROCTIMER CCScript::m_ProcTimer[50];

CCScript::CCScript()
{
	WCHAR tPath[512];
	GetCurrentDirectory(512,tPath);
	m_strPath = tPath;
	//m_strPath += ("\\Script");

	m_L = NULL;
	m_RunIntervalTime = 0;
	m_bExitScript = true;
	if(m_HandleCount < MAX_SCRIPT_COUNT){
		m_Handle = m_HandleCount++;
	}else{
		m_Handle = m_HandleCount;
	}
	m_pScripts[m_Handle] = this;
	for(int Index = 0;Index < 50;Index++){
		m_ProcStep[Index] = 0;
		m_ProcTimer[Index].SetValue = 0;
		m_ProcTimer[Index].Timer = 0;
	}
}

CCScript::~CCScript()
{
	StopScript();

	if(m_L){
		lua_close(m_L);
	}
}

void CCScript::StopScript()
{
	m_bExitScript = true;
	Stop();
}

void CCScript::RegisterFunctions()
{
	lua_register(m_L, "EndScript", func_ScripEnd);
	lua_register(m_L, "IsEndScript",func_IsScriptEnd);

	lua_register(m_L, "IO_GetInputStatus", func_IO_GetInputStatus);
	lua_register(m_L, "IO_GetOutputStatus", func_IO_GetOutputStatus);
	lua_register(m_L, "IO_SetOutput", func_IO_SetOutput);
	
	lua_register(m_L, "Proc_GetRunMode", func_Proc_GetRunMode);
	lua_register(m_L, "Proc_SetRunMode", func_Proc_SetRunMode);
	lua_register(m_L, "Proc_GetRunType", func_Proc_GetRunType);
	lua_register(m_L, "Proc_SetRunType", func_Proc_SetRunType);
	lua_register(m_L, "Proc_SetRunAbort", func_Proc_SetRunAbort);
	lua_register(m_L, "Proc_GetMessage", func_Proc_GetMessage);
	lua_register(m_L, "Proc_SetMessage", func_Proc_SetMessage);

	lua_register(m_L, "Proc_GetStep", func_Proc_GetStep);
	lua_register(m_L, "Proc_SetStep", func_Proc_SetStep);

	lua_register(m_L, "Proc_GetStateInteger", func_Proc_GetStateInteger);
	lua_register(m_L, "Proc_SetStateInteger", func_Proc_SetStateInteger);
	lua_register(m_L, "Proc_GetStateDouble", func_Proc_GetStateDouble);
	lua_register(m_L, "Proc_SetStateDouble", func_Proc_SetStateDouble);

	lua_register(m_L, "Proc_SetTimer", func_Proc_SetTimer);
	lua_register(m_L, "Proc_IsTimeOver", func_Proc_IsTimeover);

	char tmp[255];
	sprintf_s(tmp,255,"ScriptHandle = %d",m_Handle);
	luaL_dostring(m_L,tmp);
}

void CCScript::SetScriptFile(CString ScriptFileName,unsigned long IntervalTime,bool bRun)
{
	m_strScriptFileName = ScriptFileName;
	m_RunIntervalTime = IntervalTime;

	if(ScriptFileName != "" && bRun && IsStopped() == TRUE) Start();
}

unsigned CCScript::ThreadFunction(void)
{
	clock_t timer;

	m_bExitScript = false;

	SetThreadPriority(m_hThread,THREAD_PRIORITY_IDLE);

	/////////////////////////////////////
	//  ** Add global function for Lua **
	/////////////////////////////////////
	//	Robot Control (moving, homing)
	//	I/O -- Input / output status, output On/Off
	//	Error Message Handling (Current Message No, Set Error Message)
	//	MessageBox
	//	Run/Stop/Resume/Abort Process, Program version
	//	Load/Save Program, Current Program Name
	//	Temperature status, control
	//	Weighting status, control
	//	PCB Inspection information, Bad mark information
	//	Barcode
	
	//	Dispensing Status,Control
	//	Unit Select/De-Select
	//	Debug - Process Step/Timer
	//
	//	TCP/IP, RS232C -- MES, SECS , GEMS
	//	Sequence control
	//	Disk Control (Data Save/Load)
	//	Windows , DialogBox
	//	Extension Device,

	//  ** Sequence Control **
	//  퍼지가 OFF된 후 퍼지노즐에에 뭍은 용액이 충분히 떨어질 수 있도록 10초의 시간을 더 준다
	//  별도로 추가된 탱크에서 밸브로 용액이 공급될 때 I/O를 제어한다.
	//
	//  ** Situation Event **
	//  시작 후 Dispenser에 작업을 넘기기 전까지 제품을 핸들링하는 이벤트 (예:  BeltConveyor, Shuttle Conveyor , Fliiper, Vacuum unit)
	//  제품을 받는 Interface, 디스펜싱 후 제품을 넘기는 Interface (SMEMA interface ,  상위장비와 interface)
	//  if(isLoadScript()){
	//		if(isAvailableFunc("EVENT_ReceiveDevice"){				// Script에서 제품받는 함수가 정의 되있는가?
	//			lua_call(L,"EVENT_ReceiveDevice");					// Script의 함수를 실행한다.
	//			bReceive = lua_tointeger(L,1) ? true : false;	// 제품을 받았다.
	//			nDeviceExistInfo = lua_tointeger(L,2);			// 제품 몇개를 받았는가? 배열정보
	//			if(bReceive){
	//				gProcDispenser.bRequestDevice = true;		// 디스펜싱을 시작해라
	//				while(gProcDispenser.bRequestDevice == true) Sleep(10);	// 작업이 완료되었는가?
	//				if(isAvailableFunc("EVENT_TransferDevice"){		// Script에서 제품보내는 함수가 정의 되있는가?
	//
	//------------------------------------------------
	//   SMEMA Interface in Lua
	//------------------------------------------------
	//	INP_BOARD_CHECK_INRAIL = 10
	//	OUT_SMEMA_MACHINE_READY = 11
	//	INP_SMEMA_BOARD_AVAILABLE = 11
	//
	//	function SMEMA_SetMachineReady(Value)
	//		IO_SetOutput(OUT_SMEMA_MACHINE_READY,Value)
	//	end
	//
	//	function SMEMA_GetBoardAvailable()
	//		return IO_GetInputStatus(INP_SMEMA_BOARD_AVAILABLE)
	//	end
	//
	//	repeat
	//		SMEMA_SetMachineReady(0);
	//		while (SMEMA_GetBoardAvailable() == 0 and IO_GetInputStatus(INP_BOARD_CHECK_INRAIL) == 0) do
	//		end
	//		SMEMA_SetMachineReady(1)
	//		Proc_SetTimer(10,5000)
	//		while (Proc_IsTimeOver(10) == 0 or IO_GetInputStatus(INP_BOARD_CHECK_INRAIL) == 0) do
	//		end
	//		SMEMA_SetMachineReady(0)
	//		if Proc_IsTimeOver(10) == 0 then
	//			-- 제품진입성공
	//		end
	//	until Proc_GetRunMode() == 1
	//	


	if(m_L){
		lua_close(m_L);
		m_L = NULL;
	}
	
	if(m_strScriptFileName != ""){
		// 매번 파일을 읽어 처리
		// 매번 파일을 읽기위해 새로 Lua가 생성되므로 Lua에서 선언된 변수는 한번만 사용할 수 있으므로 시퀜스의 Step으로 사용할 수 없다.
		do{
			m_L = luaL_newstate();
			if (m_L) {
				luaL_openlibs(m_L);
				RegisterFunctions();
				CStringA strFileName = CStringA(m_strPath + _T("\\Script\\") + m_strScriptFileName);
				if(luaL_dofile(m_L, strFileName)){
					MessageBoxA(AfxGetMainWnd()->GetSafeHwnd(),lua_tostring(m_L, -1),"Script syntax error",MB_OK + MB_ICONEXCLAMATION);
					lua_close(m_L);
					m_L = NULL;
					return FALSE;
				}
				/*
				//Lua에서 사용자가 정의한 EVENT_ReceiveDevice 함수가 있으면 실행
				lua_getglobal(m_L, "EVENT_ReceiveDevice");
				if (!lua_isfunction(m_L, -1)) {
					lua_close(m_L);
					m_L = NULL;
					AfxMessageBox("IReceiveDevice is not define\n");
					return FALSE;
				}else{
					if(lua_pcall(m_L, 0, 0, 0)){
						MessageBox(AfxGetMainWnd()->GetSafeHwnd(),lua_tostring(m_L, -1),"Script syntax error",MB_OK + MB_ICONEXCLAMATION);
						lua_close(m_L);
						m_L = NULL;
						return FALSE;
					}
				}
				*/
				lua_close(m_L);
				m_L = NULL;
				if(m_RunIntervalTime > 0){
					_TimerReset(timer);
					while(IsStopped() == FALSE && m_bExitScript == false && _GetTimer(timer) < m_RunIntervalTime) Sleep(10);
				}
			}else
				return FALSE;
		}while(IsStopped() == FALSE && m_bExitScript == false && m_RunIntervalTime > 0);
		return TRUE;

		// 한번읽어 계속처리함. 내부 변수를 사용가능
		/*
		m_L = luaL_newstate();
		if (m_L) {
			luaL_openlibs(m_L);
			RegisterFunctions();
			if(luaL_loadfile(m_L, m_strScriptFileName)){
				MessageBox(AfxGetMainWnd()->GetSafeHwnd(),lua_tostring(m_L, -1),"Script syntax error",MB_OK + MB_ICONEXCLAMATION);
				lua_close(m_L);
				m_L = NULL;
				return FALSE;
			}
		}else{
			AfxMessageBox("Lua new state error");
			lua_close(m_L);
			m_L = NULL;
			return FALSE;
		}
		int ptop;
		do{
			//if(lua_pcall(m_L, 0, LUA_MULTRET, 0)){
			ptop = lua_gettop(m_L);
			if(lua_pcall(m_L, 0, 0, 0)){
				MessageBox(AfxGetMainWnd()->GetSafeHwnd(),lua_tostring(m_L, -1),"Script syntax error",MB_OK + MB_ICONEXCLAMATION);
				lua_close(m_L);
				m_L = NULL;
				return FALSE;
			}
			if(m_RunIntervalTime > 0){
				_TimerReset(timer);
				while(IsStopped() == FALSE && m_bExitScript == false && _GetTimer(timer) < m_RunIntervalTime) Sleep(10);
				lua_settop(m_L,ptop);
			}
		}while(IsStopped() == FALSE && m_bExitScript == false && m_RunIntervalTime > 0);
		return TRUE;
		*/
	}
	return FALSE;
}

//
//
// Global C++ functions for lua
//
//

int CCScript::GetScripHandle(lua_State *L)
{
	lua_getglobal(L, "ScriptHandle");
    int Handle = lua_tointeger(L, -1);
	if(Handle < 0 || Handle >= 50) return -1;
	return Handle;
}

int  CCScript::func_ScripEnd(lua_State *L)
{
	int Handle = GetScripHandle(L);
	if(Handle != -1) m_pScripts[Handle]->m_bExitScript = true;
	return 0;
}

int  CCScript::func_IsScriptEnd(lua_State *L)
{
	int Handle = GetScripHandle(L);
	if(Handle != -1){
		lua_pushboolean(L,m_pScripts[Handle]->m_bExitScript);
		return 1;
	}
	return 0;
}

// IO_GetInputStatus(InputNumber)
// return :
//			Input Status (integer) , 0: OFF, 1:ON
int CCScript::func_IO_GetInputStatus(lua_State *L)
{
	// 순간적인 노이즈를 제거하기 위한 필터를 자체적으로 제공한다.
	if(lua_gettop(L) > 0){
		int input_no = lua_tointeger(L, 1);
		int OnCount = 0,OffCount = 0;
		int count = 0;
		while(count++ < 10){	//10msec동안 센서신호 상태를 모니터링한다.
			Sleep(1);
			//if(gIO.GetInputPort(input_no)) OnCount++;
			//else OffCount++;
		}
		lua_pushinteger(L, OnCount > OffCount ? 1 : 0);
		return 1;
	}
	return 0;
}

// IO_GetOutputStatus(InputNumber)
// return :
//			Output Status (integer) , 0: OFF, 1:ON
int CCScript::func_IO_GetOutputStatus(lua_State *L)
{
	if(lua_gettop(L) > 0){
		int output_no = lua_tointeger(L, 1);
		//lua_pushinteger(L, gIO.GetOutputPort(output_no) ? 1 : 0);
		return 1;
	}
	return 0;
}

int CCScript::func_IO_SetOutput(lua_State *L)
{
	if(lua_gettop(L) > 1){
		int output_no = lua_tointeger(L, 1);
		int value = lua_tointeger(L, 2);
		//gIO.SetOutputPort(output_no,value ? true : false);
	}
	return 0;
}


int CCScript::func_Proc_GetRunMode(lua_State *L)
{
	//lua_pushinteger(L, gProcess.m_bRunMode ? 1 : 0);
	return 1;
}

int CCScript::func_Proc_SetRunMode(lua_State *L)
{
	if(lua_gettop(L) > 0){
		//gProcess.SetRunMode(lua_tointeger(L, 1) ? true : false);
	}
	return 0;
}

int CCScript::func_Proc_GetRunType(lua_State *L)
{
	//lua_pushinteger(L, gProcDispenser.m_RunType);
	return 1;
}

int CCScript::func_Proc_SetRunType(lua_State *L)
{
	if(lua_gettop(L) > 0){
		//gProcDispenser.m_RunType = lua_tointeger(L, 1);
	}
	return 0;
}

int CCScript::func_Proc_SetRunAbort(lua_State *L)
{
	//gProcDispenser.m_bAbortRun = true;
	return 0;
}

int CCScript::func_Proc_GetMessage(lua_State *L)
{
	//lua_pushinteger(L, gMessage.m_nMessageNo);
	return 1;
}

int CCScript::func_Proc_SetMessage(lua_State *L)
{
	if(lua_gettop(L) > 0){
		//gMessage.MessageNo(lua_tointeger(L, 1));
	}
	return 0;
}

int CCScript::func_Proc_GetStep(lua_State *L)
{
	int Handle = GetScripHandle(L);
	if(Handle != -1){
		if(lua_gettop(L) > 0){
			int StepNo = lua_tointeger(L, 1);
			if(StepNo >= 0 && StepNo < 50) lua_pushinteger(L, m_pScripts[Handle]->m_ProcStep[StepNo]);
			else lua_pushinteger(L, 0);
			return 1;
		}
	}
	return 0;
}

int CCScript::func_Proc_SetStep(lua_State *L)
{
	int Handle = GetScripHandle(L);
	if(Handle != -1){
		if(lua_gettop(L) > 1){
			int StepNo = lua_tointeger(L, 1);
			if(StepNo >= 0 && StepNo < 50) m_pScripts[Handle]->m_ProcStep[StepNo] = lua_tointeger(L, 2);
		}
	}
	return 0;
}


int CCScript::func_Proc_GetStateInteger(lua_State *L)
{
	if(lua_gettop(L) > 0){
		int StepNo = lua_tointeger(L, 1);
		if(StepNo >= 0 && StepNo < 50) lua_pushinteger(L, m_ProcState_integer[StepNo]);
		else lua_pushinteger(L, 0);
		return 1;
	}
	return 0;
}

int CCScript::func_Proc_SetStateInteger(lua_State *L)
{
	if(lua_gettop(L) > 1){
		int StepNo = lua_tointeger(L, 1);
		if(StepNo >= 0 && StepNo < 50) m_ProcState_integer[StepNo] = lua_tointeger(L, 2);
	}
	return 0;
}

int CCScript::func_Proc_GetStateDouble(lua_State *L)
{
	if(lua_gettop(L) > 0){
		int StepNo = lua_tointeger(L, 1);
		if(StepNo >= 0 && StepNo < 50) lua_pushnumber(L, m_ProcState_double[StepNo]);
		else lua_pushnumber(L, 0);
		return 1;
	}
	return 0;
}

int CCScript::func_Proc_SetStateDouble(lua_State *L)
{
	if(lua_gettop(L) > 1){
		int StepNo = lua_tointeger(L, 1);
		if(StepNo >= 0 && StepNo < 50) m_ProcState_double[StepNo] = lua_tonumber(L, 2);
	}
	return 0;
}

int CCScript::func_Proc_SetTimer(lua_State *L)
{
	int Handle = GetScripHandle(L);
	if(Handle != -1){
		if(lua_gettop(L) > 1){
			int StepNo = lua_tointeger(L, 1);
			if(StepNo >= 0 && StepNo < 50){
				m_pScripts[Handle]->m_ProcTimer[StepNo].SetValue = (long)lua_tonumber(L, 2);
				_TimerReset(m_pScripts[Handle]->m_ProcTimer[StepNo].Timer);
			}
		}
	}
	return 0;
}

int CCScript::func_Proc_IsTimeover(lua_State *L)
{
	int Handle = GetScripHandle(L);
	if(Handle != -1){
		if(lua_gettop(L) > 0){
			int StepNo = lua_tointeger(L, 1);
			if(StepNo >= 0 && StepNo < 50) lua_pushinteger(L, _GetTimer(m_pScripts[Handle]->m_ProcTimer[StepNo].Timer) < m_pScripts[Handle]->m_ProcTimer[StepNo].SetValue ? 0 : 1);
			else lua_pushnumber(L, 1);
			return 1;
		}
	}
	return 0;
}
