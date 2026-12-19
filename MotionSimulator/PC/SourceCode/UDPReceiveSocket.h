#pragma once
#include "afxsock.h"
class CUDPReceiveSocket :
	public CAsyncSocket
{
public:
	CUDPReceiveSocket();
	~CUDPReceiveSocket();

	bool Connect(UINT Port,CString IPAddress, void *pParent = NULL,void(*func)(void *pParent,void *pReceiveData, int Length) = NULL);

	void OnReceive(int nErrorCode);

	bool	m_bConnected;
	UINT	m_UDPPort;
	CString m_UDPIP;
	u8		m_ReceiveBuffer[_RECEIVE_BUFFER_MAX];
	int		m_ReceiveLength;
	void	*m_pParent;
	void(*m_pfnHookFunction)(void *pParent,void *pReceiveData,int Length);
};
