#include "stdafx.h"
#include "HMDInterface.h"

#pragma data_seg(".sharememory")
CIMU CHMDInterface::m_IMUDevice;
INT16 CHMDInterface::m_SensorDataRaw[12] = { 0, };
float CHMDInterface::m_SensorData[12] = { 0, };
UINT8 CHMDInterface::m_SensorDataByte[12][4] = { 0, };
int CHMDInterface::m_GyroScaleRange = CHMDInterface::_GYRO_SCALE_250;
int CHMDInterface::m_AccelerationScaleRange = CHMDInterface::_ACCEL_SCALE_2G;

bool CHMDInterface::m_bIsProcessing = false;
bool CHMDInterface::m_bBulkMode = false;
BYTE CHMDInterface::m_FrameBuffer[256] = { 0, };
int CHMDInterface::m_FrameBufferLength = 0;
CHMDInterface::_COMMAND CHMDInterface::m_SendCommand = _CMD_NONE;
CHMDInterface::_COMMAND CHMDInterface::m_ResponseCommand = _CMD_NONE;
bool CHMDInterface::m_bResponseOK = false;
#pragma data_seg()
#pragma  comment( linker, "/SECTION:.sharememory,RWS")

#define Deg2Rad(Angle)	(Angle * 3.14159265358979 / 180.0)

CHMDInterface::CHMDInterface()
{
	m_Step = 0;
	m_parserStep = 0;
	m_bIsProcessing = false;
	m_bBulkMode = false;
	m_bResponseOK = false;
	m_bUpdataData = false;
	m_SendCommand = _CMD_NONE;
	m_ResponseCommand = _CMD_NONE;
	m_ReceiveBufferLength = 0;
	m_ErrorNo = _ERR_OK;

	SetGyroResolution(_GYRO_SCALE_250);
	SetAccelerationResolution(_ACCEL_SCALE_2G);
	SetMagnecticResolution(0);
}


CHMDInterface::~CHMDInterface()
{
}

void CHMDInterface::DoEvents(unsigned long dWellTime, long iSleep)
{
	/*
	static bool bEntry = false;
	if (bEntry == false) {
		bEntry = true;
		MSG Msg;
		unsigned long dTime;
		_TimerReset(dTime);
		do {
			if (PeekMessage(&Msg, 0, 0, 0, PM_REMOVE)) {
				if (!ghWnd_DoEvents || (Msg.hwnd == ghWnd_DoEvents) || ghWnd_DoEvents == GetParent(Msg.hwnd)) {
					TranslateMessage(&Msg);
					DispatchMessage(&Msg);
				}
			}
			if (iSleep >= 0) Sleep(iSleep);
		} while (_GetTimer(dTime) < dWellTime);
		bEntry = false;
	}*/
}

unsigned CHMDInterface::ThreadFunction()
{
	LARGE_INTEGER freq, start, end;
	//MSG Msg;

	m_IMUDevice.Init();
	PortOpen(4, 115200);// 250000);

	//StartBulkMode();
	StartBulkModeRealData();

	QueryPerformanceFrequency(&freq);
	while (IsStopped() == FALSE) {	
		QueryPerformanceCounter(&start);
		Process();
		Parser();
		do {
			Sleep(0);
			/*if (::PeekMessage(&Msg, 0, 0, 0, PM_REMOVE)) {
				MessageBox(NULL, _T("OK"), _T("VR"), MB_OK);
				if (gpDlgDebug && Msg.hwnd == gpDlgDebug->m_hWnd || gpDlgDebug->m_hWnd == GetParent(Msg.hwnd)) {
					::TranslateMessage(&Msg);
					::DispatchMessage(&Msg);
				}
			}*/
			QueryPerformanceCounter(&end);
		} while (((end.QuadPart - start.QuadPart) * 1000000L / freq.QuadPart) < 100L);//scan interval : 100usec
	}
	
	// 처리중인 명령이 완료될 때 까지 기다림
	while (m_bIsProcessing) {
		Process();
		Parser();
		Sleep(1);
	}

	unsigned long tmr;
	_TimerReset(tmr);
	// Bulk모드일 수 있으니 
	//StopBulkMode();
	StopBulkModeRealData();

	while (m_bResponseOK == false) {
		Process();
		Parser();
		Sleep(1);
	}
	while (_GetTimer(tmr) < 1000) {
		Process();
		Parser();
		Sleep(1);
	}

	PortClose();

	if(gpDebugThread) gpDebugThread->PostThreadMessage(WM_QUIT, 0, 0);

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
			case _CMD_START_BULK_MODE_REALDATA:
			case _CMD_STOP_BULK_MODE_REALDATA:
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
							m_SensorData[0] = (float)m_SensorDataRaw[0] * m_GyroResolution;// / 32768.0 * 250.0;// *3.1415926535 / 180.0;//16bit +/-250 dgree
							m_SensorData[1] = (float)-m_SensorDataRaw[1] * m_GyroResolution;// / 32768.0 * 250.0;// *3.1415926535 / 180.0;
							m_SensorData[2] = (float)-m_SensorDataRaw[2] * m_GyroResolution;// / 32768.0 * 250.0;// *3.1415926535 / 180.0;

							m_SensorData[3] = (float)-m_SensorDataRaw[3] * m_AccelerationResolution;// / 32768.0 * 2.0;//16bit +/-2G
							m_SensorData[4] = (float)m_SensorDataRaw[4] * m_AccelerationResolution;// / 32768.0 * 2.0;//
							m_SensorData[5] = (float)m_SensorDataRaw[5] * m_AccelerationResolution;// / 32768.0 * 2.0;//

							m_SensorData[6] = (float)m_SensorDataRaw[7] * m_MagneticResolution;// / 8192.0 * 4800.0 / 100.0;// 14bit +/-4800uT -> 4800/100 = +/-48[Gauss]
							m_SensorData[7] = (float)-m_SensorDataRaw[6] * m_MagneticResolution;// / 8192.0 * 4800.0 / 100, 0;//
							m_SensorData[8] = (float)m_SensorDataRaw[8] * m_MagneticResolution;// / 8192.0 * 4800.0 / 100.0;//

							if (m_IMUDevice.m_bCalibrationMode) {
								m_IMUDevice.DoCalibration(&m_SensorData[0], &m_SensorData[3], &m_SensorData[6]);
							}
							else {
								m_IMUDevice.UpdateGyroSensor9DOF(&m_SensorData[0], &m_SensorData[3], &m_SensorData[6]);
								//m_IMUDevice.UpdateGyroSensor6DOF(&m_SensorData[0], &m_SensorData[3]);
								//m_IMUDevice.MadgwickQuaternionUpdate(m_IMUDevice.GetSamplingTime(), m_SensorData[3], m_SensorData[4], m_SensorData[5], m_SensorData[0], m_SensorData[1], m_SensorData[2], m_SensorData[6], m_SensorData[7], m_SensorData[8]);
								//m_IMUDevice.MahonyQuaternionUpdate(m_IMUDevice.GetSamplingTime(), m_SensorData[3], m_SensorData[4], m_SensorData[5], m_SensorData[0], m_SensorData[1], m_SensorData[2], m_SensorData[6], m_SensorData[7], m_SensorData[8]);
								//m_SensorData[9] = m_IMUDevice.m_imu_cntx.eulerAngle[0];
								//m_SensorData[10] = m_IMUDevice.m_imu_cntx.eulerAngle[1];
								//m_SensorData[11] = m_IMUDevice.m_imu_cntx.eulerAngle[2];
								m_SensorData[9] = m_IMUDevice.m_Yaw;
								m_SensorData[10] = m_IMUDevice.m_Pitch;
								m_SensorData[11] = m_IMUDevice.m_Roll;
							}
							m_parserCount = 0;
							m_parserStep++;
						}
					}
					break;
				case _CMD_REQUEST_REALDATA:
					//[STX][15][FFFFFFFF][FFFFFFFF][FFFFFFFF][XXXX][ETX]
				{
					int Index;
					Index = m_parserCount / 4;
					m_SensorDataByte[Index][(m_parserCount % 4)] = *pBuffer;
					/*
					switch ((m_parserCount % 4)) {
					case 0: m_SensorDataByte[Index][0] = *pBuffer; break;
					case 1: m_SensorDataByte[Index][1] = (*pBuffer << 8); break;
					case 2: m_SensorDataByte[Index][2] = (*pBuffer << 16); break;
					case 3: m_SensorDataByte[Index][3] = (*pBuffer << 24); break;
					}
					*/
					m_parserCount++;
					if (m_parserCount > 11) {
						m_IMUDevice.m_Pitch = Deg2Rad(*((float *)m_SensorDataByte[1]));
						m_IMUDevice.m_Roll = Deg2Rad(*((float *)m_SensorDataByte[0]));
						m_IMUDevice.m_Yaw = Deg2Rad(*((float *)m_SensorDataByte[2]));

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
				case _CMD_SET_GYRO_SCALE_RANGE:
				case _CMD_GET_GYRO_SCALE_RANGE:
					m_GyroScaleRange = (_GYRO_SCALE_RANGE)*pBuffer;
					if (m_GyroScaleRange < _GYRO_SCALE_250 || m_GyroScaleRange > _GYRO_SCALE_2000) {
						m_GyroScaleRange = _GYRO_SCALE_250;
					}
					SetGyroResolution(m_GyroScaleRange);
					break;
				case _CMD_SET_ACCEL_SCALE_RANGE:
				case _CMD_GET_ACCEL_SCALE_RANGE:
					m_AccelerationScaleRange = (_ACCELERATION_SCALE_RANGE)*pBuffer;
					if (m_AccelerationScaleRange < _ACCEL_SCALE_2G || m_AccelerationScaleRange > _ACCEL_SCALE_16G) {
						m_AccelerationScaleRange = _ACCEL_SCALE_2G;
					}
					SetAccelerationResolution(m_AccelerationScaleRange);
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
					COPYDATASTRUCT cds;
					cds.dwData = 0x1000;
					cds.cbData = tmpstring.GetLength() * sizeof(TCHAR);
					cds.lpData = (PVOID)(LPWSTR)(LPCWSTR)tmpstring;
					//SendMessage(m_hLogWnd, WM_UPDATE_LOG_DATA, 0, (LPARAM)(LPWSTR)(LPCWSTR)tmpstring);
					SendMessage(m_hLogWnd, WM_COPYDATA, 0, (LPARAM)&cds);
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
	case _CMD_SET_GYRO_SCALE_RANGE:
	case _CMD_SET_ACCEL_SCALE_RANGE:
		m_FrameBuffer[m_FrameBufferLength++] = FrameData[0];//Range No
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
	m_IMUDevice.ResetSamplingTime();
	return true;
}

bool CHMDInterface::StopBulkMode()
{
	if (CheckProcessing()) return false;
	m_bBulkMode = false;
	Send(_CMD_STOP_BULK_MODE, m_tempBuffer);
	return true;
}

bool CHMDInterface::StartBulkModeRealData()
{
	if (CheckProcessing()) return false;
	m_bBulkMode = true;
	Send(_CMD_START_BULK_MODE_REALDATA, m_tempBuffer);
	m_IMUDevice.ResetSamplingTime();
	return true;
}

bool CHMDInterface::StopBulkModeRealData()
{
	if (CheckProcessing()) return false;
	m_bBulkMode = false;
	Send(_CMD_STOP_BULK_MODE_REALDATA, m_tempBuffer);
	return true;
}

bool CHMDInterface::SetGyroScaleRange(int RangeNo)
{
	if (CheckProcessing()) return false;
	m_tempBuffer[0] = RangeNo;
	Send(_CMD_SET_GYRO_SCALE_RANGE, m_tempBuffer);
	return true;
}

bool CHMDInterface::QueryGyroScaleRange()
{
	if (CheckProcessing()) return false;
	Send(_CMD_SET_GYRO_SCALE_RANGE, m_tempBuffer);
	return true;
}

bool CHMDInterface::SetAccelerationScaleRange(int RangeNo)
{
	if (CheckProcessing()) return false;
	m_tempBuffer[0] = RangeNo;
	Send(_CMD_SET_ACCEL_SCALE_RANGE, m_tempBuffer);
	return true;
}

bool CHMDInterface::QueryAccelerationScaleRange()
{
	if (CheckProcessing()) return false;
	Send(_CMD_GET_ACCEL_SCALE_RANGE, m_tempBuffer);
	return true;
}

void CHMDInterface::SetGyroResolution(int RangeNo)
{
	//m_GyroResolution = 250.0 * (float)(1 << RangeNo)  / 32768.0;
	//16bit +/-250

	switch (RangeNo){
	case _GYRO_SCALE_250:
		m_GyroResolution = 250.0 / 32768.0;//16bit
		break;
	case _GYRO_SCALE_500:
		m_GyroResolution = 500.0 / 32768.0;
		break;
	case _GYRO_SCALE_1000:
		m_GyroResolution = 1000.0 / 32768.0;
		break;
	case _GYRO_SCALE_2000:
		m_GyroResolution = 2000.0 / 32768.0;
		break;
	}
	m_GyroScaleRange = RangeNo;
}

void CHMDInterface::SetAccelerationResolution(int RangeNo)
{
	//_ACCEL_SCALE_2G
	//16bit +/-2G
	m_AccelerationResolution = RangeNo == _ACCEL_SCALE_16G ? 16.0 / 32768.0 : (((float)RangeNo + 1.0) * 2.0) / 32768.0;//16bit
	m_AccelerationScaleRange = RangeNo;
}

void CHMDInterface::SetMagnecticResolution(int RangeNo)
{
	//14bit + / -4800uT -> 4800 / 100 = +/ -48[Gauss]
	//m_MagneticResolution = 4800 / 100.0 / 8192.0;//14bit
	//m_MagneticResolution = 10.0  * 4912.0 / 8190.0;//14bit
	m_MagneticResolution = 10.0  * 4912.0 / 32760.0;//16bit
}
