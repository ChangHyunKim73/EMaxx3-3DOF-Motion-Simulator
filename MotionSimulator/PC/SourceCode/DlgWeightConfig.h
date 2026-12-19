#pragma once
#include "D:\Data\TwoWiggle\SourceCode\MSControl\MSButton8.h"

// CDlgWeightConfig 대화 상자입니다.

class CDlgWeightConfig : public CMSDialog
{
	DECLARE_DYNAMIC(CDlgWeightConfig)

public:
	CDlgWeightConfig(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlgWeightConfig();

	int m_DOFno;
	double m_WeightMinusFactor;
	double m_WeightPlusFactor;

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_WEIGHT_CONFIG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CMSLabel m_lblWeightMinusFactor;
	CMSLabel m_lblWeightPlusFactor;
	CMSLabel m_Label1;
	CMSLabel m_Label2;
	CMSSliderCtrl m_Slider_WeightMinus;
	CMSSliderCtrl m_Slider_WeightPlus;
	CMSButton8 m_btnOK;
	CMSButton8 m_btnCancel;
	afx_msg void OnBnClickedOk();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	CMSButton8 m_btnReset;
	afx_msg void OnBnClickedButtonReset();
};
