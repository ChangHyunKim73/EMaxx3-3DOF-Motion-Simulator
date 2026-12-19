// PanelSetup.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "TwoWiggle.h"
#include "PanelSetup.h"
#include "afxdialogex.h"
#include "SerialComm.h"


// CPanelSetup 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPanelSetup, CMSPanel)

CPanelSetup::CPanelSetup(CWnd* pParent /*=NULL*/)
	: CMSPanel(IDC_PANEL_SETUP, pParent)
{

}

CPanelSetup::~CPanelSetup()
{
}

void CPanelSetup::DoDataExchange(CDataExchange* pDX)
{
	CMSPanel::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GROUPBOX1, m_GroupBox1);
	DDX_Control(pDX, IDC_COMBO_SIMULATOR_LIST, m_cboSimulaterList);
	DDX_Control(pDX, IDC_LABEL1, m_Label1);
	DDX_Control(pDX, IDC_LABEL2, m_Label2);
	DDX_Control(pDX, IDC_LABEL3, m_Label3);
	DDX_Control(pDX, IDC_COMBO_COMPORT, m_cboCommPortNo);
	DDX_Control(pDX, IDC_COMBO_BAUDRATE, m_cboBaudrate);
	DDX_Control(pDX, IDC_BUTTON_CONFIG, m_btnConfig);
	DDX_Control(pDX, IDC_GROUPBOX2, m_GroupBox2);
	DDX_Control(pDX, IDC_BUTTON_UPDATE, m_btnFirmwareUpdate);
	DDX_Control(pDX, IDC_LABEL4, m_Label4);
	DDX_Control(pDX, IDC_CHECK_EMERGENCY_MODE, m_chkEmergencyMode);
	DDX_Control(pDX, IDC_EDIT1, m_edtEMGCommPortNo);
	DDX_Control(pDX, IDC_LABEL5, m_Label5);
	DDX_Control(pDX, IDC_BUTTON_VERSION, m_btnVersion);
	DDX_Control(pDX, IDC_LABEL_VERSION, m_lblVersion);
}


BEGIN_MESSAGE_MAP(CPanelSetup, CMSPanel)
	ON_CBN_SELCHANGE(IDC_COMBO_SIMULATOR_LIST, &OnChangeData)
	ON_CBN_SELCHANGE(IDC_COMBO_COMPORT, &OnChangeData)
	ON_CBN_SELCHANGE(IDC_COMBO_BAUDRATE, &OnChangeData)
	ON_BN_CLICKED(IDC_BUTTON_CONFIG, &CPanelSetup::OnBnClickedButtonConfig)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE, &CPanelSetup::OnBnClickedButtonUpdate)
	ON_BN_CLICKED(IDC_BUTTON_VERSION, &CPanelSetup::OnBnClickedButtonVersion)
END_MESSAGE_MAP()


// CPanelSetup 메시지 처리기입니다.


BOOL CPanelSetup::OnInitDialog()
{
	CMSPanel::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	int Index;
	CString tmp;

	m_cboSimulaterList.ResetContent();
	m_cboSimulaterList.AddString(_T("V-Maxx3 3DOF Simulator (v1)"));
	m_cboSimulaterList.AddString(_T("E-Maxx3 3DOF Simulator (v1)"));
	m_cboSimulaterList.AddString(_T("E-Maxx3 3DOF Simulator (v2)"));
	m_cboSimulaterList.AddString(_T("P-Maxx3 4DOF Simulator"));
	m_cboSimulaterList.AddString(_T("U-Maxx3 6DOF Simulator"));

	m_cboCommPortNo.ResetContent();
	for (Index = 1; Index <= 50; Index++) {
		tmp.Format(_T("COM%d"), Index);
		m_cboCommPortNo.AddString(tmp);
	}

	m_cboBaudrate.ResetContent();
	m_cboBaudrate.AddString(_T("19200"));
	m_cboBaudrate.AddString(_T("38400"));
	m_cboBaudrate.AddString(_T("115200"));
	m_cboBaudrate.AddString(_T("250000"));

	m_cboSimulaterList.SetCurSel(0);
	m_cboCommPortNo.SetCurSel(0);
	m_cboBaudrate.SetWindowText(_T("115200"));

	ListupParameter();
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CPanelSetup::PostNcDestroy()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	delete this;
	CMSPanel::PostNcDestroy();
}

void CPanelSetup::ListupParameter()
{
	CString tmp;
	if(gINI.m_MotionSimulator.SimulatorType >= CMotionBase::_MOTIONBASE_BEGIN 
		&& gINI.m_MotionSimulator.SimulatorType < CMotionBase::_MOTIONBASE_END) m_cboSimulaterList.SetCurSel(gINI.m_MotionSimulator.SimulatorType);
	tmp.Format(_T("COM%d"), gINI.m_MotionSimulator.CommPortNo);
	m_cboCommPortNo.SetWindowText(tmp);
	tmp.Format(_T("%d"), gINI.m_MotionSimulator.Baudrate);
	m_cboBaudrate.SetWindowText(tmp);
	m_bModify = false;
}

void CPanelSetup::UpdateParameter()
{
	CString tmp;
	gINI.m_MotionSimulator.SimulatorType = m_cboSimulaterList.GetCurSel();
	m_cboCommPortNo.GetWindowText(tmp);
	gINI.m_MotionSimulator.CommPortNo = _ttoi(tmp.Mid(3));
	m_cboBaudrate.GetWindowText(tmp);
	gINI.m_MotionSimulator.Baudrate = _ttoi(tmp);
	m_bModify = false;
}


bool CPanelSetup::ClosePanel()
{
	if(m_bModify == true){
		switch (gMsgBox.MsgBox(_T("Error"), _T("Parameter was changed!!\nDo you want to save parameters?"), MB_YESNOCANCEL)) {
		case IDYES:
			UpdateParameter();
			gINI.Save();
			break;
		case IDCANCEL:
			return false;
		}
	}
	return true;
}


void CPanelSetup::OnChangeData()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bModify = true;
}


void CPanelSetup::OnBnClickedButtonConfig()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CPanelSetup::OnBnClickedButtonUpdate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CFileDialog dlg(TRUE, _T("hex"), NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Program (*.hex)||"), NULL);
	CString sPath = gINI.m_strPath + _T("\\Firmware");
	dlg.m_ofn.lpstrInitialDir = sPath;

	if (dlg.DoModal() == IDOK) {
		CWaitCursor cur;
		/*
		m_cboSimulaterList.AddString(_T(""));
		m_cboSimulaterList.AddString(_T(""));
		m_cboSimulaterList.AddString(_T(""));
		m_cboSimulaterList.AddString(_T(""));
		*/
		switch (gINI.m_MotionSimulator.SimulatorType) {
		case CMotionBase::_MOTIONBASE_VMAXX3://V-Maxx3 3DOF Simulator (v1)
		case CMotionBase::_MOTIONBASE_EMAXX3://E-Maxx3 2DOF Simulator (v1)
		case CMotionBase::_MOTIONBASE_EMAXX3_2://E-Maxx3 2DOF Simulator (v2)
			{
			//m_lblMotionDataName.SetText(dlg.GetFileName());
			//avrdude - v - v - patmega2560 - cstk500v2 - PCOM12 - b57600 - Uflash:w:Control.ino.hex:i
			//ShellExecute(NULL, _T("open"), _T("steam://rungameid/400330"), NULL, NULL, SW_SHOW);
			CString filename = dlg.GetFolderPath() + _T("\\") + dlg.GetFileName();
			CString sPort;
			CSerialComm tmpcomm;
			int portlist[2][128], portcount[2] = { 0,0 };
			int i1,i2,detectport;

			gMotion->Close();
			Sleep(500);

			if (m_chkEmergencyMode.GetCheck() == false) {
				portcount[0] = DetectComPorts(portlist[0], 128);
				tmpcomm.PortOpen(gINI.m_MotionSimulator.CommPortNo, CBR_1200);
				Sleep(200);
				tmpcomm.PortClose();
				Sleep(3000);
				portcount[1] = DetectComPorts(portlist[1], 128);
				detectport = 0;
				for (i1 = 0; i1 < portcount[1]; i1++) {
					for (i2 = 0; i2 < portcount[0]; i2++) {
						if (portlist[0][i2] == portlist[1][i1]) break;
					}
					if (i2 == portcount[0]) {
						detectport = portlist[1][i1];
						break;
					}
				}
			}
			else
				m_edtEMGCommPortNo.GetData(detectport);

			if (detectport == 0) {
				gMsgBox.MsgBox(_T("Error"), _T("Device Bootloader port not found."));
				return;
			}

 			sPort.Format(_T("%d"), detectport);
			
			//avrdude.exe avrdude.conf - v - v - patmega2560 - cstk500v2 - PCOM30 - b57600 - Uflash:w:C:\Users\chkim\AppData\Local\Temp\arduino_build_483294 / Control.ino.hex:i

			SHELLEXECUTEINFO ShExecInfo = { 0 };
			CString ssFile = sPath + _T("\\avrdude.exe");
			//CString ssParameters = _T("-v -v -patmega2560 -cstk500v2 -PCOM") + sPort + _T(" -b57600 -Uflash:w:") + filename + _T(":i");
			CString ssParameters = _T("-C") + sPath + _T("\\avrdude.conf -v -v -patmega2560 -cstk500v2 -PCOM") + sPort + _T(" -b57600 -Uflash:w:") + filename + _T(":i");
			ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
			ShExecInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
			ShExecInfo.hwnd = NULL;
			ShExecInfo.lpVerb = NULL;
			ShExecInfo.lpFile = ssFile;
			ShExecInfo.lpParameters = ssParameters;
			ShExecInfo.lpDirectory = sPath;
			ShExecInfo.nShow = SW_SHOW;
			ShExecInfo.hInstApp = NULL;
			ShellExecuteEx(&ShExecInfo);
			WaitForSingleObject(ShExecInfo.hProcess, INFINITE);

			//ShellExecuteW(NULL, _T("open"), sPath + _T("\\avrdude.exe"), _T("-v -v -patmega2560 -cstk500v2 -PCOM") + sPort + _T(" -b57600 -Uflash:w:") + filename + _T(":i"), sPath, SW_SHOW);

			}
			Sleep(3000);
			while (gMotion->Open(gINI.m_MotionSimulator.CommPortNo, gINI.m_MotionSimulator.Baudrate) == false) {// 5, 250000);// CBR_115200);
				if (::MessageBox(NULL,_T("Retry connect to motion simulator?"), _T("Error"), MB_YESNO | MB_ICONEXCLAMATION) != IDYES) break;
			}
			gMsgBox.MsgBox(_T("Firmware Update"), _T("Update Complete!!!"));
			break;
		case CMotionBase::_MOTIONBASE_PMAXX3://P-Maxx3 4DOF Simulator
		case CMotionBase::_MOTIONBASE_UMAXX3://U-Maxx3 6DOF Simulator
			gMsgBox.MsgBox(_T("Update"), _T("It's not support!!"));
			break;
		}

	}
}


void CPanelSetup::OnBnClickedButtonVersion()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CWaitCursor cur;
	gMotion->GetVersion();
	while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
	if (gMotion->m_nError > 0) AfxMessageBox(_T("Communication Error"));
	m_lblVersion.SetText(_T("%04d"), gMotion->m_Version);
}
