
// TwoWiggleDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "TwoWiggleDlg.h"
#include "afxdialogex.h"
#include "PanelLOG.h"
#include "PanelTuning.h"
#include "PanelSetup.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CTwoWiggleDlg dialog


CTwoWiggleDlg::CTwoWiggleDlg(CWnd* pParent /*=NULL*/)
	: CMSDialog(IDD_TWOWIGGLE_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_CurrentTabPageNo = 0;
	m_bufMSPanelIndex = 0;

	for (int Index = 0; Index < 6; Index++) {
		m_pTabButtons[Index] = NULL;
	}
}

void CTwoWiggleDlg::DoDataExchange(CDataExchange* pDX)
{
	CMSDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LABEL_ERROR_MESSAGE, m_lblErrorMessage);
	DDX_Control(pDX, IDC_LABEL_RUNSTATUS, m_lblRunStatus);
	DDX_Control(pDX, IDC_LABEL_CLOCK, m_lblClock);
	DDX_Control(pDX, IDC_LABEL_BUILDINFO, m_lblBuildInfo);
	DDX_Control(pDX, IDC_LABEL_LEVEL, m_lblLevel);
	DDX_Control(pDX, IDC_FRAME_TOP, m_FrameTop);
	DDX_Control(pDX, IDC_FRAME_LEFT, m_FrameLeft);
	DDX_Control(pDX, IDC_FRAME_BOTTOM, m_FrameBottom);
	DDX_Control(pDX, IDC_TAB_MAIN, m_TabMain);
	DDX_Control(pDX, IDC_TAB_SETUP, m_TabSetup);
	DDX_Control(pDX, IDC_TAB_TUNING, m_TabTuning);
	DDX_Control(pDX, IDC_TAB_LOG, m_TabLOG);
}

BEGIN_MESSAGE_MAP(CTwoWiggleDlg, CMSDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_WM_CLOSE()
	ON_WM_LBUTTONDOWN()
	ON_WM_NCHITTEST()
	ON_BN_CLICKED(IDC_TAB_MAIN, &CTwoWiggleDlg::OnBnClickedTabMain)
	ON_BN_CLICKED(IDC_TAB_SETUP, &CTwoWiggleDlg::OnBnClickedTabSetup)
	ON_BN_CLICKED(IDC_TAB_TUNING, &CTwoWiggleDlg::OnBnClickedTabTuning)
	ON_BN_CLICKED(IDC_TAB_LOG, &CTwoWiggleDlg::OnBnClickedTabLog)
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()


bool CTwoWiggleDlg::SelectTabPage(int PageNo)
{
	if (m_CurrentTabPageNo != PageNo) {
		if (m_bufMSPanelIndex > 1) if (SetPopPanel() == -1) return false;
		switch (PageNo) {
		case 0://Main
			break;
		case 1://LOG
			{
			CPanelLOG *pdlg = new CPanelLOG;
			SetPushPanel(pdlg, IDC_PANEL_LOG, _T("LOG"));
			}
			break;
		case 2://tuning
			{
				CPanelTuning *pdlg = new CPanelTuning;
				SetPushPanel(pdlg, IDC_PANEL_TUNING, _T("Tuning"));
			}
			break;
		case 3://setup
			{
				CPanelSetup *pdlg = new CPanelSetup;
				SetPushPanel(pdlg, IDC_PANEL_SETUP, _T("Setup"));
			}
			break;
		}

		CRect srect, prect;
		m_pTabButtons[PageNo]->GetWindowRect(prect);
		ScreenToClient(prect);
		m_pTabButtons[m_CurrentTabPageNo]->GetWindowRect(srect);
		ScreenToClient(srect);
		m_pTabButtons[m_CurrentTabPageNo]->MoveWindow(srect.left, srect.top, srect.Width(), prect.Height(), FALSE);
		m_pTabButtons[PageNo]->MoveWindow(prect.left, prect.top, prect.Width(), prect.Height() + 2, FALSE);

		m_pTabButtons[m_CurrentTabPageNo]->SetButtonColor(RGB(20, 21, 24));
		m_pTabButtons[m_CurrentTabPageNo]->SetTextColor(RGB(108, 108, 108));
		m_pTabButtons[PageNo]->SetButtonColor(RGB(124, 132, 144));
		m_pTabButtons[PageNo]->SetTextColor(RGB(255, 255, 255));
		m_CurrentTabPageNo = PageNo;
		return true;
	}
	return false;
}

void CTwoWiggleDlg::SetPushPanel(CMSPanel *pdlg, UINT IDDialog, CString panelTitle)
{
	CRect rect;

	if (m_bPaintWindow) {
		GetWindowRect(rect);
		SetWindowPos(&wndTopMost, rect.left, rect.top, rect.Width(), rect.Height(), SWP_SHOWWINDOW);
	}

	m_bufMSPanel[m_bufMSPanelIndex] = pdlg;
	m_bufMSPanelTitle.Add(panelTitle);

	pdlg->Create(IDDialog, theApp.m_pMainWnd);
	pdlg->SetWindowText(panelTitle);
	pdlg->ShowWindow(SW_SHOW);
	if (m_bufMSPanelIndex > 0) m_bufMSPanel[m_bufMSPanelIndex - 1]->ShowWindow(SW_HIDE);
	m_bufMSPanelIndex++;

	if (m_bPaintWindow) {
		SetWindowPos(&wndNoTopMost, rect.left, rect.top, rect.Width(), rect.Height(), SWP_SHOWWINDOW);
	}

}

int CTwoWiggleDlg::SetPopPanel()
{
	if (m_bufMSPanelIndex > 0) {
		m_bufMSPanelIndex--;
		if (m_bufMSPanelIndex > 0) {
			if (m_bufMSPanel[m_bufMSPanelIndex]->ClosePanel() == false) {
				m_bufMSPanelIndex++;
				return -1;
			}
			m_bufMSPanel[m_bufMSPanelIndex - 1]->ShowWindow(SW_SHOW);
			m_bufMSPanel[m_bufMSPanelIndex - 1]->SetFocus();
			m_bufMSPanel[m_bufMSPanelIndex - 1]->UpdatePanel();
		}
		m_bufMSPanel[m_bufMSPanelIndex]->DestroyWindow();
		m_bufMSPanelTitle.RemoveAt(m_bufMSPanelIndex);
	}
	return m_bufMSPanelIndex;
}

CMSPanel* CTwoWiggleDlg::CurrentPanel()
{
	if (m_bufMSPanelIndex > 0)
		return m_bufMSPanel[m_bufMSPanelIndex - 1];
	else
		return (CMSPanel *)NULL;
}


void CTwoWiggleDlg::UpdateUserLevel(int nLevel)
{
	if (nLevel == -1) nLevel = gINI.m_nCurrentPasswordLevel;
	CString tmpstr;
	switch (nLevel) {
	case 0:
		m_TabSetup.EnableWindow(FALSE);
		m_TabTuning.EnableWindow(FALSE);
		break;
	case 1:case 2:
		m_TabSetup.EnableWindow(FALSE);
		m_TabTuning.EnableWindow(TRUE);
		break;
	case 3:
		m_TabSetup.EnableWindow(TRUE);
		m_TabTuning.EnableWindow(TRUE);
		break;
	}

	switch (nLevel) {
	case 3:
		tmpstr = _T("Hardware Manager");
		break;
	case 2:
		tmpstr = _T("Master");
		break;
	case 1:
		tmpstr = _T("Engineer");
		break;
	default:
		tmpstr = _T("Operator");
		break;
	}
	m_lblLevel.SetText(_T("Level : ") + tmpstr);

	CurrentPanel()->UpdatePanel();
}

// CTwoWiggleDlg message handlers

BOOL CTwoWiggleDlg::OnInitDialog()
{
	m_strTitle = _T("V-Maxx3 Motion Simulator");
	m_bEnableMove = false;
	m_bVisibleCaptionBar = false;
	m_bDimmingBackground = false;

	CMSDialog::OnInitDialog();


	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	m_lblRunStatus.SetFontName(_T("Tahoma"));
	m_lblRunStatus.SetFontSize(26);
	m_lblRunStatus.SetFontBold(TRUE);
	m_lblRunStatus.SetTextColor(RGB(208, 50, 80));

	m_lblClock.SetFontSize(11);
	m_lblClock.SetTextColor(RGB(111, 125, 133));

	m_lblLevel.SetFontSize(12);
	m_lblLevel.SetTextColor(RGB(20, 110, 110));
	m_lblLevel.SetFont3D(TRUE);
	m_lblLevel.SetText3DHiliteColor(RGB(0, 86, 89));

	m_lblBuildInfo.SetFontSize(11);
	m_lblBuildInfo.SetTextColor(RGB(111, 125, 133));
	m_lblBuildInfo.SetText(_T("[Build %d]"), BUILD_NUMBER);

	m_lblErrorMessage.SetTextColor(RGB(255, 150, 150));
	m_lblErrorMessage.SetFontBold(TRUE);

	CRect rect;
	int Index, width, height;
	m_pTabButtons[0] = &m_TabMain;
	m_pTabButtons[1] = &m_TabLOG;
	m_pTabButtons[2] = &m_TabTuning;
	m_pTabButtons[3] = &m_TabSetup;

	m_FrameTop.GetWindowRect(rect);
	rect.OffsetRect(1, 0);
	m_FrameTop.MoveWindow(rect, FALSE);
	m_FrameBottom.GetWindowRect(rect);
	rect.OffsetRect(1, -1);
	m_FrameBottom.MoveWindow(rect, FALSE);

	m_TabMain.GetWindowRect(rect);
	ScreenToClient(rect);
	width = rect.Width();
	height = rect.Height();
	for (Index = 0; Index < 6; Index++) {
		if (m_pTabButtons[Index]) {
			m_pTabButtons[Index]->SetFontSize(120);
			if (Index > 0) {
				rect.OffsetRect(width, 0);
				m_pTabButtons[Index]->MoveWindow(rect, FALSE);
			}
		}
	}
	m_TabMain.GetWindowRect(rect);
	ScreenToClient(rect);
	m_TabMain.MoveWindow(rect.left, rect.top, rect.Width(), rect.Height() + 2, FALSE);

	m_TabMain.SetButtonColor(RGB(124, 132, 144));//RGB(255,255,255));
	m_TabMain.SetTextColor(RGB(255, 255, 255));//RGB(108,108,108));
	m_TabMain.SetIcon(IDI_ICON_TAB_PLAY);

	m_TabLOG.SetButtonColor(RGB(20, 21, 24));
	m_TabLOG.SetTextColor(RGB(108, 108, 108));
	m_TabLOG.SetIcon(IDI_ICON_TAB_LOG);

	m_TabTuning.SetButtonColor(RGB(20, 21, 24));
	m_TabTuning.SetTextColor(RGB(108, 108, 108));
	m_TabTuning.SetIcon(IDI_ICON_TAB_TUNING);

	m_TabSetup.SetButtonColor(RGB(20, 21, 24));
	m_TabSetup.SetTextColor(RGB(108, 108, 108));
	m_TabSetup.SetIcon(IDI_ICON_TAB_SETUP);

	if (gINI.m_MotionSimulator.CommPortNo < 1) {
		gMsgBox.MsgBox(_T("Setup"), _T("Controller Port is not assigned..\nPlease Assign communication port"));
		CMSTenKey tk;
		CString Value;
	reinput:;
		if (tk.GetValue(Value) == true) {
			gINI.m_MotionSimulator.CommPortNo = _ttoi(Value);
			gINI.Save();
			if (gINI.m_MotionSimulator.CommPortNo > 0) {
				while (gMotion->Open(gINI.m_MotionSimulator.CommPortNo, gINI.m_MotionSimulator.Baudrate) == false) {// 5, 250000);// CBR_115200);
					if (MessageBox(_T("Retry connect to motion simulator?"), _T("Error"), MB_YESNO | MB_ICONEXCLAMATION) != IDYES) break;
				}
			}
			else goto reinput;
		}

	}

	SetTimer(0, 500, NULL);

	SetPushPanel(&m_PanelMonitor, IDD_PANEL_MONITOR, _T("Monitor"));

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CTwoWiggleDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CMSDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CTwoWiggleDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CMSDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CTwoWiggleDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CTwoWiggleDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	switch (nIDEvent) {
		case 0:
			{
				CTime stm;
				stm = CTime::GetCurrentTime();
				m_lblClock.SetText(stm.Format(_T("%Y-%m-%d %H:%M:%S")));
				/*
				if (bRun != gProcess.m_bRunMode) {
					bRun = gProcess.m_bRunMode;
					m_lblRunStatus.SetText(bRun ? _T("RUN") : _T("STOP"));
					m_lblErrorMessage.SetText(bRun ? _T("Auto Running...") : _T("Ready to run..."));
					if (bRun) {
						m_btnPauseDown.ShowWindow(SW_HIDE);
						m_btnStart.ShowWindow(SW_HIDE);
						m_btnPauseUp.ShowWindow(SW_SHOW);
					}
					else {
						m_btnPauseUp.ShowWindow(SW_HIDE);
						m_btnPauseDown.ShowWindow(SW_HIDE);
						m_btnStart.ShowWindow(SW_HIDE);
					}
				}*/
			}
			break;
	
	}
	CMSDialog::OnTimer(nIDEvent);
}


void CTwoWiggleDlg::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	while (SetPopPanel() > 0);
	gGame->Stop();

	CMSDialog::OnClose();
}


void CTwoWiggleDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	
	CMSDialog::OnLButtonDown(nFlags, point);
}


LRESULT CTwoWiggleDlg::OnNcHitTest(CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	CPoint pt = point;
	CRect rect;
	CWnd *pWnd = GetDlgItem(IDC_FRAME_TOP);
	ScreenToClient(&pt);
	pWnd->GetWindowRect(&rect);
	ScreenToClient(&rect);

	if (rect.PtInRect(pt)) return HTCAPTION;//Move the window when the virtual title bar is clicked

	return CMSDialog::OnNcHitTest(point);
}


void CTwoWiggleDlg::OnBnClickedTabMain()
{
	// TODO: Add your control notification handler code here
	SelectTabPage(0);
}


void CTwoWiggleDlg::OnBnClickedTabSetup()
{
	// TODO: Add your control notification handler code here
	SelectTabPage(3);
}


void CTwoWiggleDlg::OnBnClickedTabTuning()
{
	// TODO: Add your control notification handler code here
	SelectTabPage(2);
}


void CTwoWiggleDlg::OnBnClickedTabLog()
{
	// TODO: Add your control notification handler code here
	SelectTabPage(1);
}


void CTwoWiggleDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if (nFlags == 0) {
		CWnd *pWnd;
		CRect rect;
		pWnd = GetDlgItem(IDC_BTN_USERLEVEL);
		pWnd->GetWindowRect(&rect);
		ScreenToClient(&rect);
		if (rect.PtInRect(point)) {
			int nLevel = gINI.GetUserLevel();
			UpdateUserLevel(nLevel);
		}
		else {
			// TODO: Add your message handler code here and/or call default
			pWnd = GetDlgItem(IDC_BTN_DEBUG);
			pWnd->GetWindowRect(&rect);
			ScreenToClient(&rect);
			if (rect.PtInRect(point)) {
				gMsgBox.MsgBox(_T("Debug"), _T("Not supported.."));
				/*
				CMenu menu;
				CPoint pt;

				GetCursorPos(&pt);
				VERIFY(menu.LoadMenu(IDR_POPUP_MENU1));

				CMenu* popup = menu.GetSubMenu(7);
				ASSERT(popup);
				UINT nState;
				nState = popup->GetMenuState(0, MF_BYPOSITION);
				popup->ModifyMenu(0, MF_BYPOSITION | nState, popup->GetMenuItemID(0), gLang.GetString(214) + _T(" ") + gLang.GetString(210));
				nState = popup->GetMenuState(2, MF_BYPOSITION);
				popup->ModifyMenu(2, MF_BYPOSITION | nState, popup->GetMenuItemID(2), gLang.GetString(239));
				nState = popup->GetMenuState(3, MF_BYPOSITION);
				popup->ModifyMenu(3, MF_BYPOSITION | nState, popup->GetMenuItemID(3), gLang.GetString(590));
				nState = popup->GetMenuState(4, MF_BYPOSITION);
				popup->ModifyMenu(4, MF_BYPOSITION | nState, popup->GetMenuItemID(4), gLang.GetString(241));

				CString menuname;
				popup->GetMenuString(8, menuname, MF_BYPOSITION);
				nState = popup->GetMenuState(8, MF_BYPOSITION) | (gINI.m_nCurrentPasswordLevel < 2 ? MF_DISABLED : MF_ENABLED);
				popup->ModifyMenu(8, MF_BYPOSITION | nState, popup->GetMenuItemID(8), menuname);

				nState = popup->GetMenuState(10, MF_BYPOSITION);
				popup->ModifyMenu(10, MF_BYPOSITION | nState, popup->GetMenuItemID(10), gLang.GetString(246));
				popup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, this);
				*/
			}
		}
	}
	CMSDialog::OnLButtonUp(nFlags, point);
}
