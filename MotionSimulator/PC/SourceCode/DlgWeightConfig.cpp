// DlgWeightConfig.cpp : implementation file
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "DlgWeightConfig.h"
#include "afxdialogex.h"


// CDlgWeightConfig dialog

IMPLEMENT_DYNAMIC(CDlgWeightConfig, CMSDialog)

CDlgWeightConfig::CDlgWeightConfig(CWnd* pParent /*=NULL*/)
	: CMSDialog(IDD_DIALOG_WEIGHT_CONFIG, pParent)
{
	m_DOFno = 0;
	m_WeightMinusFactor = 1.0;
	m_WeightPlusFactor = 1.0;
}

CDlgWeightConfig::~CDlgWeightConfig()
{
}

void CDlgWeightConfig::DoDataExchange(CDataExchange* pDX)
{
	CMSDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LABEL_FACTOR1, m_lblWeightMinusFactor);
	DDX_Control(pDX, IDC_LABEL_FACTOR2, m_lblWeightPlusFactor);
	DDX_Control(pDX, IDC_LABEL1, m_Label1);
	DDX_Control(pDX, IDC_LABEL2, m_Label2);
	DDX_Control(pDX, IDC_SLIDER1, m_Slider_WeightMinus);
	DDX_Control(pDX, IDC_SLIDER2, m_Slider_WeightPlus);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_BUTTON_RESET, m_btnReset);
}


BEGIN_MESSAGE_MAP(CDlgWeightConfig, CMSDialog)
	ON_BN_CLICKED(IDOK, &CDlgWeightConfig::OnBnClickedOk)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_RESET, &CDlgWeightConfig::OnBnClickedButtonReset)
END_MESSAGE_MAP()


// CDlgWeightConfig message handlers


BOOL CDlgWeightConfig::OnInitDialog()
{
	switch (m_DOFno) {
	case _DOF_ROLL:m_strTitle = _T("Roll"); break;
	case _DOF_PITCH:m_strTitle = _T("Pitch"); break;
	case _DOF_YAW:m_strTitle = _T("Yaw"); break;
	case _DOF_SURGE:m_strTitle = _T("Surge"); break;
	case _DOF_SWAY:m_strTitle = _T("Sway"); break;
	case _DOF_HEAVE:m_strTitle = _T("Heave"); break;
	}
	m_strTitle += _T(" Weight Configuration");

	CMSDialog::OnInitDialog();

	// TODO:  Add extra initialization here
	m_lblWeightMinusFactor.SetTextColor(RGB(0, 255, 0));
	m_lblWeightPlusFactor.SetTextColor(RGB(0, 255, 0));

	m_Slider_WeightMinus.SetRange(0, 200);
	m_Slider_WeightPlus.SetRange(0, 200);
	m_Slider_WeightMinus.SetPos((int)(m_WeightMinusFactor * 100));
	m_Slider_WeightPlus.SetPos((int)(m_WeightPlusFactor * 100));

	m_lblWeightMinusFactor.SetText(_T("%d"), m_Slider_WeightMinus.GetPos());
	m_lblWeightPlusFactor.SetText(_T("%d"), m_Slider_WeightPlus.GetPos());

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CDlgWeightConfig::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	m_WeightMinusFactor = (double)m_Slider_WeightMinus.GetPos() / 100.0;
	m_WeightPlusFactor = (double)m_Slider_WeightPlus.GetPos() / 100.0;

	EndDialog(IDOK);
}


void CDlgWeightConfig::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	if (m_Slider_WeightMinus.m_hWnd == pScrollBar->m_hWnd) {
		m_lblWeightMinusFactor.SetText(_T("%d"), m_Slider_WeightMinus.GetPos());
	}
	else if (m_Slider_WeightPlus.m_hWnd == pScrollBar->m_hWnd) {
		m_lblWeightPlusFactor.SetText(_T("%d"), m_Slider_WeightPlus.GetPos());
	}
	CMSDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CDlgWeightConfig::OnBnClickedButtonReset()
{
	// TODO: Add your control notification handler code here
	m_Slider_WeightMinus.SetPos(100);
	m_lblWeightMinusFactor.SetText(_T("100"));
	m_Slider_WeightPlus.SetPos(100);
	m_lblWeightPlusFactor.SetText(_T("100"));
}
