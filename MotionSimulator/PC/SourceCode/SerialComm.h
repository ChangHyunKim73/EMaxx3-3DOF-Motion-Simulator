// SerialComm.h: interface for the CSerialComm class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERIALCOMM_H__1500B7C4_DC89_42FF_AED7_D3758609D584__INCLUDED_)
#define AFX_SERIALCOMM_H__1500B7C4_DC89_42FF_AED7_D3758609D584__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define COMM_EOC 0x0d	//End of charactor [CR]
#define COMM_SOH	1
#define COMM_STX	2
#define COMM_ETX	3
#define COMM_EOT	4
#define COMM_ENQ	5
#define COMM_ACK	6

#define COMM_BUFFER_LENGTH	8192

#include "cbythread.h"

class CSerialComm :  public CbyThread
{
public:
	enum _PARITY_BIT{
		_PARITY_NONE,
		_PARITY_ODD,
		_PARITY_EVEN,
		_PARITY_MARK,
		_PARITY_SPACE,
	};
	enum _STOP_BIT{
		_STOP_BIT_1,
		_STOP_BIT_1_5,
		_STOP_BIT_2,
	};

	CSerialComm();
	virtual ~CSerialComm();

	int PortOpen(int port, int brate);
	void PortClose(void);
	void WriteData(char *data);
	void WriteData(char *data,int Length);
	void SendString(CString refString,...);
	void SendFrame(unsigned char *pFrameData,int FrameLength);
	void ClearBuffer(void);
	long StringToHex(CString &Cstr);
	bool isBufferEmpty(void);
	bool isOutBufferEmpty(void){return CommOutIndex >= CommOutLength;}
	bool isCommCheckSumError(CString &str);
	bool isEOC(unsigned char eoc = COMM_EOC);
	bool isEOC(char *eoc);
	void GetString(CString &refString , unsigned char eoc = COMM_EOC);
	void GetString(CString &refString , char *eoc);
	bool GetFrame(unsigned char *pFrameData,int FrameLength);
	void CommProcess(void);

private:
	void SetCommPort(DWORD Baudrate, DWORD Timeout);
	DWORD ReadData(char *data);

public:
	void SetCommbyString(CString strSetString);
	HANDLE m_CommThread;
	bool m_ThreadExit;
	int	 m_nCommPort;
	DWORD m_nBaudrate;
	int  m_nDataBit;
	int  m_nStopBit;
	int  m_nParityBit;

	bool m_bPortOpen;
	bool m_bRePortOpen;
	unsigned char *m_pCommBuffer;
	int *m_pCommIndex,*m_pCommLength,*m_pCommOutIndex,*m_pCommOutLength;;

	//Debugging 
	CWnd*	m_pLogWnd;
	CString	m_strLogDeviceName;

private:
	HANDLE m_hComm;
	unsigned char CommBuffer[COMM_BUFFER_LENGTH],CommOutBuffer[COMM_BUFFER_LENGTH];
	int CommIndex,CommLength,CommOutIndex,CommOutLength;
};

#endif // !defined(AFX_SERIALCOMM_H__1500B7C4_DC89_42FF_AED7_D3758609D584__INCLUDED_)
