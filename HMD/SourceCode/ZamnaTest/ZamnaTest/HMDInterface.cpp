#include "stdafx.h"
#include "HMDInterface.h"

CHMDInterface::CHMDInterface()
{
	m_Step = 0;
	m_parserStep = 0;
	m_bIsProcessing = false;
	m_bResponseOK = false;
	m_bUpdataData = false;
	m_SendCommand = _CMD_NONE;
	m_ResponseCommand = _CMD_NONE;
	m_ReceiveBufferLength = 0;
	m_ErrorNo = _ERR_OK;
	
	CalibrationStart();
	
}


CHMDInterface::~CHMDInterface()
{
}

void CHMDInterface::CalibrationStart()
{
	m_bCalibrated = false;
	for (int Index = 0; Index < 3; Index++) {
		m_CalGyro[Index] = m_CalAccel[Index] = m_CalMag[Index] = 0;
		m_CalSamplingCount = 0;;
	}
}

void CHMDInterface::DoCalibrationSampling()
{
	if (m_bCalibrated == false) {
		m_CalGyro[0] += m_SensorData[0];
		m_CalGyro[1] += m_SensorData[1];
		m_CalGyro[2] += m_SensorData[2];

		m_CalAccel[0] += m_SensorData[3];
		m_CalAccel[1] += m_SensorData[4];
		m_CalAccel[2] += m_SensorData[5];

		m_CalMag[0] += m_SensorData[6];
		m_CalMag[1] += m_SensorData[7];
		m_CalMag[2] += m_SensorData[8];

		if (++m_CalSamplingCount >= 100) {
			m_CalGyro[0] /= 100.0;
			m_CalGyro[1] /= 100.0;
			m_CalGyro[2] /= 100.0;

			m_CalAccel[0] /= 100.0;
			m_CalAccel[1] /= 100.0;
			m_CalAccel[2] /= 100.0;

			m_CalMag[0] /= 100.0;
			m_CalMag[1] /= 100.0;
			m_CalMag[2] /= 100.0;
			m_bCalibrated = true;
		}
	}
	else {
		m_SensorData[0] -= m_CalGyro[0];
		m_SensorData[1] -= m_CalGyro[1];
		m_SensorData[2] -= m_CalGyro[2];

		m_SensorData[3] -= m_CalAccel[0];
		m_SensorData[4] -= m_CalAccel[1];
		m_SensorData[5] -= m_CalAccel[2];

		m_SensorData[6] -= m_CalMag[0];
		m_SensorData[7] -= m_CalMag[1];
		m_SensorData[8] -= m_CalMag[2];
	}
}

unsigned CHMDInterface::ThreadFunction()
{
	LARGE_INTEGER freq, start, end;

	m_IMUDevice.Init();
	PortOpen(9, 250000);

	StopBulkMode();

	QueryPerformanceFrequency(&freq);
	while (IsStopped() == FALSE) {	
		QueryPerformanceCounter(&start);
		Process();
		Parser();
		do {
			Sleep(0);
			QueryPerformanceCounter(&end);
		} while (((end.QuadPart - start.QuadPart) * 1000000L / freq.QuadPart) < 100L);//scan interval : 100usec
	}
	
	// 처리중인 명령이 완료될 때 까지 기다림
	while (m_bIsProcessing) {
		Process();
		Parser();
		Sleep(1);
	}

	// Bulk모드일 수 있으니 
	StopBulkMode();

	while (m_bResponseOK == false) {
		Process();
		Parser();
		Sleep(1);
	}

	PortClose();
	return TRUE;
}

void CHMDInterface::Process()
{
	switch (m_Step) {
		case 0:
			if (m_bIsProcessing) {
				m_bResponseOK = false;
				m_ErrorCount = 0;
				m_Step++;
				goto tag_senddata;
			}
			return;
		case 1:
		tag_senddata:;
			SendFrame(m_FrameBuffer, m_FrameBufferLength, false);
			switch (m_SendCommand) {
			case _CMD_START_BULK_MODE:
			case _CMD_STOP_BULK_MODE:
				m_bIsProcessing = false;
				m_bResponseOK = true;
				m_Step--;
				return;
			}
			_TimerReset(m_Timer);
			break;
		case 2:
			if (_GetTimer(m_Timer) > 3000) {
				if (++m_ErrorCount > 3) {
					m_Step = 0;
					m_bIsProcessing = false;
				}
				else {
					m_Step = 1;
					goto tag_senddata;
				}
			}
			if (m_bResponseOK == false) return;
			//MessageBox(NULL, _T("OK"), _T("VR"), MB_OK);
			if (m_ErrorNo != _ERR_OK) {
				//
			}
			m_bIsProcessing = false;
			m_Step = 0;
			return;
	}
	m_Step++;
}

void CHMDInterface::Parser()
{
	DWORD dwNoOfRead;
	//bool bExit = false;
	BYTE *pBuffer;
	//do {
		ReadFile(m_hComm, m_pCommBuffer, COMM_BUFFER_LENGTH, &dwNoOfRead, NULL);
		//if (dwNoOfRead == 0) return;
		//TRACE(_T("Receive %lu  - %ld \n"), dwNoOfRead, clock());
		//dwNoOfRead++;
		pBuffer = m_pCommBuffer;
		while (dwNoOfRead > 0) {
			m_ReceiveBuffer[m_ReceiveBufferLength++] = *pBuffer;
			if (m_ReceiveBufferLength > 254) {
				m_ReceiveBufferLength = 0;
				m_parserCount = 0;
				m_parserStep = 0;
				goto nextframe;
			}
			switch (m_parserStep) {
			case 0://STX
				if (*pBuffer != COMM_STX) {
					m_ReceiveBufferLength = 0;
					goto nextframe;
				}
				//MessageBox(NULL, _T("Step1"), _T("VR"), MB_OK);
				m_ReceiveBufferLength = 1;
				m_ReceiveBuffer[0] = COMM_STX;
				m_parserStep++;
				break;
			case 1://COMMAND
				//MessageBox(NULL, _T("Step2"), _T("VR"), MB_OK);
				m_ResponseCommand = (_COMMAND) *pBuffer;
				if (*pBuffer < 0x10 || *pBuffer > 0x70) {
					TRACE(_T("Error %ld\n"),clock());
					m_ReceiveBufferLength = 0;
					m_parserCount = 0;
					m_parserStep = 0;
					goto nextframe;
				}
				m_parserCount = 0;
				m_parserStep++;
				break;
			case 2://DATA
				switch (m_ResponseCommand) {
				case _CMD_SENSOR_DATA:
					//[STX][10][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][XXXX][ETX]
					{
						int Index;
						Index = m_parserCount / 2;
						if ((m_parserCount % 2) == 0) m_SensorDataRaw[Index] = *pBuffer;
						else m_SensorDataRaw[Index] |= (*pBuffer << 8);
						m_parserCount++;
						if (m_parserCount > 17) {
							//m_SensorData[0] = m_SensorData[0] / 32768.0 * 250.0 * 3.1415926535 / 180.0;
							m_SensorData[0] = (double)m_SensorDataRaw[0] / 32768.0 * 250.0;// *3.1415926535 / 180.0;//16bit +/-250 dgree
							m_SensorData[1] = (double)m_SensorDataRaw[1] / 32768.0 * 250.0;// *3.1415926535 / 180.0;
							m_SensorData[2] = (double)m_SensorDataRaw[2] / 32768.0 * 250.0;// *3.1415926535 / 180.0;

							m_SensorData[3] = (double)m_SensorDataRaw[3] / 32768.0 * 2.0;//16bit +/-2G  , 1G = 9.8065
							m_SensorData[4] = (double)m_SensorDataRaw[4] / 32768.0 * 2.0;//
							m_SensorData[5] = (double)m_SensorDataRaw[5] / 32768.0 * 2.0;//

							m_SensorData[6] = (double)m_SensorDataRaw[6] / 8192.0 * 48.0;// 14bit +/-4800uT 
							m_SensorData[7] = (double)m_SensorDataRaw[7] / 8192.0 * 48.0;//
							m_SensorData[8] = (double)m_SensorDataRaw[8] / 8192.0 * 48.0;//

							//DoCalibrationSampling();

							//if (m_bCalibrated == true) {
								m_IMUDevice.UpdateGyroSensor9DOF(&m_SensorData[0], &m_SensorData[3], &m_SensorData[6]);
								//m_IMUDevice.MadgwickQuaternionUpdate(0.002, m_SensorData[3], m_SensorData[4], m_SensorData[5], m_SensorData[0], m_SensorData[1], m_SensorData[2], m_SensorData[6], m_SensorData[7], m_SensorData[8]);
								//m_IMUDevice.UpdateGyroSensor6DOF(&m_SensorData[0], &m_SensorData[3]);
							//}
							m_parserCount = 0;
							m_parserStep++;
						}
					}
					break;
				case _CMD_ERROR:
					m_ErrorNo = *pBuffer;
					m_parserCount = 0;
					m_parserStep++;
					break;
				case _CMD_CALIBRATION:
				case _CMD_RESET_HMD:
				case _CMD_FIRMWARE_DOWNLOAD:
				case _CMD_FIRMWARE_VERSION:
				case _CMD_START_BULK_MODE:
				case _CMD_STOP_BULK_MODE:
					pBuffer--;
					m_ReceiveBufferLength--;
					m_parserCount = 0;
					m_parserStep++;
					break;
				}
				break;
			case 3://Check CRC
				if ((m_parserCount % 2) == 0) {
					m_ReceiveCRC = *pBuffer;
					m_parserCount++;
				}
				else {
					m_ReceiveCRC |= (*pBuffer << 8);
					
					/*if (CRC16(m_ReceiveBuffer, m_ReceiveBufferLength - 2) == m_ReceiveCRC) {
						m_parserStep++;
					}else{
						m_parserStep = 0;
						m_ReceiveBufferLength = 0;
						SendError(_ERR_CRC);
					}
					*/
					m_parserCount = 0;
					m_parserStep++;
				}
				break;
			case 4://ETX
				if (*pBuffer != COMM_ETX) {
					//SendError(_ERR_ETX);
				}

				if (m_hLogWnd != NULL) {
					CString tmpstring, tmp;
					int Index;
					for (Index = 0; Index < m_ReceiveBufferLength; Index++) {
						tmp.Format(_T("%02X "), m_ReceiveBuffer[Index]);
						tmpstring += tmp;
					}
					SendMessage(m_hLogWnd, WM_UPDATE_LOG_DATA, 0, (LPARAM)(LPWSTR)(LPCWSTR)tmpstring);
				}
				//TRACE(_T("Receive %lu \n"),clock());
				m_parserStep = 0;
				m_ReceiveBufferLength = 0;
				
				if(m_SendCommand == m_ResponseCommand) m_bResponseOK = true;
				//MessageBox(NULL, _T("OK"), _T("VR"), MB_OK);
				break;
			}
		nextframe:;
			pBuffer++;
			dwNoOfRead--;
		}
	//} while (dwNoOfRead > 0 && bExit == false);
}

void CHMDInterface::Send(_COMMAND Command, BYTE *FrameData)
{
	m_FrameBufferLength = 0;

	m_FrameBuffer[m_FrameBufferLength++] = COMM_STX;
	m_FrameBuffer[m_FrameBufferLength++] = Command;

	switch (Command) {
	case _CMD_ERROR:
		//[STX][70][01][XXXX][ETX]
		m_FrameBuffer[m_FrameBufferLength++] = FrameData[0];//Error Code
		break;
	}

	unsigned short crc = CRC16(m_FrameBuffer, m_FrameBufferLength);
	m_FrameBuffer[m_FrameBufferLength++] = crc & 0xff;
	m_FrameBuffer[m_FrameBufferLength++] = (crc >> 8) & 0xff;
	/*
	m_FrameBuffer[ID][6] = CRC % 0x100;
	m_FrameBuffer[ID][7] = CRC / 0x100;
	*/
	m_FrameBuffer[m_FrameBufferLength++] = COMM_ETX;

	if (Command != _CMD_ERROR) {
		m_SendCommand = Command;
		m_bIsProcessing = true;
	}
	//MessageBox(NULL, _T("Send"), _T("VR"), MB_OK);
}

void CHMDInterface::SendError(int ErrorNo)
{
	m_tempBuffer[0] = (BYTE)ErrorNo;
	Send(_CMD_ERROR, m_tempBuffer);
}

bool CHMDInterface::CheckProcessing()
{
	return m_bIsProcessing;
}

bool CHMDInterface::QuerySensorData()
{
	if (CheckProcessing()) return false;
	Send(_CMD_SENSOR_DATA, m_tempBuffer);
	return true;
}

bool CHMDInterface::QueryFirmwareVersion()
{
	if (CheckProcessing()) return false;
	return true;
}

bool CHMDInterface::RunCalibration()
{
	if (CheckProcessing()) return false;
	return true;
}

bool CHMDInterface::ResetHMD()
{
	if (CheckProcessing()) return false;
	Send(_CMD_RESET_HMD, m_tempBuffer);
	return true;
}

bool CHMDInterface::StartBulkMode()
{
	if (CheckProcessing()) return false;
	m_bBulkMode = true;
	Send(_CMD_START_BULK_MODE, m_tempBuffer);
	return true;
}

bool CHMDInterface::StopBulkMode()
{
	if (CheckProcessing()) return false;
	m_bBulkMode = false;
	Send(_CMD_STOP_BULK_MODE, m_tempBuffer);
	return true;
}
