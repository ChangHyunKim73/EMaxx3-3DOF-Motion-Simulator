
// TwoWiggle.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CTwoWiggleApp:
// See TwoWiggle.cpp for the implementation of this class
//

class CTwoWiggleApp : public CWinApp
{
public:
	CTwoWiggleApp();

	HANDLE m_hMutexOneInstance;

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
	virtual int ExitInstance();
};

extern CTwoWiggleApp theApp;
int PluginEventHandler(CPluginGame *pGame, CPluginGame::_PLUG_MSG Message, LPARAM Para1, LPARAM Para2);
bool SyncSimulatorHandler(void *pParent, void *pReceiveData, int Length);