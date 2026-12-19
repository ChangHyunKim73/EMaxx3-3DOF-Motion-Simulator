#pragma once
#include "PageTuningAxis.h"
#include "PageTuningMotion.h"
#include "PageTuningGraph.h"


// CPanelTuning dialog

class CPanelTuning : public CMSPanel
{
	DECLARE_DYNAMIC(CPanelTuning)

public:
	CPanelTuning(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelTuning();

	void ListupParameter();
	void UpdateParameter();

	bool ClosePanel();

	CPageTuningAxis	m_PageTuningAxis;
	CPageTuningMotion	m_PageTuningMotion;
	CPageTuningGraph	m_PageTuningGraph;

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDC_PANEL_TUNING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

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
