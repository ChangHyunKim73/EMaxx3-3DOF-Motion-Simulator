
// ZamnaDashBoardDlg.h : header file
//

#pragma once


// CZamnaDashBoardDlg dialog
class CZamnaDashBoardDlg : public CMSPanel
{
// Construction
public:
	CZamnaDashBoardDlg(CWnd* pParent = NULL);	// Standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ZAMNADASHBOARD_DIALOG };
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
	afx_msg void OnBnClickedButton1();
};
