#include "stdafx.h"
#include "UDPSendSocket.h"


CUDPSendSocket::CUDPSendSocket()
{
	m_bReadyToSend = false;
	m_bConnected = false;
}


CUDPSendSocket::~CUDPSendSocket()
{
	m_bConnected = false;
}

bool CUDPSendSocket::Connect(UINT Port, CString IPAddress)
{
	m_bReadyToSend = false;
	m_UDPPort = Port;
	m_UDPIP = IPAddress;
	BOOL bRet = Create(0, SOCK_DGRAM, FD_WRITE);
	if (bRet != TRUE)
	{
		UINT uErr = GetLastError();
		TCHAR szError[256];
		wsprintf(szError, _T("Send Socket Create() failed: %d"), uErr);
		AfxMessageBox(szError);
		return false;
	}
	m_bConnected = true;
	return true;
}

void CUDPSendSocket::OnSend(int nErrorCode)
{
	m_bReadyToSend = true;    // The socket is now ready to send
	CAsyncSocket::OnSend(nErrorCode);
}

bool CUDPSendSocket::Send(const void* lpBuf, int nBufLen)
{
	//if (m_bConnected == false || !m_bReadyToSend) return false;
	if (m_bConnected == false) return false;
	m_bReadyToSend = false;
	int dwBytes;
	//CAsyncSocket *paSocket = this;
	// Specify destination here (IP number obscured - could use computer name instead)
	//if ((dwBytes = CAsyncSocket::SendToEx((LPCWSTR)lpBuf, nBufLen, m_UDPPort, m_UDPIP)) == SOCKET_ERROR){
	if ((dwBytes = SendToEx(lpBuf, nBufLen, m_UDPPort, m_UDPIP)) == SOCKET_ERROR) {
		UINT uErr = GetLastError();
		if (uErr != WSAEWOULDBLOCK)
		{
			TCHAR szError[256];
			wsprintf(szError, _T("Server Socket failed to send: %d"), uErr);
			AfxMessageBox(szError);
		}
		return false;
	}
	return true;
}