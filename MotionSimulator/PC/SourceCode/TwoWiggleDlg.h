
// TwoWiggleDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"
#include "PanelMonitor.h"

// CTwoWiggleDlg 대화 상자
class CTwoWiggleDlg : public CMSDialog
{
// 생성입니다.
public:
	CTwoWiggleDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.
	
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

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TWOWIGGLE_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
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
	CMSButton8 m_TabTunning;
	afx_msg void OnBnClickedTabTunning();
	CMSButton8 m_TabLOG;
	afx_msg void OnBnClickedTabLog();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
};
