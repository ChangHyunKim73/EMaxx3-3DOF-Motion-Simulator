
// ZamnaTestDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "ZamnaTest.h"
#include "ZamnaTestDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()

};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
	
END_MESSAGE_MAP()


// CZamnaTestDlg 대화 상자



CZamnaTestDlg::CZamnaTestDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ZAMNATEST_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CZamnaTestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, m_edtLog);
	DDX_Control(pDX, IDC_CHECK1, m_chkHexa);
	DDX_Control(pDX, IDC_CHECK2, m_chkOnlyCurrentData);
	DDX_Control(pDX, IDC_CHECK3, m_chkEnableLog);
	DDX_Control(pDX, IDC_LABEL_ROLL, m_lblRoll);
	DDX_Control(pDX, IDC_LABEL_PITCH, m_lblPitch);
	DDX_Control(pDX, IDC_LABEL_YAW, m_lblYaw);
	DDX_Control(pDX, IDC_LABEL_GYRO, m_lblGyro);
	DDX_Control(pDX, IDC_LABEL_ACCEL, m_lblAccel);
	DDX_Control(pDX, IDC_LABEL_MAGNETIC, m_lblMagnetic);
	DDX_Control(pDX, IDC_CHECK4, m_chkShowReceiveLog);
	DDX_Control(pDX, IDC_PROGRESS1, m_pgs_GyroX);
	DDX_Control(pDX, IDC_PROGRESS2, m_pgs_GyroY);
	DDX_Control(pDX, IDC_PROGRESS3, m_pgs_GyroZ);
	DDX_Control(pDX, IDC_PROGRESS4, m_pgs_AccelX);
	DDX_Control(pDX, IDC_PROGRESS5, m_pgs_AccelY);
	DDX_Control(pDX, IDC_PROGRESS6, m_pgs_AccelZ);
	DDX_Control(pDX, IDC_PROGRESS7, m_pgs_MagX);
	DDX_Control(pDX, IDC_PROGRESS8, m_pgs_MagY);
	DDX_Control(pDX, IDC_PROGRESS9, m_pgs_MagZ);
	DDX_Control(pDX, IDC_PROGRESS10, m_pgs_Roll);
	DDX_Control(pDX, IDC_PROGRESS11, m_pgs_Pitch);
	DDX_Control(pDX, IDC_PROGRESS12, m_pgs_Yaw);
}

BEGIN_MESSAGE_MAP(CZamnaTestDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, &CZamnaTestDlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CZamnaTestDlg::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON3, &CZamnaTestDlg::OnBnClickedButton3)
	ON_BN_CLICKED(IDC_BUTTON4, &CZamnaTestDlg::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_BUTTON5, &CZamnaTestDlg::OnBnClickedButton5)
	ON_BN_CLICKED(IDC_BUTTON6, &CZamnaTestDlg::OnBnClickedButton6)
	ON_BN_CLICKED(IDC_BUTTON7, &CZamnaTestDlg::OnBnClickedButton7)
	ON_BN_CLICKED(IDC_BUTTON8, &CZamnaTestDlg::OnBnClickedButton8)
	ON_MESSAGE(WM_UPDATE_LOG_DATA, OnUpdateLog)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_CHECK3, &CZamnaTestDlg::OnBnClickedCheck3)
	ON_BN_CLICKED(IDC_CHECK4, &CZamnaTestDlg::OnBnClickedCheck4)
END_MESSAGE_MAP()


// CZamnaTestDlg 메시지 처리기

BOOL CZamnaTestDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	m_pgs_GyroX.SetRange(0, 5000);
	m_pgs_GyroY.SetRange(0, 5000);
	m_pgs_GyroZ.SetRange(0, 5000);
	m_pgs_AccelX.SetRange(0, 400);
	m_pgs_AccelY.SetRange(0, 400);
	m_pgs_AccelZ.SetRange(0, 400);
	m_pgs_MagX.SetRange(0, 1000);
	m_pgs_MagY.SetRange(0, 1000);
	m_pgs_MagZ.SetRange(0, 1000);
	m_pgs_Roll.SetRange(0, 1800);
	m_pgs_Pitch.SetRange(0, 1800);
	m_pgs_Yaw.SetRange(0, 1800);
	//m_Serial.PortOpen(9, 250000);
	//SetTimer(0, 1, NULL);
	SetTimer(10, 10, NULL);
	m_chkOnlyCurrentData.SetCheck(1);
	m_chkEnableLog.SetCheck(1);
	//m_Interface.m_hLogWnd = m_hWnd;
	m_Interface.Start();
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CZamnaTestDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CZamnaTestDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CZamnaTestDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CZamnaTestDlg::OnBnClickedButton1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//SendFrame(0x10);
	m_Interface.QuerySensorData();
}


void CZamnaTestDlg::OnBnClickedButton2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x11);
}


void CZamnaTestDlg::OnBnClickedButton3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x12);
}


void CZamnaTestDlg::OnBnClickedButton4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x13);
}


void CZamnaTestDlg::OnBnClickedButton5()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//SendFrame(0x20);
	m_Interface.StartBulkMode();
}


void CZamnaTestDlg::OnBnClickedButton6()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//SendFrame(0x21);
	m_Interface.StopBulkMode();
}


void CZamnaTestDlg::OnBnClickedButton7()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x50);
}


void CZamnaTestDlg::OnBnClickedButton8()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x51);
}


void CZamnaTestDlg::PostNcDestroy()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	m_Interface.Stop();

	m_Serial.PortClose();
	CDialogEx::PostNcDestroy();
}


void CZamnaTestDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 0) {
		KillTimer(0);
		m_Serial.CommProcess();
		if (m_Serial.isBufferEmpty() == false) {
			int Len = m_Serial.GetBufferLength();
			BYTE *pBuffer = &m_Buffer[0];
			CString msg, buff, buff2;
			msg.Format(_T("Len %d"), Len);
			m_Serial.GetFrame(m_Buffer, Len);
			m_edtLog.GetWindowText(msg);
			while (Len > 0) {
				if (*pBuffer == 0x02) {
					buff += _T("\r\n");
				}
				buff2.Format(_T("%02X "), *pBuffer);
				buff += buff2;
				pBuffer++;
				Len--;
			}
			msg += buff;
			m_edtLog.SetWindowText(msg);
			m_edtLog.SendMessage(WM_VSCROLL, SB_BOTTOM, 0);
		}

		SetTimer(0, 1, NULL);
	}
	else {
		CString tmp;
		/*double data[3];
		m_Interface.m_IMUDevice.GetEuler(data);
		tmp.Format(_T(": %0.3f"), data[0]);
		m_lblYaw.SetWindowText(tmp);
		tmp.Format(_T(": %0.3f"), data[1]);
		m_lblPitch.SetWindowText(tmp);
		tmp.Format(_T(": %0.3f"), data[2]);
		m_lblRoll.SetWindowText(tmp);
		*/
		tmp.Format(_T(": %0.3f"), m_Interface.m_IMUDevice.m_Yaw * 180.0 / 3.141592);
		m_lblYaw.SetWindowText(tmp);
		tmp.Format(_T(": %0.3f"), m_Interface.m_IMUDevice.m_Pitch * 180.0 / 3.141592);
		m_lblPitch.SetWindowText(tmp);
		tmp.Format(_T(": %0.3f"), m_Interface.m_IMUDevice.m_Roll * 180.0 / 3.141592);
		m_lblRoll.SetWindowText(tmp);

		tmp.Format(_T(": %03.3f %03.3f %03.3f"), m_Interface.m_SensorData[0], m_Interface.m_SensorData[1], m_Interface.m_SensorData[2]);
		m_lblGyro.SetWindowText(tmp);
		tmp.Format(_T(": %3.3f %3.3f %3.3f"), m_Interface.m_SensorData[3], m_Interface.m_SensorData[4], m_Interface.m_SensorData[5]);
		m_lblAccel.SetWindowText(tmp);
		tmp.Format(_T(": %3.3f %3.3f %3.3f"), m_Interface.m_SensorData[6], m_Interface.m_SensorData[7], m_Interface.m_SensorData[8]);
		m_lblMagnetic.SetWindowText(tmp);

		m_pgs_GyroX.SetPos(2500 - (m_Interface.m_SensorData[0] * 10.0));
		m_pgs_GyroY.SetPos(2500 - (m_Interface.m_SensorData[1] * 10.0));
		m_pgs_GyroZ.SetPos(2500 - (m_Interface.m_SensorData[2] * 10.0));
		m_pgs_AccelX.SetPos(200 - (m_Interface.m_SensorData[3] * 100.0));
		m_pgs_AccelY.SetPos(200 - (m_Interface.m_SensorData[4] * 100.0));
		m_pgs_AccelZ.SetPos(200 - (m_Interface.m_SensorData[5] * 100.0));
		m_pgs_MagX.SetPos(500 - (m_Interface.m_SensorData[6] * 100.0));
		m_pgs_MagY.SetPos(500 - (m_Interface.m_SensorData[7] * 100.0));
		m_pgs_MagZ.SetPos(500 - (m_Interface.m_SensorData[8] * 100.0));

		m_pgs_Roll.SetPos(900 - (m_Interface.m_IMUDevice.m_Roll * 180.0 / 3.141592 * 10.0));
		m_pgs_Pitch.SetPos(900 - (m_Interface.m_IMUDevice.m_Pitch * 180.0 / 3.141592 * 10.0));
		m_pgs_Yaw.SetPos(900 - (m_Interface.m_IMUDevice.m_Yaw * 180.0 / 3.141592 * 10.0));
	}
	CDialogEx::OnTimer(nIDEvent);
}

void CZamnaTestDlg::SendFrame(int Command)
{
	BYTE buff[5];
	buff[0] = 0x02;
	buff[1] = (BYTE)Command;
	buff[2] = 0;
	buff[3] = 0;
	buff[4] = 0x03;
	m_Serial.SendFrame(buff, 5, false);
}

LRESULT CZamnaTestDlg::OnUpdateLog(WPARAM wParam, LPARAM lParam)
{
	WCHAR *Data = (WCHAR *)lParam;
	CString strText;
	m_edtLog.GetWindowText(strText);
	if (m_chkOnlyCurrentData.GetCheck()) {
		strText = _T("");
	}
	else {
		strText += _T("\r\n");
	}

	if (m_chkHexa.GetCheck() == false) strText += Data;
	else {
		CString tmp = Data, strConv;
		int nStart = tmp.Find(_T(":"));//CAW220> Send:~~~
		int len = tmp.GetLength();
		if (nStart > 0) {
			strText += tmp.Left(nStart + 1);
			for (nStart += 1; nStart < len; nStart++) {
				tmp.Format(_T("%02X"), Data[nStart]);
				strText += tmp + _T(" ");
			}
		}
		else {
			strText += Data;
		}
	}
	m_edtLog.SetWindowText(strText);
	m_edtLog.SendMessage(WM_VSCROLL, SB_BOTTOM, 0);
	return NULL;
}

void CZamnaTestDlg::OnBnClickedCheck3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_chkEnableLog.GetCheck()) SetTimer(0, 1, NULL);
	KillTimer(0);
}


void CZamnaTestDlg::OnBnClickedCheck4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Interface.m_hLogWnd = m_chkShowReceiveLog.GetCheck() ? m_hWnd : NULL;
}
