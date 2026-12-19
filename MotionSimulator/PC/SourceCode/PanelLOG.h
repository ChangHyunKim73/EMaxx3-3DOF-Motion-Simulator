#pragma once


// CPanelLOG 대화 상자입니다.

class CPanelLOG : public CMSPanel
{
	DECLARE_DYNAMIC(CPanelLOG)

public:
	CPanelLOG(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPanelLOG();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDC_PANEL_LOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual void PostNcDestroy();
	CMSGroupBox m_GroupBox1;
	CMSLabel m_Label1;
	CMSLabel m_Label2;
};
