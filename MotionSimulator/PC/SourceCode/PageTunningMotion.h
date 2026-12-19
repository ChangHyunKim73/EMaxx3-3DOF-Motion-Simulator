#pragma once
#include "D:\Data\TwoWiggle\SourceCode\MSControl\MSButton8.h"

// CPageTunningMotion 대화 상자입니다.

class CPageTunningMotion : public CMSTabPage
{
	DECLARE_DYNAMIC(CPageTunningMotion)

public:
	CPageTunningMotion(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPageTunningMotion();

	void ListupParameter();
	void UpdateParameter();

	bool	m_bModify;
	int		m_nCurrentUserMode;

	CMSSliderCtrl *m_pSliderScale[6];
	CMSSliderCtrl *m_pSliderSmooth[6];
	CMSSliderCtrl *m_pSliderMotionFilter[4];
	CMSSliderCtrl *m_pSliderWindEffect[4];
	CMSLabel *m_plblScale[6];
	CMSLabel *m_plblSmooth[6];
	CMSLabel *m_plblMotionFilter[4];
	CMSLabel *m_plblWindEffect[4];

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDC_PAGE_TUNNING_MOTION };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CMSGroupBox m_GroupBox2;
	CMSLabel m_Label1;
	CMSLabel m_Label2;
	CMSLabel m_Label3;
	CMSLabel m_Label4;
	CMSLabel m_Label5;
	CMSLabel m_Label6;
	CMSLabel m_Label7;
	CMSLabel m_Label8;
	CMSLabel m_Label54;
	CMSLabel m_Label55;
	CMSLabel m_Label56;
	CMSLabel m_Label57;
	CMSLabel m_lblScaleRoll;
	CMSLabel m_lblScalePitch;
	CMSLabel m_lblScaleYaw;
	CMSLabel m_lblScaleSurge;
	CMSLabel m_lblScaleSway;
	CMSLabel m_lblScaleHeave;
	CMSLabel m_lblSmoothRoll;
	CMSLabel m_lblSmoothPitch;
	CMSLabel m_lblSmoothYaw;
	CMSLabel m_lblSmoothSurge;
	CMSLabel m_lblSmoothSway;
	CMSLabel m_lblSmoothHeave;
	CMSLabel m_lblWindMaxPower;
	CMSLabel m_lblWindMinPower;
	CMSLabel m_lblWindSpeedMaxPower;
	CMSLabel m_lblWindSpeedMinPower;
	CMSSliderCtrl m_Slider_Scale_Roll;
	CMSSliderCtrl m_Slider_Scale_Pitch;
	CMSSliderCtrl m_Slider_Scale_Yaw;
	CMSSliderCtrl m_Slider_Scale_Surge;
	CMSSliderCtrl m_Slider_Scale_Sway;
	CMSSliderCtrl m_Slider_Scale_Heave;
	CMSSliderCtrl m_Slider_Smooth_Roll;
	CMSSliderCtrl m_Slider_Smooth_Pitch;
	CMSSliderCtrl m_Slider_Smooth_Yaw;
	CMSSliderCtrl m_Slider_Smooth_Surge;
	CMSSliderCtrl m_Slider_Smooth_Sway;
	CMSSliderCtrl m_Slider_Smooth_Heave;
	CMSSliderCtrl m_Slider_Wind_MaxPower;
	CMSSliderCtrl m_Slider_Wind_MinPower;
	CMSSliderCtrl m_Slider_Wind_SpeedMaxPower;
	CMSSliderCtrl m_Slider_Wind_SpeedMinPower;
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	CMSButton8 m_btnReset;
	afx_msg void OnBnClickedButtonReset();
	CMSGroupBox m_GroupBox4;
	CMSGroupBox m_GroupBox6;
	CMSLabel m_Label10;
	CMSLabel m_Label11;
	CMSLabel m_Label12;
	CMSLabel m_Label13;
	CMSSliderCtrl m_Slider_RoadSurface_Sensitivity;
	CMSSliderCtrl m_Slider_RoadSurface_Sensitivity_Scale;
	CMSSliderCtrl m_Slider_CollisionEffect_Scale;
	CMSSliderCtrl m_Slider_CollisionEffect_Time;
	CMSLabel m_lblRoadSurfaceSensitivity;
	CMSLabel m_lblRoadSurfaceSensitivityScale;
	CMSLabel m_lblCollisionEffectScale;
	CMSLabel m_lblCollisionEffectTime;
	CMSButton8 m_btnResetMotionFilter;
	CMSButton8 m_btnResetWindEffect;
	afx_msg void OnBnClickedButtonReset2();
	afx_msg void OnBnClickedButtonReset3();
	CMSButton8 m_btnWeight1;
	CMSButton8 m_btnWeight2;
	CMSButton8 m_btnWeight3;
	CMSButton8 m_btnWeight4;
	CMSButton8 m_btnWeight5;
	CMSButton8 m_btnWeight6;
	afx_msg void OnBnClickedBtnWeight();
};
