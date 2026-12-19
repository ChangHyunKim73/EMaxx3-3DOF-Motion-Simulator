
// TwoWiggleDlg.h : header file
//

#pragma once
#include "afxwin.h"
#include "PanelMonitor.h"

// CTwoWiggleDlg dialog
class CTwoWiggleDlg : public CMSDialog
{
// Construction
public:
	CTwoWiggleDlg(CWnd* pParent = NULL);	// standard constructor
	
	CPanelMonitor		m_PanelMonitor;
	int					m_CurrentTabPageNo;
	bool				m_bPaintWindow;
	CMSButton8			*m_pTabButtons[6];

	CMSPanel *m_bufMSPanel[20];
	CStringArray m_bufMSPanelTitle;
	int		m_bufMSPanelIndex;

	bool	SelectTabPage(int PageNo);
	void	SetPushPanel(CMSPanel *pdlg, UINT IDDialog, CString panelTitle);
	int		SetPopPanel();
	CMSPanel* CurrentPanel();
	void	UpdateUserLevel(int nLevel);

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TWOWIGGLE_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	CMSLabel m_lblErrorMessage;
	CMSLabel m_lblRunStatus;
	CMSLabel m_lblClock;
	CMSLabel m_lblBuildInfo;
	CMSLabel m_lblLevel;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CStatic m_FrameTop;
	CStatic m_FrameLeft;
	CStatic m_FrameBottom;
	afx_msg void OnClose();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	CMSButton8 m_TabMain;
	CMSButton8 m_TabSetup;
	afx_msg void OnBnClickedTabMain();
	afx_msg void OnBnClickedTabSetup();
	CMSButton8 m_TabTuning;
	afx_msg void OnBnClickedTabTuning();
	CMSButton8 m_TabLOG;
	afx_msg void OnBnClickedTabLog();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
};
