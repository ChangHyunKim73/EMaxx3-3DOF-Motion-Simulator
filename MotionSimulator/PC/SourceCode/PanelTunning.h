#pragma once
#include "PageTunningAxis.h"
#include "PageTunningMotion.h"
#include "PageTunningGraph.h"


// CPanelTunning 대화 상자입니다.

class CPanelTunning : public CMSPanel
{
	DECLARE_DYNAMIC(CPanelTunning)

public:
	CPanelTunning(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPanelTunning();

	void ListupParameter();
	void UpdateParameter();

	bool ClosePanel();

	CPageTunningAxis	m_PageTunningAxis;
	CPageTunningMotion	m_PageTunningMotion;
	CPageTunningGraph	m_PageTunningGraph;

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDC_PANEL_TUNNING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CMSTabCtrl m_TabList;
	virtual void PostNcDestroy();
	CMSGroupBox m_GroupBox1;
	CMSRadioButton m_optUserMode1;
	CMSRadioButton m_optUserMode2;
	CMSRadioButton m_optUserMode3;
	CMSLabel m_Label1;
	CMSLabel m_Label2;
	CMSSliderCtrl m_Slider_VibrationIdle;
	CMSSliderCtrl m_Slider_VibrationRacing;
	CMSEditBox m_edtVibrationIdle;
	CMSEditBox m_edtVibrationRacing;
	CMSButton8 m_btnUpdate;
	afx_msg void OnBnClickedButtonUpdate();
	afx_msg void OnBnClickedOptLevel1();
	afx_msg void OnBnClickedOptLevel2();
	afx_msg void OnBnClickedOptLevel3();
	CMSLabel m_Label3;
	CMSEditBox m_edtDetectStandbyTime;
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
};
