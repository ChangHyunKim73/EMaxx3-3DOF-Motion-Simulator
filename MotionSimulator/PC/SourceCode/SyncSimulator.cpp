#include "stdafx.h"
#include "SyncSimulator.h"


//
// Protocol
//
// 1. Set Slave Mode
//		-> X!M0E
//		<- X!ME
// 2. Send Motion Data
//		-> X!T{Roll}{Pitch}{Heave}{Tractionloss}E
//		<- X!TE
// 3. Query Current Racing File Name
//		-> X?FE
//		<- X?F{File Name}E


CSyncSimulator::CSyncSimulator()
{
	m_UDPPort = 5555;
	m_UDPIP = _T("127.0.0.1");
	m_bHostMode = false;
	m_bReadyToSend = false;
	m_bConnected = false;

	m_UDPPort = 0;
	m_pfnHookFunction = (bool(__cdecl *)(void *pParent, void *pReceiveData, int Length))NULL;
	m_bConnected = false;

	m_bEnableSyncSimulator = false;
}


CSyncSimulator::~CSyncSimulator()
{
	m_bConnected = false;
}

bool CSyncSimulator::Connect(bool bHostMode , CString IPAddress, bool(*func)(void *pParent, void *pReceiveData, int Length))
{
	m_bHostMode = bHostMode;
	m_UDPPort = 5555;
	m_UDPIP = IPAddress;
	//m_pParent = pParent;
	m_pfnHookFunction = func;

	if (m_bEnableSyncSimulator == false) return false;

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

bool CSyncSimulator::Disconnect()
{
	return SendString(_T("X!DE"));//disconnect
}

void CSyncSimulator::OnSend(int nErrorCode)
{
	m_bReadyToSend = true;    // The socket is now ready to send
	CAsyncSocket::OnSend(nErrorCode);
}

bool CSyncSimulator::Send(const void* lpBuf, int nBufLen)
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


void CSyncSimulator::OnReceive(int nErrorCode)
{
	CString strSendersIp;
	UINT uSendersPort;

	m_ReceiveLength = ReceiveFromEx(m_ReceiveBuffer, _RECEIVE_BUFFER_MAX, strSendersIp, uSendersPort);

	//TRACE(_T("Received %d\n"), m_ReceiveLength);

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
		//m_ReceiveBuffer[m_ReceiveLength] = 0; //terminate the string (assuming a string for this example)
		if (m_pfnHookFunction) {
			if (m_pfnHookFunction(m_pParent, m_ReceiveBuffer, m_ReceiveLength)) {
				//
			}
		}
		break;
	}

	CAsyncSocket::OnReceive(nErrorCode);
}

unsigned int CSyncSimulator::ThreadFunction()
{
	int nStep = 0;
	MSG Msg;
	while (IsStopped() == FALSE) {
		//socket message Ã³¸®
		if (PeekMessage(&Msg, 0, 0, 0, PM_REMOVE)) {
			TranslateMessage(&Msg);
			DispatchMessage(&Msg);
		}
		Sleep(1);
	}
	return TRUE;
}

bool CSyncSimulator::SendString(CString sMessage)
{
	CStringA buffer(sMessage);
	int Index,Length = buffer.GetLength();
	for (Index = 0; Index < Length; Index++) m_SendBuffer[Index] = buffer[Index];
	return Send(&m_SendBuffer[0], Length);
}

bool CSyncSimulator::SendMotionData(int Roll, int Pitch, int Heave, int Tractionloss)
{
	if (m_bHostMode == false || m_bEnableSyncSimulator == false) return true;
	CString tmp;
	tmp.Format(_T("X!T%03d%03d%03d%03dE"), Roll, Pitch, Heave, Tractionloss);
	return SendString(tmp);;
}

bool CSyncSimulator::RequestStartGame()
{
	if (m_bHostMode == false || m_bEnableSyncSimulator == false) return true;
	return SendString(_T("X!SE"));
}