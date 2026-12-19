#pragma once
#include "afxsock.h"

class CSyncSimulator :
	public CAsyncSocket , public CbyThread
{
public:
	CSyncSimulator();
	~CSyncSimulator();

	bool Connect(bool bHostMode, CString IPAddress, bool(*func)(void *pParent, void *pReceiveData, int Length) = NULL);
	bool Disconnect();

	virtual bool Send(const void* lpBuf, int nBufLen);
	virtual void OnSend(int nErrorCode);
	virtual void OnReceive(int nErrorCode);

	unsigned int ThreadFunction();
	bool SendString(CString sMessage);
	bool SendMotionData(int Roll, int Pitch, int Heave, int Tractionloss);

	bool RequestStartGame();

	bool	m_bHostMode;
	bool	m_bReadyToSend;

	UINT	m_UDPPort;
	CString m_UDPIP;
	bool	m_bConnected;

	BYTE	m_SendBuffer[256];
	BYTE	m_ReceiveBuffer[256];
	int		m_ReceiveLength;
	void	*m_pParent;
	bool(*m_pfnHookFunction)(void *pParent, void *pReceiveData, int Length);

	bool	m_bEnableSyncSimulator;
};

