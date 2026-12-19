// DlgDebugMonitor.cpp : implementation file
//

#include "stdafx.h"
#include "ZamnaDashBoard.h"
#include "DlgDebugMonitor.h"
#include "afxdialogex.h"


// CDlgDebugMonitor dialog

IMPLEMENT_DYNAMIC(CDlgDebugMonitor, CMSDialog)

CDlgDebugMonitor::CDlgDebugMonitor(CWnd* pParent /*=NULL*/)
	: CMSDialog(IDD_DIALOG_DEBUG, pParent)
{

}

CDlgDebugMonitor::~CDlgDebugMonitor()
{
}

void CDlgDebugMonitor::DoDataExchange(CDataExchange* pDX)
{
	CMSDialog::DoDataExchange(pDX);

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
}


BEGIN_MESSAGE_MAP(CDlgDebugMonitor, CMSDialog)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON1, &CDlgDebugMonitor::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CDlgDebugMonitor::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON3, &CDlgDebugMonitor::OnBnClickedButton3)
	ON_BN_CLICKED(IDC_BUTTON4, &CDlgDebugMonitor::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_BUTTON5, &CDlgDebugMonitor::OnBnClickedButton5)
	ON_BN_CLICKED(IDC_BUTTON6, &CDlgDebugMonitor::OnBnClickedButton6)
	ON_BN_CLICKED(IDC_BUTTON7, &CDlgDebugMonitor::OnBnClickedButton7)
	ON_BN_CLICKED(IDC_BUTTON8, &CDlgDebugMonitor::OnBnClickedButton8)
	ON_MESSAGE(WM_UPDATE_LOG_DATA, OnUpdateLog)
	ON_BN_CLICKED(IDC_CHECK3, &CDlgDebugMonitor::OnBnClickedCheck3)
	ON_BN_CLICKED(IDC_CHECK4, &CDlgDebugMonitor::OnBnClickedCheck4)
	ON_WM_COPYDATA()
END_MESSAGE_MAP()


// CDlgDebugMonitor message handlers


BOOL CDlgDebugMonitor::OnInitDialog()
{
	CMSDialog::OnInitDialog();

	// TODO:  Add extra initialization here
	
	m_chkOnlyCurrentData.SetCheck(1);
	
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CDlgDebugMonitor::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	/*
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
		double data[3];
		m_Interface.m_IMUDevice.GetEuler(data);
		tmp.Format(_T(": %0.3f"), data[0]);
		m_lblYaw.SetWindowText(tmp);
		tmp.Format(_T(": %0.3f"), data[1]);
		m_lblPitch.SetWindowText(tmp);
		tmp.Format(_T(": %0.3f"), data[2]);
		m_lblRoll.SetWindowText(tmp);

		tmp.Format(_T(": %03.3f %03.3f %03.3f"), m_Interface.m_SensorData[0], m_Interface.m_SensorData[1], m_Interface.m_SensorData[2]);
		m_lblGyro.SetWindowText(tmp);
		tmp.Format(_T(": %3.3f %3.3f %3.3f"), m_Interface.m_SensorData[3], m_Interface.m_SensorData[4], m_Interface.m_SensorData[5]);
		m_lblAccel.SetWindowText(tmp);
		tmp.Format(_T(": %3.3f %3.3f %3.3f"), m_Interface.m_SensorData[6], m_Interface.m_SensorData[7], m_Interface.m_SensorData[8]);
		m_lblMagnetic.SetWindowText(tmp);
	}
	*/
	CMSDialog::OnTimer(nIDEvent);
}


void CDlgDebugMonitor::OnBnClickedButton1()
{
	// TODO: Add your control notification handler code here
	gDriver_Zamna.DoInterface(0x10);
}


void CDlgDebugMonitor::OnBnClickedButton2()
{
	// TODO: Add your control notification handler code here
	gDriver_Zamna.DoInterface(0x100);

}


void CDlgDebugMonitor::OnBnClickedButton3()
{
	// TODO: Add your control notification handler code here
	gDriver_Zamna.DoInterface(0x100);
}


void CDlgDebugMonitor::OnBnClickedButton4()
{
	// TODO: Add your control notification handler code here
}


void CDlgDebugMonitor::OnBnClickedButton5()
{
	// TODO: Add your control notification handler code here
	gDriver_Zamna.DoInterface(0x20);
}


void CDlgDebugMonitor::OnBnClickedButton6()
{
	// TODO: Add your control notification handler code here
	gDriver_Zamna.DoInterface(0x21);
}


void CDlgDebugMonitor::OnBnClickedButton7()
{
	// TODO: Add your control notification handler code here
}


void CDlgDebugMonitor::OnBnClickedButton8()
{
	// TODO: Add your control notification handler code here
}

LRESULT CDlgDebugMonitor::OnUpdateLog(WPARAM wParam, LPARAM lParam)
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
		int nStart = tmp.Find(_T(":"));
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

void CDlgDebugMonitor::OnBnClickedCheck3()
{
	// TODO: Add your control notification handler code here
	gDriver_Zamna.SetDebugWindow(m_chkEnableLog.GetCheck() ? this->m_hWnd : NULL);
}


void CDlgDebugMonitor::OnBnClickedCheck4()
{
	// TODO: Add your control notification handler code here
	gDriver_Zamna.DoInterface(0x100);
}


BOOL CDlgDebugMonitor::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{
	// TODO: Add your message handler code here and/or call default
	if (pCopyDataStruct->dwData = 0x1000) {
		WCHAR *Data = (WCHAR *)pCopyDataStruct->lpData;
		CString strText;

		double data[9];
		gDriver_Zamna.GetIMU_RollPitchYaw(data);
		m_lblYaw.SetText(_T(": %0.3f"), data[0] * 180.0 / 3.141592);
		m_lblPitch.SetText(_T(": %0.3f"), data[1] * 180.0 / 3.141592);
		m_lblRoll.SetText(_T(": %0.3f"), data[2] * 180.0 / 3.141592);

		gDriver_Zamna.GetIMU_9DOFData(data);
		m_lblGyro.SetText(_T(": %03.3f %03.3f %03.3f"), data[0], data[1], data[2]);
		m_lblAccel.SetText(_T(": %03.3f %03.3f %03.3f"), data[3], data[4], data[5]);
		m_lblMagnetic.SetText(_T(": %03.3f %03.3f %03.3f"), data[6], data[7], data[8]);

		if (m_chkShowReceiveLog.GetCheck()) {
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
		}
	}
	return CMSDialog::OnCopyData(pWnd, pCopyDataStruct);
}
