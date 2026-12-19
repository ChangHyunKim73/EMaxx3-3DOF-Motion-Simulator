#include "stdafx.h"
#include "PluginForzaHorizon4.h"


CPluginForzaHorizon4::CPluginForzaHorizon4()
{
	m_GameName = _GAMENAME_FORZA_HORIZON4;

	m_bConnectGameServer = false;

	/*
	m_MotionFilter.m_CollisionLevel[_DOF_SURGE] = 100;
	m_MotionFilter.m_CollisionLevel[_DOF_SWAY] = 100;
	m_MotionFilter.m_CollisionLevel[_DOF_HEAVE] = 100;

	m_MotionFilter.m_LowPassFilterRatio[7] = 0.1;//Low-speed suspension adjustment filter
	*/
}


CPluginForzaHorizon4::~CPluginForzaHorizon4()
{
}


bool CPluginForzaHorizon4::ConnectToGame()
{
	m_bConnectGameServer = false;
	BOOL bRet = Create(4123, SOCK_DGRAM, FD_READ);
	if (bRet != TRUE)
	{
		UINT uErr = GetLastError();
		TCHAR szError[256];
		wsprintf(szError, _T("Server Receive Socket Create() failed: %d"), uErr);
		AfxMessageBox(szError);
		return false;
	}
	m_bConnectGameServer = true;
	return true;
}

unsigned int CPluginForzaHorizon4::ThreadFunction()
{
	int nStep = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		switch (nStep) {
		case 0:
			if (m_bGameStart == true) {
				_TimerReset(m_Timer);
				nStep++;
			}
			break;
		case 1:
			if (m_bGameStart == false) nStep--;
			else {
				if (_GetTimer(m_Timer) > gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
					/*
					m_Geometry.m_Pitch = 128;
					m_Geometry.m_Roll = 128;
					m_Geometry.m_Yaw = 128;
					m_Geometry.m_Surge = 128;
					m_Geometry.m_Sway = 128;
					m_Geometry.m_Heave = 0;
					DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)m_TelemetryData, NULL);
					*/
					m_bGameStart = false;
					DoEvent(this, PM_GAMEEND, NULL, NULL);
					gMotion->MoveHome();
					gMotion->WaitResponse();
					m_nGameStep = 0;
					nStep = 0;
				}
			}
			break;
		}
		Sleep(100);
	}
	m_bConnectGameServer = false;
	m_bExitGame = true;
	return TRUE;
}
/*
int CPluginForzaHorizon4::ReceiveFromEx2(void* lpBuf, int nBufLen)
{
	SOCKADDR_STORAGE sockAddr;
	memset(&sockAddr, 0, sizeof(sockAddr));

	int nSockAddrLen = sizeof(sockAddr);
	int nResult = ReceiveFrom(lpBuf, nBufLen, (SOCKADDR*)&sockAddr, &nSockAddrLen, 0);
	return nResult;
}
*/

void CPluginForzaHorizon4::OnReceive(int nErrorCode)
{
	u8 rcvBuffer[_RECEIVE_BUFFER_MAX];
	int recvMsgSize;


	recvMsgSize = Receive(rcvBuffer, _RECEIVE_BUFFER_MAX);

	switch (recvMsgSize)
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
		rcvBuffer[recvMsgSize] = 0; //terminate the string (assuming a string for this example)
		m_TelemetryData = (sTelemetryData *)rcvBuffer;
		switch (m_nGameStep) {
		case 0:
			if (m_TelemetryData->IsRaceOn == 0) goto extfunc;// Game start
			DoEvent(this, PM_GAMESTART, NULL, NULL);
			gMotion->MoveIdle();
			gMotion->WaitResponse();
			m_bGameStart = true;
			_TimerReset(m_CheckHeaveReferenceTimer);
			m_nGameStep++;
			break;
		case 1:
			if (_GetTimer(m_CheckHeaveReferenceTimer) < 1000) goto extfunc;
			m_HeaveReference = 1 - (((m_TelemetryData->NormalizedSuspensionTravelFrontLeft + m_TelemetryData->NormalizedSuspensionTravelRearLeft
				+ m_TelemetryData->NormalizedSuspensionTravelFrontRight + m_TelemetryData->NormalizedSuspensionTravelRearRight)) / 4.0);
			m_nGameStep++;
			break;
		case 2:
			if (m_TelemetryData->IsRaceOn) {// Game start
				//Processing relative to the body center feels different from what a person perceives; do not use
				/*
				m_Geometry.m_Yaw = m_TelemetryData->Yaw * 100.0 + 128;
				m_Geometry.m_Roll = (fabs(m_TelemetryData->Roll) * 180.0 / _PI - 90) / 16.46 * 128.0 + 128;//maximum angle 16.46
				m_Geometry.m_Pitch = -(m_TelemetryData->Pitch * 180.0 / _PI) / 7.69 * 128.0 * 2 + 128;//maximum angle 7.69
				m_Geometry.m_Heave = cos(m_TelemetryData->Roll) * m_TelemetryData->Acceleration[1] * 100.0 + 128;
				*/
				m_Geometry.m_Speed = _CONVERT_SPEED_MILE_KM(m_TelemetryData->Speed);
				m_Geometry.m_EnginRPM = m_TelemetryData->CurrentEngineRpm;

				m_Geometry.m_Sway =
					m_MotionFilter.Do_LowPassFilter(_DOF_SWAY, m_TelemetryData->AccelerationX * -2) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->AccelerationX * -2);

				m_Geometry.m_SuspensionPitch = m_MotionFilter.Do_HighPassFilter(_DOF_SURGE, (((m_TelemetryData->NormalizedSuspensionTravelFrontLeft + m_TelemetryData->NormalizedSuspensionTravelFrontRight) / 2.0) -
					((m_TelemetryData->NormalizedSuspensionTravelRearLeft + m_TelemetryData->NormalizedSuspensionTravelRearRight) / 2.0)) * 25.0);
				if (m_Geometry.m_Speed < 60) m_Geometry.m_SuspensionPitch *= (m_Geometry.m_Speed / 60);//At low speed it rattles too much, so the slower the speed, the less suspension is applied
				double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData->AccelerationZ * -1.5);
				m_Geometry.m_Surge = m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData->AccelerationZ * -3) + CollisionPitch;

				// Handle the feel of slopes and hills   - (m_TelemetryData->PitchVector[1] * _CONVERT_RAD_PITCH)
				m_Geometry.m_Roll = -(m_TelemetryData->Roll * _CONVERT_RAD_ROLL_HALF);
				m_Geometry.m_Pitch = (m_TelemetryData->Pitch * _CONVERT_RAD_PITCH);
				m_Geometry.m_Pitch += m_Geometry.m_SuspensionPitch;
				m_Geometry.m_Yaw = -(m_TelemetryData->Yaw * 36);

				m_Geometry.m_Heave = m_MotionFilter.Do_HighPassFilter(_DOF_HEAVE, (0.5 - (((m_TelemetryData->NormalizedSuspensionTravelFrontLeft + m_TelemetryData->NormalizedSuspensionTravelRearLeft
					+ m_TelemetryData->NormalizedSuspensionTravelFrontRight + m_TelemetryData->NormalizedSuspensionTravelRearRight)) / 4.0)) * -25.0);// -m_HeaveReference;
				m_Geometry.m_Heave += m_MotionFilter.Do_LowPassFilter(_DOF_HEAVE, m_TelemetryData->AccelerationY * 2) + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData->AccelerationY * 2);

				if (m_Geometry.m_Speed < 1 && gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle != 0) {
					if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle > 0) {
						if (m_TelemetryData->CurrentEngineRpm > 0)
							m_Geometry.m_Pitch += (((rand() % 20000) / m_TelemetryData->CurrentEngineRpm * 2.5) - 16) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / 5.0);
						else
							m_Geometry.m_Pitch += 0;
					}
					else {
						if (m_TelemetryData->CurrentEngineRpm > 0)
							m_Geometry.m_Pitch += (((rand() % int(m_TelemetryData->CurrentEngineRpm)) / 280 - 16.0) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / -5.0));
						else
							m_Geometry.m_Pitch += 0;
					}
				}

				// Traction loss handling
				m_Geometry.m_TractionLoss = m_MotionFilter.Do_TractionLossFilterTireGrip(
					(double)(255 - (m_TelemetryData->TireSlipRatioFrontLeft + m_TelemetryData->TireSlipRatioRearLeft + m_TelemetryData->TireSlipRatioFrontRight + m_TelemetryData->TireSlipRatioRearRight) / 4.0 * 180), m_Geometry.m_Roll);
				// Vehicle height handling for Heave during a jump
				// The suspension usage range is 0~1 and the value must be inverted, so subtract the half value 0.5.
				double jumpvector = m_MotionFilter.Do_JumpFilter(
					((m_TelemetryData->NormalizedSuspensionTravelFrontLeft + m_TelemetryData->NormalizedSuspensionTravelRearLeft
						+ m_TelemetryData->NormalizedSuspensionTravelFrontRight + m_TelemetryData->NormalizedSuspensionTravelRearRight) / 4 - 0.5) * 250, 
						m_TelemetryData->PositionY2, m_TelemetryData->Roll, m_TelemetryData->Pitch);
				m_Geometry.m_Heave += (jumpvector / 2.0);//Many players jump too high, so halve the landing distance so that a wider range can be expressed
				if (m_MotionFilter.m_bJumpEffect == true) {
					m_Geometry.m_Roll += (m_MotionFilter.m_JumpCarPositionRollReference - m_TelemetryData->Roll) * _CONVERT_RAD_ROLL_HALF;
					if (m_Geometry.m_Heave < (50 - 127)) m_Geometry.m_Heave = (50 - 127);//If it is fully lowered to the bottom during landing, the impact on touchdown may not be expressed, so it must be limited. 
				}

				// When driving at 60 km/h or more, generate fine vibration so that road sections with no vibration at all are handled
				// No vibration handling while jumping, since the car is not touching the road.
				if (m_MotionFilter.m_bJumpEffect == false && gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing > 0) {
					double speed = m_Geometry.m_Speed;
					if (speed > 60) {
						m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0);
					}
					else {
						m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0 * (speed / 60.0));
					}
				}

				DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)m_TelemetryData, NULL);
				_TimerReset(m_Timer);
			}
			else {
				m_bGameStart = false;
				DoEvent(this, PM_GAMEEND, NULL, NULL);
				gMotion->MoveHome();
				gMotion->WaitResponse();
				m_nGameStep = 0;
			}
			break;
		}	
		break;
	}
extfunc:;
	CAsyncSocket::OnReceive(nErrorCode);
}