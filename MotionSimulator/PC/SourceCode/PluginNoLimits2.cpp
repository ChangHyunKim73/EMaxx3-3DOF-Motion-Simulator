#include "stdafx.h"
#include "PluginNoLimits2.h"


CPluginNoLimits2::CPluginNoLimits2()
{
	m_GameName = _GAMENAME_NOLIMITS2;

	m_bConnectGameServer = false;

	m_bReceiveOK = true;
	m_bCreateSocket = false;
	m_bConnected = false;
	m_bClosed = false;
	m_bConnecting = false;
	m_bError = false;

	m_bSendCommand = false;
	m_SendLength = 0;

	m_EffectDelta = 0;

	m_bEventSignChange = false;
	m_PreviousPitchAngle = 0;
	m_ConvertSign = 1;
	m_AngleSign = 1;

}


CPluginNoLimits2::~CPluginNoLimits2()
{

}

bool CPluginNoLimits2::ConnectToGame()
{
	m_bConnectGameServer = false;
	return true;
	BOOL bRet;
	bRet = Create();
	if (bRet == FALSE)
	{
		UINT uErr = GetLastError();
		TCHAR szError[256];
		wsprintf(szError, _T("Server Receive Socket Create() failed: %d"), uErr);
		AfxMessageBox(szError);
		return false;
	}
	Connect(m_GameServerIP, 15151);
	return true;
}


unsigned int CPluginNoLimits2::ThreadFunction()
{
	MSG Msg;

	m_bExitGame = false;
	int nStep = 0;
	_TimerReset(m_Timer);
	//(16비트 데이터를 넣을 때 상위하위바이트를 거꾸로 넣어야 한다, ex) 0x1234-> m_SendBuffer[0] = 0x12, m_SendBuffer[1] = 0x34;
	//Start Code
	m_SendBuffer[0] = 'N';
	//Message Type : Get Telemetry  0x5 
	m_SendBuffer[1] = 0;
	m_SendBuffer[2] = 0x5;
	// Request ID
	m_SendBuffer[3] = 0x1;
	m_SendBuffer[4] = 0x0;
	m_SendBuffer[5] = 0x0;
	m_SendBuffer[6] = 0x0;
	// Data Length
	m_SendBuffer[7] = 0x0;
	m_SendBuffer[8] = 0x0;
	m_SendBuffer[9] = 'L';

	while (IsStopped() == FALSE) {
		//CAsyncSocket의 이벤트는 Thread내에서 처리가 되지 않고 메세지 기반의 Thread에서 가능한다.
		// cbythead를 사용하고자 한다면 메세지 펌핑을 해야한다.
		//DoEvents(1, 1);//메세지 펌핑
		//socket message 처리
		if (PeekMessage(&Msg, 0, 0, 0, PM_REMOVE)) {
			TranslateMessage(&Msg);
			DispatchMessage(&Msg);
		}

		if (m_bCreateSocket == false) {
			if (!Create()) {
				//AfxMessageBox("Socket을 생성할 수 없으므로 통신은 할 수 없습니다.",MB_OK + MB_ICONEXCLAMATION);
				m_bCreateSocket = false;
				Sleep(1000);
			}
			else {
				m_bCreateSocket = true;
			}
		}
		if (m_bCreateSocket == true) {
			if (m_bConnected == false) {
				if (m_bClosed == true) {
					m_bError = false;
					m_bClosed = false;
					nStep = 0;
				}
				else {
					if (m_bConnecting == false) {
						m_bConnecting = true;
						m_bError = false;
						m_bClosed = false;
						nStep = 0;
						Connect(m_GameServerIP, 15151);
						_TimerReset(m_Timer1);
					}
					else {
						if (_GetTimer(m_Timer1) > 1000) {
							m_bConnecting = false;
							Close();
							m_bCreateSocket = false;
							nStep = 0;
						}
					}
				}
			}
		}
		if (m_bConnected == false) continue;
		switch (nStep) {
		case 0:
			if (m_bConnectGameServer == true){
				if (m_bReceiveOK == true) {
					m_bReceiveOK = false;
					if (m_bSendCommand) {
						Send(m_SendCommand, m_SendLength);
						m_bSendCommand = false;
					}
					else Send(m_SendBuffer, 10);
					_TimerReset(m_Timer2);
				}else if (_GetTimer(m_Timer2) > 500) m_bReceiveOK = true;
			}
			if (_GetTimer(m_Timer) > gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
				/*
				m_Geometry.m_Pitch = 128;
				m_Geometry.m_Roll = 128;
				m_Geometry.m_Yaw = 128;
				m_Geometry.m_Surge = 128;
				m_Geometry.m_Sway = 128;
				m_Geometry.m_Heave = 0;
				DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
				*/
				m_bGameStart = false;
				DoEvent(this, PM_GAMEEND, NULL, NULL);
				gMotion->MoveHome();
				gMotion->WaitResponse();
				m_nGameStep = 0;
				m_bReceiveOK = true;
				nStep++;
			}
			break;
		case 1:
			if (m_bConnectGameServer == true){
				if (m_bReceiveOK == true) {					
					m_bReceiveOK = false;
					if (m_bSendCommand) {
						Send(m_SendCommand, m_SendLength);
						m_bSendCommand = false;
					}
					else Send(m_SendBuffer, 10);
					_TimerReset(m_Timer2);
				}else if (_GetTimer(m_Timer2) > 500) m_bReceiveOK = true;
				if (m_bGameStart == true) {
					nStep = 0;
				}
			}
			break;
		}
		DoEvents(1, 1);
	}
	Close();
	m_bConnectGameServer = false;
	m_bExitGame = true;
	return TRUE;
}

void CPluginNoLimits2::OnConnect(int nErrorCode)
{
	m_bConnecting = false;
	if (nErrorCode == 0) {
		m_bConnectGameServer = true;
		m_bConnected = true;
	}
	else {
		m_bConnectGameServer = false;
		m_bError = true;//Connection fail
		m_bClosed = true;
	}

	CAsyncSocket::OnConnect(nErrorCode);
}

void CPluginNoLimits2::OnClose(int nErrorCode)
{
	m_bConnectGameServer = false;
	m_bConnected = false;
	m_bConnecting = false;
	m_bClosed = true;

	CAsyncSocket::OnClose(nErrorCode);
}

void CPluginNoLimits2::OnReceive(int nErrorCode)
{
	m_recvMsgSize = Receive(m_rcvBuffer, _RECEIVE_BUFFER_MAX);

	switch (m_recvMsgSize)
	{
	case 0:       // Connection was closed.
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
		switch (m_rcvBuffer[2]) {
		case 6:// telemetry data
			ConvertTelemetry(&m_rcvBuffer[9]);
			switch (m_nGameStep) {
			case 0:
				if (m_TelemetryData.CurrentRenderFrame == 0) goto extfunc;// Game start
				//m_MotionFilter.m_LowPassFilterRatio[0] = 0.2;//Roll이 경우에 따라 급격히 움직이는 구간이 있어 모두 표현을 하되 충격을 줄이기 위해 로패스 필터량을 높임
				m_bGameStart = true;
				m_bEffectOn = false;

				m_bEventSignChange = false;
				m_PreviousPitchAngle = 0;
				m_ConvertSign = 1;
				m_AngleSign = 1;

				DoEvent(this, PM_GAMESTART, NULL, NULL);
				gMotion->MoveIdle();
				gMotion->WaitResponse();
				m_nGameStep++;
				_TimerReset(m_Timer);
				break;
			case 1:
				if (m_TelemetryData.CurrentRenderFrame != 0) {// Game start

					// 갑자기 부호가 바뀌면
					if (m_bEventSignChange == false) {
						if (fabs(m_PreviousPitchAngle - m_TelemetryData.RotationX) > 0.2) {//0.25부터 갑자기 부호가 바뀐다
							m_bEventSignChange = true;
							m_AngleSign = m_TelemetryData.RotationX >= 0 ? 1 : -1;
							m_ConvertSign = -1;
						}
					}
					else {
						if ((m_AngleSign > 0 && m_TelemetryData.RotationX < 0) || (m_AngleSign < 0 && m_TelemetryData.RotationX > 0)) {
							m_ConvertSign = 1;
							m_bEventSignChange = false;
						}
					}

					m_Geometry.m_Speed = m_TelemetryData.Speed;
					m_Geometry.m_EnginRPM = 0;

					//초기 시작시 쓰레기값이 들어와서 1보다 작은 값으로 필터링 함
					//if(fabs(m_TelemetryData.GForceX < 1)) 
					// 기존방식 (쇼미더VR)
					//m_Geometry.m_Roll = m_TelemetryData.GForceX * 125; //m_MotionFilter.Do_LowPassFilter(0,m_TelemetryData.GForceX * 125);
					//m_Geometry.m_Pitch = (m_TelemetryData.RotationX) * -_CONVERT_RAD_PITCH * m_ConvertSign + (1 - m_TelemetryData.GForceY) * 10;
					
					// 새로운방식
					//m_MotionFilter.ConvertEulerAngle(m_TelemetryData.RotationW, m_TelemetryData.RotationX, m_TelemetryData.RotationY, m_TelemetryData.RotationZ, m_Geometry.m_Roll, m_Geometry.m_Pitch, m_Geometry.m_Yaw);
					//m_Geometry.m_Roll *= (_CONVERT_RAD_ROLL_HALF / 2.0);
					//m_Geometry.m_Pitch *= -_CONVERT_RAD_PITCH_HALF;

					// ConvertEulerAngle함수는 정확히 각도를 구하지만 360회전할 때 문제가 발생되어 사용할 수 없음
					m_Geometry.m_Roll = 0;
					m_Geometry.m_Pitch = (m_TelemetryData.RotationX) * -_CONVERT_RAD_PITCH * m_ConvertSign * 1.5;
					
					//속도에 따라 Pitch를 작게 작용하고 Surge가 더 강하게 느끼도록, 속도가 60Km이상일 때 Pitch는 20%만 처리
					if (m_TelemetryData.Speed > 0) {
						double ratio = 0.2;
						if (m_TelemetryData.Speed < 60) ratio = 1 - (m_TelemetryData.Speed / 60 * 0.8);
						m_Geometry.m_Pitch *= ratio;
					}

					m_Geometry.m_Sway = m_TelemetryData.GForceX * 125;
					m_Geometry.m_Surge = (1 - m_TelemetryData.GForceY);
					if(m_Geometry.m_Surge >= 0) m_Geometry.m_Surge *= 40;
					if (m_Geometry.m_Surge < 0) m_Geometry.m_Surge *= 80;//가속에 대해 더 크게느끼도록
					//m_Geometry.m_Yaw *= 10.0;
					

					m_PreviousPitchAngle = m_TelemetryData.RotationX;

					//아래로 가속은 강하게 느끼게 하고 위쪽으로는 약하게 걸어 롤러코스터가 경사가 큰곳을 천천히 올라갈 때 Pitch가 잘 표현되도록
					if(m_TelemetryData.GForceZ < 0) m_Geometry.m_Heave = m_TelemetryData.GForceZ * 100;
					else m_Geometry.m_Heave = m_TelemetryData.GForceZ * 25;

					if (m_TelemetryData.Speed > 0) {
						if (_GetTimer(m_EffectTimer) > (1000 / m_TelemetryData.Speed)) {
							_TimerReset(m_EffectTimer);
							if (m_bEffectOn == false) {
								double delta = (5 + (0.8 * (m_MotionFilter.m_HighPassFilterLimitScale[2] / 100.0)) * m_TelemetryData.Speed) * (m_MotionFilter.m_HighPassFilterScale[2] / 100.0) * fabs((gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing + 10.0) / 10.0);
								if (delta == 0) delta = 1;
								if (m_Geometry.m_Heave >= (127 - delta)) m_Geometry.m_Heave = 127 - delta;
								else if (m_Geometry.m_Heave < (-127 + delta / 2)) m_Geometry.m_Heave = -127 + delta / 2;
								m_EffectDelta = (FLOAT)(delta * ((rand() % 2) ? 1 : -1));
							}
							else {
								m_EffectDelta = 0;
							}
							m_bEffectOn = !m_bEffectOn;
						}
						m_Geometry.m_Heave += m_EffectDelta;
					}
					else {
						m_EffectDelta = 0;
						_TimerReset(m_EffectTimer);
					}
					DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
					_TimerReset(m_Timer);
				}
				else {
					DoEvent(this, PM_GAMEEND, NULL, NULL);
					gMotion->MoveHome();
					gMotion->WaitResponse();
					m_nGameStep = 0;
				}
				break;
			}
			break;
		default:
			AfxMessageBox(_T("Unknown message"));
			break;
		}
	}
extfunc:;
	m_bReceiveOK = true;
	CAsyncSocket::OnReceive(nErrorCode);
}
void CPluginNoLimits2::ConvertTelemetry(u8 *pData)
{
	/*
	s32 StateFlags;	//Bit0:Play Mode, bit1:Braking, Bit2~31:reserved
	s32 CurrentRenderFrame;//can be used to detect if telemetry data is new
	s32 ViewMode;
	s32 CurrentCoaster;
	s32 CoasterStyleId;
	s32 CurrentTrain;
	s32 CurrentCar;
	s32 CurrentSeat;
	f32 Speed;
	f32 PositionX;
	f32 PositionY;
	f32 PositionZ;
	f32 PositionW;
	f32 RotationX;//rotation quaternion
	f32 RotationY;//rotation quaternion
	f32 RotationZ;//rotation quaternion
	f32 RotationW;//rotation quaternion
	f32 GForceX;
	f32 GForceY;
	f32 GForceZ;
	*/
	m_TelemetryData.StateFlags = Convert8toS32(&pData[0]);	//Bit0:Play Mode, bit1:Braking, Bit2~31:reserved
	m_TelemetryData.CurrentRenderFrame = Convert8toS32(&pData[4]);//can be used to detect if telemetry data is new
	m_TelemetryData.ViewMode = Convert8toS32(&pData[8]);
	m_TelemetryData.CurrentCoaster = Convert8toS32(&pData[12]);
	m_TelemetryData.CoasterStyleId = Convert8toS32(&pData[16]);
	m_TelemetryData.CurrentTrain = Convert8toS32(&pData[20]);
	m_TelemetryData.CurrentCar = Convert8toS32(&pData[24]);
	m_TelemetryData.CurrentSeat = Convert8toS32(&pData[28]);
	m_TelemetryData.Speed = (FLOAT)fabs(_CONVERT_SPEED_MILE_KM(Convert8toF32(&pData[32])));// Shuttle rail의 경우 속도가 음수로 나오는 경우도 있다.
	m_TelemetryData.PositionX = Convert8toF32(&pData[36]);
	m_TelemetryData.PositionY = Convert8toF32(&pData[40]);
	m_TelemetryData.PositionZ = Convert8toF32(&pData[44]);
	m_TelemetryData.RotationX = Convert8toF32(&pData[48]);
	m_TelemetryData.RotationY = Convert8toF32(&pData[52]);
	m_TelemetryData.RotationZ = Convert8toF32(&pData[56]);
	m_TelemetryData.RotationW = Convert8toF32(&pData[60]);
	m_TelemetryData.GForceX = Convert8toF32(&pData[64]);
	m_TelemetryData.GForceY = Convert8toF32(&pData[68]);
	m_TelemetryData.GForceZ = Convert8toF32(&pData[72]);
}

s16 CPluginNoLimits2::Convert8toS16(u8 *pData)
{
	s16 data;
	data = ((u16)pData[0]) << 8;
	data |= pData[1];
	return data;
}

s32 CPluginNoLimits2::Convert8toS32(u8 *pData)
{
	s32 data;
	data = ((u32)pData[0]) << 24;
	data |= ((u32)pData[1]) << 16;
	data |= ((u32)pData[2]) << 8;
	data |= pData[3];
	return data;
}

f32 CPluginNoLimits2::Convert8toF32(u8 *pData)
{
	typedef union {
		u8 b[4];
		f32 f;
	} bfloat;
	bfloat temp;
	temp.b[3] = pData[0];
	temp.b[2] = pData[1];
	temp.b[1] = pData[2];
	temp.b[0] = pData[3];
	return temp.f;
}

bool CPluginNoLimits2::SetAttractionMode(bool bMode)
{
	if (m_bSendCommand) return false;

	//(16비트 데이터를 넣을 때 상위하위바이트를 거꾸로 넣어야 한다, ex) 0x1234-> m_SendBuffer[0] = 0x12, m_SendBuffer[1] = 0x34;
	//Start Code
	m_SendCommand[0] = 'N';
	//Message Type : Get Telemetry  0x5 
	m_SendCommand[1] = 0;
	m_SendCommand[2] = 30;//attraction mode
	// Request ID
	m_SendCommand[3] = 0x1;
	m_SendCommand[4] = 0x0;
	m_SendCommand[5] = 0x0;
	m_SendCommand[6] = 0x0;
	// Data Length
	m_SendCommand[7] = 0;
	m_SendCommand[8] = 1;
	//mode (0 = default disable, 1 = enable)
	m_SendCommand[9] = bMode ? 1 : 0;
	m_SendCommand[10] = 'L';
	m_SendLength = 11;
	m_bSendCommand = true;
	return true;
}

bool CPluginNoLimits2::LoadPark(CString ParkName)
{
	if (m_bSendCommand) return false;
	//CStringA sParkName(_T("/") + ParkName);
	CStringA sParkName("intern:parks\\Forest Mountain Park\\Forest Mountain Park.nl2park");
	sParkName.Replace("\\", "/");
	int Index, Length = sParkName.GetLength();

	//(16비트 데이터를 넣을 때 상위하위바이트를 거꾸로 넣어야 한다, ex) 0x1234-> m_SendBuffer[0] = 0x12, m_SendBuffer[1] = 0x34;
	//Start Code
	m_SendCommand[0] = 'N';
	//Message Type : Get Telemetry  0x5 
	m_SendCommand[1] = 0;
	m_SendCommand[2] = 24;//load park
	// Request ID
	m_SendCommand[3] = 0x1;
	m_SendCommand[4] = 0x0;
	m_SendCommand[5] = 0x0;
	m_SendCommand[6] = 0x0;
	// Data Length
	Length++;//include mode (0 = default start mode, 1 = start in paused state)
	m_SendCommand[7] = (Length >> 8) & 0xff;
	m_SendCommand[8] = Length & 0xff;
	Length--;
	//mode (0 = default start mode, 1 = start in paused state)
	m_SendCommand[9] = 1;//1 = start in paused state
	for (Index = 0; Index < Length; Index++) {
		m_SendCommand[10 + Index] = sParkName[Index];
	}
	m_SendCommand[10 + Index] = 'L';
	m_SendLength = 11 + Index;
	m_bSendCommand = true;
	return true;
}