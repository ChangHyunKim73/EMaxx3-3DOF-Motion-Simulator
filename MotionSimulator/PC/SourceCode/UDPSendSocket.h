#pragma once
#include "afxsock.h"
class CUDPSendSocket :
	public CAsyncSocket
{
public:
	CUDPSendSocket();
	~CUDPSendSocket();

	bool Connect(UINT Port, CString IPAddress);

	virtual bool Send(const void* lpBuf, int nBufLen);
	virtual void OnSend(int nErrorCode);

	bool m_bReadyToSend;

	UINT	m_UDPPort;
	CString m_UDPIP;
	bool	m_bConnected;
};
