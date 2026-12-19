#include "stdafx.h"
#include "PluginProjectCars2.h"

//
// Patch
// ProjectCars2 실행 후 설정에서 UDP옵션을 '1'로 설정
//

CPluginProjectCars2::CPluginProjectCars2()
{
	m_GameName = _GAMENAME_PROJECTCARS2;

	m_bConnectGameServer = false;

	m_GameStatus = 1;
	m_ParticipantIndex = 0;

	memset(&m_GameStateData, 0, sizeof(sGameStateData));
	memset(&m_TimingsData, 0, sizeof(sTimingsData));
	memset(&m_TelemetryData, 0, sizeof(sTelemetryData));

	//for (int Index = 0; Index < 6; Index++)
	//	m_MotionFilter.m_HighPassFilterLimit[Index] = 15;

	m_MotionFilter.m_LowPassFilterRatio[9] = 0.1;//경사 및 비탈길 경사용 필터

	m_MotionFilter.m_TractionLossHomingSpeed = 0.8;

	m_MotionFilter.m_CollisionLevel[_DOF_SURGE] = 255;
	m_MotionFilter.m_CollisionLevel[_DOF_HEAVE] = 255;
}


CPluginProjectCars2::~CPluginProjectCars2()
{

}

bool CPluginProjectCars2::ConnectToGame()
{
	m_bConnectGameServer = false;
	BOOL bRet = Create(5606, SOCK_DGRAM, FD_READ);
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

unsigned int CPluginProjectCars2::ThreadFunction()
{
	int nStep = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		switch (nStep) {
		case 0:
			if (m_bGameStart == true && m_GameStatus != 1 && (m_GameStatus >= 90 || m_CurrentTime > 1)) nStep++;
			break;
		case 1:
			if (m_bGameStart == false || m_GameStatus == 1) nStep--;
			else if (_GetTimer(m_Timer) > gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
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
				m_nGameStep = 10;
				nStep++;
			}
			break;
		case 2:
			if (_GetTimer(m_Timer) < 1000) nStep--;
			break;
		}
		Sleep(100);
	}
	m_bConnectGameServer = false;
	m_bExitGame = true;
	return TRUE;
}

void CPluginProjectCars2::OnReceive(int nErrorCode)
{
	u8 rcvBuffer[_RECEIVE_BUFFER_MAX];
	int recvMsgSize;

	//CString strSendersIp;

	//UINT uSendersPort;

	//recvMsgSize = ReceiveFromEx(rcvBuffer, _RECEIVE_BUFFER_MAX, strSendersIp, uSendersPort);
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
		switch (recvMsgSize) {
		case sGameStateData::sPacketSize://24
			memcpy(&m_GameStateData, rcvBuffer, sizeof(sGameStateData));
			m_GameStatus = m_GameStateData.mGameState;
			break;
		case 1059://sTimingsData::sPacketSize://993
			memcpy(&m_TimingsData, rcvBuffer, sizeof(sTimeStatsData));
			m_CurrentTime = m_TimingsData.sPartcipants[m_ParticipantIndex].sCurrentTime;
			break;
		case 555://sTelemetryData::sPacketSize://538
			memcpy(&m_TelemetryData, rcvBuffer, sizeof(sTelemetryData));
			m_ParticipantIndex = m_TelemetryData.sViewedParticipantIndex;
			switch (m_nGameStep) {
			case 0:
				if (m_GameStatus == 1) return;// Game start
				DoEvent(this, PM_GAMESTART, NULL, NULL);
				gMotion->MoveIdle();
				gMotion->WaitResponse();
				m_bGameStart = true;
				m_nGameStep++;
				break;
			case 1:
				if (m_GameStatus != 1) {// Game start
					ConvertRange(3, m_TelemetryData.sWorldAcceleration, 10);//left/right - up/down - front/back
					ConvertRange(3, m_TelemetryData.sLocalAcceleration, 10);//left/right - up/down - front/back
					ConvertRange(3, m_TelemetryData.sAngularVelocity, 10);	// pitch, yaw, roll

					m_Geometry.m_Speed = m_TelemetryData.sSpeed;
					m_Geometry.m_EnginRPM = m_TelemetryData.sRpm;

					m_Geometry.m_Roll =
						//(((m_TelemetryData.sSuspensionTravel[0] + m_TelemetryData.sSuspensionTravel[2]) / 2.0) -
						//((m_TelemetryData.sSuspensionTravel[1] + m_TelemetryData.sSuspensionTravel[3]) / 2.0)) * 100.0 + //1000
						m_TelemetryData.sLocalAcceleration[0] * 0.2 +
						m_MotionFilter.Do_CollisionFilter(0, m_TelemetryData.sLocalAcceleration[0] * 0.2) + 128;//0.12
					double sus_pitch = m_MotionFilter.Do_HighPassFilter(1, 
						(m_TelemetryData.sSuspensionTravel[1] - ((m_TelemetryData.sSuspensionTravel[2] + m_TelemetryData.sSuspensionTravel[3]) / 2.0)) * 10000);
					//TRACE(_T("\n %f %f"), sus_pitch , m_TelemetryData.sSuspensionTravel[1]);
					double MainPitch = m_MotionFilter.Do_LowPassFilter(1, m_TelemetryData.sLocalAcceleration[2] * 0.7);
					double CollisionPitch = m_MotionFilter.Do_CollisionFilter(1, m_TelemetryData.sLocalAcceleration[2] * 0.4);
					m_Geometry.m_Pitch = sus_pitch + MainPitch + CollisionPitch + 128;
					
					// 경사 또는 비탈길의 느낌처리
					//m_Geometry.m_Pitch -= m_MotionFilter.Do_LowPassFilter(9, double(m_TimingsData.sPartcipants[m_ParticipantIndex].sOrientation[1] - 127) / 256.0 * _PI * _CONVERT_RAD_PITCH);
					m_Geometry.m_Roll += (m_TelemetryData.sOrientation[2] * _CONVERT_RAD_ROLL);
					m_Geometry.m_Pitch -= (m_TelemetryData.sOrientation[0] * _CONVERT_RAD_PITCH);

					// 충돌상황이 아닐 때 급브레이크를 밟으면 최대의 피치로 처리되어 잔진동처리가 묻히는 문제를 보완
					if (fabs(CollisionPitch) < 64) {
						if (m_Geometry.m_Pitch > 255) m_Geometry.m_Pitch = 255 - (m_MotionFilter.GetHighPassFilterActualLimit(1) * 2) + sus_pitch;
						else if (m_Geometry.m_Pitch < 0) m_Geometry.m_Pitch = 0 + (m_MotionFilter.GetHighPassFilterActualLimit(1) * 2) + sus_pitch;
					}
					//TRACE(_T("\n %f %f "), sus_pitch,
						//((((m_TelemetryData.sSuspensionTravel[2] + m_TelemetryData.sSuspensionTravel[1] + m_TelemetryData.sSuspensionTravel[3]) / 3.0) * 1000) - 75) * -1);
						//m_MotionFilter.Do_HighPassFilter(2, (m_TelemetryData.sSuspensionTravel[2] + m_TelemetryData.sSuspensionTravel[1] + m_TelemetryData.sSuspensionTravel[3]) / 3.0 * 1000));
					m_Geometry.m_Heave = 
						m_MotionFilter.Do_HighPassFilter(2,(((m_TelemetryData.sSuspensionTravel[2] + m_TelemetryData.sSuspensionTravel[1] + m_TelemetryData.sSuspensionTravel[3]) / 3.0) * 10000) * -1) +
						m_TelemetryData.sLocalAcceleration[1] * 0.1 + m_MotionFilter.Do_CollisionFilter(2, m_TelemetryData.sLocalAcceleration[1] * 0.6) + 128;

					// tacking loss 처리
					//m_Geometry.m_TractionLoss = m_MotionFilter.Do_TractionLossFilterTireSlipSpeed(
//						(double)(m_TelemetryData.mTyreSlipSpeed[0] + m_TelemetryData.mTyreSlipSpeed[1] + m_TelemetryData.mTyreSlipSpeed[2] + m_TelemetryData.mTyreSlipSpeed[3]) / 6.0, m_TelemetryData.mLocalAcceleration[0] * 0.15);

					// 속도가 60km이상 주행 중일 때 미세한 진동을 발생시켜 도로에 따라 전혀 진동이 발생되지 않는 구간을 처리한다.
					if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing > 0) {
						double speed = _CONVERT_SPEED_MILE_KM(m_TelemetryData.sSpeed);
						if (speed > 60) {
							m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0);
						}
						else {
							m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0 * (speed / 60.0));
						}
					}

					DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
					//m_GameStatus >= 80 : Competition game
					//m_GameStatus >= 90 : Time trial game, lap time은 항상 -1
					if (m_GameStatus < 90) {
						if (m_CurrentTime > 0 && m_PreviousTime == m_CurrentTime) {
							if (_GetTimer(m_Timer) > gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
								/*
								m_Geometry.m_Pitch = 128;
								m_Geometry.m_Roll = 128;
								m_Geometry.m_Yaw = 128;
								m_Geometry.m_Surge = 128;
								m_Geometry.m_Sway = 128;
								m_Geometry.m_Heave = 0;
								DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)m_TelemetryData, NULL);*/
								m_bGameStart = false;
								DoEvent(this, PM_GAMEEND, NULL, NULL);
								gMotion->MoveHome();
								gMotion->WaitResponse();
								m_nGameStep = 10;
							}
						}
						else {
							_TimerReset(m_Timer);
							m_PreviousTime = m_CurrentTime;
							if (m_CurrentTime <= 0 && gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle != 0) {//출발전 정지선에서 악셀발을 때 차의 진동을 표현
																												  //m_Geometry.m_Roll = 128 + (m_TelemetryData.sRpm - 1000.0) / 2000.0;
								if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle > 0) {
									if (m_TelemetryData.sRpm > 0)
										m_Geometry.m_Pitch = 128 +
										(((rand() % 20000) / m_TelemetryData.sRpm * 2.5) - 16) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / 5.0);
									else
										//m_Geometry.m_Heave = 128;
										m_Geometry.m_Pitch = 128;
								}
								else {
									if (m_TelemetryData.sRpm > 0) {
										m_Geometry.m_Pitch = 128 +
											(((rand() % m_TelemetryData.sRpm) / 280 - 16.0) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / -5.0));
									}
									else
										//m_Geometry.m_Heave = 128;
										m_Geometry.m_Pitch = 128;
								}
								DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
							}
						}
					}
				}
				else {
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
				}
				break;
			case 10:
				if (m_bGameStart == true || m_CurrentTime != m_PreviousTime || m_GameStatus == 1) {
					m_PreviousTime = m_CurrentTime;
					m_bGameStart = true;
					m_nGameStep = 1;
					DoEvent(this, PM_GAMESTART, NULL, NULL);
					gMotion->MoveIdle();
					gMotion->WaitResponse();
				}
				break;
			}
			break;
		}
		break;
	}
	CAsyncSocket::OnReceive(nErrorCode);
}
