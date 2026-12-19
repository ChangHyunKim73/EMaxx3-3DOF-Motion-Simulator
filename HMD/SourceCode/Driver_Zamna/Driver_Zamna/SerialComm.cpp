// SerialComm.cpp: implementation of the CSerialComm class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialComm.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

#pragma data_seg(".sharememory")
HWND	CSerialComm::m_hLogWnd = NULL;
#pragma data_seg()
#pragma  comment( linker, "/SECTION:.sharememory,RWS")

CSerialComm::CSerialComm()
{
	m_hComm = NULL;
	m_ThreadExit = false;
	m_nCommPort = 1;
	m_nBaudrate = CBR_115200;
	m_nDataBit = 8;
	m_nStopBit = _STOP_BIT_1;		//0,1,2 = 1, 1.5, 2
	m_nParityBit = _PARITY_NONE;	// 0-4=no,odd,even,mark,spa
	m_bPortOpen = false;
	m_bRePortOpen = false;
	//m_hLogWnd = NULL;
	m_pCommBuffer	= &CommBuffer[0];
	m_pCommIndex	= &CommIndex;
	m_pCommLength	= &CommLength;
	m_pCommOutIndex	= &CommOutIndex;
	m_pCommOutLength= &CommOutLength;
}

CSerialComm::~CSerialComm()
{
	PortClose();
}

void CSerialComm::SetCommPort(DWORD Baudrate, DWORD Timeout)
{
	int fSuccess;
	COMMTIMEOUTS CommTimeOut; 
	DCB LdpDcb;

	GetCommState(m_hComm,&LdpDcb);
	LdpDcb.BaudRate = Baudrate;
	LdpDcb.fDtrControl = DTR_CONTROL_DISABLE;
	//LdpDcb.fDtrControl = DTR_CONTROL_ENABLE;
	//LdpDcb.fRtsControl = RTS_CONTROL_ENABLE;
	//LdpDcb.fRtsControl = RTS_CONTROL_DISABLE;
	LdpDcb.Parity = m_nParityBit;
	LdpDcb.StopBits = m_nStopBit;
	LdpDcb.ByteSize = m_nDataBit;
	fSuccess = SetCommState(m_hComm,&LdpDcb); 
	if (!fSuccess) 
	{
		MessageBox(NULL, _T(" Error : Setting the ComPort for LDP "), _T("Port Open"), MB_OK | MB_ICONEXCLAMATION);
		return;
	}

	CommTimeOut.ReadIntervalTimeout = 0;
	CommTimeOut.ReadTotalTimeoutMultiplier = 0;
	CommTimeOut.ReadTotalTimeoutConstant = Timeout;
	CommTimeOut.WriteTotalTimeoutMultiplier = 0;
	CommTimeOut.WriteTotalTimeoutConstant = 0; 

	fSuccess=SetCommTimeouts(m_hComm,&CommTimeOut);

	if(!fSuccess)
	{
		MessageBox(NULL,_T(" Error : Setting the Timeout of the ComPort for LDP"),_T("Error"),MB_OK); 
		return;
	}
}

unsigned short CSerialComm::CRC16(unsigned char * puchMsg, unsigned short  usDataLen) /* The function returns the CRC as a unsigned short type */
																					  //puchMsg ; /* message to calculate CRC upon */
																					  //usDataLen ; /* quantity of bytes in message */
{
	unsigned char uchCRCHi = 0xFF; /* high byte of CRC initialized */
	unsigned char uchCRCLo = 0xFF; /* low byte of CRC initialized */
	unsigned uIndex; /* will index into CRC lookup table */
	while (usDataLen--) /* pass through message buffer */
	{
		uIndex = uchCRCLo ^ *puchMsg++; /* calculate the CRC */
		uchCRCLo = uchCRCHi ^ auchCRCHi[uIndex];
		uchCRCHi = auchCRCLo[uIndex];
	}
	return (uchCRCHi << 8 | uchCRCLo);
}

unsigned char CSerialComm::BCC(unsigned char *Msg, int Length)
{
	unsigned char exsum = Msg[0];
	for (int Index = 1; Index < Length; Index++) {
		exsum ^= Msg[Index];
	}
	return exsum;
}

int CSerialComm::PortOpen(int port, int brate)
{
	DWORD dwError;
	WCHAR str[20];

	m_bPortOpen = false;

	swprintf_s(str,20,_T("\\\\.\\COM%d"),port);

	m_hComm = CreateFile(str,GENERIC_READ | GENERIC_WRITE,0, NULL, OPEN_EXISTING, 0, NULL);
	if(m_hComm == INVALID_HANDLE_VALUE){
		CString msgStr;
		dwError = GetLastError();
		msgStr.Format(_T("Error : Open the Com Port #%d"),port);
		MessageBox(NULL,msgStr,_T("Error"),MB_OK); 
		return 0;
	} 
	SetCommPort(brate,1);//time out을 반드시 1이상으로 해야함.
	//SetCommMask(m_hComm,EV_RXCHAR);
	SetupComm(m_hComm, COMM_BUFFER_LENGTH, COMM_BUFFER_LENGTH);
	PurgeComm(m_hComm,PURGE_TXABORT|PURGE_TXCLEAR|PURGE_RXABORT|PURGE_RXCLEAR);
	ClearBuffer();
	CommOutIndex = CommOutLength = 0;

	m_bPortOpen = true;

	return 1;

}

void CSerialComm::PortClose(void)
{
	if(m_hComm){
		CloseHandle(m_hComm);
		m_hComm = NULL;
	}
}

void CSerialComm::WriteData(char *data)
{
	DWORD dwcharsWritten;
	WriteFile(m_hComm,data,(DWORD)strlen(data),&dwcharsWritten,NULL);
}

void CSerialComm::WriteData(char *data,int Length)
{
	DWORD dwcharsWritten;
	WriteFile(m_hComm,data,(DWORD)Length,&dwcharsWritten,NULL);
}


DWORD CSerialComm::ReadData(char *data)
{
	DWORD dwNoOfRead = 0;
	if(CommLength < COMM_BUFFER_LENGTH) ReadFile(m_hComm,data, COMM_BUFFER_LENGTH  - CommLength,&dwNoOfRead,NULL);
	// 2005/09/21 modify
	return CommLength + dwNoOfRead >= COMM_BUFFER_LENGTH ? 0 : dwNoOfRead;
}

void CSerialComm::SendString(CString refString,...)
{
	va_list argList;
	va_start(argList, refString);
	WCHAR sBuffer[COMM_BUFFER_LENGTH];
	vswprintf_s(sBuffer, COMM_BUFFER_LENGTH , (LPWSTR)(LPCWSTR)refString,argList);
	va_end(argList);
	refString = sBuffer;

	CStringA refStringA(refString);

	int Index,slen = refStringA.GetLength();
	char *data = refStringA.GetBuffer(refStringA.GetLength());

	if(CommOutIndex >= CommOutLength) CommOutIndex = CommOutLength = 0;
	for(Index = 0;Index < slen;Index++){
		CommOutBuffer[CommOutLength + Index] = data[Index];
	}
	CommOutBuffer[CommOutLength + slen] = 0;
	CommOutLength += slen;
	ClearBuffer();
	if(m_hLogWnd != NULL){
		CString tmpstring;
		tmpstring.Format(_T("%s> Send:%s"),m_strLogDeviceName,CString(refStringA));
		//SendMessage(m_hLogWnd, WM_UPDATE_LOG_DATA, 0, (LPARAM)(LPWSTR)(LPCWSTR)tmpstring);
		COPYDATASTRUCT cds;
		cds.dwData = 0x1000;
		cds.cbData = tmpstring.GetLength() * sizeof(TCHAR);
		cds.lpData = (PVOID)(LPWSTR)(LPCWSTR)tmpstring;
		//SendMessage(m_hLogWnd, WM_UPDATE_LOG_DATA, 0, (LPARAM)(LPWSTR)(LPCWSTR)tmpstring);
		SendMessage(m_hLogWnd, WM_COPYDATA, 0, (LPARAM)&cds);
	}
}

void CSerialComm::SendFrame(unsigned char *pFrameData,int FrameLength, bool bSendToBuffer)
{
	int Index;
	if (bSendToBuffer) {
		if (CommOutIndex >= CommOutLength) CommOutIndex = CommOutLength = 0;
		for (Index = 0; Index < FrameLength; Index++) {
			CommOutBuffer[CommOutLength + Index] = pFrameData[Index];
		}
		CommOutBuffer[CommOutLength + FrameLength] = 0;
		CommOutLength += FrameLength;
		ClearBuffer();
	}
	else {
		//CString buff;
		//buff.Format(_T("%d- %02X %02X %02X %02X %02X"), FrameLength, pFrameData[0], pFrameData[1], pFrameData[2], pFrameData[3], pFrameData[4]);
		//MessageBox(NULL, buff, _T("VR"), MB_OK);
		WriteData((char *)pFrameData, FrameLength);
		//TRACE(_T("Send Frame\n"));
	}
	if(m_hLogWnd != NULL){
		CString tmpstring,tmp;
		tmpstring.Format(_T("%s> Send:"),m_strLogDeviceName);
		for(Index = 0;Index < FrameLength - 1;Index++){
			tmp.Format(_T("%02X,"),pFrameData[Index]);
			tmpstring += tmp;
		}
		tmp.Format(_T("%02X"),pFrameData[Index]);
		tmpstring += tmp;
		//SendMessage(m_hLogWnd, WM_UPDATE_LOG_DATA, 0, (LPARAM)(LPWSTR)(LPCWSTR)tmpstring);
		COPYDATASTRUCT cds;
		cds.dwData = 0x1000;
		cds.cbData = tmpstring.GetLength() * sizeof(TCHAR);
		cds.lpData = (PVOID)(LPWSTR)(LPCWSTR)tmpstring;
		SendMessage(m_hLogWnd, WM_COPYDATA, 0, (LPARAM)&cds);
	}
}


void CSerialComm::ClearBuffer(void)
{
	CommIndex = CommLength = 0;
}

long CSerialComm::StringToHex(CString &Cstr)
{
	int idx = 0,digit,slen,cnt;
	long hex,ret_val=0;
	digit = slen = Cstr.GetLength();
	while(idx < slen){
		hex = Cstr.GetAt(idx);
		if(hex >= '0' && hex <= '9') hex -= '0';
		else hex -= 0x37;
		for(cnt = 0;cnt < digit - 1;cnt++) hex <<= 4;
		ret_val += hex;
		digit--;
		idx++;
	}
	return ret_val;
}


bool CSerialComm::isBufferEmpty(void)
{
	return CommIndex < CommLength ? false : true;
}

int CSerialComm::GetBufferLength()
{
	return CommLength - CommIndex;
}

bool CSerialComm::isCommCheckSumError(CString &str)
{
	int Index , sLen = str.GetLength() - 2;
	BYTE sum = 0,cSum;
	cSum = (BYTE)StringToHex(str.Mid(sLen,2));
	for(Index = 0;Index < sLen;Index++) sum ^= str.GetAt(Index);
	return sum == cSum ? true : false;
}


bool CSerialComm::isEOC(unsigned char eoc)
{
	//End of Charactor
	int Index;
	for(Index=CommIndex;Index<CommLength;Index++) 
		if(CommBuffer[Index] == eoc) return true;
	return false;
}

bool CSerialComm::isEOC(char *eoc)
{
	//End of Charactor
	int Index,sidx;
	for(Index = CommIndex;Index < CommLength;Index++){
		if(CommBuffer[Index] == eoc[0]){
			sidx = 0;
			while(eoc[sidx] && (Index + sidx) < CommLength){
				if(CommBuffer[Index + sidx] != eoc[sidx]) break;
				sidx++;
			}
			if(eoc[sidx] == NULL) return true;
		}
	}
	return false;
}

void CSerialComm::GetString(CString &refString , unsigned char eoc)
{
	if((CommLength - CommIndex) > 0){
		char buff[COMM_BUFFER_LENGTH],*tbuff;
		tbuff = &buff[0];
//		if(buff != NULL){
			while(CommIndex < CommLength){
				*tbuff = CommBuffer[CommIndex];
				if(CommBuffer[CommIndex++] == eoc){
					*tbuff = 0;
					break;	//end of charactor [CR]
				}
				tbuff++;
			}
			//CommIndex++;
			refString = buff;
//		}
	}else
		refString = _T("");
	if(m_hLogWnd != NULL){
		CString tmpstring;
		tmpstring.Format(_T("%s> Receive:%s"),m_strLogDeviceName,refString);
		//SendMessage(m_hLogWnd, WM_UPDATE_LOG_DATA,0,(LPARAM)(LPWSTR)(LPCWSTR)tmpstring);
		COPYDATASTRUCT cds;
		cds.dwData = 0x1000;
		cds.cbData = tmpstring.GetLength() * sizeof(TCHAR);
		cds.lpData = (PVOID)(LPWSTR)(LPCWSTR)tmpstring;
		SendMessage(m_hLogWnd, WM_COPYDATA, 0, (LPARAM)&cds);
	}
}

void CSerialComm::GetString(CString &refString , char *eoc)
{
	COPYDATASTRUCT cds;
	cds.dwData = 0x1000;

	if((CommLength - CommIndex) > 0){
		char buff[COMM_BUFFER_LENGTH],*tbuff;
		int sidx = 0;
		
		tbuff = &buff[0];
		//		if(buff != NULL){
		while(CommIndex < CommLength){
			*tbuff = CommBuffer[CommIndex];
			tbuff++;
			if(CommBuffer[CommIndex] == eoc[sidx]){
				while(eoc[sidx] && (CommIndex + sidx) < CommLength){
					if(CommBuffer[CommIndex + sidx] != eoc[sidx]) break;
					sidx++;
				}
				if(eoc[sidx] == NULL){
					*tbuff = 0;
					refString = buff;
					CommIndex += sidx;
					if(m_hLogWnd != NULL){
						CString tmpstring;
						tmpstring.Format(_T("%s> Receive:%s"),m_strLogDeviceName,refString);
						//SendMessage(m_hLogWnd, WM_UPDATE_LOG_DATA,0,(LPARAM)(LPWSTR)(LPCWSTR)tmpstring);			
						cds.cbData = tmpstring.GetLength() * sizeof(TCHAR);
						cds.lpData = (PVOID)(LPWSTR)(LPCWSTR)tmpstring;
						SendMessage(m_hLogWnd, WM_COPYDATA, 0, (LPARAM)&cds);
					}
					return;
				}
			}
			CommIndex++;
		}
		//CommIndex++;
		*tbuff = 0;
		refString = buff;
		//		}
	}else
		refString = _T("");
	if(m_hLogWnd != NULL){
		CString tmpstring;
		tmpstring.Format(_T("%s> Receive:%s"),m_strLogDeviceName,refString);
		//SendMessage(m_hLogWnd, WM_UPDATE_LOG_DATA,0,(LPARAM)(LPWSTR)(LPCWSTR)tmpstring);
		cds.cbData = tmpstring.GetLength() * sizeof(TCHAR);
		cds.lpData = (PVOID)(LPWSTR)(LPCWSTR)tmpstring;
		SendMessage(m_hLogWnd, WM_COPYDATA, 0, (LPARAM)&cds);
	}
}

bool CSerialComm::GetFrame(unsigned char *pFrameData,int FrameLength)
{
	int FrameIndex = 0,Index;
	if((CommLength - CommIndex) > 0){
		do{
			if(CommIndex >= CommLength){
				CommIndex = CommLength = 0;
				break;
			}
			if(FrameLength <= FrameIndex) break;
			pFrameData[FrameIndex++] = CommBuffer[CommIndex++];
		}while(true);
	}

	if(m_hLogWnd != NULL){
		CString tmpstring,tmp;
		tmpstring.Format(_T("%s> Receive:"),m_strLogDeviceName);
		for(Index = 0;Index < FrameIndex - 1;Index++){
			tmp.Format(_T("%02X,"),pFrameData[Index]);
			tmpstring += tmp;
		}
		tmp.Format(_T("%02X"),pFrameData[Index]);
		tmpstring += tmp;
		//SendMessage(m_hLogWnd, WM_UPDATE_LOG_DATA,0,(LPARAM)(LPWSTR)(LPCWSTR)tmpstring);
		COPYDATASTRUCT cds;
		cds.dwData = 0x1000;
		cds.cbData = tmpstring.GetLength() * sizeof(TCHAR);
		cds.lpData = (PVOID)(LPWSTR)(LPCWSTR)tmpstring;
		SendMessage(m_hLogWnd, WM_COPYDATA, 0, (LPARAM)&cds);
	}
	return (FrameLength == FrameIndex);
}

void CSerialComm::CommProcess(void)
{
	if(m_hComm){
		if(CommIndex >= CommLength) CommIndex = CommLength = 0;
		CommLength += ReadData((char *)&CommBuffer[CommLength]);
		if(CommOutLength > CommOutIndex){
			WriteData((char *)&CommOutBuffer[CommOutIndex],CommOutLength - CommOutIndex);
			CommOutLength = CommOutIndex = 0;
		}
	}
}

void CSerialComm::SetCommbyString(CString strSetString)
{
	//1_19200_n_8_1	; COMM1,BaudRate:19200,No Parity,Data 8bit,Stop 1bit
	int sIndex,pIndex;
	CString tmpbuf;
	if((sIndex = strSetString.Find('_')) > 0){
		m_nCommPort = _ttoi(strSetString.Left(sIndex));
		sIndex++;
		pIndex = sIndex;
		if((sIndex = strSetString.Find('_',sIndex)) > pIndex){
			m_nBaudrate = _ttoi(strSetString.Mid(pIndex,sIndex - pIndex));
			sIndex++;
			pIndex = sIndex;
			if((sIndex = strSetString.Find('_',sIndex)) > pIndex){
				tmpbuf = strSetString.Mid(pIndex,sIndex - pIndex);
				if(tmpbuf == _T("n")) m_nParityBit = 0;
				else if(tmpbuf == _T("o")) m_nParityBit = 1;
				else if(tmpbuf == _T("e")) m_nParityBit = 2;
				else m_nParityBit = 0;
				sIndex++;
				pIndex = sIndex;
				if((sIndex = strSetString.Find('_',sIndex)) > pIndex){
					m_nDataBit = _ttoi(strSetString.Mid(pIndex,sIndex - pIndex));
					sIndex++;
					pIndex = sIndex;
					if((sIndex = strSetString.Find('_',sIndex)) > pIndex){
						tmpbuf = strSetString.Mid(pIndex,sIndex - pIndex);
						if(tmpbuf == _T("1")) m_nStopBit = 0;
						else if(tmpbuf == _T("1.5")) m_nStopBit = 1;
						else if(tmpbuf == _T("2")) m_nStopBit = 2;
					}
				}
			}
		}
	}
}
