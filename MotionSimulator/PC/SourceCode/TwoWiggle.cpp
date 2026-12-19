
// TwoWiggle.cpp : 응용 프로그램에 대한 클래스 동작을 정의합니다.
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


// CTwoWiggleApp 생성

CTwoWiggleApp::CTwoWiggleApp()
{
	// 다시 시작 관리자 지원
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;

	// TODO: 여기에 생성 코드를 추가합니다.
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.
	gGame = NULL;
	gMotion = NULL;

	SetArrangeAppDirectory();
}


// 유일한 CTwoWiggleApp 개체입니다.

CTwoWiggleApp theApp;

bool gGameStartFlag;
// CTwoWiggleApp 초기화

BOOL CTwoWiggleApp::InitInstance()
{
	// 응용 프로그램 매니페스트가 ComCtl32.dll 버전 6 이상을 사용하여 비주얼 스타일을
	// 사용하도록 지정하는 경우, Windows XP 상에서 반드시 InitCommonControlsEx()가 필요합니다.
	// InitCommonControlsEx()를 사용하지 않으면 창을 만들 수 없습니다.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// 응용 프로그램에서 사용할 모든 공용 컨트롤 클래스를 포함하도록
	// 이 항목을 설정하십시오.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}

	AfxEnableControlContainer();

	// 대화 상자에 셸 트리 뷰 또는
	// 셸 목록 뷰 컨트롤이 포함되어 있는 경우 셸 관리자를 만듭니다.
	CShellManager *pShellManager = new CShellManager;

	// MFC 컨트롤의 테마를 사용하기 위해 "Windows 원형" 비주얼 관리자 활성화
	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

	// 표준 초기화
	// 이들 기능을 사용하지 않고 최종 실행 파일의 크기를 줄이려면
	// 아래에서 필요 없는 특정 초기화
	// 루틴을 제거해야 합니다.
	// 해당 설정이 저장된 레지스트리 키를 변경하십시오.
	// TODO: 이 문자열을 회사 또는 조직의 이름과 같은
	// 적절한 내용으로 수정해야 합니다.
	//SetRegistryKey(_T("로컬 응용 프로그램 마법사에서 생성된 응용 프로그램"));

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

	//gHistory.AddSystemEventLog(CMSHistory::EVENT_POWERON, _T("Program start"));

	gGame->SetEventHandler(PluginEventHandler);
	gGame->ConnectToGame();
	DoEvents(1000);
	gGame->Start();

	if (gINI.m_MotionSimulator.CommPortNo > 0) {
		while (gMotion->Open(gINI.m_MotionSimulator.CommPortNo, gINI.m_MotionSimulator.Baudrate) == false) {// 5, 250000);// CBR_115200);
			if (MessageBox(NULL, _T("Retry connect to motion simulator?"), _T("Error"), MB_YESNO | MB_ICONEXCLAMATION) != IDYES) break;
		}
		//if (gMotion->Open(gINI.m_MotionSimulator.CommPortNo, gINI.m_MotionSimulator.Baudrate) == false) {
			//int portlist[128], portcount = 0;
			//int i1, i2, detectport;
			//portcount = DetectComPorts(portlist, 128);

		//}
	}

	CTwoWiggleDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();

	gGame->Stop();

	if (nResponse == IDOK)
	{
		// TODO: 여기에 [확인]을 클릭하여 대화 상자가 없어질 때 처리할
		//  코드를 배치합니다.
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: 여기에 [취소]를 클릭하여 대화 상자가 없어질 때 처리할
		//  코드를 배치합니다.
	}
	else if (nResponse == -1)
	{
		TRACE(traceAppMsg, 0, "경고: 대화 상자를 만들지 못했으므로 응용 프로그램이 예기치 않게 종료됩니다.\n");
		TRACE(traceAppMsg, 0, "경고: 대화 상자에서 MFC 컨트롤을 사용하는 경우 #define _AFX_NO_MFC_CONTROLS_IN_DIALOGS를 수행할 수 없습니다.\n");
	}

	// 위에서 만든 셸 관리자를 삭제합니다.
	if (pShellManager != NULL)
	{
		delete pShellManager;
	}

#ifndef _AFXDLL
	ControlBarCleanUp();
#endif

	// 대화 상자가 닫혔으므로 응용 프로그램의 메시지 펌프를 시작하지 않고  응용 프로그램을 끝낼 수 있도록 FALSE를
	// 반환합니다.
	::CloseHandle(m_hMutexOneInstance);
	return FALSE;
}



int CTwoWiggleApp::ExitInstance()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (m_hMutexOneInstance)
		::ReleaseMutex(m_hMutexOneInstance);
	timeEndPeriod(0);

	//gHistory.AddSystemEventLog(CMSHistory::EVENT_POWEROFF, _T("Program end"));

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
	//if(gINI.m_MotionSyncInfo.bHostMode && gINI.m_MotionSyncInfo.bMotionSync) gSyncSimulator.SendMotionData(cRoll, cPitch, cHeave, cTraction);

	switch (Message) {
		case CPluginGame::PM_TELEMETRYDATA:
		{
			//if (gMotion->IsRunningMotion()) {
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
								// 충돌상황이 아닐 때 급브레이크를 밟으면 최대의 피치로 처리되어 잔진동처리가 묻히는 문제를 보완
								if (pGame->m_MotionFilter.m_bCollisionEffect[_DOF_SURGE] == false) {
									if (cPitch > 255) cPitch = 255 - (pGame->m_MotionFilter.GetHighPassFilterActualLimit(_DOF_SURGE) * 2) + pGame->m_Geometry.m_SuspensionPitch;
									else if (cPitch < 0) cPitch = 0 + (pGame->m_MotionFilter.GetHighPassFilterActualLimit(_DOF_SURGE) * 2) + pGame->m_Geometry.m_SuspensionPitch;
								}
								else {//충동일 때 Scale 적용을 하지 않고 원래의 데이터를 사용한다. Scale을 사용할 경우 충격의 느낌이 작아질 수 있다.
									cPitch = cFilter[1] + pGame->m_Geometry.m_Surge + 128;
								}

								//충동일 때 Scale 적용을 하지 않고 원래의 데이터를 사용한다. Scale을 사용할 경우 충격의 느낌이 작아질 수 있다.
								if (pGame->m_MotionFilter.m_bCollisionEffect[_DOF_SWAY] == true) {
									cRoll = cFilter[0] + pGame->m_Geometry.m_Sway + 128;
								}
								break;
						}
						((CArduinoMotionBase *)gMotion)->SetMotionPosition(cRoll,cPitch,cHeave,cWind);
						break;
				}
			//}
			if (pWnd) {
				if(pWnd->GetSafeHwnd() && pWnd->IsWindowVisible()) pWnd->SendMessage(WM_TELEMETRYDATA, 0, Para1);
			}
			if (gpWndTelemetryLog) {
				//cMotion = cRoll | (cPitch << 8) | (cHeave << 16) | (cTraction << 24);
				//gpWndTelemetryLog->SendMessage(WM_TELEMETRYDATA, 0, cMotion);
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

