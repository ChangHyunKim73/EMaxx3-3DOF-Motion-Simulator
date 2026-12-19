#pragma once


// CDlgDebugMonitor dialog

class CDlgDebugMonitor : public CMSDialog
{
	DECLARE_DYNAMIC(CDlgDebugMonitor)

public:
	CDlgDebugMonitor(CWnd* pParent = NULL);   // Standard constructor
	virtual ~CDlgDebugMonitor();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_DEBUG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButton3();
	afx_msg void OnBnClickedButton4();
	afx_msg void OnBnClickedButton5();
	afx_msg void OnBnClickedButton6();
	afx_msg void OnBnClickedButton7();
	afx_msg void OnBnClickedButton8();
	LRESULT OnUpdateLog(WPARAM wParam, LPARAM lParam);

	CMSEditBox m_edtLog;
	CMSCheckBox m_chkHexa;
	CMSCheckBox m_chkOnlyCurrentData;
	CMSCheckBox m_chkEnableLog;
	afx_msg void OnBnClickedCheck3();
	CMSLabel m_lblRoll;
	CMSLabel m_lblPitch;
	CMSLabel m_lblYaw;
	CMSLabel m_lblGyro;
	CMSLabel m_lblAccel;
	CMSLabel m_lblMagnetic;
	CMSCheckBox m_chkShowReceiveLog;
	afx_msg void OnBnClickedCheck4();
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
};
