#pragma once


// CPanelSetup 대화 상자입니다.

class CPanelSetup : public CMSPanel
{
	DECLARE_DYNAMIC(CPanelSetup)

public:
	CPanelSetup(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPanelSetup();

	void ListupParameter();
	void UpdateParameter();

	bool ClosePanel();

	bool m_bModify;

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDC_PANEL_SETUP };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual void PostNcDestroy();
	CMSGroupBox m_GroupBox1;
	CMSComboBox m_cboSimulaterList;
	CMSLabel m_Label1;
	CMSLabel m_Label2;
	CMSLabel m_Label3;
	CMSComboBox m_cboCommPortNo;
	CMSComboBox m_cboBaudrate;
	CMSButton8 m_btnConfig;
	afx_msg void OnChangeData();
	afx_msg void OnBnClickedButtonConfig();
	CMSGroupBox m_GroupBox2;
	CMSButton8 m_btnFirmwareUpdate;
	CMSLabel m_Label4;
	afx_msg void OnBnClickedButtonUpdate();
	CMSCheckBox m_chkEmergencyMode;
	CMSEditBox m_edtEMGCommPortNo;
	CMSLabel m_Label5;
	CMSButton8 m_btnVersion;
	CMSLabel m_lblVersion;
	afx_msg void OnBnClickedButtonVersion();
};
