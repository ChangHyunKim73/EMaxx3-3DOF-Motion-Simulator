// PanelMonitor.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "PanelMonitor.h"
#include "afxdialogex.h"
#include "TwoWiggleDlg.h"

// CPanelMonitor 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPanelMonitor, CMSPanel)

CPanelMonitor::CPanelMonitor(CWnd* pParent /*=NULL*/)
	: CMSPanel(IDD_PANEL_MONITOR, pParent)
{
	m_pWndCurrentGame = NULL;
}

CPanelMonitor::~CPanelMonitor()
{
}

void CPanelMonitor::ListupData(bool bOnlyMotorParameter)
{
	m_IPAddressSlave.SetWindowText(gINI.m_MotionSyncInfo.IPAddress);
	if (gINI.m_MotionSyncInfo.bHostMode) m_optMultiModeHost.SetCheck(1);
	else m_optMultiModeSlave.SetCheck(1);

	int Mode = gINI.m_PlayMode;

	if (bOnlyMotorParameter == false) {
		m_cboGameName.SetCurSel(gINI.m_GameType - CPluginGame::_GAMENAME_BEGIN);
		m_lblMotionProfile.SetText(gINI.m_GameProfile[gINI.m_GameType].MotionProfileName);
		if (Mode == 0) m_optGameLevel1.SetCheck(1);
		else if (Mode == 2) m_optGameLevel3.SetCheck(1);
		else m_optGameLevel2.SetCheck(1);
	}

	m_edtGainP_UP.SetData(gINI.m_GameData[Mode].P[0]);
	m_edtGainI_UP.SetData(gINI.m_GameData[Mode].I[0]);
	m_edtGainD_UP.SetData(gINI.m_GameData[Mode].D[0]);
	m_edtGainP_DOWN.SetData(gINI.m_GameData[Mode].P[1]);
	m_edtGainI_DOWN.SetData(gINI.m_GameData[Mode].I[1]);
	m_edtGainD_DOWN.SetData(gINI.m_GameData[Mode].D[1]);
	m_edtPowerLimit.SetData(gINI.m_GameData[Mode].PowerLimit);

	gINI.SendParameters();
}

bool CPanelMonitor::UpdateData()
{
	m_IPAddressSlave.GetWindowText(gINI.m_MotionSyncInfo.IPAddress);
	gINI.m_MotionSyncInfo.bHostMode = m_optMultiModeHost.GetCheck() ? true : false;

	gINI.m_GameType = CPluginGame::_GAMENAME_PROJECTCARS + m_cboGameName.GetCurSel();
	if (gINI.m_GameType >= CPluginGame::_GAMENAME_END) gINI.m_GameType = CPluginGame::_GAMENAME_PROJECTCARS;

	if (m_optGameLevel1.GetCheck()) gINI.m_PlayMode = 0;
	else if (m_optGameLevel2.GetCheck()) gINI.m_PlayMode = 1;
	else if (m_optGameLevel3.GetCheck()) gINI.m_PlayMode = 2;

	int Mode = gINI.m_PlayMode;

	m_edtGainP_UP.GetData(gINI.m_GameData[Mode].P[0]);
	m_edtGainI_UP.GetData(gINI.m_GameData[Mode].I[0]);
	m_edtGainD_UP.GetData(gINI.m_GameData[Mode].D[0]);
	m_edtGainP_DOWN.GetData(gINI.m_GameData[Mode].P[1]);
	m_edtGainI_DOWN.GetData(gINI.m_GameData[Mode].I[1]);
	m_edtGainD_DOWN.GetData(gINI.m_GameData[Mode].D[1]);
	m_edtPowerLimit.GetData(gINI.m_GameData[Mode].PowerLimit);
	return true;
}

void CPanelMonitor::DoDataExchange(CDataExchange* pDX)
{
	CMSPanel::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LABEL_SPEED, m_lblSpeed);
	DDX_Control(pDX, IDC_LABEL_RPM, m_lblRPM);
	DDX_Control(pDX, IDC_LABEL_GEAR, m_lblGear);
	DDX_Control(pDX, IDC_LABEL1, m_Label1);
	DDX_Control(pDX, IDC_LABEL2, m_Label2);
	DDX_Control(pDX, IDC_LABEL3, m_Label3);
	DDX_Control(pDX, IDC_LABEL4, m_Label4);
	DDX_Control(pDX, IDC_LABEL5, m_Label5);
	DDX_Control(pDX, IDC_LABEL6, m_Label6);
	DDX_Control(pDX, IDC_LABEL7, m_Label7);
	DDX_Control(pDX, IDC_LABEL8, m_Label8);
	DDX_Control(pDX, IDC_LABEL9, m_Label9);
	DDX_Control(pDX, IDC_LABEL10, m_Label10);
	DDX_Control(pDX, IDC_LABEL11, m_Label11);
	DDX_Control(pDX, IDC_LABEL_ROLL, m_lblRoll);
	DDX_Control(pDX, IDC_LABEL_PITCH, m_lblPitch);
	DDX_Control(pDX, IDC_LABEL12, m_Label12);
	DDX_Control(pDX, IDC_LABEL_YAW, m_lblYaw);
	DDX_Control(pDX, IDC_LABEL_SURGE, m_lblSurge);
	DDX_Control(pDX, IDC_LABEL_SWAY, m_lblSway);
	DDX_Control(pDX, IDC_LABEL_HEAVE, m_lblHeave);
	DDX_Control(pDX, IDC_LABEL13, m_Label13);
	DDX_Control(pDX, IDC_LABEL14, m_Label14);
	DDX_Control(pDX, IDC_LABEL15, m_Label15);
	DDX_Control(pDX, IDC_SLIDER1, m_Slide_Roll);
	DDX_Control(pDX, IDC_SLIDER2, m_Slide_Pitch);
	DDX_Control(pDX, IDC_SLIDER3, m_Slide_Yaw);
	DDX_Control(pDX, IDC_SLIDER4, m_Slide_Surge);
	DDX_Control(pDX, IDC_SLIDER5, m_Slide_Sway);
	DDX_Control(pDX, IDC_SLIDER6, m_Slide_Heave);
	DDX_Control(pDX, IDC_LABEL16, m_Label16);
	DDX_Control(pDX, IDC_LABEL17, m_Label17);
	DDX_Control(pDX, IDC_LABEL18, m_Label18);
	DDX_Control(pDX, IDC_LABEL19, m_Label19);
	DDX_Control(pDX, IDC_LABEL20, m_Label20);
	DDX_Control(pDX, IDC_LABEL21, m_Label21);
	DDX_Control(pDX, IDC_LABEL22, m_Label22);
	DDX_Control(pDX, IDC_LABEL23, m_Label23);
	DDX_Control(pDX, IDC_LABEL_SAMPLINGRATE, m_lblSamplingRate);
	DDX_Control(pDX, IDC_GROUPBOX1, m_GroupBox1);
	DDX_Control(pDX, IDC_GROUPBOX2, m_GroupBox2);
	DDX_Control(pDX, IDC_EDIT1, m_edtGainP_UP);
	DDX_Control(pDX, IDC_EDIT2, m_edtGainI_UP);
	DDX_Control(pDX, IDC_EDIT3, m_edtGainD_UP);
	DDX_Control(pDX, IDC_EDIT4, m_edtGainP_DOWN);
	DDX_Control(pDX, IDC_EDIT5, m_edtGainI_DOWN);
	DDX_Control(pDX, IDC_EDIT6, m_edtGainD_DOWN);
	DDX_Control(pDX, IDC_EDIT7, m_edtJogSpeed);
	DDX_Control(pDX, IDC_EDIT8, m_edtPowerLimit);
	DDX_Control(pDX, IDC_BUTTON_SET_PID, m_btnSetPID);
	DDX_Control(pDX, IDC_BUTTON_SET_JOGSPEED, m_btnSetJogSpeed);
	DDX_Control(pDX, IDC_BUTTON_SET_POWERLIMIT, m_btnSetPowerLimit);
	DDX_Control(pDX, IDC_BUTTON_GET_SAMPLINGRATE, m_btnGetSamplingRate);
	DDX_Control(pDX, IDC_COMBO_GAMENAME, m_cboGameName);
	DDX_Control(pDX, IDC_groupbox3, m_GroupBox3);
	DDX_Control(pDX, IDC_LABEL24, m_Label24);
	DDX_Control(pDX, IDC_LABEL25, m_Label25);
	DDX_Control(pDX, IDC_OPT_LEVEL1, m_optGameLevel1);
	DDX_Control(pDX, IDC_OPT_LEVEL2, m_optGameLevel2);
	DDX_Control(pDX, IDC_OPT_LEVEL3, m_optGameLevel3);
	DDX_Control(pDX, IDC_EDIT9, m_edtI1GainP_UP);
	DDX_Control(pDX, IDC_EDIT10, m_edtI1GainI_UP);
	DDX_Control(pDX, IDC_EDIT11, m_edtI1GainD_UP);
	DDX_Control(pDX, IDC_EDIT12, m_edtI1GainP_DOWN);
	DDX_Control(pDX, IDC_EDIT13, m_edtI1GainI_DOWN);
	DDX_Control(pDX, IDC_EDIT14, m_edtI1GainD_DOWN);

	DDX_Control(pDX, IDC_EDIT15, m_edtI2GainP_UP);
	DDX_Control(pDX, IDC_EDIT16, m_edtI2GainI_UP);
	DDX_Control(pDX, IDC_EDIT17, m_edtI2GainD_UP);
	DDX_Control(pDX, IDC_EDIT18, m_edtI2GainP_DOWN);
	DDX_Control(pDX, IDC_EDIT19, m_edtI2GainI_DOWN);
	DDX_Control(pDX, IDC_EDIT20, m_edtI2GainD_DOWN);

	DDX_Control(pDX, IDC_EDIT21, m_edtI3GainP_UP);
	DDX_Control(pDX, IDC_EDIT22, m_edtI3GainI_UP);
	DDX_Control(pDX, IDC_EDIT23, m_edtI3GainD_UP);
	DDX_Control(pDX, IDC_EDIT24, m_edtI3GainP_DOWN);
	DDX_Control(pDX, IDC_EDIT25, m_edtI3GainI_DOWN);
	DDX_Control(pDX, IDC_EDIT26, m_edtI3GainD_DOWN);
	DDX_Control(pDX, IDC_LABEL26, m_Label26);
	DDX_Control(pDX, IDC_LABEL27, m_Label27);
	DDX_Control(pDX, IDC_LABEL28, m_Label28);
	DDX_Control(pDX, IDC_LABEL29, m_Label29);

	DDX_Control(pDX, IDC_LABEL30, m_Label30);
	DDX_Control(pDX, IDC_LABEL31, m_Label31);
	DDX_Control(pDX, IDC_LABEL32, m_Label32);
	DDX_Control(pDX, IDC_LABEL33, m_Label33);
	DDX_Control(pDX, IDC_LABEL34, m_Label34);
	DDX_Control(pDX, IDC_CHECK_INDIVIDUAL, m_chkIndividualSetting);
	DDX_Control(pDX, IDC_LABEL_MOTION_PROFILE, m_lblMotionProfile);
	DDX_Control(pDX, IDC_BUTTON_LOAD, m_btnLoad);
	DDX_Control(pDX, IDC_BUTTON_SAVEAS, m_btnSaveAs);
	DDX_Control(pDX, IDC_BUTTON_EDIT, m_btnEdit);
	DDX_Control(pDX, IDC_LABEL35, m_Label35);
	DDX_Control(pDX, IDC_GROUPBOX4, m_GroupBox4);
	DDX_Control(pDX, IDC_BUTTONLOGIN, m_btnLogin);
	DDX_Control(pDX, IDC_CHECK_RECORDMOVIE, m_chkRecordMovieInGaming);
	DDX_Control(pDX, IDC_EDIT27, m_edtUserID);
	DDX_Control(pDX, IDC_EDIT28, m_edtPassword);
	DDX_Control(pDX, IDC_GROUPBOX5, m_GroupBox5);
	DDX_Control(pDX, IDC_LABEL_DIRECTCODE, m_lblDirectCode);
	DDX_Control(pDX, IDC_LABEL36, m_Label36);
	DDX_Control(pDX, IDC_LABEL37, m_Label37);
	DDX_Control(pDX, IDC_LABEL38, m_Label38);
	DDX_Control(pDX, IDC_LABEL_TRACTIONLOSS, m_lblTractionLoss);
	DDX_Control(pDX, IDC_SLIDER17, m_Slide_TractionLoss);
	DDX_Control(pDX, IDC_LABEL39, m_Label39);
	DDX_Control(pDX, IDC_CHECK_MULTIMODE, m_chkMultiMode);
	DDX_Control(pDX, IDC_LABEL41, m_Label41);
	DDX_Control(pDX, IDC_LABEL42, m_Label42);
	DDX_Control(pDX, IDC_LABEL43, m_Label43);
	DDX_Control(pDX, IDC_IPADDRESS_SLAVE, m_IPAddressSlave);
	DDX_Control(pDX, IDC_EDIT29, m_edtRacingCircuitName);
	DDX_Control(pDX, IDC_BUTTON_LOAD_CIRCUIT, m_btnLoadCircuit);
	DDX_Control(pDX, IDC_BUTTON_READY_RACING, m_btnReadyRacing);
	DDX_Control(pDX, IDC_BUTTON_START_RACING, m_btnStartRacing);
	DDX_Control(pDX, IDC_RADIO_MULTIMODE1, m_optMultiModeHost);
	DDX_Control(pDX, IDC_RADIO_MULTIMODE2, m_optMultiModeSlave);
	DDX_Control(pDX, IDC_GROUPBOX6, m_GroupBox6);
	DDX_Control(pDX, IDC_CHECK_VRMODE, m_chkVRMode);
	DDX_Control(pDX, IDC_CHECK_MOTION_SYNC, m_chkMotionSync);
	DDX_Control(pDX, IDC_BUTTON_REGISTER, m_btnRegister);
	DDX_Control(pDX, IDC_BUTTON_PATCH, m_btnPatch);
	DDX_Control(pDX, IDC_LABEL47, m_Label47);
	DDX_Control(pDX, IDC_LABEL48, m_Label48);
	DDX_Control(pDX, IDC_LABEL49, m_Label49);
	DDX_Control(pDX, IDC_LABEL50, m_Label50);
	DDX_Control(pDX, IDC_LABEL51, m_Label51);
	DDX_Control(pDX, IDC_LABEL52, m_Label52);
	DDX_Control(pDX, IDC_LABEL53, m_Label53);
	DDX_Control(pDX, IDC_LABEL_AXIS1, m_lblAxis1);
	DDX_Control(pDX, IDC_LABEL_AXIS2, m_lblAxis2);
	DDX_Control(pDX, IDC_LABEL_AXIS3, m_lblAxis3);
	DDX_Control(pDX, IDC_LABEL_AXIS4, m_lblAxis4);
	DDX_Control(pDX, IDC_LABEL_AXIS5, m_lblAxis5);
	DDX_Control(pDX, IDC_LABEL_AXIS6, m_lblAxis6);
	DDX_Control(pDX, IDC_LABEL_AXIS7, m_lblAxis7);
	DDX_Control(pDX, IDC_SLIDER_AXIS1, m_Slide_Axis1);
	DDX_Control(pDX, IDC_SLIDER_AXIS2, m_Slide_Axis2);
	DDX_Control(pDX, IDC_SLIDER_AXIS3, m_Slide_Axis3);
	DDX_Control(pDX, IDC_SLIDER_AXIS4, m_Slide_Axis4);
	DDX_Control(pDX, IDC_SLIDER_AXIS5, m_Slide_Axis5);
	DDX_Control(pDX, IDC_SLIDER_AXIS6, m_Slide_Axis6);
	DDX_Control(pDX, IDC_SLIDER_AXIS7, m_Slide_Axis7);
	DDX_Control(pDX, IDC_GROUPBOX7, m_GroupBox7);
	DDX_Control(pDX, IDC_LABEL_MOTIONDEVICE, m_lblMotionDevice);
	DDX_Control(pDX, IDC_CHECK_AXES_REALDATA, m_chkAxesRealData);
	DDX_Control(pDX, IDC_LABEL58, m_Label58);
	DDX_Control(pDX, IDC_LABEL_WIND_POWER, m_lblWindPower);
	DDX_Control(pDX, IDC_SLIDER22, m_Slide_WindPower);

	DDX_Control(pDX, IDC_LABEL_GAMECOUNT, m_lblGameCount);
	DDX_Control(pDX, IDC_LABEL59, m_Label59);
	DDX_Control(pDX, IDC_BUTTON_COUNT_RESET, m_btnCountReset);
}


BEGIN_MESSAGE_MAP(CPanelMonitor, CMSPanel)
	ON_WM_HSCROLL()
	ON_WM_DESTROY()
	ON_MESSAGE(WM_TELEMETRYDATA, OnTelemetryData)
	ON_BN_CLICKED(IDC_BUTTON_SET_PID, &CPanelMonitor::OnBnClickedButtonSetPid)
	ON_BN_CLICKED(IDC_BUTTON_SET_JOGSPEED, &CPanelMonitor::OnBnClickedButtonSetJogspeed)
	ON_BN_CLICKED(IDC_BUTTON_SET_POWERLIMIT, &CPanelMonitor::OnBnClickedButtonSetPowerlimit)
	ON_BN_CLICKED(IDC_BUTTON_GET_SAMPLINGRATE, &CPanelMonitor::OnBnClickedButtonGetSamplingrate)
	ON_BN_CLICKED(IDC_OPT_LEVEL1, &CPanelMonitor::OnBnClickedOptLevel1)
	ON_BN_CLICKED(IDC_OPT_LEVEL2, &CPanelMonitor::OnBnClickedOptLevel2)
	ON_BN_CLICKED(IDC_OPT_LEVEL3, &CPanelMonitor::OnBnClickedOptLevel3)
	ON_CBN_SELCHANGE(IDC_COMBO_GAMENAME, &CPanelMonitor::OnCbnSelchangeComboGamename)
	ON_BN_CLICKED(IDC_CHECK_INDIVIDUAL, &CPanelMonitor::OnBnClickedCheckIndividual)
	ON_BN_CLICKED(IDC_BUTTON_LOAD, &CPanelMonitor::OnBnClickedButtonLoad)
	ON_BN_CLICKED(IDC_BUTTON_SAVEAS, &CPanelMonitor::OnBnClickedButtonSaveas)
	ON_BN_CLICKED(IDC_BUTTON_EDIT, &CPanelMonitor::OnBnClickedButtonEdit)
	ON_BN_CLICKED(IDC_BUTTON_START_RACING, &CPanelMonitor::OnBnClickedButtonStartRacing)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_CIRCUIT, &CPanelMonitor::OnBnClickedButtonLoadCircuit)
	ON_BN_CLICKED(IDC_BUTTON_READY_RACING, &CPanelMonitor::OnBnClickedButtonReadyRacing)
	ON_BN_CLICKED(IDC_CHECK_MULTIMODE, &CPanelMonitor::OnBnClickedCheckMultimode)
	ON_BN_CLICKED(IDC_CHECK_VRMODE, &CPanelMonitor::OnBnClickedCheckVrmode)
	ON_BN_CLICKED(IDC_CHECK_MOTION_SYNC, &CPanelMonitor::OnBnClickedCheckMotionSync)
	ON_BN_CLICKED(IDC_BUTTON_PATCH, &CPanelMonitor::OnBnClickedButtonPatch)
	ON_BN_CLICKED(IDC_BUTTON_COUNT_RESET, &CPanelMonitor::OnBnClickedButtonCountReset)
END_MESSAGE_MAP()


// CPanelMonitor 메시지 처리기입니다.


BOOL CPanelMonitor::OnInitDialog()
{
	CMSPanel::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	m_Label1.SetFontSize(26);
	m_Label1.SetFontBold(TRUE);
	m_Label1.SetTextColor(RGB(208, 50, 80));

	//m_lblSpeed.SetFontName(_T("Tahoma"));
	m_lblSpeed.SetFontSize(26);
	m_lblSpeed.SetFontBold(TRUE);
	m_lblSpeed.SetTextColor(RGB(208, 50, 80));

	m_Label2.SetFontSize(26);
	m_Label2.SetFontBold(TRUE);
	m_Label2.SetTextColor(RGB(208, 50, 80));

	m_lblRPM.SetFontSize(26);
	m_lblRPM.SetFontBold(TRUE);
	m_lblRPM.SetTextColor(RGB(208, 50, 80));

	m_Label3.SetFontSize(26);
	m_Label3.SetFontBold(TRUE);
	m_Label3.SetTextColor(RGB(208, 50, 80));

	m_lblGear.SetFontSize(26);
	m_lblGear.SetFontBold(TRUE);
	m_lblGear.SetTextColor(RGB(208, 50, 80));

	m_lblDirectCode.SetFontSize(12);
	m_lblDirectCode.SetFontBold(TRUE);
	m_lblDirectCode.SetTextColor(RGB(255, 200, 0));

	m_edtGainP_UP.SetRange(0.01, 9.99);
	m_edtGainI_UP.SetRange(0.01, 9.99);
	m_edtGainD_UP.SetRange(0.01, 9.99);

	m_edtGainP_DOWN.SetRange(0.01, 9.99);
	m_edtGainI_DOWN.SetRange(0.01, 9.99);
	m_edtGainD_DOWN.SetRange(0.01, 9.99);

	m_edtI1GainP_UP.SetRange(0.01, 9.99);
	m_edtI1GainI_UP.SetRange(0.01, 9.99);
	m_edtI1GainD_UP.SetRange(0.01, 9.99);
	m_edtI1GainP_DOWN.SetRange(0.01, 9.99);
	m_edtI1GainI_DOWN.SetRange(0.01, 9.99);
	m_edtI1GainD_DOWN.SetRange(0.01, 9.99);

	m_edtI2GainP_UP.SetRange(0.01, 9.99);
	m_edtI2GainI_UP.SetRange(0.01, 9.99);
	m_edtI2GainD_UP.SetRange(0.01, 9.99);
	m_edtI2GainP_DOWN.SetRange(0.01, 9.99);
	m_edtI2GainI_DOWN.SetRange(0.01, 9.99);
	m_edtI2GainD_DOWN.SetRange(0.01, 9.99);

	m_edtI3GainP_UP.SetRange(0.01, 9.99);
	m_edtI3GainI_UP.SetRange(0.01, 9.99);
	m_edtI3GainD_UP.SetRange(0.01, 9.99);
	m_edtI3GainP_DOWN.SetRange(0.01, 9.99);
	m_edtI3GainI_DOWN.SetRange(0.01, 9.99);
	m_edtI3GainD_DOWN.SetRange(0.01, 9.99);

	m_edtJogSpeed.SetRange(1, 40);
	m_edtPowerLimit.SetRange(50, 128);

	m_edtUserID.SetIncludeMask();

	m_btnLoad.SetIcon(IDI_ICONOPEN);
	m_btnSaveAs.SetIcon(IDI_ICONSAVEAS);
	//m_btnEdit.SetIcon(IDI_ICONRECIPE);
	m_btnLogin.SetIcon(IDI_ICONLOCK);
	m_btnLogin.SetIconPosition(CMSButton8::ICONPOS_LEFT);
	m_lblMotionProfile.SetTransparent(FALSE);
	m_lblMotionProfile.SetBkColor(RGB(0, 0, 0));
	m_lblMotionProfile.SetTextColor(RGB(200, 200, 200));

	m_Slide_Roll.SetRange((int)gMotion->m_MotionValue_Roll->Min, (int)gMotion->m_MotionValue_Roll->Max);
	m_Slide_Pitch.SetRange((int)gMotion->m_MotionValue_Pitch->Min, (int)gMotion->m_MotionValue_Pitch->Max);
	m_Slide_Yaw.SetRange((int)gMotion->m_MotionValue_Yaw->Min, (int)gMotion->m_MotionValue_Yaw->Max);
	m_Slide_Surge.SetRange((int)gMotion->m_MotionValue_Surge->Min, (int)gMotion->m_MotionValue_Surge->Max);
	m_Slide_Sway.SetRange((int)gMotion->m_MotionValue_Sway->Min, (int)gMotion->m_MotionValue_Sway->Max);
	m_Slide_Heave.SetRange((int)gMotion->m_MotionValue_Heave->Min, (int)gMotion->m_MotionValue_Heave->Max);
	m_Slide_TractionLoss.SetRange((int)gMotion->m_MotionValue_TractionLoss->Min, (int)gMotion->m_MotionValue_TractionLoss->Max);
	m_Slide_WindPower.SetRange((int)gMotion->m_MotionValue_WindPower->Min, (int)gMotion->m_MotionValue_WindPower->Max);


	m_Slide_Roll.SetPos((int)gMotion->m_MotionValue_Roll->CurrentValue);
	m_Slide_Pitch.SetPos((int)gMotion->m_MotionValue_Pitch->CurrentValue);
	m_Slide_Yaw.SetPos((int)gMotion->m_MotionValue_Yaw->CurrentValue);
	m_Slide_Surge.SetPos((int)gMotion->m_MotionValue_Surge->CurrentValue);
	m_Slide_Sway.SetPos((int)gMotion->m_MotionValue_Sway->CurrentValue);
	m_Slide_Heave.SetPos((int)gMotion->m_MotionValue_Heave->CurrentValue);
	m_Slide_TractionLoss.SetPos((int)gMotion->m_MotionValue_TractionLoss->CurrentValue);
	m_Slide_WindPower.SetPos((int)gMotion->m_MotionValue_WindPower->CurrentValue);


	m_Slide_Axis1.SetRange((int)gMotion->m_AxisPosition[0].ScaleMin, (int)gMotion->m_AxisPosition[0].ScaleMax);
	m_Slide_Axis2.SetRange((int)gMotion->m_AxisPosition[1].ScaleMin, (int)gMotion->m_AxisPosition[1].ScaleMax);
	m_Slide_Axis3.SetRange((int)gMotion->m_AxisPosition[2].ScaleMin, (int)gMotion->m_AxisPosition[2].ScaleMax);
	m_Slide_Axis4.SetRange((int)gMotion->m_AxisPosition[3].ScaleMin, (int)gMotion->m_AxisPosition[3].ScaleMax);
	m_Slide_Axis5.SetRange((int)gMotion->m_AxisPosition[4].ScaleMin, (int)gMotion->m_AxisPosition[4].ScaleMax);
	m_Slide_Axis6.SetRange((int)gMotion->m_AxisPosition[5].ScaleMin, (int)gMotion->m_AxisPosition[5].ScaleMax);
	m_Slide_Axis7.SetRange((int)gMotion->m_AxisPosition[6].ScaleMin, (int)gMotion->m_AxisPosition[6].ScaleMax);

	m_edtGainP_UP.SetData(3);
	m_edtGainI_UP.SetData(0.5);
	m_edtGainD_UP.SetData(0.0);

	m_edtGainP_DOWN.SetData(3);
	m_edtGainI_DOWN.SetData(0.5);
	m_edtGainD_DOWN.SetData(0.0);

	m_edtJogSpeed.SetData(5);
	m_edtPowerLimit.SetData(128);

	m_cboGameName.AddString(_T("ProjectCars"));
	m_cboGameName.AddString(_T("Dirt Rally"));
	m_cboGameName.AddString(_T("Assetto Corsa"));
	m_cboGameName.AddString(_T("No Limits2"));
	m_cboGameName.AddString(_T("Grid AutoSport"));
	m_cboGameName.AddString(_T("IRacing"));
	m_cboGameName.AddString(_T("Flight Simulator X"));
	m_cboGameName.AddString(_T("Colin McRae Dirt2"));
	m_cboGameName.AddString(_T("ProjectCars2"));
	m_cboGameName.AddString(_T("rFactor2"));
	m_cboGameName.AddString(_T("GTA5"));
	m_cboGameName.AddString(_T("F1 2015"));
	m_cboGameName.AddString(_T("Dirt Rally2"));
	m_cboGameName.AddString(_T("Forza Horizon4"));
	m_cboGameName.AddString(_T("KartKraft"));
	m_cboGameName.AddString(_T("Simtools Plugin"));

	m_cboGameName.SetCurSel(0);
	m_optGameLevel1.SetCheck(1);

	//m_chkMultiMode.SetCheck(true);
	m_chkVRMode.SetCheck(true);
	m_optMultiModeHost.SetCheck(1);

	m_lblGameCount.SetText(_T("%ld"), gINI.m_GameCount);

	gGame->SetParent(this);

	ListupData();

	switch (gMotion->m_MotionBaseName) {
		case CMotionBase::_MOTIONBASE_VMAXX3:
			m_lblMotionDevice.SetText(_T("V-Maxx3"));
			((CArduinoMotionBase *)gMotion)->SetMotionPosition((double)m_Slide_Roll.GetPos(), (double)m_Slide_Pitch.GetPos(), (double)m_Slide_Heave.GetPos(), 0);
			break;
		case CMotionBase::_MOTIONBASE_EMAXX3:
			m_lblMotionDevice.SetText(_T("E-Maxx3"));
			((CArduinoMotionBase *)gMotion)->SetMotionPosition((double)m_Slide_Roll.GetPos(), (double)m_Slide_Pitch.GetPos(), (double)m_Slide_Heave.GetPos(), 0);
			break;
		case CMotionBase::_MOTIONBASE_EMAXX3_2:
			m_lblMotionDevice.SetText(_T("E-Maxx3(v2)"));
			((CArduinoMotionBase *)gMotion)->SetMotionPosition((double)m_Slide_Roll.GetPos(), (double)m_Slide_Pitch.GetPos(), (double)m_Slide_Heave.GetPos(), 0);
			break;
	}

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

LRESULT CPanelMonitor::OnTelemetryData(WPARAM wParam, LPARAM lParam)
{
	double WindPower = gINI.Do_WindEffect(gGame->m_Geometry.m_Speed);
	if (gGame->m_MotionFilter.m_bCollisionEffect[_DOF_SWAY] 
		||gGame->m_MotionFilter.m_bCollisionEffect[_DOF_SURGE] || gGame->m_MotionFilter.m_bCollisionEffect[_DOF_HEAVE]) m_lblSpeed.SetTextColor(RGB(255, 255, 0));
	else m_lblSpeed.SetTextColor(RGB(208, 50, 80));

	m_lblRoll.SetText(_T(": %3.3f"), gGame->m_Geometry.m_Roll + 128);
	m_lblPitch.SetText(_T(": %3.3f"), gGame->m_Geometry.m_Pitch + 128);
	m_lblYaw.SetText(_T(": %3.3f"), gGame->m_Geometry.m_Yaw + 128);
	m_lblSurge.SetText(_T(": %3.3f"), gGame->m_Geometry.m_Surge + 128);
	m_lblSway.SetText(_T(": %3.3f"), gGame->m_Geometry.m_Sway + 128);
	m_lblHeave.SetText(_T(": %3.3f"), gGame->m_Geometry.m_Heave + 128);
	m_lblTractionLoss.SetText(_T(": %3.3f"), gGame->m_Geometry.m_TractionLoss + 128);
	m_lblWindPower.SetText(_T(": %3.3f"), WindPower);

	m_lblAxis1.SetText(_T("%d"),(int)gMotion->m_AxisPosition[0].ScaleValue);
	m_lblAxis2.SetText(_T("%d"), (int)gMotion->m_AxisPosition[1].ScaleValue);
	m_lblAxis3.SetText(_T("%d"), (int)gMotion->m_AxisPosition[2].ScaleValue);
	m_lblAxis4.SetText(_T("%d"), (int)gMotion->m_AxisPosition[3].ScaleValue);
	m_lblAxis5.SetText(_T("%d"), (int)gMotion->m_AxisPosition[4].ScaleValue);
	m_lblAxis6.SetText(_T("%d"), (int)gMotion->m_AxisPosition[5].ScaleValue);
	m_lblAxis7.SetText(_T("%d"), (int)gMotion->m_AxisPosition[6].ScaleValue);


	if (lParam != NULL) {
		switch (gGame->m_GameName) {
		case CPluginGame::_GAMENAME_PROJECTCARS:
		{
			CPluginProjectCars::sTelemetryData *pTelemetryData = (CPluginProjectCars::sTelemetryData *)lParam;
			int curGear = pTelemetryData->sGearNumGears & 0xf;

			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->sSpeed));
			m_lblRPM.SetText(_T(": %d"), pTelemetryData->sRpm);
			m_lblGear.SetText(_T(": %c"), curGear == 15 ? 'R' : curGear == 0 ? 'N' : curGear + '0');
			/*
			pCARS_SharedMemory *pTelemetryData = (pCARS_SharedMemory *)lParam;
			int curGear = pTelemetryData->mGear & 0xf;

			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->mSpeed));
			m_lblRPM.SetText(_T(": %d"), (int)pTelemetryData->mRpm);
			m_lblGear.SetText(_T(": %c"), curGear == 15 ? 'R' : curGear == 0 ? 'N' : curGear + '0');
			*/
		}
		break;
		case CPluginGame::_GAMENAME_DIRTRALLY:
		case CPluginGame::_GAMENAME_DIRTRALLY2:
		case CPluginGame::_GAMENAME_DIRT2:
		case CPluginGame::_GAMENAME_GTA5:
		{
			CPluginDirtRally::sTelemetryData *pTelemetryData = (CPluginDirtRally::sTelemetryData *)lParam;
			int curGear = (int)pTelemetryData->Gear & 0xf;

			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->Speed));
			m_lblRPM.SetText(_T(": %d"), (int)(pTelemetryData->SpeedofEngine * 10));
			m_lblGear.SetText(_T(": %c"), curGear == 10 ? 'R' : curGear == 0 ? 'N' : curGear + '0');

		}
		break;
		case CPluginGame::_GAMENAME_ASSETTOCORSA:
		{
			CPluginAssettoCorsa::sTelemetryData *pTelemetryData = (CPluginAssettoCorsa::sTelemetryData *)lParam;
			int curGear = pTelemetryData->gear & 0xf;

			m_lblSpeed.SetText(_T(": %0.0f km/h"), pTelemetryData->speedKmh);
			m_lblRPM.SetText(_T(": %d"), pTelemetryData->rpms);
			m_lblGear.SetText(_T(": %c"), curGear == 0 ? 'R' : curGear == 1 ? 'N' : curGear - 2 + '1');

		}
		break;
		case CPluginGame::_GAMENAME_NOLIMITS2:
		{
			CPluginNoLimits2::sTelemetryData *pTelemetryData = (CPluginNoLimits2::sTelemetryData *)lParam;
			//int curGear = pTelemetryData->gear & 0xf;

			m_lblSpeed.SetText(_T(": %0.0f km/h"), pTelemetryData->Speed);
			m_lblRPM.SetText(_T(": 0"));
			m_lblGear.SetText(_T(": 0"));

		}
		break;
		case CPluginGame::_GAMENAME_GRIDAUTOSPORT:
		{
			CPluginGridAutoSport::sTelemetryData *pTelemetryData = (CPluginGridAutoSport::sTelemetryData *)lParam;
			int curGear = (int)pTelemetryData->Gear & 0xf;
			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->Speed));
			m_lblRPM.SetText(_T(": %d"), (int)(pTelemetryData->SpeedofEngine * 10));
			m_lblGear.SetText(_T(": %c"), curGear == 10 ? 'R' : curGear == 0 ? 'N' : curGear + '0');

		}
		break;
		case CPluginGame::_GAMENAME_IRACING:
		{
			CPluginIRacing::sTelemetryData *pTelemetryData = (CPluginIRacing::sTelemetryData *)lParam;
			int curGear = (int)pTelemetryData->Gear & 0xf;
			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->Speed));
			m_lblRPM.SetText(_T(": %d"), (int)(pTelemetryData->RPM));
			m_lblGear.SetText(_T(": %c"), curGear == 15 ? 'R' : curGear == 0 ? 'N' : curGear + '0');

		}
		break;
		case CPluginGame::_GAMENAME_FSX:
		{
			CPluginFSX::sTelemetryData *pTelemetryData = (CPluginFSX::sTelemetryData *)lParam;
			//int curGear = 1;
			m_lblSpeed.SetText(_T(": %0.0f knots"), pTelemetryData->Speed);
			m_lblRPM.SetText(_T(": %d"), (int)(pTelemetryData->EnginRPM));
			//m_lblGear.SetText(_T(": %c"), curGear == 15 ? 'R' : curGear == 0 ? 'N' : curGear + '0');
		}
		break;
		case CPluginGame::_GAMENAME_PROJECTCARS2:
		{
			//CPluginProjectCars2::sTelemetryData *pTelemetryData = (CPluginProjectCars2::sTelemetryData *)lParam;
			//int curGear = pTelemetryData->sGearNumGears & 0xf;
			//m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->sSpeed));
			//m_lblRPM.SetText(_T(": %d"), pTelemetryData->sRpm);
			//m_lblGear.SetText(_T(": %c"), curGear == 15 ? 'R' : curGear == 0 ? 'N' : curGear + '0');
			pCARS2_SharedMemory *pTelemetryData = (pCARS2_SharedMemory *)lParam;
			int curGear = pTelemetryData->mGear & 0xf;

			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->mSpeed));
			m_lblRPM.SetText(_T(": %d"), (int)pTelemetryData->mRpm);
			m_lblGear.SetText(_T(": %c"), curGear == 15 ? 'R' : curGear == 0 ? 'N' : curGear + '0');

		}
		break;
		case CPluginGame::_GAMENAME_RFACTOR2:
		{
			rF2VehicleTelemetry *pTelemetryData = (rF2VehicleTelemetry *)lParam;
			int curGear = (int)pTelemetryData->mGear;

			double Speed = sqrt((pTelemetryData->mLocalVel.x * pTelemetryData->mLocalVel.x)
				+ (pTelemetryData->mLocalVel.y * pTelemetryData->mLocalVel.y)
				+ (pTelemetryData->mLocalVel.z * pTelemetryData->mLocalVel.z));

			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(Speed));
			m_lblRPM.SetText(_T(": %d"), (int)(pTelemetryData->mEngineRPM));
			m_lblGear.SetText(_T(": %c"), curGear == -1 ? 'R' : curGear == 0 ? 'N' : curGear + '0');
		}
		break;
		case CPluginGame::_GAMENAME_F1_2015:
		{
			CPluginF12015::sTelemetryData *pTelemetryData = (CPluginF12015::sTelemetryData *)lParam;
			int curGear = (int)pTelemetryData->Gear & 0xf;
			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->Speed));
			m_lblRPM.SetText(_T(": %d"), (int)(pTelemetryData->SpeedofEngine * 10));
			m_lblGear.SetText(_T(": %c"), curGear == 0 ? 'R' : curGear == 1 ? 'N' : ('0' + curGear - 1));

		}
		break;
		case CPluginGame::_GAMENAME_FORZA_HORIZON4:
		{
			CPluginForzaHorizon4::sTelemetryData *pTelemetryData = (CPluginForzaHorizon4::sTelemetryData *)lParam;
			int curGear = (int)pTelemetryData->Gear;

			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->Speed));
			m_lblRPM.SetText(_T(": %d"), (int)(pTelemetryData->CurrentEngineRpm));
			m_lblGear.SetText(_T(": %c"), curGear > 5  ? 'N' : curGear == 0 ? 'R' : curGear + '0');
			break;
		}
		case CPluginGame::_GAMENAME_KARTKRAFT:
		{
			CPluginKartKraft::TelemetryData *pTelemetryData = (CPluginKartKraft::TelemetryData *)lParam;
			int curGear = (int)pTelemetryData->Gear;

			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->Speed));
			m_lblRPM.SetText(_T(": %d"), (int)(pTelemetryData->Rpm));
			m_lblGear.SetText(_T(": %c"), curGear > 5 ? 'N' : curGear == 0 ? 'R' : curGear + '0');
			break;
		}

		case CPluginGame::_GAMENAME_SIMTOOLS:
		{
			/*CPluginKartKraft::TelemetryData *pTelemetryData = (CPluginKartKraft::TelemetryData *)lParam;
			int curGear = (int)pTelemetryData->Gear;

			m_lblSpeed.SetText(_T(": %0.0f km/h"), _CONVERT_SPEED_MILE_KM(pTelemetryData->Speed));
			m_lblRPM.SetText(_T(": %d"), (int)(pTelemetryData->Rpm));
			m_lblGear.SetText(_T(": %c"), curGear > 5 ? 'N' : curGear == 0 ? 'R' : curGear + '0');
			*/
			break;
		}



		}

		m_Slide_Roll.SetPos(int(gGame->m_Geometry.m_Roll + 128));
		m_Slide_Pitch.SetPos(int(gGame->m_Geometry.m_Pitch + 128));
		m_Slide_Yaw.SetPos(int(gGame->m_Geometry.m_Yaw + 128));
		m_Slide_Surge.SetPos(int(gGame->m_Geometry.m_Surge + 128));
		m_Slide_Sway.SetPos(int(gGame->m_Geometry.m_Sway + 128));
		m_Slide_Heave.SetPos(int(gGame->m_Geometry.m_Heave + 128));
		m_Slide_TractionLoss.SetPos(int(gGame->m_Geometry.m_TractionLoss + 128));
		m_Slide_WindPower.SetPos((int)WindPower);
	}

	m_Slide_Axis1.SetPos((int)gMotion->m_AxisPosition[0].ScaleValue);
	m_Slide_Axis2.SetPos((int)gMotion->m_AxisPosition[1].ScaleValue);
	m_Slide_Axis3.SetPos((int)gMotion->m_AxisPosition[2].ScaleValue);
	m_Slide_Axis4.SetPos((int)gMotion->m_AxisPosition[3].ScaleValue);
	m_Slide_Axis5.SetPos((int)gMotion->m_AxisPosition[4].ScaleValue);
	m_Slide_Axis6.SetPos((int)gMotion->m_AxisPosition[5].ScaleValue);
	m_Slide_Axis7.SetPos((int)gMotion->m_AxisPosition[6].ScaleValue);

	m_lblGameCount.SetText(_T("%ld"), gINI.m_GameCount);
	
	return NULL;
}


void CPanelMonitor::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CSliderCtrl *pSlideCtlr = NULL;
	CMotionBase::_MOTION_VALUE *pMotionValue = NULL;
	if (pScrollBar->m_hWnd == m_Slide_Roll.m_hWnd) {
		pSlideCtlr = &m_Slide_Roll;
		pMotionValue = gMotion->m_MotionValue_Roll;
	}else if(pScrollBar->m_hWnd == m_Slide_Pitch.m_hWnd) {
		pSlideCtlr = &m_Slide_Pitch;
		pMotionValue = gMotion->m_MotionValue_Pitch;
	}else if(pScrollBar->m_hWnd == m_Slide_Yaw.m_hWnd) {
		pSlideCtlr = &m_Slide_Yaw;
		pMotionValue = gMotion->m_MotionValue_Yaw;
	}else if (pScrollBar->m_hWnd == m_Slide_Surge.m_hWnd) {
		pSlideCtlr = &m_Slide_Surge;
		pMotionValue = gMotion->m_MotionValue_Surge;
	}else if (pScrollBar->m_hWnd == m_Slide_Sway.m_hWnd) {
		pSlideCtlr = &m_Slide_Sway;
		pMotionValue = gMotion->m_MotionValue_Sway;
	}else if (pScrollBar->m_hWnd == m_Slide_Heave.m_hWnd) {
		pSlideCtlr = &m_Slide_Heave;
		pMotionValue = gMotion->m_MotionValue_Heave;
	}
	else if (pScrollBar->m_hWnd == m_Slide_WindPower.m_hWnd) {
		pSlideCtlr = &m_Slide_WindPower;
		pMotionValue = gMotion->m_MotionValue_WindPower;
	}
	else pSlideCtlr = NULL;

	if(pSlideCtlr != NULL){
		UINT tPos;
		tPos = (UINT)pMotionValue->CurrentValue;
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
		pSlideCtlr->SetPos(tPos);
		switch (gMotion->m_MotionBaseName) {
			case CMotionBase::_MOTIONBASE_VMAXX3:
			case CMotionBase::_MOTIONBASE_EMAXX3:
			case CMotionBase::_MOTIONBASE_EMAXX3_2:
				((CArduinoMotionBase *)gMotion)->SetMotionPosition(
					(double)m_Slide_Roll.GetPos() + (double)m_Slide_Sway.GetPos() - 128,
					(double)m_Slide_Pitch.GetPos() + (double)m_Slide_Surge.GetPos() - 128,
					(double)m_Slide_Heave.GetPos(),(double)m_Slide_WindPower.GetPos()
				);
				break;
		}		
	}
	OnTelemetryData(0, 0);

	CMSPanel::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CPanelMonitor::OnDestroy()
{
	CMSPanel::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	gGame->SetParent(NULL);
	gMotion->Close();
}


void CPanelMonitor::OnBnClickedButtonSetPid()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	double UP[3], DOWN[3];
	m_edtGainP_UP.GetData(UP[0]);
	m_edtGainI_UP.GetData(UP[1]);
	m_edtGainD_UP.GetData(UP[2]);

	m_edtGainP_DOWN.GetData(DOWN[0]);
	m_edtGainI_DOWN.GetData(DOWN[1]);
	m_edtGainD_DOWN.GetData(DOWN[2]);

	int Mode = gINI.m_PlayMode;
	gINI.m_GameData[Mode].P[0] = UP[0];
	gINI.m_GameData[Mode].I[0] = UP[1];
	gINI.m_GameData[Mode].D[0] = UP[2];
	gINI.m_GameData[Mode].P[1] = DOWN[0];
	gINI.m_GameData[Mode].I[1] = DOWN[1];
	gINI.m_GameData[Mode].D[1] = DOWN[2];

	gINI.Save();

	gMotion->SetPIDControlFactor(0, UP[0], UP[1],UP[2]);
	while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
	if (gMotion->m_nError > 0) goto err;
	gMotion->SetPIDControlFactor(1, DOWN[0], DOWN[1], DOWN[2]);
	while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
	if (gMotion->m_nError == 0) return;
err:;
	AfxMessageBox(_T("Communication Error"));
}


void CPanelMonitor::OnBnClickedButtonSetJogspeed()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CWaitCursor cur;
	double Speed;
	m_edtJogSpeed.GetData(Speed);
	gMotion->SetJogSpeed(Speed);
	while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
	if (gMotion->m_nError > 0) AfxMessageBox(_T("Communication Error"));
}


void CPanelMonitor::OnBnClickedButtonSetPowerlimit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CWaitCursor cur;
	double Limit;
	m_edtPowerLimit.GetData(Limit);
	for (int Index = 0; Index < 3; Index++) {
		gMotion->SetPowerLimit(Index,Limit);
		while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
		if (gMotion->m_nError > 0) AfxMessageBox(_T("Communication Error"));
	}
	gINI.m_GameData[gINI.m_PlayMode].PowerLimit = Limit;
	gINI.Save();
}


void CPanelMonitor::OnBnClickedButtonGetSamplingrate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CWaitCursor cur;
	gMotion->GetSamplingTime();
	while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
	if (gMotion->m_nError > 0) AfxMessageBox(_T("Communication Error"));
	m_lblSamplingRate.SetText(_T("%d"), gMotion->m_SamplingTime);
}


void CPanelMonitor::OnBnClickedOptLevel1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	gINI.m_PlayMode = 0;
	ListupData(true);
	gINI.Save(false);
	gINI.SendParameters();
}


void CPanelMonitor::OnBnClickedOptLevel2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	gINI.m_PlayMode = 1;
	ListupData(true);
	gINI.Save(false);
	gINI.SendParameters();
}


void CPanelMonitor::OnBnClickedOptLevel3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	gINI.m_PlayMode = 2;
	ListupData(true);
	gINI.Save(false);
	gINI.SendParameters();
}


void CPanelMonitor::OnCbnSelchangeComboGamename()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CWaitCursor cur;
	gGame->Stop();
	while (gGame->IsRunning() || gGame->m_bExitGame == false) DoEvents(100,1);
	switch (gINI.m_GameType) {
		case CPluginGame::_GAMENAME_PROJECTCARS:
			((CPluginProjectCars *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_DIRTRALLY:
			((CPluginDirtRally *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_GRIDAUTOSPORT:
			((CPluginGridAutoSport *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_DIRT2:
			((CPluginDirt2 *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_PROJECTCARS2:
			//((CPluginProjectCars2 *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_GTA5:
			((CPluginGTA5 *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_F1_2015:
			((CPluginF12015 *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_DIRTRALLY2:
			((CPluginDirtRally2 *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_FORZA_HORIZON4:
			((CPluginForzaHorizon4 *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_KARTKRAFT:
			((CPluginKartKraft *)gGame)->Close();
			break;
		case CPluginGame::_GAMENAME_SIMTOOLS:
			//((CPluginSimTools *)gGame)->Close();
			break;
	}
	//DoEvents(1000);


	gINI.m_GameType = m_cboGameName.GetCurSel() + CPluginGame::_GAMENAME_BEGIN;
	if (gINI.m_GameType < CPluginGame::_GAMENAME_BEGIN || gINI.m_GameType >= CPluginGame::_GAMENAME_END) gINI.m_GameType = CPluginGame::_GAMENAME_PROJECTCARS;
	gINI.Save(false);
	gINI.LoadMotionProfile();
	ListupData(false);

	switch(gINI.m_GameType) {
		case CPluginGame::_GAMENAME_PROJECTCARS:
			gGame = &gGame_ProjectCars;
			break;
		case CPluginGame::_GAMENAME_DIRTRALLY:
			gGame = &gGame_DirtRally;
			break;
		case CPluginGame::_GAMENAME_ASSETTOCORSA:
			gGame = &gGame_AssettoCorsa;
			break;
		case CPluginGame::_GAMENAME_NOLIMITS2:
			gGame = &gGame_NoLimits2;
			break;
		case CPluginGame::_GAMENAME_GRIDAUTOSPORT:
			gGame = &gGame_GridAutoSport;
			break;
		case CPluginGame::_GAMENAME_IRACING:
			gGame = &gGame_IRacing;
			break;
		case CPluginGame::_GAMENAME_FSX:
			gGame = &gGame_FSX;
			break;
		case CPluginGame::_GAMENAME_DIRT2:
			gGame = &gGame_Dirt2;
			break;
		case CPluginGame::_GAMENAME_PROJECTCARS2:
			gGame = &gGame_ProjectCars2;
			break;
		case CPluginGame::_GAMENAME_RFACTOR2:
			gGame = &gGame_rFactor2;
			break;
		case CPluginGame::_GAMENAME_GTA5:
			gGame = &gGame_GTA5;
			break;
		case CPluginGame::_GAMENAME_F1_2015:
			gGame = &gGame_F12015;
			break;
		case CPluginGame::_GAMENAME_DIRTRALLY2:
			gGame = &gGame_DirtRally2;
			break;
		case CPluginGame::_GAMENAME_FORZA_HORIZON4:
			gGame = &gGame_ForzaHorizon4;
			break;
		case CPluginGame::_GAMENAME_KARTKRAFT:
			gGame = &gGame_KartKraft;
			break;
		case CPluginGame::_GAMENAME_SIMTOOLS:
			gGame = &gGame_SimTools;
			break;
	}
	gGame->SetParent(this);
	gMotion->SetGame(gGame);
	gGame->SetEventHandler(PluginEventHandler);
	gGame->ConnectToGame();
	DoEvents(1000);
	gGame->Start();

	//gMsgBox.MsgBox(_T("Game Changed"), _T("You have to re-start this program"));
}

void CPanelMonitor::OnBnClickedCheckIndividual()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	BOOL bEnable = m_chkIndividualSetting.GetCheck() ? TRUE : FALSE;

	m_edtI1GainP_UP.EnableWindow(bEnable);
	m_edtI1GainI_UP.EnableWindow(bEnable);
	m_edtI1GainD_UP.EnableWindow(bEnable);
	m_edtI1GainP_DOWN.EnableWindow(bEnable);
	m_edtI1GainI_DOWN.EnableWindow(bEnable);
	m_edtI1GainD_DOWN.EnableWindow(bEnable);

	m_edtI2GainP_UP.EnableWindow(bEnable);
	m_edtI2GainI_UP.EnableWindow(bEnable);
	m_edtI2GainD_UP.EnableWindow(bEnable);
	m_edtI2GainP_DOWN.EnableWindow(bEnable);
	m_edtI2GainI_DOWN.EnableWindow(bEnable);
	m_edtI2GainD_DOWN.EnableWindow(bEnable);

	m_edtI3GainP_UP.EnableWindow(bEnable);
	m_edtI3GainI_UP.EnableWindow(bEnable);
	m_edtI3GainD_UP.EnableWindow(bEnable);
	m_edtI3GainP_DOWN.EnableWindow(bEnable);
	m_edtI3GainI_DOWN.EnableWindow(bEnable);
	m_edtI3GainD_DOWN.EnableWindow(bEnable);
}

void CPanelMonitor::OnBnClickedButtonLoad()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CFileDialog dlg(TRUE, _T("mot"), NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,_T("Motion Profile (*.mot)||"), NULL);
	CString sPath = gINI.m_strPath + _T("\\MotionProfile");
	dlg.m_ofn.lpstrInitialDir = sPath;

	if (dlg.DoModal() == IDOK) {
		CWaitCursor cur;
		m_lblMotionProfile.SetText(dlg.GetFileName());
		if (gINI.LoadMotionProfile(dlg.GetFileName())) {
			gINI.m_GameProfile[gINI.m_GameType].MotionProfileName = dlg.GetFileName();
			gINI.Save(false);
		}
		else {
			gMsgBox.MsgBox(_T("Load Motion Profile"), _T("Loading Error!!"));
		}
	}
}

void CPanelMonitor::OnBnClickedButtonSaveas()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CFileDialog dlg(FALSE, _T("mot"), NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Motion Profile (*.mot)||"), NULL);
	CString sPath = gINI.m_strPath + _T("\\MotionProfile");
	dlg.m_ofn.lpstrInitialDir = sPath;

	if (dlg.DoModal() == IDOK) {
		m_lblMotionProfile.SetText(dlg.GetFileName());
		gINI.m_GameProfile[gINI.m_GameType].MotionProfileName = dlg.GetFileName();
		gINI.Save();
	}
}


void CPanelMonitor::OnBnClickedButtonEdit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CTwoWiggleDlg *pWnd = (CTwoWiggleDlg *)GetParent();
	if (pWnd) {
		pWnd->SelectTabPage(1);
	}
}

void CPanelMonitor::CheckConditionMultiPlay()
{
	m_chkMultiMode.SetCheck(true);
	m_chkMotionSync.SetCheck(true);
	switch (gGame->m_GameName) {
	case CPluginGame::_GAMENAME_NOLIMITS2:
		m_chkMotionSync.SetCheck(false);
		break;
	}
}

bool CPanelMonitor::FindCurrentGame(int nGameIndex)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int cGameIndex = gGame->m_GameName;
	if (nGameIndex >= CPluginGame::_GAMENAME_BEGIN) cGameIndex = nGameIndex;;
	CString sGameClassName;
	
	switch (gGame->m_GameName) {
		case CPluginGame::_GAMENAME_NOLIMITS2:
			sGameClassName = _T("NL3D_MAIN_{7F825CE1-21E4-4C1B-B657-DE6FCD9AEB12}");
			break;
	}

	HWND hWnd = ::FindWindow(sGameClassName, NULL);
	if (hWnd) {
		m_pWndCurrentGame = FromHandle(hWnd);
	}
	else {
		m_pWndCurrentGame = NULL;
		gMsgBox.MsgBox(_T("Error"), _T("Game is not running...!!!"));
		switch (gGame->m_GameName) {
		case CPluginGame::_GAMENAME_ASSETTOCORSA:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/244210"), NULL, NULL, SW_SHOW); 
			break;
		case CPluginGame::_GAMENAME_DIRTRALLY:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/310560"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_FSX:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/314160"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_GRIDAUTOSPORT:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/255220"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_IRACING:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/266410"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_NOLIMITS2:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/301320"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_PROJECTCARS:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/429180"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_PROJECTCARS2:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/378860"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_RFACTOR2:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/400330"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_GTA5:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/400330"), NULL, NULL, SW_SHOW);///////////////////////
			break;
		case CPluginGame::_GAMENAME_F1_2015:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/286570"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_DIRTRALLY2:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/690790"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_FORZA_HORIZON4:
			//ShellExecute(NULL, _T("open"), _T("steam://rungameid/690790"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_KARTKRAFT:
			ShellExecute(NULL, _T("open"), _T("steam://rungameid/406350"), NULL, NULL, SW_SHOW);
			break;
		case CPluginGame::_GAMENAME_SIMTOOLS:
			//ShellExecute(NULL, _T("open"), _T("steam://rungameid/406350"), NULL, NULL, SW_SHOW);
			break;
		default:
			gMsgBox.MsgBox(_T("Error"), _T("Please execute the game directly."));
		}
		return false;
	}
	return true;
}


bool CPanelMonitor::StartGame()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_pWndCurrentGame && m_pWndCurrentGame->GetSafeHwnd()) {
		CRect rect;
		CString tmp,tmp2;
		CPoint MousePosition;
		int Index;
		bool bError = false;
		//m_pWndCurrentGame->GetWindowRect(rect);
		//tmp.Format(_T("width %d , Height %d"), rect.Width(), rect.Height());
		//AfxMessageBox(tmp);
		//1920*1024  - 576,916  - 688,963
		
		switch (gGame->m_GameName) {
		case CPluginGame::_GAMENAME_NOLIMITS2:
			m_pWndCurrentGame->GetWindowText(tmp);
			tmp2 = _T("NoLimits 2");
			if (tmp == tmp2) {//파일명이 열려 있지 않기 때문에 Slave에 신호를 보내지 않는다.
				gMsgBox.MsgBox(_T("Error"), _T("Rollercoaster file is not loading!!!\nSTEP1: Select Roller Coast Circuit\nSTEP2: Pause the Game and back to VMaxx\nSTEP3: Click [Start Racing] button"));
				bError = true;
				goto clickplay;
			}
			
			// Get current rollercoaster file name
			Index = tmp.Find(tmp2);
			if (Index < 0) {
				gMsgBox.MsgBox(_T("Error"), _T("NoLimits 2 game is invalid"));
				return false;
			}
			tmp.MakeUpper();
			Index = tmp.Find(_T(".NL2PARK"));
			if (Index < 0) {
				gMsgBox.MsgBox(_T("Error"), _T("Rollercoaster file name is invalid"));
				return false;
			}
			tmp2 = tmp.Left(Index + 8);
			tmp2.Trim();
			m_edtRacingCircuitName.SetData(tmp2);

			if (bError == false) {
				// send start signal to slave pc
				if (gINI.m_MotionSyncInfo.bHostMode) {
					gSyncSimulator.RequestStartGame();
				}
			}
			
			// query ready to run from slave pc ' current file name'
			// tmp2: Current Rollercoaster file name;
			
			// long time;
			// _TimerReset(time);
			// m_Game->QuerySlaveFileName();
			// while(m_Game->m_bReadyOK == false && _GetTimer(time) > 1000) Sleep(10);
			// if(m_Game->m_bError) return error
			// tmp = m_Game->GetFileName();
			// tmp.MakeUpper();
			// if(tmp2 != tmp){
			//		gMsgBox.MsgBox(_T("Error"),tmp == _T("") ? _T("Slave PC's file name is not Loading") : _T("Slave PC's file name is not matching"));
			//		return false;
			// }

		clickplay:;
			m_pWndCurrentGame->SetForegroundWindow();
			
			//MousePosition.x = 610;//pimax
			MousePosition.x = 560;//oculus
			MousePosition.y = m_chkVRMode.GetCheck() ? 780 : 940;

			//DoEvents(1000L);
			/*
			MSG Msg;
			long dTime;
			_TimerReset(dTime);
			do {
				if (PeekMessage(&Msg, 0, 0, 0, PM_REMOVE)) {
					TranslateMessage(&Msg);
					DispatchMessage(&Msg);
				}
				Sleep(1);
			} while (_GetTimer(dTime) < 1000);
			*/
			Sleep(3000);
			m_pWndCurrentGame->SetFocus();

			SetCursorPos(MousePosition.x, MousePosition.y);
			Sleep(100);

			MousePosition.x = MousePosition.x * 65535 / GetSystemMetrics(SM_CXSCREEN);
			MousePosition.y = MousePosition.y * 65535 / GetSystemMetrics(SM_CYSCREEN);

			mouse_event(MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_MOVE, MousePosition.x, MousePosition.y, 0, 0);
			Sleep(100);
			mouse_event(MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_LEFTDOWN, MousePosition.x, MousePosition.y, 0, 0);
			Sleep(100);
			mouse_event(MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_LEFTUP, MousePosition.x, MousePosition.y, 0, 0);

			break;
		}
	}
	else {
		m_pWndCurrentGame = NULL;
		gMsgBox.MsgBox(_T("Error"), _T("Game is not running...!!!"));
		return false;
	}
	return true;
}

void CPanelMonitor::OnBnClickedButtonStartRacing()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CheckConditionMultiPlay();
	switch (gGame->m_GameName) {
	case CPluginGame::_GAMENAME_NOLIMITS2:
		//((CPluginNoLimits2*)gGame)->SetAttractionMode(true);
		//((CPluginNoLimits2*)gGame)->LoadPark(filename);
		//send information to slave simulator with IPAddress
		if (FindCurrentGame() == false || StartGame() == false) {
			return;
		}
		break;
	default:
		gMsgBox.MsgBox(_T("Errpr"), _T("This Game is not support multi mode!!!"));
		break;
	}
}


void CPanelMonitor::OnBnClickedButtonLoadCircuit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CFileDialog dlg(TRUE, _T("nl2park"), NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("No Limits 2 Roller Coaster (*.nl2park)||"), NULL);
	CString sPath = gINI.m_strPath + _T("\\MotionProfile");
	dlg.m_ofn.lpstrInitialDir = _T("d:\\Game\\steamapps\\common\\NoLimits 2\\parks");

	if (dlg.DoModal() == IDOK) {
		CString filename(dlg.GetFolderPath() + _T("\\") + dlg.GetFileName());
		m_edtRacingCircuitName.SetData(filename);
		//((CPluginNoLimits2*)gGame)->LoadPark(filename);
	}
}


void CPanelMonitor::OnBnClickedButtonReadyRacing()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (FindCurrentGame() == false) {
		gMsgBox.MsgBox(_T("Error"), _T("Game is not running...!!!"));
	}
}


void CPanelMonitor::OnBnClickedCheckMultimode()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	// send enable / disable signal to slave pc
	if (m_chkMultiMode.GetCheck()) {
		gSyncSimulator.m_bEnableSyncSimulator = true;
		m_chkVRMode.EnableWindow(FALSE);
		m_chkMotionSync.EnableWindow(FALSE);
		m_optMultiModeHost.EnableWindow(FALSE);
		m_optMultiModeSlave.EnableWindow(FALSE);
		m_IPAddressSlave.EnableWindow(FALSE);
		m_btnReadyRacing.EnableWindow(TRUE);
		m_btnStartRacing.EnableWindow(TRUE);

		m_IPAddressSlave.GetWindowText(gINI.m_MotionSyncInfo.IPAddress);
		gINI.m_MotionSyncInfo.bHostMode = m_optMultiModeHost.GetCheck() ? true : false;
		gINI.Save();

		gSyncSimulator.Connect(gINI.m_MotionSyncInfo.bHostMode, gINI.m_MotionSyncInfo.IPAddress, SyncSimulatorHandler);
		gSyncSimulator.Start();
	}
	else {
		m_chkVRMode.EnableWindow(TRUE);
		m_chkMotionSync.EnableWindow(TRUE);
		m_optMultiModeHost.EnableWindow(TRUE);
		m_optMultiModeSlave.EnableWindow(TRUE);
		m_IPAddressSlave.EnableWindow(TRUE);
		m_btnReadyRacing.EnableWindow(FALSE);
		m_btnStartRacing.EnableWindow(FALSE);

		gSyncSimulator.Close();
		gSyncSimulator.Stop();

		gSyncSimulator.m_bEnableSyncSimulator = false;
	}
}


void CPanelMonitor::OnBnClickedCheckVrmode()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_chkVRMode.GetCheck() && m_chkMotionSync.GetCheck()) m_chkMotionSync.SetCheck(false);
}


void CPanelMonitor::OnBnClickedCheckMotionSync()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_chkVRMode.GetCheck() && m_chkMotionSync.GetCheck()) m_chkVRMode.SetCheck(false);
}


void CPanelMonitor::OnBnClickedButtonPatch()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString GameName;
	switch (m_cboGameName.GetCurSel() + CPluginGame::_GAMENAME_BEGIN)
	{
	case CPluginGame::_GAMENAME_ASSETTOCORSA:
	case CPluginGame::_GAMENAME_IRACING:
	case CPluginGame::_GAMENAME_FSX:
		gMsgBox.MsgBox(_T("Patch"), _T("Game Patched!!"));
		break;
	case CPluginGame::_GAMENAME_F1_2015:
		GameName = _T("F1 2015");
		AfxMessageBox(_T(	"Step1: File open 'My Document / My Games / ") + GameName + _T(" / hardwaresettings / hardware_settings_config.xml' with WordPad.exe'\n"
							"Step2: Edit string as following\n<motion_platform>\n<dbox enabled = \"true\" / >\n<udp enabled = \"true\" ip = \"127.0.0.1\" port = \"20777\" / >\n"
							"Step3: Save file"
		));
		break;
	case CPluginGame::_GAMENAME_GTA5:
		GameName = _T("GTA5");
		goto DoMsg;
	case CPluginGame::_GAMENAME_DIRT2:
		GameName = _T("Dirt2");
		goto DoMsg;
	case CPluginGame::_GAMENAME_DIRTRALLY:
		GameName = _T("DirtRally");
		goto DoMsg;
	case CPluginGame::_GAMENAME_DIRTRALLY2:
		GameName = _T("DirtRally2");
		goto DoMsg;
	case CPluginGame::_GAMENAME_GRIDAUTOSPORT:
		GameName = _T("GridAutoSport");
	DoMsg:;
		AfxMessageBox(_T(	"Step1: File open 'My Document / My Games / ") + GameName + _T(" / hardwaresettings / hardware_settings_config.xml' with WordPad.exe'\n"
							"Step2: Edit string as following\n<motion_platform>\n<dbox enabled = \"true\" / >\n<udp enabled = \"true\" extradata = \"3\" ip = \"127.0.0.1\" port = \"20777\" delay = \"1\" / >\n"
							"Step3: Save file"
		));
		break;
	case CPluginGame::_GAMENAME_NOLIMITS2:
		gMsgBox.MsgBox(_T("Patch"), _T("Enter '--telemetry' in the Start option of NoLimits2 game on Steam."));
		break;
	case CPluginGame::_GAMENAME_PROJECTCARS:
		gMsgBox.MsgBox(_T("Patch"), _T("'Game Play' Menu -> 'Use Shared Memory' -> Select 'Yes'"));
		break;
	case CPluginGame::_GAMENAME_PROJECTCARS2:
		gMsgBox.MsgBox(_T("Patch"), _T("Option Menu -> System -> 'Shared Memory' -> Select 'Project CARS2'"));
		break;
	case CPluginGame::_GAMENAME_RFACTOR2:
		AfxMessageBox(_T(	"Step1: Copy VMaxx3/rFactor2/rFactor2SharedMemoryMapPlugin64.dll to 'rFactor/Bin64/Plugins'\n"
							"Step2: Game Option Menu->Plugins/Difficulty->Click 'rFactor2SharedMemoryMapPlugin64.dll' to ON\n"
							"Step3: Restart the game"
		));
		break;
	case CPluginGame::_GAMENAME_FORZA_HORIZON4:
		AfxMessageBox(_T("Go to the options menu\n"
			"Select HUD\n"
			"Set Data Out to \"ON\"\n"
			"Set Data Out IP Address to your IP Address (Do not use addr 127.0.0.1)\n"
			"Set Data Port to the port on the code(You can configure this) Default: 4013\n"
			//"Set Data Out Packet Format to \"Car Dash\"\n"
			"Press OK\n"
			"Set External Port = UDP 4122, Internal Port = UDP 4123 in LAN HUB (Port Forward)"
		));
		break;
	case CPluginGame::_GAMENAME_KARTKRAFT:
		AfxMessageBox(_T(	"Step1: Move to menu SETUP->GAME->TELEMETRY->UDP OUTPUT\n"
							"Step2: Set UDP OUTPUT to ON\n"
							"Step3: Set PORT to 5000"
		));
		break;
	case CPluginGame::_GAMENAME_SIMTOOLS:
		break;
	}
}


void CPanelMonitor::OnBnClickedButtonCountReset()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	gINI.m_GameCount = 0;
	gINI.Save(false);
	m_lblGameCount.SetText(_T("%ld"), gINI.m_GameCount);
}
