// Driver_Zamna.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "Driver_Zamna.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//
//TODO: If this DLL is dynamically linked against the MFC DLLs,
//		any functions exported from this DLL which call into
//		MFC must have the AFX_MANAGE_STATE macro added at the
//		very beginning of the function.
//
//		For example:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// normal function body here
//
//		It is very important that this macro appear in each
//		function, prior to any calls into MFC.  This means that
//		it must appear as the first statement within the 
//		function, even before any object variable declarations
//		as their constructors may generate calls into the MFC
//		DLL.
//
//		Please see MFC Technical Notes 33 and 58 for additional
//		details.
//

// CDriver_ZamnaApp

BEGIN_MESSAGE_MAP(CDriver_ZamnaApp, CWinApp)
END_MESSAGE_MAP()


// CDriver_ZamnaApp construction

CDriver_ZamnaApp::CDriver_ZamnaApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CDriver_ZamnaApp object

CDriver_ZamnaApp theApp;

CHMDInterface gHMDInterface;
CDebugThread *gpDebugThread = NULL;
CDlgDebug *gpDlgDebug = NULL;


// CDriver_ZamnaApp initialization

BOOL CDriver_ZamnaApp::InitInstance()
{
	CWinApp::InitInstance();

	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}

	AFX_MANAGE_STATE(AfxGetStaticModuleState());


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
	}
	*/

	return TRUE;
}


int CDriver_ZamnaApp::ExitInstance()
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CWinApp::ExitInstance();
}
