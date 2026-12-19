#pragma once
#include "afxwin.h"
#include "DlgDebug.h"

class CDebugThread :
	public CWinThread
{
	DECLARE_DYNCREATE(CDebugThread)

public:
	CDebugThread();
	~CDebugThread();

	virtual BOOL InitInstance();
	virtual int Run();

	CDlgDebug *m_pDlgDebug;
	
};

