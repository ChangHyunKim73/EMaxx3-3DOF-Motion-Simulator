// DlgDebug.cpp : implementation file
//

#include "stdafx.h"
#include "Driver_Zamna.h"
#include "DlgDebug.h"
#include "afxdialogex.h"


// CDlgDebug dialog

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


// CDlgDebug message handlers


BOOL CDlgDebug::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CDlgDebug::PostNcDestroy()
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
	CDialogEx::PostNcDestroy();
}


void CDlgDebug::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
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
	// TODO: Add your control notification handler code here
	SendFrame(0x10);
}

void CDlgDebug::OnBnClickedButton2()
{
	// TODO: Add your control notification handler code here
	SendFrame(0x11);
}


void CDlgDebug::OnBnClickedButton3()
{
	// TODO: Add your control notification handler code here
	SendFrame(0x12);
}


void CDlgDebug::OnBnClickedButton4()
{
	// TODO: Add your control notification handler code here
	SendFrame(0x13);
}


void CDlgDebug::OnBnClickedButton5()
{
	// TODO: Add your control notification handler code here
	SendFrame(0x20);
}


void CDlgDebug::OnBnClickedButton6()
{
	// TODO: Add your control notification handler code here
	SendFrame(0x21);
}


void CDlgDebug::OnBnClickedButton7()
{
	// TODO: Add your control notification handler code here
	SendFrame(0x50);
}

void CDlgDebug::OnBnClickedButton8()
{
	// TODO: Add your control notification handler code here
	SendFrame(0x51);
}
