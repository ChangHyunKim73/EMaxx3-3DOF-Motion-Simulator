#pragma once
#include "MSControl/MSButton8.h"

// CDlgWeightConfig dialog

class CDlgWeightConfig : public CMSDialog
{
	DECLARE_DYNAMIC(CDlgWeightConfig)

public:
	CDlgWeightConfig(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgWeightConfig();

	int m_DOFno;
	double m_WeightMinusFactor;
	double m_WeightPlusFactor;

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_WEIGHT_CONFIG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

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
