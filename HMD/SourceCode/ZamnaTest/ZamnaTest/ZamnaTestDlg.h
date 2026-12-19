
// ZamnaTestDlg.h : header file
//

#pragma once
#include "afxwin.h"

#include "HMDInterface.h"
#include "afxcmn.h"


// CZamnaTestDlg dialog
class CZamnaTestDlg : public CDialogEx
{
// Construction
public:
	CZamnaTestDlg(CWnd* pParent = NULL);	// standard constructor

	void SendFrame(int Command);

	CSerialComm m_Serial;
	CHMDInterface m_Interface;
	BYTE m_Buffer[65536];

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ZAMNATEST_DIALOG };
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
	virtual void PostNcDestroy();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	DECLARE_MESSAGE_MAP()
public:
	CEdit m_edtLog;
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButton3();
	afx_msg void OnBnClickedButton4();
	afx_msg void OnBnClickedButton5();
	afx_msg void OnBnClickedButton6();
	afx_msg void OnBnClickedButton7();
	afx_msg void OnBnClickedButton8();
	LRESULT OnUpdateLog(WPARAM wParam, LPARAM lParam);
	
	CButton m_chkHexa;
	CButton m_chkOnlyCurrentData;
	CButton m_chkEnableLog;
	afx_msg void OnBnClickedCheck3();
	CStatic m_lblRoll;
	CStatic m_lblPitch;
	CStatic m_lblYaw;
	CStatic m_lblGyro;
	CStatic m_lblAccel;
	CStatic m_lblMagnetic;
	CButton m_chkShowReceiveLog;
	afx_msg void OnBnClickedCheck4();
	CProgressCtrl m_pgs_GyroX;
	CProgressCtrl m_pgs_GyroY;
	CProgressCtrl m_pgs_GyroZ;
	CProgressCtrl m_pgs_AccelX;
	CProgressCtrl m_pgs_AccelY;
	CProgressCtrl m_pgs_AccelZ;
	CProgressCtrl m_pgs_MagX;
	CProgressCtrl m_pgs_MagY;
	CProgressCtrl m_pgs_MagZ;
	CProgressCtrl m_pgs_Roll;
	CProgressCtrl m_pgs_Pitch;
	CProgressCtrl m_pgs_Yaw;
};
