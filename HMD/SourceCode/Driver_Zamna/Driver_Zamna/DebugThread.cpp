#include "stdafx.h"
#include "DebugThread.h"
#include "resource.h"

IMPLEMENT_DYNCREATE(CDebugThread, CWinThread)

CDebugThread::CDebugThread()
{
}


CDebugThread::~CDebugThread()
{
}

BOOL CDebugThread::InitInstance()
{
	MessageBox(NULL, _T("Init"), _T("VR"), MB_OK);
	//m_pDlgDebug = new CDlgDebug();
	//m_pDlgDebug->Create(IDD_DIALOG_DEBUG);
	//m_pDlgDebug->ShowWindow(SW_SHOW);
	//m_pDlgDebug->UpdateWindow();
	return TRUE;
}	

int CDebugThread::Run()
{
	MessageBox(NULL, _T("Init"), _T("VR"), MB_OK);
	//m_pDlgDebug->Create(IDD_DIALOG_DEBUG);
	/*m_pDlgDebug = new CDlgDebug();
	m_pDlgDebug->Create(IDD_DIALOG_DEBUG);
	m_pDlgDebug->ShowWindow(SW_SHOW);
	m_pDlgDebug->UpdateWindow();*/
	return 0;
}