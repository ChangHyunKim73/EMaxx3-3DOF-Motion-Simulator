#pragma once


// CPanelLOG dialog

class CPanelLOG : public CMSPanel
{
	DECLARE_DYNAMIC(CPanelLOG)

public:
	CPanelLOG(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelLOG();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDC_PANEL_LOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual void PostNcDestroy();
	CMSGroupBox m_GroupBox1;
	CMSLabel m_Label1;
	CMSLabel m_Label2;
};
