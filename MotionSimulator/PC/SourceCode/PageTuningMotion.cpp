// PageTuningMotion.cpp : implementation file
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "PageTuningMotion.h"
#include "afxdialogex.h"
#include "DlgWeightConfig.h"

// CPageTuningMotion dialog

IMPLEMENT_DYNAMIC(CPageTuningMotion, CMSTabPage)

CPageTuningMotion::CPageTuningMotion(CWnd* pParent /*=NULL*/)
	: CMSTabPage(IDC_PAGE_TUNING_MOTION, pParent)
{
	m_nCurrentUserMode = 1;//standard
	m_bModify = false;
}

CPageTuningMotion::~CPageTuningMotion()
{
}

void CPageTuningMotion::DoDataExchange(CDataExchange* pDX)
{
	CMSTabPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GROUPBOX2, m_GroupBox2);
	DDX_Control(pDX, IDC_LABEL1, m_Label1);
	DDX_Control(pDX, IDC_LABEL2, m_Label2);
	DDX_Control(pDX, IDC_LABEL3, m_Label3);
	DDX_Control(pDX, IDC_LABEL4, m_Label4);
	DDX_Control(pDX, IDC_LABEL5, m_Label5);
	DDX_Control(pDX, IDC_LABEL6, m_Label6);
	DDX_Control(pDX, IDC_LABEL7, m_Label7);
	DDX_Control(pDX, IDC_LABEL8, m_Label8);
	DDX_Control(pDX, IDC_LABEL54, m_Label54);
	DDX_Control(pDX, IDC_LABEL55, m_Label55);
	DDX_Control(pDX, IDC_LABEL56, m_Label56);
	DDX_Control(pDX, IDC_LABEL57, m_Label57);
	DDX_Control(pDX, IDC_LABEL_SCALE1, m_lblScaleRoll);
	DDX_Control(pDX, IDC_LABEL_SCALE2, m_lblScalePitch);
	DDX_Control(pDX, IDC_LABEL_SCALE3, m_lblScaleYaw);
	DDX_Control(pDX, IDC_LABEL_SCALE4, m_lblScaleSurge);
	DDX_Control(pDX, IDC_LABEL_SCALE5, m_lblScaleSway);
	DDX_Control(pDX, IDC_LABEL_SCALE6, m_lblScaleHeave);
	DDX_Control(pDX, IDC_LABEL_SMOOTH1, m_lblSmoothRoll);
	DDX_Control(pDX, IDC_LABEL_SMOOTH2, m_lblSmoothPitch);
	DDX_Control(pDX, IDC_LABEL_SMOOTH3, m_lblSmoothYaw);
	DDX_Control(pDX, IDC_LABEL_SMOOTH4, m_lblSmoothSurge);
	DDX_Control(pDX, IDC_LABEL_SMOOTH5, m_lblSmoothSway);
	DDX_Control(pDX, IDC_LABEL_SMOOTH6, m_lblSmoothHeave);
	DDX_Control(pDX, IDC_LABEL_WIND_EFFECT1, m_lblWindMaxPower);
	DDX_Control(pDX, IDC_LABEL_WIND_EFFECT2, m_lblWindMinPower);
	DDX_Control(pDX, IDC_LABEL_WIND_EFFECT3, m_lblWindSpeedMaxPower);
	DDX_Control(pDX, IDC_LABEL_WIND_EFFECT4, m_lblWindSpeedMinPower);
	DDX_Control(pDX, IDC_SLIDER1, m_Slider_Scale_Roll);
	DDX_Control(pDX, IDC_SLIDER2, m_Slider_Scale_Pitch);
	DDX_Control(pDX, IDC_SLIDER3, m_Slider_Scale_Yaw);
	DDX_Control(pDX, IDC_SLIDER4, m_Slider_Scale_Surge);
	DDX_Control(pDX, IDC_SLIDER5, m_Slider_Scale_Sway);
	DDX_Control(pDX, IDC_SLIDER6, m_Slider_Scale_Heave);
	DDX_Control(pDX, IDC_SLIDER7, m_Slider_Smooth_Roll);
	DDX_Control(pDX, IDC_SLIDER8, m_Slider_Smooth_Pitch);
	DDX_Control(pDX, IDC_SLIDER9, m_Slider_Smooth_Yaw);
	DDX_Control(pDX, IDC_SLIDER10, m_Slider_Smooth_Surge);
	DDX_Control(pDX, IDC_SLIDER11, m_Slider_Smooth_Sway);
	DDX_Control(pDX, IDC_SLIDER12, m_Slider_Smooth_Heave);
	DDX_Control(pDX, IDC_SLIDER18, m_Slider_Wind_MaxPower);
	DDX_Control(pDX, IDC_SLIDER19, m_Slider_Wind_MinPower);
	DDX_Control(pDX, IDC_SLIDER20, m_Slider_Wind_SpeedMaxPower);
	DDX_Control(pDX, IDC_SLIDER21, m_Slider_Wind_SpeedMinPower);
	DDX_Control(pDX, IDC_BUTTON_RESET, m_btnReset);
	DDX_Control(pDX, IDC_GROUPBOX4, m_GroupBox4);
	DDX_Control(pDX, IDC_GROUPBOX6, m_GroupBox6);
	DDX_Control(pDX, IDC_LABEL10, m_Label10);
	DDX_Control(pDX, IDC_LABEL11, m_Label11);
	DDX_Control(pDX, IDC_LABEL12, m_Label12);
	DDX_Control(pDX, IDC_LABEL13, m_Label13);
	DDX_Control(pDX, IDC_SLIDER13, m_Slider_RoadSurface_Sensitivity);
	DDX_Control(pDX, IDC_SLIDER14, m_Slider_RoadSurface_Sensitivity_Scale);
	DDX_Control(pDX, IDC_SLIDER15, m_Slider_CollisionEffect_Scale);
	DDX_Control(pDX, IDC_SLIDER16, m_Slider_CollisionEffect_Time);
	DDX_Control(pDX, IDC_LABEL_MOTION_FILTER1, m_lblRoadSurfaceSensitivity);
	DDX_Control(pDX, IDC_LABEL_MOTION_FILTER2, m_lblRoadSurfaceSensitivityScale);
	DDX_Control(pDX, IDC_LABEL_MOTION_FILTER3, m_lblCollisionEffectScale);
	DDX_Control(pDX, IDC_LABEL_MOTION_FILTER4, m_lblCollisionEffectTime);
	DDX_Control(pDX, IDC_BUTTON_RESET2, m_btnResetMotionFilter);
	DDX_Control(pDX, IDC_BUTTON_RESET3, m_btnResetWindEffect);
	DDX_Control(pDX, IDC_BTN_WEIGHT1, m_btnWeight1);
	DDX_Control(pDX, IDC_BTN_WEIGHT2, m_btnWeight2);
	DDX_Control(pDX, IDC_BTN_WEIGHT3, m_btnWeight3);
	DDX_Control(pDX, IDC_BTN_WEIGHT4, m_btnWeight4);
	DDX_Control(pDX, IDC_BTN_WEIGHT5, m_btnWeight5);
	DDX_Control(pDX, IDC_BTN_WEIGHT6, m_btnWeight6);
}


BEGIN_MESSAGE_MAP(CPageTuningMotion, CMSTabPage)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BUTTON_RESET, &CPageTuningMotion::OnBnClickedButtonReset)
	ON_BN_CLICKED(IDC_BUTTON_RESET2, &CPageTuningMotion::OnBnClickedButtonReset2)
	ON_BN_CLICKED(IDC_BUTTON_RESET3, &CPageTuningMotion::OnBnClickedButtonReset3)
	ON_BN_CLICKED(IDC_BTN_WEIGHT1, &CPageTuningMotion::OnBnClickedBtnWeight)
	ON_BN_CLICKED(IDC_BTN_WEIGHT2, &CPageTuningMotion::OnBnClickedBtnWeight)
	ON_BN_CLICKED(IDC_BTN_WEIGHT3, &CPageTuningMotion::OnBnClickedBtnWeight)
	ON_BN_CLICKED(IDC_BTN_WEIGHT4, &CPageTuningMotion::OnBnClickedBtnWeight)
	ON_BN_CLICKED(IDC_BTN_WEIGHT5, &CPageTuningMotion::OnBnClickedBtnWeight)
	ON_BN_CLICKED(IDC_BTN_WEIGHT6, &CPageTuningMotion::OnBnClickedBtnWeight)
END_MESSAGE_MAP()


// CPageTuningMotion message handlers


BOOL CPageTuningMotion::OnInitDialog()
{
	CMSTabPage::OnInitDialog();

	// TODO:  Add extra initialization here

	int Index;

	m_pSliderScale[0] = &m_Slider_Scale_Roll;
	m_pSliderScale[1] = &m_Slider_Scale_Pitch;
	m_pSliderScale[2] = &m_Slider_Scale_Yaw;
	m_pSliderScale[3] = &m_Slider_Scale_Surge;
	m_pSliderScale[4] = &m_Slider_Scale_Sway;
	m_pSliderScale[5] = &m_Slider_Scale_Heave;

	m_pSliderSmooth[0] = &m_Slider_Smooth_Roll;
	m_pSliderSmooth[1] = &m_Slider_Smooth_Pitch;
	m_pSliderSmooth[2] = &m_Slider_Smooth_Yaw;
	m_pSliderSmooth[3] = &m_Slider_Smooth_Surge;
	m_pSliderSmooth[4] = &m_Slider_Smooth_Sway;
	m_pSliderSmooth[5] = &m_Slider_Smooth_Heave;

	m_pSliderMotionFilter[0] = &m_Slider_RoadSurface_Sensitivity;
	m_pSliderMotionFilter[1] = &m_Slider_RoadSurface_Sensitivity_Scale;
	m_pSliderMotionFilter[2] = &m_Slider_CollisionEffect_Scale;
	m_pSliderMotionFilter[3] = &m_Slider_CollisionEffect_Time;

	m_plblScale[0] = &m_lblScaleRoll;
	m_plblScale[1] = &m_lblScalePitch;
	m_plblScale[2] = &m_lblScaleYaw;
	m_plblScale[3] = &m_lblScaleSurge;
	m_plblScale[4] = &m_lblScaleSway;
	m_plblScale[5] = &m_lblScaleHeave;

	m_plblSmooth[0] = &m_lblSmoothRoll;
	m_plblSmooth[1] = &m_lblSmoothPitch;
	m_plblSmooth[2] = &m_lblSmoothYaw;
	m_plblSmooth[3] = &m_lblSmoothSurge;
	m_plblSmooth[4] = &m_lblSmoothSway;
	m_plblSmooth[5] = &m_lblSmoothHeave;

	m_plblMotionFilter[0] = &m_lblRoadSurfaceSensitivity;
	m_plblMotionFilter[1] = &m_lblRoadSurfaceSensitivityScale;
	m_plblMotionFilter[2] = &m_lblCollisionEffectScale;
	m_plblMotionFilter[3] = &m_lblCollisionEffectTime;

	for (Index = 0; Index < 6; Index++) {
		m_pSliderScale[Index]->SetRange(0, 200);
		m_pSliderSmooth[Index]->SetRange(0, 100);

		m_pSliderScale[Index]->SetPos(100);
		m_pSliderSmooth[Index]->SetPos(0);

		m_plblScale[Index]->SetTextColor(RGB(0, 255, 0));
		m_plblScale[Index]->SetText(_T("100"));
		m_plblSmooth[Index]->SetTextColor(RGB(0, 255, 0));
		m_plblSmooth[Index]->SetText(_T("0"));
	}

	for (Index = 0; Index < 4; Index++) {
		m_pSliderMotionFilter[Index]->SetRange(0, 200);//Road Sensitivi,scale,Collisionscale,time
		m_pSliderMotionFilter[Index]->SetPos(100);
		m_plblMotionFilter[Index]->SetTextColor(RGB(0, 255, 0));
		m_plblMotionFilter[Index]->SetText(_T("100"));
	}

	m_plblWindEffect[0] = &m_lblWindMaxPower;
	m_plblWindEffect[1] = &m_lblWindMinPower;
	m_plblWindEffect[2] = &m_lblWindSpeedMaxPower;
	m_plblWindEffect[3] = &m_lblWindSpeedMinPower;

	m_pSliderWindEffect[0] = &m_Slider_Wind_MaxPower;
	m_pSliderWindEffect[1] = &m_Slider_Wind_MinPower;
	m_pSliderWindEffect[2] = &m_Slider_Wind_SpeedMaxPower;
	m_pSliderWindEffect[3] = &m_Slider_Wind_SpeedMinPower;

	m_Slider_Wind_MaxPower.SetRange(0, 255);
	m_Slider_Wind_MinPower.SetRange(0, 255);
	m_Slider_Wind_SpeedMaxPower.SetRange(0, 300);
	m_Slider_Wind_SpeedMinPower.SetRange(0, 300);

	for (Index = 0; Index < 4; Index++) {
		m_plblWindEffect[Index]->SetTextColor(RGB(0, 255, 0));
	}

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CPageTuningMotion::ListupParameter()
{
	m_Slider_Scale_Roll.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[0].Scale));
	m_Slider_Scale_Pitch.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[1].Scale));
	m_Slider_Scale_Yaw.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[2].Scale));
	m_Slider_Scale_Sway.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[3].Scale));
	m_Slider_Scale_Surge.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[4].Scale));
	m_Slider_Scale_Heave.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[5].Scale));
	
	m_Slider_Smooth_Roll.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[0].Smooth));
	m_Slider_Smooth_Pitch.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[1].Smooth));
	m_Slider_Smooth_Yaw.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[2].Smooth));
	m_Slider_Smooth_Sway.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[3].Smooth));
	m_Slider_Smooth_Surge.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[4].Smooth));
	m_Slider_Smooth_Heave.SetPos(int(gINI.m_GameData[m_nCurrentUserMode].DOF[5].Smooth));

	m_lblScaleRoll.SetText(_T("%d"),(int)gINI.m_GameData[m_nCurrentUserMode].DOF[0].Scale);
	m_lblScalePitch.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[1].Scale);
	m_lblScaleYaw.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[2].Scale);
	m_lblScaleSway.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[3].Scale);
	m_lblScaleSurge.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[4].Scale);
	m_lblScaleHeave.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[5].Scale);

	m_lblSmoothRoll.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[0].Smooth);
	m_lblSmoothPitch.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[1].Smooth);
	m_lblSmoothYaw.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[2].Smooth);
	m_lblSmoothSway.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[3].Smooth);
	m_lblSmoothSurge.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[4].Smooth);
	m_lblSmoothHeave.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].DOF[5].Smooth);

	m_Slider_RoadSurface_Sensitivity.SetPos((int)gINI.m_GameData[m_nCurrentUserMode].MotionFilter.RoadSurfaceSensitivity);
	m_Slider_RoadSurface_Sensitivity_Scale.SetPos((int)gINI.m_GameData[m_nCurrentUserMode].MotionFilter.RoadSurfaceSensitivityScale);
	m_Slider_CollisionEffect_Scale.SetPos((int)gINI.m_GameData[m_nCurrentUserMode].MotionFilter.CollisionEffectScale);
	m_Slider_CollisionEffect_Time.SetPos((int)gINI.m_GameData[m_nCurrentUserMode].MotionFilter.CollisionEffectDuration);

	m_lblRoadSurfaceSensitivity.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].MotionFilter.RoadSurfaceSensitivity);
	m_lblRoadSurfaceSensitivityScale.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].MotionFilter.RoadSurfaceSensitivityScale);
	m_lblCollisionEffectScale.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].MotionFilter.CollisionEffectScale);
	m_lblCollisionEffectTime.SetText(_T("%lu"), gINI.m_GameData[m_nCurrentUserMode].MotionFilter.CollisionEffectDuration);

	m_Slider_Wind_MaxPower.SetPos((int)gINI.m_GameData[m_nCurrentUserMode].WindEffect.MaximumPower);
	m_Slider_Wind_MinPower.SetPos((int)gINI.m_GameData[m_nCurrentUserMode].WindEffect.MinimumPower);
	m_Slider_Wind_SpeedMaxPower.SetPos((int)gINI.m_GameData[m_nCurrentUserMode].WindEffect.SpeedForMaximumPower);
	m_Slider_Wind_SpeedMinPower.SetPos((int)gINI.m_GameData[m_nCurrentUserMode].WindEffect.SpeedForMinimumPower);

	m_lblWindMaxPower.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].WindEffect.MaximumPower);
	m_lblWindMinPower.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].WindEffect.MinimumPower);
	m_lblWindSpeedMaxPower.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].WindEffect.SpeedForMaximumPower);
	m_lblWindSpeedMinPower.SetText(_T("%d"), (int)gINI.m_GameData[m_nCurrentUserMode].WindEffect.SpeedForMinimumPower);
}

void CPageTuningMotion::UpdateParameter()
{
	gINI.m_GameData[m_nCurrentUserMode].DOF[0].Scale = m_Slider_Scale_Roll.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[1].Scale = m_Slider_Scale_Pitch.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[2].Scale = m_Slider_Scale_Yaw.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[3].Scale = m_Slider_Scale_Sway.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[4].Scale = m_Slider_Scale_Surge.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[5].Scale = m_Slider_Scale_Heave.GetPos();
	
	gINI.m_GameData[m_nCurrentUserMode].DOF[0].Smooth = m_Slider_Smooth_Roll.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[1].Smooth = m_Slider_Smooth_Pitch.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[2].Smooth = m_Slider_Smooth_Yaw.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[3].Smooth = m_Slider_Smooth_Sway.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[4].Smooth = m_Slider_Smooth_Surge.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].DOF[5].Smooth = m_Slider_Smooth_Heave.GetPos();

	gINI.m_GameData[m_nCurrentUserMode].MotionFilter.RoadSurfaceSensitivity = m_Slider_RoadSurface_Sensitivity.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].MotionFilter.RoadSurfaceSensitivityScale = m_Slider_RoadSurface_Sensitivity_Scale.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].MotionFilter.CollisionEffectScale = m_Slider_CollisionEffect_Scale.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].MotionFilter.CollisionEffectDuration = m_Slider_CollisionEffect_Time.GetPos();

	gINI.m_GameData[m_nCurrentUserMode].WindEffect.MaximumPower = m_Slider_Wind_MaxPower.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].WindEffect.MinimumPower = m_Slider_Wind_MinPower.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].WindEffect.SpeedForMaximumPower = m_Slider_Wind_SpeedMaxPower.GetPos();
	gINI.m_GameData[m_nCurrentUserMode].WindEffect.SpeedForMinimumPower = m_Slider_Wind_SpeedMinPower.GetPos();

	m_bModify = false;
}



void CPageTuningMotion::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	for (int Index = 0; Index < 6; Index++) {
		if (m_pSliderScale[Index]->m_hWnd == pScrollBar->m_hWnd) {
			m_plblScale[Index]->SetText(_T("%d"), m_pSliderScale[Index]->GetPos());
			m_bModify = true;
		}
		else if (m_pSliderSmooth[Index]->m_hWnd == pScrollBar->m_hWnd) {
			m_plblSmooth[Index]->SetText(_T("%d"), m_pSliderSmooth[Index]->GetPos());
			m_bModify = true;
		}
		else if (Index < 4){
			if (m_pSliderMotionFilter[Index]->m_hWnd == pScrollBar->m_hWnd) {
				m_plblMotionFilter[Index]->SetText(_T("%d"), m_pSliderMotionFilter[Index]->GetPos());
				m_bModify = true;
			}
			if (m_pSliderWindEffect[Index]->m_hWnd == pScrollBar->m_hWnd) {
				m_plblWindEffect[Index]->SetText(_T("%d"), m_pSliderWindEffect[Index]->GetPos());
				m_bModify = true;
			}
		}
	}
	CMSTabPage::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CPageTuningMotion::OnBnClickedButtonReset()
{
	// TODO: Add your control notification handler code here
	if (gMsgBox.MsgBox(_T("Reset"), _T("Are you sure?\nParameter will set default value."), MB_YESNO) == IDYES) {
		for (int Index = 0; Index < 6; Index++) {
			m_pSliderScale[Index]->SetPos(100);
			m_pSliderSmooth[Index]->SetPos(0);

			m_plblScale[Index]->SetText(_T("100"));
			m_plblSmooth[Index]->SetText(_T("0"));
		}
	}
}


void CPageTuningMotion::OnBnClickedButtonReset2()
{
	// TODO: Add your control notification handler code here
	if (gMsgBox.MsgBox(_T("Reset"), _T("Are you sure?\nParameter will set default value."), MB_YESNO) == IDYES) {
		for (int Index = 0; Index < 4; Index++) {
			m_pSliderMotionFilter[Index]->SetPos(100);
			m_plblMotionFilter[Index]->SetText(_T("100"));
		}
	}
}


void CPageTuningMotion::OnBnClickedButtonReset3()
{
	// TODO: Add your control notification handler code here
	if (gMsgBox.MsgBox(_T("Reset"), _T("Are you sure?\nParameter will set default value."), MB_YESNO) == IDYES) {
		m_Slider_Wind_MaxPower.SetPos(255);
		m_Slider_Wind_MinPower.SetPos(0);
		m_Slider_Wind_SpeedMaxPower.SetPos(150);
		m_Slider_Wind_SpeedMinPower.SetPos(0);

		m_lblWindMaxPower.SetText(_T("255"));
		m_lblWindMinPower.SetText(_T("0"));
		m_lblWindSpeedMaxPower.SetText(_T("150"));
		m_lblWindSpeedMinPower.SetText(_T("0"));
	}
}


void CPageTuningMotion::OnBnClickedBtnWeight()
{
	// TODO: Add your control notification handler code here
	CWnd *pWnd = GetFocus();
	if (pWnd && pWnd->GetSafeHwnd()) {
		int Index = -1;
		switch (pWnd->GetDlgCtrlID()) {
		case IDC_BTN_WEIGHT1:Index = 0; break;
		case IDC_BTN_WEIGHT2:Index = 1; break;
		case IDC_BTN_WEIGHT3:Index = 2; break;
		case IDC_BTN_WEIGHT4:Index = 3; break;
		case IDC_BTN_WEIGHT5:Index = 4; break;
		case IDC_BTN_WEIGHT6:Index = 5; break;
		}
		if (Index != -1) {
			CDlgWeightConfig dlg;
			dlg.m_DOFno = Index;
			dlg.m_WeightMinusFactor = gINI.m_GameData[m_nCurrentUserMode].DOF[Index].Weight_Minus;
			dlg.m_WeightPlusFactor = gINI.m_GameData[m_nCurrentUserMode].DOF[Index].Weight_Plus;
			if (dlg.DoModal() == IDOK) {
				gINI.m_GameData[m_nCurrentUserMode].DOF[Index].Weight_Minus = dlg.m_WeightMinusFactor;
				gINI.m_GameData[m_nCurrentUserMode].DOF[Index].Weight_Plus = dlg.m_WeightPlusFactor;
			}
		}
	}
}
