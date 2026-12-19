// DlgWeightConfig.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "DlgWeightConfig.h"
#include "afxdialogex.h"


// CDlgWeightConfig 대화 상자입니다.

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


// CDlgWeightConfig 메시지 처리기입니다.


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

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_lblWeightMinusFactor.SetTextColor(RGB(0, 255, 0));
	m_lblWeightPlusFactor.SetTextColor(RGB(0, 255, 0));

	m_Slider_WeightMinus.SetRange(0, 200);
	m_Slider_WeightPlus.SetRange(0, 200);
	m_Slider_WeightMinus.SetPos((int)(m_WeightMinusFactor * 100));
	m_Slider_WeightPlus.SetPos((int)(m_WeightPlusFactor * 100));

	m_lblWeightMinusFactor.SetText(_T("%d"), m_Slider_WeightMinus.GetPos());
	m_lblWeightPlusFactor.SetText(_T("%d"), m_Slider_WeightPlus.GetPos());

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CDlgWeightConfig::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_WeightMinusFactor = (double)m_Slider_WeightMinus.GetPos() / 100.0;
	m_WeightPlusFactor = (double)m_Slider_WeightPlus.GetPos() / 100.0;

	EndDialog(IDOK);
}


void CDlgWeightConfig::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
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
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Slider_WeightMinus.SetPos(100);
	m_lblWeightMinusFactor.SetText(_T("100"));
	m_Slider_WeightPlus.SetPos(100);
	m_lblWeightPlusFactor.SetText(_T("100"));
}
