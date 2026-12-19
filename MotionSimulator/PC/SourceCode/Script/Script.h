// Script.h: interface for the CCScript class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SCRIPT_H__C196D99C_683A_44DD_A4AA_CF2A26F1E634__INCLUDED_)
#define AFX_SCRIPT_H__C196D99C_683A_44DD_A4AA_CF2A26F1E634__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Lua/include/lua.hpp"
#include "..\CbyThread.h"

#define MAX_SCRIPT_COUNT	50

class CCScript : public CbyThread
{
public:
	CCScript();
	virtual ~CCScript();

	CString		m_strPath;
	bool		m_bExitScript;
	CString		m_strScriptFileName;
	
	lua_State *m_L;

	void		StopScript();
	int			GetHandle(){return m_Handle;};
	void		RegisterFunctions();
	void		SetScriptFile(CString ScriptFileName,unsigned long IntervalTime = 10,bool bRun = false);
	unsigned	ThreadFunction(void);

private:
	unsigned long	m_RunIntervalTime;

	static int		m_HandleCount;
	int				m_Handle;

	int		m_ProcStep[50];	//Process Step
	struct _PROCTIMER{
		unsigned long		SetValue;
		unsigned long		Timer;
	} m_ProcTimer[50];

	// Shared Memory in each Script
	static CCScript *m_pScripts[];
	static int		m_ProcState_integer[];	//Process State;
	static double	m_ProcState_double[];	//Process State;
	// shared memory

	
	
protected:
	static int GetScripHandle(lua_State *L);
	static int func_ScripEnd(lua_State *L);
	static int func_IsScriptEnd(lua_State *L);

	static int func_IO_GetInputStatus(lua_State *L);
	static int func_IO_GetOutputStatus(lua_State *L);
	static int func_IO_SetOutput(lua_State *L);

	static int func_Proc_GetRunMode(lua_State *L);
	static int func_Proc_SetRunMode(lua_State *L);
	static int func_Proc_GetRunType(lua_State *L);
	static int func_Proc_SetRunType(lua_State *L);
	static int func_Proc_SetRunAbort(lua_State *L);

	static int func_Proc_GetMessage(lua_State *L);
	static int func_Proc_SetMessage(lua_State *L);

	static int func_Proc_GetStep(lua_State *L);
	static int func_Proc_SetStep(lua_State *L);
	
	static int func_Proc_GetStateInteger(lua_State *L);
	static int func_Proc_SetStateInteger(lua_State *L);
	static int func_Proc_GetStateDouble(lua_State *L);
	static int func_Proc_SetStateDouble(lua_State *L);

	static int func_Proc_SetTimer(lua_State *L);
	static int func_Proc_IsTimeover(lua_State *L);
};

#endif // !defined(AFX_SCRIPT_H__C196D99C_683A_44DD_A4AA_CF2A26F1E634__INCLUDED_)
