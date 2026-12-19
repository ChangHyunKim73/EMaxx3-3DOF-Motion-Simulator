#include "stdafx.h"
#include "UDPReceiveSocket.h"


CUDPReceiveSocket::CUDPReceiveSocket()
{
	// Just specify input PORT#, local machine is assumed
	m_UDPPort = 0;
	m_pfnHookFunction = (void(__cdecl *)(void *pParent,void *pReceiveData, int Length))NULL;
	m_bConnected = false;
}


CUDPReceiveSocket::~CUDPReceiveSocket()
{
	m_bConnected = false;
}

bool CUDPReceiveSocket::Connect(UINT Port, CString IPAddress, void *pParent,void(*func)(void *pParent,void *pReceiveData, int Length))
{
	m_UDPPort = Port;
	m_UDPIP = IPAddress;
	m_pParent = pParent;
	m_pfnHookFunction = func;

	BOOL bRet = Create(m_UDPPort, SOCK_DGRAM, FD_READ);
	if (bRet != TRUE)
	{
		UINT uErr = GetLastError();
		TCHAR szError[256];
		wsprintf(szError, _T("Server Receive Socket Create() failed: %d"), uErr);
		AfxMessageBox(szError);
		return false;
	}
	m_bConnected = true;
	return true;
}

void CUDPReceiveSocket::OnReceive(int nErrorCode)
{
	if (m_pParent && m_pfnHookFunction) {
		CString strSendersIp;
		UINT uSendersPort;

		m_ReceiveLength  = ReceiveFromEx(m_ReceiveBuffer, _RECEIVE_BUFFER_MAX, strSendersIp, uSendersPort);

		TRACE(_T("Received %d\n"), m_ReceiveLength);

		switch (m_ReceiveLength)
		{
			case 0:       // Connection was closed.
				m_bConnected = false;
				Close();
				break;
			case SOCKET_ERROR:
				if (GetLastError() != WSAEWOULDBLOCK)
				{
					AfxMessageBox(_T("Error occurred"));
					Close();
				}
				break;
			default: // Normal case: Receive() returned the # of bytes received.
				m_ReceiveBuffer[m_ReceiveLength] = 0; //terminate the string (assuming a string for this example)
				m_pfnHookFunction(m_pParent,m_ReceiveBuffer, m_ReceiveLength);
				break;
		}
	}
	CAsyncSocket::OnReceive(nErrorCode);
}