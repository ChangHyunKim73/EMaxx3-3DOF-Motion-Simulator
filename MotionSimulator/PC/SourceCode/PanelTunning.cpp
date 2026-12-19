// PanelTunning.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "PanelTunning.h"
#include "afxdialogex.h"


// CPanelTunning 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPanelTunning, CMSPanel)

CPanelTunning::CPanelTunning(CWnd* pParent /*=NULL*/)
	: CMSPanel(IDC_PANEL_TUNNING, pParent)
{

}

CPanelTunning::~CPanelTunning()
{
}

void CPanelTunning::DoDataExchange(CDataExchange* pDX)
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


BEGIN_MESSAGE_MAP(CPanelTunning, CMSPanel)

	ON_BN_CLICKED(IDC_BUTTON_UPDATE, &CPanelTunning::OnBnClickedButtonUpdate)
	ON_BN_CLICKED(IDC_OPT_LEVEL1, &CPanelTunning::OnBnClickedOptLevel1)
	ON_BN_CLICKED(IDC_OPT_LEVEL2, &CPanelTunning::OnBnClickedOptLevel2)
	ON_BN_CLICKED(IDC_OPT_LEVEL3, &CPanelTunning::OnBnClickedOptLevel3)
	ON_WM_HSCROLL()
END_MESSAGE_MAP()


// CPanelTunning 메시지 처리기입니다.


BOOL CPanelTunning::OnInitDialog()
{
	CMSPanel::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_TabList.m_OrientationSize = 0;
	m_TabList.m_clrSelectTab = RGB(73, 78, 89);//RGB(38,43,52);
	m_TabList.m_clrTab = RGB(21, 24, 30);
	m_TabList.m_clrBorder = RGB(81, 83, 87);

	m_TabList.RemoveAllTabPage();
	m_PageTunningAxis.Create(IDC_PAGE_TUNNING_AXIS, this);
	m_TabList.AddTabPage(_T("Axis"), &m_PageTunningAxis);
	m_PageTunningMotion.Create(IDC_PAGE_TUNNING_MOTION, this);
	m_TabList.AddTabPage(_T("Motion"), &m_PageTunningMotion);
	m_PageTunningGraph.Create(IDC_PAGE_TUNNING_GRAPH, this);
	m_TabList.AddTabPage(_T("Graph"), &m_PageTunningGraph);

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

	m_PageTunningAxis.m_nCurrentUserMode = gINI.m_PlayMode;
	m_PageTunningMotion.m_nCurrentUserMode = gINI.m_PlayMode;
	ListupParameter();
	
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CPanelTunning::PostNcDestroy()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	delete this;
	CMSPanel::PostNcDestroy();
}


void CPanelTunning::OnBnClickedButtonUpdate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CWaitCursor cur;
	UpdateParameter();
	gINI.Save();
	//Send parameters to Motion Controller
	gINI.SendParameters();
}

void CPanelTunning::OnBnClickedOptLevel1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateParameter();
	m_PageTunningAxis.m_nCurrentUserMode = 0;
	m_PageTunningMotion.m_nCurrentUserMode = 0;
	ListupParameter();
}


void CPanelTunning::OnBnClickedOptLevel2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateParameter();
	m_PageTunningAxis.m_nCurrentUserMode = 1;
	m_PageTunningMotion.m_nCurrentUserMode = 1;
	ListupParameter();
}


void CPanelTunning::OnBnClickedOptLevel3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateParameter();
	m_PageTunningAxis.m_nCurrentUserMode = 2;
	m_PageTunningMotion.m_nCurrentUserMode = 2;
	ListupParameter();
}

void CPanelTunning::ListupParameter()
{
	m_edtVibrationIdle.SetData((int)gINI.m_GameData[m_PageTunningAxis.m_nCurrentUserMode].VibrationRateInIdle);
	m_edtVibrationRacing.SetData((int)gINI.m_GameData[m_PageTunningAxis.m_nCurrentUserMode].VibrationRateInRacing);
	m_edtDetectStandbyTime.SetData((long)gINI.m_GameData[m_PageTunningAxis.m_nCurrentUserMode].DetectStanbyTime);

	m_Slider_VibrationIdle.SetPos((int)gINI.m_GameData[m_PageTunningAxis.m_nCurrentUserMode].VibrationRateInIdle + 10);
	m_Slider_VibrationRacing.SetPos((int)gINI.m_GameData[m_PageTunningAxis.m_nCurrentUserMode].VibrationRateInRacing + 10);

	m_PageTunningAxis.ListupParameter();
	m_PageTunningMotion.ListupParameter();
}

void CPanelTunning::UpdateParameter()
{
	long iTime;
	m_edtVibrationIdle.GetData(gINI.m_GameData[m_PageTunningAxis.m_nCurrentUserMode].VibrationRateInIdle);
	m_edtVibrationRacing.GetData(gINI.m_GameData[m_PageTunningAxis.m_nCurrentUserMode].VibrationRateInRacing);
	m_edtDetectStandbyTime.GetData(iTime);
	gINI.m_GameData[m_PageTunningAxis.m_nCurrentUserMode].DetectStanbyTime = iTime;

	m_PageTunningAxis.UpdateParameter();
	m_PageTunningMotion.UpdateParameter();
}


void CPanelTunning::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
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

bool CPanelTunning::ClosePanel()
{
	if (m_PageTunningGraph.m_bMotionRunning == true) {
		gMsgBox.MsgBox(_T("Error"), _T("Please stop before close panel"));
		return false;
	}
	return true;
}
