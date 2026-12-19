#pragma once

#include "PluginProjectCars.h"
#include "ArduinoMotionBase.h"
#include "afxcmn.h"
#include "D:\Data\TwoWiggle\SourceCode\MSControl\MSLabel.h"
#include "D:\Data\TwoWiggle\SourceCode\MSControl\MSButton8.h"


// CPanelMonitor 대화 상자입니다.

class CPanelMonitor : public CMSPanel
{
	DECLARE_DYNAMIC(CPanelMonitor)

public:
	CPanelMonitor(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPanelMonitor();

	void ListupData(bool bOnlyMotorParameter = false);
	bool UpdateData();
	void CheckConditionMultiPlay();
	bool FindCurrentGame(int nGameIndex = -1);
	bool StartGame();

	CWnd *m_pWndCurrentGame;

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_MONITOR };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	CMSLabel m_lblSpeed;
	CMSLabel m_lblRPM;
	CMSLabel m_lblGear;
	CMSLabel m_Label1;
	CMSLabel m_Label2;
	CMSLabel m_Label3;
	CMSLabel m_Label4;
	CMSLabel m_Label5;
	CMSLabel m_Label6;
	CMSLabel m_Label7;
	CMSLabel m_Label8;
	CMSLabel m_Label9;
	CMSLabel m_Label10;
	CMSLabel m_Label11;
	CMSLabel m_lblRoll;
	CMSLabel m_lblPitch;
	CMSLabel m_Label12;
	CMSLabel m_lblYaw;
	CMSLabel m_lblSurge;
	CMSLabel m_lblSway;
	CMSLabel m_lblHeave;
	CMSLabel m_Label13;
	CMSLabel m_Label14;
	CMSLabel m_Label15;
	CMSSliderCtrl m_Slide_Roll;
	CMSSliderCtrl m_Slide_Pitch;
	CMSSliderCtrl m_Slide_Yaw;
	CMSSliderCtrl m_Slide_Surge;
	CMSSliderCtrl m_Slide_Sway;
	CMSSliderCtrl m_Slide_Heave;
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDestroy();
	afx_msg LRESULT OnTelemetryData(WPARAM wParam, LPARAM lParam);
	CMSLabel m_Label16;
	CMSLabel m_Label17;
	CMSLabel m_Label18;
	CMSLabel m_Label19;
	CMSLabel m_Label20;
	CMSLabel m_Label21;
	CMSLabel m_Label22;
	CMSLabel m_Label23;
	CMSLabel m_lblSamplingRate;
	CMSGroupBox m_GroupBox1;
	CMSGroupBox m_GroupBox2;
	CMSEditBox m_edtGainP_UP;
	CMSEditBox m_edtGainI_UP;
	CMSEditBox m_edtGainD_UP;
	CMSEditBox m_edtGainP_DOWN;
	CMSEditBox m_edtGainI_DOWN;
	CMSEditBox m_edtGainD_DOWN;
	CMSEditBox m_edtJogSpeed;
	CMSEditBox m_edtPowerLimit;
	CMSButton8 m_btnSetPID;
	CMSButton8 m_btnSetJogSpeed;
	CMSButton8 m_btnSetPowerLimit;
	CMSButton8 m_btnGetSamplingRate;
	afx_msg void OnBnClickedButtonSetPid();
	afx_msg void OnBnClickedButtonSetJogspeed();
	afx_msg void OnBnClickedButtonSetPowerlimit();
	afx_msg void OnBnClickedButtonGetSamplingrate();
	CMSComboBox m_cboGameName;
	CMSGroupBox m_GroupBox3;
	CMSLabel m_Label24;
	CMSLabel m_Label25;
	CMSRadioButton m_optGameLevel1;
	CMSRadioButton m_optGameLevel2;
	CMSRadioButton m_optGameLevel3;
	afx_msg void OnBnClickedOptLevel1();
	afx_msg void OnBnClickedOptLevel2();
	afx_msg void OnBnClickedOptLevel3();
	afx_msg void OnCbnSelchangeComboGamename();
	CMSEditBox m_edtI1GainP_UP;
	CMSEditBox m_edtI1GainI_UP;
	CMSEditBox m_edtI1GainD_UP;
	CMSEditBox m_edtI1GainP_DOWN;
	CMSEditBox m_edtI1GainI_DOWN;
	CMSEditBox m_edtI1GainD_DOWN;

	CMSEditBox m_edtI2GainP_UP;
	CMSEditBox m_edtI2GainI_UP;
	CMSEditBox m_edtI2GainD_UP;
	CMSEditBox m_edtI2GainP_DOWN;
	CMSEditBox m_edtI2GainI_DOWN;
	CMSEditBox m_edtI2GainD_DOWN;

	CMSEditBox m_edtI3GainP_UP;
	CMSEditBox m_edtI3GainI_UP;
	CMSEditBox m_edtI3GainD_UP;
	CMSEditBox m_edtI3GainP_DOWN;
	CMSEditBox m_edtI3GainI_DOWN;
	CMSEditBox m_edtI3GainD_DOWN;
	CMSLabel m_Label26;
	CMSLabel m_Label27;
	CMSLabel m_Label28;
	CMSLabel m_Label29;
	CMSLabel m_Label30;
	CMSLabel m_Label31;
	CMSLabel m_Label32;
	CMSLabel m_Label33;
	CMSLabel m_Label34;
	afx_msg void OnBnClickedCheckIndividual();
	CMSCheckBox m_chkIndividualSetting;
	CMSLabel m_lblMotionProfile;
	CMSButton8 m_btnLoad;
	CMSButton8 m_btnSaveAs;
	CMSButton8 m_btnEdit;
	CMSLabel m_Label35;
	CMSGroupBox m_GroupBox4;
	afx_msg void OnBnClickedButtonLoad();
	afx_msg void OnBnClickedButtonSaveas();
	afx_msg void OnBnClickedButtonEdit();
	CMSButton8 m_btnLogin;
	CMSCheckBox m_chkRecordMovieInGaming;
	CMSEditBox m_edtUserID;
	CMSEditBox m_edtPassword;
	CMSGroupBox m_GroupBox5;
	CMSLabel m_lblDirectCode;
	CMSLabel m_Label36;
	CMSLabel m_Label37;
	CMSLabel m_Label38;
	CMSLabel m_lblTractionLoss;
	CMSSliderCtrl m_Slide_TractionLoss;
	CMSLabel m_Label39;
	CMSCheckBox m_chkMultiMode;
	CMSLabel m_Label41;
	CMSLabel m_Label42;
	CMSLabel m_Label43;
	CIPAddressCtrl m_IPAddressSlave;
	CMSEditBox m_edtRacingCircuitName;
	CMSButton8 m_btnLoadCircuit;
	CMSButton8 m_btnReadyRacing;
	CMSButton8 m_btnStartRacing;
	CMSRadioButton m_optMultiModeHost;
	CMSRadioButton m_optMultiModeSlave;
	afx_msg void OnBnClickedButtonStartRacing();
	afx_msg void OnBnClickedButtonLoadCircuit();
	afx_msg void OnBnClickedButtonReadyRacing();
	CMSGroupBox m_GroupBox6;
	CMSCheckBox m_chkVRMode;
	CMSCheckBox m_chkMotionSync;
	afx_msg void OnBnClickedCheckMultimode();
	CMSButton8 m_btnRegister;
	afx_msg void OnBnClickedCheckVrmode();
	afx_msg void OnBnClickedCheckMotionSync();
	CMSButton8 m_btnPatch;
	afx_msg void OnBnClickedButtonPatch();
	CMSLabel m_Label47;
	CMSLabel m_Label48;
	CMSLabel m_Label49;
	CMSLabel m_Label50;
	CMSLabel m_Label51;
	CMSLabel m_Label52;
	CMSLabel m_Label53;
	CMSLabel m_lblAxis1;
	CMSLabel m_lblAxis2;
	CMSLabel m_lblAxis3;
	CMSLabel m_lblAxis4;
	CMSLabel m_lblAxis5;
	CMSLabel m_lblAxis6;
	CMSLabel m_lblAxis7;
	CMSSliderCtrl m_Slide_Axis1;
	CMSSliderCtrl m_Slide_Axis2;
	CMSSliderCtrl m_Slide_Axis3;
	CMSSliderCtrl m_Slide_Axis4;
	CMSSliderCtrl m_Slide_Axis5;
	CMSSliderCtrl m_Slide_Axis6;
	CMSSliderCtrl m_Slide_Axis7;
	CMSGroupBox m_GroupBox7;
	CMSLabel m_lblMotionDevice;
	CMSCheckBox m_chkAxesRealData;
	CMSLabel m_Label58;
	CMSLabel m_lblWindPower;
	CMSSliderCtrl m_Slide_WindPower;
	CMSLabel m_lblGameCount;
	CMSLabel m_Label59;
	CMSButton8 m_btnCountReset;
	afx_msg void OnBnClickedButtonCountReset();
};
