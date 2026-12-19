
// TwoWiggle.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "TwoWiggleDlg.h"
#include <mmsystem.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//#import "simtools/Game_PluginAPI.tlb" no_namespace

// CTwoWiggleApp

BEGIN_MESSAGE_MAP(CTwoWiggleApp, CWinApp)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()


// CTwoWiggleApp construction

CTwoWiggleApp::CTwoWiggleApp()
{
	// support Restart Manager
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;

	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
	gGame = NULL;
	gMotion = NULL;

	SetArrangeAppDirectory();
}


// The one and only CTwoWiggleApp object

CTwoWiggleApp theApp;

bool gGameStartFlag;
// CTwoWiggleApp initialization

BOOL CTwoWiggleApp::InitInstance()
{
	// InitCommonControlsEx() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// Set this to include all the common control classes you want to use
	// in your application.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}

	AfxEnableControlContainer();

	// Create the shell manager, in case the dialog contains
	// any shell tree view or shell list view controls.
	CShellManager *pShellManager = new CShellManager;

	// Activate "Windows Native" visual manager for enabling themes in MFC controls
	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	//SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	m_hMutexOneInstance = ::CreateMutex(NULL, TRUE, _T("TwoWigglePlayer"));
	
	gGameStartFlag = false;

	if (::GetLastError() == ERROR_ALREADY_EXISTS)
	{
		HWND hWnd = FindWindow(NULL, _T("TwoWigglePlayer"));
		AfxMessageBox(_T("프로그램이 이미 실행 중입니다.\n화면에 나타나지 않았다면 작업관리자에서 직접 제거한 후 다시 실행하세요."));
		if (hWnd != 0) SetForegroundWindow(hWnd);
		return FALSE;
	}

	SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
	timeBeginPeriod(1);

	gGame = &gGame_ProjectCars;

	gINI.Load();

	gMotion = &gMotion_Arduino;
	gMotion->SetGame(gGame);


	gGame->SetEventHandler(PluginEventHandler);
	gGame->ConnectToGame();
	DoEvents(1000);
	gGame->Start();

	if (gINI.m_MotionSimulator.CommPortNo > 0) {
		while (gMotion->Open(gINI.m_MotionSimulator.CommPortNo, gINI.m_MotionSimulator.Baudrate) == false) {// 5, 250000);// CBR_115200);
			if (MessageBox(NULL, _T("Retry connect to motion simulator?"), _T("Error"), MB_YESNO | MB_ICONEXCLAMATION) != IDYES) break;
		}

	}

	CTwoWiggleDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();

	gGame->Stop();

	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}
	else if (nResponse == -1)
	{
		TRACE(traceAppMsg, 0, "Warning: dialog creation failed, so application is terminating unexpectedly.\n");
		TRACE(traceAppMsg, 0, "Warning: if you are using MFC controls on the dialog, you cannot #define _AFX_NO_MFC_CONTROLS_IN_DIALOGS.\n");
	}

	// Delete the shell manager created above.
	if (pShellManager != NULL)
	{
		delete pShellManager;
	}

#ifndef _AFXDLL
	ControlBarCleanUp();
#endif

	// Since the dialog has been closed, return FALSE so that we exit the
	// application, rather than start the application's message pump.
	::CloseHandle(m_hMutexOneInstance);
	return FALSE;
}


int CTwoWiggleApp::ExitInstance()
{
	// TODO: Add your specialized code here and/or call the base class
	if (m_hMutexOneInstance)
		::ReleaseMutex(m_hMutexOneInstance);
	timeEndPeriod(0);


	return CWinApp::ExitInstance();
}

int PluginEventHandler(CPluginGame *pGame, CPluginGame::_PLUG_MSG Message, LPARAM Para1, LPARAM Para2)
{
	static double cFilter[7],cRoll,cPitch,cHeave,cTraction,cWind;
	static LPARAM cMotion;
	CWnd *pWnd = pGame->GetParent();
	cFilter[0] = gINI.Do_DOFFilter(0, pGame->m_Geometry.m_Roll);
	cFilter[1] = gINI.Do_DOFFilter(1, pGame->m_Geometry.m_Pitch);
	cFilter[2] = gINI.Do_DOFFilter(2, pGame->m_Geometry.m_Yaw);
	cFilter[3] = gINI.Do_DOFFilter(3, pGame->m_Geometry.m_Sway);
	cFilter[4] = gINI.Do_DOFFilter(4, pGame->m_Geometry.m_Surge);
	cFilter[5] = gINI.Do_DOFFilter(5, pGame->m_Geometry.m_Heave);
	cFilter[6] = pGame->m_Geometry.m_TractionLoss;
	cWind = gINI.Do_WindEffect(pGame->m_Geometry.m_Speed);

	switch (Message) {
		case CPluginGame::PM_TELEMETRYDATA:
		{
				switch (gMotion->m_MotionBaseName) {
					case CMotionBase::_MOTIONBASE_VMAXX3:
					case CMotionBase::_MOTIONBASE_EMAXX3:
					case CMotionBase::_MOTIONBASE_EMAXX3_2:
						cRoll = cFilter[0] + cFilter[3] + 128;
						cPitch = cFilter[1] + cFilter[4] + 128;
						cHeave = cFilter[5] + 128;
						cTraction = cFilter[6] + 128;
						switch (pGame->m_GameName) {
							case CPluginGame::_GAMENAME_FSX:
							case CPluginGame::_GAMENAME_NOLIMITS2:
								break;
							default:
							/*
							case CPluginGame::_GAMENAME_ASSETTOCORSA:
							case CPluginGame::_GAMENAME_DIRT2:
							case CPluginGame::_GAMENAME_DIRTRALLY:
							case CPluginGame::_GAMENAME_DIRTRALLY2:
							case CPluginGame::_GAMENAME_GRIDAUTOSPORT:
							case CPluginGame::_GAMENAME_GTA5:
							case CPluginGame::_GAMENAME_IRACING:
							case CPluginGame::_GAMENAME_PROJECTCARS:
							case CPluginGame::_GAMENAME_PROJECTCARS2:
							case CPluginGame::_GAMENAME_FORZA_HORIZON4:
							case CPluginGame::_GAMENAME_KARTKRAFT:
							case CPluginGame::_GAMENAME_SIMTOOLS:
							*/
								// Compensates for the problem where, when not in a collision, a hard brake is treated as maximum pitch and buries the fine vibration handling
								if (pGame->m_MotionFilter.m_bCollisionEffect[_DOF_SURGE] == false) {
									if (cPitch > 255) cPitch = 255 - (pGame->m_MotionFilter.GetHighPassFilterActualLimit(_DOF_SURGE) * 2) + pGame->m_Geometry.m_SuspensionPitch;
									else if (cPitch < 0) cPitch = 0 + (pGame->m_MotionFilter.GetHighPassFilterActualLimit(_DOF_SURGE) * 2) + pGame->m_Geometry.m_SuspensionPitch;
								}
								else {//On collision, do not apply Scale and use the original data. Applying Scale can weaken the feel of the impact.
									cPitch = cFilter[1] + pGame->m_Geometry.m_Surge + 128;
								}

								//On collision, do not apply Scale and use the original data. Applying Scale can weaken the feel of the impact.
								if (pGame->m_MotionFilter.m_bCollisionEffect[_DOF_SWAY] == true) {
									cRoll = cFilter[0] + pGame->m_Geometry.m_Sway + 128;
								}
								break;
						}
						((CArduinoMotionBase *)gMotion)->SetMotionPosition(cRoll,cPitch,cHeave,cWind);
						break;
				}
			if (pWnd) {
				if(pWnd->GetSafeHwnd() && pWnd->IsWindowVisible()) pWnd->SendMessage(WM_TELEMETRYDATA, 0, Para1);
			}
			if (gpWndTelemetryLog) {
				gpWndTelemetryLog->SendMessage(WM_TELEMETRYDATA, 0, (LPARAM)cFilter);
			}
		}
		break;
		case CPluginGame::PM_GAMESTART:
			gGameStartFlag = true;
			break;
		case CPluginGame::PM_GAMEEND:
			if (gGameStartFlag) {
				gGameStartFlag = false;
				gINI.m_GameCount++;
				gINI.Save(false);
				if (pWnd) {
					if (pWnd->GetSafeHwnd() && pWnd->IsWindowVisible()) pWnd->SendMessage(WM_TELEMETRYDATA, NULL, NULL);
				}
			}
			break;
	}
	return 0;
}

bool SyncSimulatorHandler(void *pParent, void *pReceiveData, int Length)
{
	BYTE *pData = (BYTE *)pReceiveData;
	if (pReceiveData && Length > 3 && pData[0] == 'X' && pData[Length - 1] == 'E') {
		switch (pData[1]) {
		case '!':
			switch (pData[2]) {
			case 'T':// Set Target Position in slave PC   // X!T{000}{000}{000}{000}E
				if (gINI.m_MotionSyncInfo.bHostMode == false) {
					if (gMotion->IsRunningMotion()) {
						switch (gMotion->m_MotionBaseName) {
						case CMotionBase::_MOTIONBASE_VMAXX3:
						case CMotionBase::_MOTIONBASE_EMAXX3:
						case CMotionBase::_MOTIONBASE_EMAXX3_2:
							((CArduinoMotionBase *)gMotion)->SetMotionPosition(
								(double)_gStringToIntegerWithLength(&pData[3], 3),
								(double)_gStringToIntegerWithLength(&pData[6], 3),
								(double)_gStringToIntegerWithLength(&pData[6], 3),0);
							return true;
						}
					}
				}
				break;
			case 'S':// Request Start Game from Host PC
				if(gINI.m_MotionSyncInfo.bHostMode == false) ((CTwoWiggleDlg *)AfxGetMainWnd())->m_PanelMonitor.OnBnClickedButtonStartRacing();//check slave mode
				break;
			}
		case '?':
			break;
		default:
			break;
		}
	}
	return false;
}

