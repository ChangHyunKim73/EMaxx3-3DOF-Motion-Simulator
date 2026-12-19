// Driver_Zamna.cpp : 해당 DLL의 초기화 루틴을 정의합니다.
//

#include "stdafx.h"
#include "Driver_Zamna.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//
//TODO: 이 DLL이 MFC DLL에 대해 동적으로 링크되어 있는 경우
//		MFC로 호출되는 이 DLL에서 내보내지는 모든 함수의
//		시작 부분에 AFX_MANAGE_STATE 매크로가
//		들어 있어야 합니다.
//
//		예:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// 일반적인 함수 본문은 여기에 옵니다.
//		}
//
//		이 매크로는 MFC로 호출하기 전에
//		각 함수에 반드시 들어 있어야 합니다.
//		즉, 매크로는 함수의 첫 번째 문이어야 하며 
//		개체 변수의 생성자가 MFC DLL로
//		호출할 수 있으므로 개체 변수가 선언되기 전에
//		나와야 합니다.
//
//		자세한 내용은
//		MFC Technical Note 33 및 58을 참조하십시오.
//

// CDriver_ZamnaApp

BEGIN_MESSAGE_MAP(CDriver_ZamnaApp, CWinApp)
END_MESSAGE_MAP()


// CDriver_ZamnaApp 생성

CDriver_ZamnaApp::CDriver_ZamnaApp()
{
	// TODO: 여기에 생성 코드를 추가합니다.
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.
}


// 유일한 CDriver_ZamnaApp 개체입니다.

CDriver_ZamnaApp theApp;

CHMDInterface gHMDInterface;
CDebugThread *gpDebugThread = NULL;
CDlgDebug *gpDlgDebug = NULL;


// CDriver_ZamnaApp 초기화

BOOL CDriver_ZamnaApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}

	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	//CDebugThread*  gpDebugThread = new CDebugThread();
	//gpDebugThread->CreateThread();
	//gpDebugThread->ResumeThread();
	//gpDebugThread = ::AfxBeginThread(RUNTIME_CLASS(CDebugThread));

	/*
	gpDlgDebug = new CDlgDebug;
	m_pMainWnd = gpDlgDebug;
	gpDlgDebug->Create(IDD_DIALOG_DEBUG, AfxGetMainWnd());
	gpDlgDebug->ShowWindow(SW_SHOW);
	gpDlgDebug->UpdateWindow();
	gpDlgDebug->ShowWindow(SW_SHOW);
	*/

	/*
	clock_t tmr;
	_TimerReset(tmr);
	MSG Msg;
	while (_GetTimer(tmr) < 10000) {
		if (PeekMessage(&Msg, 0, 0, 0, PM_REMOVE)) {
			if (Msg.hwnd == gpDlgDebug->m_hWnd || gpDlgDebug->m_hWnd == GetParent(Msg.hwnd)) {
				TranslateMessage(&Msg);
				DispatchMessage(&Msg);
			}
		}
		//Sleep(0);
	}
	*/
	//m_thread = AfxBeginThread(RunDialogThread, this, THREAD_PRIORITY_NORMAL);

	return TRUE;
}


int CDriver_ZamnaApp::ExitInstance()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	//if (gpDlgDebug && gpDlgDebug->GetSafeHwnd() && gpDlgDebug->IsWindowVisible()) {
		//gpDlgDebug->DestroyWindow();
	//}
	
	return CWinApp::ExitInstance();
}
