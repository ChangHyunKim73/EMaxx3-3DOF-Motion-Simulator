// PanelTuning.cpp : implementation file
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "PanelTuning.h"
#include "afxdialogex.h"


// CPanelTuning dialog

IMPLEMENT_DYNAMIC(CPanelTuning, CMSPanel)

CPanelTuning::CPanelTuning(CWnd* pParent /*=NULL*/)
	: CMSPanel(IDC_PANEL_TUNING, pParent)
{

}

CPanelTuning::~CPanelTuning()
{
}

void CPanelTuning::DoDataExchange(CDataExchange* pDX)
{
	CMSPanel::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TABLIST, m_TabList);
	DDX_Control(pDX, IDC_GROUPBOX1, m_GroupBox1);
	DDX_Control(pDX, IDC_OPT_LEVEL1, m_optUserMode1);
	DDX_Control(pDX, IDC_OPT_LEVEL2, m_optUserMode2);
	DDX_Control(pDX, IDC_OPT_LEVEL3, m_optUserMode3);
	DDX_Control(pDX, IDC_LABEL1, m_Label1);
	DDX_Control(pDX, IDC_LABEL2, m_Label2);
	DDX_Control(pDX, IDC_SLIDER_VIBRATION_IDLE, m_Slider_VibrationIdle);
	DDX_Control(pDX, IDC_SLIDER_VIBRATION_RACING, m_Slider_VibrationRacing);
	DDX_Control(pDX, IDC_EDIT1, m_edtVibrationIdle);
	DDX_Control(pDX, IDC_EDIT2, m_edtVibrationRacing);
	DDX_Control(pDX, IDC_BUTTON_UPDATE, m_btnUpdate);
	DDX_Control(pDX, IDC_LABEL3, m_Label3);
	DDX_Control(pDX, IDC_EDIT3, m_edtDetectStandbyTime);
}


BEGIN_MESSAGE_MAP(CPanelTuning, CMSPanel)

	ON_BN_CLICKED(IDC_BUTTON_UPDATE, &CPanelTuning::OnBnClickedButtonUpdate)
	ON_BN_CLICKED(IDC_OPT_LEVEL1, &CPanelTuning::OnBnClickedOptLevel1)
	ON_BN_CLICKED(IDC_OPT_LEVEL2, &CPanelTuning::OnBnClickedOptLevel2)
	ON_BN_CLICKED(IDC_OPT_LEVEL3, &CPanelTuning::OnBnClickedOptLevel3)
	ON_WM_HSCROLL()
END_MESSAGE_MAP()


// CPanelTuning message handlers


BOOL CPanelTuning::OnInitDialog()
{
	CMSPanel::OnInitDialog();

	// TODO:  Add extra initialization here
	m_TabList.m_OrientationSize = 0;
	m_TabList.m_clrSelectTab = RGB(73, 78, 89);//RGB(38,43,52);
	m_TabList.m_clrTab = RGB(21, 24, 30);
	m_TabList.m_clrBorder = RGB(81, 83, 87);

	m_TabList.RemoveAllTabPage();
	m_PageTuningAxis.Create(IDC_PAGE_TUNING_AXIS, this);
	m_TabList.AddTabPage(_T("Axis"), &m_PageTuningAxis);
	m_PageTuningMotion.Create(IDC_PAGE_TUNING_MOTION, this);
	m_TabList.AddTabPage(_T("Motion"), &m_PageTuningMotion);
	m_PageTuningGraph.Create(IDC_PAGE_TUNING_GRAPH, this);
	m_TabList.AddTabPage(_T("Graph"), &m_PageTuningGraph);

	m_edtVibrationIdle.SetRange(-10, 10);
	m_edtVibrationRacing.SetRange(-10, 10);
	m_edtDetectStandbyTime.SetRange(0, 10000);

	m_Slider_VibrationIdle.SetRange(0, 20);
	m_Slider_VibrationRacing.SetRange(0, 20);

	m_btnUpdate.SetIcon(IDI_ICONSAVE);
	m_btnUpdate.SetButtonColor(RGB(255, 204, 0));
	m_btnUpdate.SetTextColor(RGB(0, 0, 0));


	if (gINI.m_PlayMode == 0) m_optUserMode1.SetCheck(1);
	else if (gINI.m_PlayMode == 1) m_optUserMode2.SetCheck(1);
	else m_optUserMode3.SetCheck(1);

	m_PageTuningAxis.m_nCurrentUserMode = gINI.m_PlayMode;
	m_PageTuningMotion.m_nCurrentUserMode = gINI.m_PlayMode;
	ListupParameter();
	
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CPanelTuning::PostNcDestroy()
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
	CMSPanel::PostNcDestroy();
}


void CPanelTuning::OnBnClickedButtonUpdate()
{
	// TODO: Add your control notification handler code here
	CWaitCursor cur;
	UpdateParameter();
	gINI.Save();
	//Send parameters to Motion Controller
	gINI.SendParameters();
}

void CPanelTuning::OnBnClickedOptLevel1()
{
	// TODO: Add your control notification handler code here
	UpdateParameter();
	m_PageTuningAxis.m_nCurrentUserMode = 0;
	m_PageTuningMotion.m_nCurrentUserMode = 0;
	ListupParameter();
}


void CPanelTuning::OnBnClickedOptLevel2()
{
	// TODO: Add your control notification handler code here
	UpdateParameter();
	m_PageTuningAxis.m_nCurrentUserMode = 1;
	m_PageTuningMotion.m_nCurrentUserMode = 1;
	ListupParameter();
}


void CPanelTuning::OnBnClickedOptLevel3()
{
	// TODO: Add your control notification handler code here
	UpdateParameter();
	m_PageTuningAxis.m_nCurrentUserMode = 2;
	m_PageTuningMotion.m_nCurrentUserMode = 2;
	ListupParameter();
}

void CPanelTuning::ListupParameter()
{
	m_edtVibrationIdle.SetData((int)gINI.m_GameData[m_PageTuningAxis.m_nCurrentUserMode].VibrationRateInIdle);
	m_edtVibrationRacing.SetData((int)gINI.m_GameData[m_PageTuningAxis.m_nCurrentUserMode].VibrationRateInRacing);
	m_edtDetectStandbyTime.SetData((long)gINI.m_GameData[m_PageTuningAxis.m_nCurrentUserMode].DetectStanbyTime);

	m_Slider_VibrationIdle.SetPos((int)gINI.m_GameData[m_PageTuningAxis.m_nCurrentUserMode].VibrationRateInIdle + 10);
	m_Slider_VibrationRacing.SetPos((int)gINI.m_GameData[m_PageTuningAxis.m_nCurrentUserMode].VibrationRateInRacing + 10);

	m_PageTuningAxis.ListupParameter();
	m_PageTuningMotion.ListupParameter();
}

void CPanelTuning::UpdateParameter()
{
	long iTime;
	m_edtVibrationIdle.GetData(gINI.m_GameData[m_PageTuningAxis.m_nCurrentUserMode].VibrationRateInIdle);
	m_edtVibrationRacing.GetData(gINI.m_GameData[m_PageTuningAxis.m_nCurrentUserMode].VibrationRateInRacing);
	m_edtDetectStandbyTime.GetData(iTime);
	gINI.m_GameData[m_PageTuningAxis.m_nCurrentUserMode].DetectStanbyTime = iTime;

	m_PageTuningAxis.UpdateParameter();
	m_PageTuningMotion.UpdateParameter();
}


void CPanelTuning::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	/*
	UINT tPos;
	if (pScrollBar->m_hWnd == m_Slider_VibrationIdle.m_hWnd) tPos = gVision.m_Brightness[m_CurrentCameraNo];
	else if (pScrollBar->m_hWnd == m_slideContrast.m_hWnd) tPos = gVision.m_Contrast[m_CurrentCameraNo];
	else tPos = gVision.m_LightLevel[m_CurrentCameraNo];
	switch (nSBCode) {
	case SB_LINELEFT:
		tPos -= 1;
		break;
	case SB_LINERIGHT:
		tPos += 1;
		break;
	case SB_PAGELEFT:
		tPos -= 10;
		break;
	case SB_PAGERIGHT:
		tPos += 10;
		break;
	case SB_THUMBTRACK:
		tPos = nPos;
		break;
	}
	if (gProcDispenser.m_bRunMode == false) {
		if (pScrollBar->m_hWnd == m_slideBrightness.m_hWnd)
			gVision.m_Brightness[m_CurrentCameraNo] = tPos;
		else if (pScrollBar->m_hWnd == m_slideContrast.m_hWnd)
			gVision.m_Contrast[m_CurrentCameraNo] = tPos;
		else
			gVision.m_LightLevel[m_CurrentCameraNo] = tPos;

		gVision.UpdateCondition(m_CurrentCameraNo);

		UpdateLight(false);
	}
	*/

	if (pScrollBar->m_hWnd == m_Slider_VibrationIdle.m_hWnd) {
		m_edtVibrationIdle.SetData(m_Slider_VibrationIdle.GetPos() - 10);
	}
	else if (pScrollBar->m_hWnd == m_Slider_VibrationRacing.m_hWnd) {
		m_edtVibrationRacing.SetData(m_Slider_VibrationRacing.GetPos() - 10);
	}
	CMSPanel::OnHScroll(nSBCode, nPos, pScrollBar);
}

bool CPanelTuning::ClosePanel()
{
	if (m_PageTuningGraph.m_bMotionRunning == true) {
		gMsgBox.MsgBox(_T("Error"), _T("Please stop before close panel"));
		return false;
	}
	return true;
}
