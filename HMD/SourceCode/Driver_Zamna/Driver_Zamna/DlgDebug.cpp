// DlgDebug.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Driver_Zamna.h"
#include "DlgDebug.h"
#include "afxdialogex.h"


// CDlgDebug 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlgDebug, CDialogEx)

CDlgDebug::CDlgDebug(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_DEBUG, pParent)
{

}

CDlgDebug::~CDlgDebug()
{
}

void CDlgDebug::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, m_edtLog);
}


BEGIN_MESSAGE_MAP(CDlgDebug, CDialogEx)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON1, &CDlgDebug::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CDlgDebug::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON3, &CDlgDebug::OnBnClickedButton3)
	ON_BN_CLICKED(IDC_BUTTON4, &CDlgDebug::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_BUTTON5, &CDlgDebug::OnBnClickedButton5)
	ON_BN_CLICKED(IDC_BUTTON6, &CDlgDebug::OnBnClickedButton6)
	ON_BN_CLICKED(IDC_BUTTON7, &CDlgDebug::OnBnClickedButton7)
	ON_BN_CLICKED(IDC_BUTTON8, &CDlgDebug::OnBnClickedButton8)
END_MESSAGE_MAP()


// CDlgDebug 메시지 처리기입니다.


BOOL CDlgDebug::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	//ShowWindow(SW_SHOW);
	
	//m_Serial.PortOpen(9, 250000);
	//OnBnClickedButton1();
	//SetTimer(0, 1, NULL);
	//MessageBox(_T("Hi"), _T("VR"), MB_OK);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CDlgDebug::PostNcDestroy()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	delete this;
	//m_Serial.PortClose();
	CDialogEx::PostNcDestroy();
}


void CDlgDebug::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	KillTimer(0);
	m_Serial.CommProcess();
	if (m_Serial.isBufferEmpty() == false) {
		int Len = m_Serial.GetBufferLength();
		BYTE *pBuffer = &m_Buffer[0];
		CString msg, buff,buff2;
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
	CDialogEx::OnTimer(nIDEvent);
}

void CDlgDebug::SendFrame(int Command)
{
	BYTE buff[5];
	buff[0] = 0x02;
	buff[1] = (BYTE)Command;
	buff[2] = 0;
	buff[3] = 0;
	buff[4] = 0x03;
	m_Serial.SendFrame(buff, 5, false);
}

void CDlgDebug::OnBnClickedButton1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x10);
}

void CDlgDebug::OnBnClickedButton2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x11);
}


void CDlgDebug::OnBnClickedButton3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x12);
}


void CDlgDebug::OnBnClickedButton4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x13);
}


void CDlgDebug::OnBnClickedButton5()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x20);
}


void CDlgDebug::OnBnClickedButton6()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x21);
}


void CDlgDebug::OnBnClickedButton7()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x50);
}

void CDlgDebug::OnBnClickedButton8()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendFrame(0x51);
}
