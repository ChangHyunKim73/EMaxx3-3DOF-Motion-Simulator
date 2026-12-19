#include "stdafx.h"
#include "PluginProjectCars.h"

//
// Patch
// ProjectCars 실행 후 설정에서 UDP옵션을 '1'로 설정
//

CPluginProjectCars::CPluginProjectCars()
{
	m_GameName = _GAMENAME_PROJECTCARS;

	m_bConnectGameServer = false;

	m_GameStatus = 1;

	//for (int Index = 0; Index < 6; Index++)
	//	m_MotionFilter.m_HighPassFilterLimit[Index] = 15;

	m_MotionFilter.m_TractionLossHomingSpeed = 0.8;

	m_MotionFilter.m_CollisionLevel[_DOF_SURGE] = 255;
	m_MotionFilter.m_CollisionLevel[_DOF_HEAVE] = 255;
}


CPluginProjectCars::~CPluginProjectCars()
{

}

bool CPluginProjectCars::ConnectToGame()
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

unsigned int CPluginProjectCars::ThreadFunction()
{
	int nStep = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		switch (nStep) {
		case 0:
			if (m_bGameStart == true  && m_GameStatus != 1 && (m_GameStatus  >= 90 || m_CurrentTime > 1)) nStep++;
			break;
		case 1:
			if (m_bGameStart == false || m_GameStatus == 1) nStep--;
			else if(_GetTimer(m_Timer) > gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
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

void CPluginProjectCars::OnReceive(int nErrorCode)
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
				case sParticipantInfoStrings::sPacketSize://1347
														  //TRACE("1347 received..\n");
					break;
				case sParticipantInfoStringsAdditional::sPacketSize://1028
																	//TRACE("1028 received..\n");
					break;
				case sTelemetryData::sPacketSize://1367
					m_TelemetryData = (sTelemetryData *)rcvBuffer;
					m_GameStatus = m_TelemetryData->sGameSessionState;
					switch(m_nGameStep){
						case 0:
							if (m_TelemetryData->sGameSessionState == 1) return;// Game start
							m_PrevDeltaZPosition = 0;
							m_PrevWorldPositionZ = m_TelemetryData->sParticipantInfo[m_TelemetryData->sViewedParticipantIndex].sWorldPosition[1];
							m_PitchDeltaSum = 0;
							DoEvent(this, PM_GAMESTART, NULL, NULL);
							gMotion->MoveIdle();
							gMotion->WaitResponse();
							m_bGameStart = true;
							m_nGameStep++;
							break;	
						case 1:
							m_CurrentTime = m_TelemetryData->sCurrentTime;
							if (m_TelemetryData->sGameSessionState != 1) {// Game start
								ConvertRange(3, m_TelemetryData->sWorldAcceleration, 10);//left/right - up/down - front/back
								ConvertRange(3, m_TelemetryData->sLocalAcceleration, 10);//left/right - up/down - front/back
								ConvertRange(3, m_TelemetryData->sAngularVelocity, 10);	// pitch, yaw, roll
								
								m_Geometry.m_Speed = m_TelemetryData->sSpeed;
								m_Geometry.m_EnginRPM = m_TelemetryData->sRpm;
							
								//m_Geometry.m_Sway = (m_TelemetryData->sLocalAcceleration[0] * 0.3) +
								//	m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->sLocalAcceleration[0] * 0.2);
								
								//2020/03/19
								if (fabs(m_TelemetryData->sLocalAcceleration[0]) <= 160.0)
									m_Geometry.m_Sway = (m_TelemetryData->sLocalAcceleration[0] * 0.225) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->sLocalAcceleration[0] * 0.2);
								else {
									if (m_TelemetryData->sLocalAcceleration[0] >= 0)
										m_Geometry.m_Sway = (36.0 + (m_TelemetryData->sLocalAcceleration[0] - 160.0) * 0.35) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->sLocalAcceleration[0] * 0.2);
									else
										m_Geometry.m_Sway = (-36.0 + (m_TelemetryData->sLocalAcceleration[0] + 160.0) * 0.35) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->sLocalAcceleration[0] * 0.2);
								}

								m_Geometry.m_SuspensionPitch = m_MotionFilter.Do_HighPassFilter(_DOF_SURGE,(((m_TelemetryData->sSuspensionTravel[0] + m_TelemetryData->sSuspensionTravel[1]) / 2.0) -
									((m_TelemetryData->sSuspensionTravel[2] + m_TelemetryData->sSuspensionTravel[3]) / 2.0)) * 10000) * 0.5;
								
								//double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData->sLocalAcceleration[2] * 0.4);
								//m_Geometry.m_Surge = m_TelemetryData->sLocalAcceleration[2] * 0.35 + CollisionPitch;
								//2020/03/13
								double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData->sLocalAcceleration[2] * 0.2);
								m_Geometry.m_Surge = CollisionPitch + m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData->sLocalAcceleration[2] * 0.4);

								// 경사 또는 비탈길의 느낌처리
								m_Geometry.m_Roll = (m_TelemetryData->sOrientation[2] * _CONVERT_RAD_ROLL);
								m_Geometry.m_Pitch = -(m_TelemetryData->sOrientation[0] * _CONVERT_RAD_PITCH);
								m_Geometry.m_Pitch += m_Geometry.m_SuspensionPitch;
								m_Geometry.m_Yaw = m_TelemetryData->sAngularVelocity[1] * 1.0;

								//m_Geometry.m_Heave = m_MotionFilter.Do_HighPassFilter(_DOF_HEAVE, (((m_TelemetryData->sSuspensionTravel[0] + m_TelemetryData->sSuspensionTravel[2]
								//	+ m_TelemetryData->sSuspensionTravel[1] + m_TelemetryData->sSuspensionTravel[3]) / 4.0) * 10000) * -1) * 0.5 +
								//	m_TelemetryData->sLocalAcceleration[1] * 0.2 + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData->sLocalAcceleration[1] * 0.6);

								//2020/03/13
								m_Geometry.m_Heave =
									m_MotionFilter.Do_HighPassFilter(_DOF_HEAVE, (((m_TelemetryData->sSuspensionTravel[0] + m_TelemetryData->sSuspensionTravel[2] 
										+ m_TelemetryData->sSuspensionTravel[1] + m_TelemetryData->sSuspensionTravel[3]) / 4.0) * 10000) * -1) * 0.5 +
										m_TelemetryData->sLocalAcceleration[1] * 0.5 + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData->sLocalAcceleration[1] * 0.2);



								// tacking loss 처리
								m_Geometry.m_TractionLoss = m_MotionFilter.Do_TractionLossFilterTireGrip(
									(double)(m_TelemetryData->sTyreGrip[0] + m_TelemetryData->sTyreGrip[1] + m_TelemetryData->sTyreGrip[2] + m_TelemetryData->sTyreGrip[3]) / 4.0, m_Geometry.m_Roll);

								// 속도가 60km이상 주행 중일 때 미세한 진동을 발생시켜 도로에 따라 전혀 진동이 발생되지 않는 구간을 처리한다.
								if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing > 0) {
									double speed = _CONVERT_SPEED_MILE_KM(m_TelemetryData->sSpeed);
									if (speed > 60) {
										m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0);
									}
									else {
										m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0 * (speed / 60.0));
									}
								}

								DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)m_TelemetryData, NULL);
								//m_TelemetryData->sGameSessionState  >= 80 : Competition game
								//m_TelemetryData->sGameSessionState  >= 90 : Time trial game, lap time은 항상 -1
								if (m_TelemetryData->sGameSessionState < 90) {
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
											//m_Geometry.m_Roll = 128 + (m_TelemetryData->sRpm - 1000.0) / 2000.0;
											if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle > 0) {
												if (m_TelemetryData->sRpm > 0)
													m_Geometry.m_Pitch = (((rand() % 20000) / m_TelemetryData->sRpm * 2.5) - 16) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / 5.0);
												else
													m_Geometry.m_Pitch = 0;
											}
											else {
												if (m_TelemetryData->sRpm > 0) {
													m_Geometry.m_Pitch = (((rand() % m_TelemetryData->sRpm) / 280 - 16.0) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / -5.0));
												}
												else
													m_Geometry.m_Pitch = 0;
											}
											DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)m_TelemetryData, NULL);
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
							m_CurrentTime = m_TelemetryData->sCurrentTime;
							if (m_bGameStart == true || m_CurrentTime != m_PreviousTime || m_TelemetryData->sGameSessionState == 1) {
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

/*
double CPluginProjectCars::Do_HighPassFilter(double Value)
{
#define _FILTER_LIMIT 15
	static double prevValue = 0, sumDelta = 0;
	double delta;

	delta = Value - prevValue;

	sumDelta += delta;

	if (sumDelta > _FILTER_LIMIT) sumDelta = _FILTER_LIMIT;
	else if (sumDelta < -_FILTER_LIMIT) sumDelta = -_FILTER_LIMIT;

	prevValue = Value;

	return sumDelta;
}

double CPluginProjectCars::Do_LowPassFilter(double Value)
{
	static double prevValue = 0;

	double _LF_K1 = 0.4;
	double LPF;

	LPF = prevValue * (1.0 - _LF_K1) + Value * _LF_K1;
	prevValue = LPF;
	return LPF;
}

double CPluginProjectCars::Do_CollisionFilter(int DOF, double Value)
{
	static double prevValue[3] = { 0,0,0 }, sumDelta[3] = { 0,0,0 };
	static bool bCollision[3] = { false,false,false };
	static long TimerCollisionEffect[3];
	double delta;

	delta = Value - prevValue[DOF];

	sumDelta[DOF] += delta;

	if (sumDelta[DOF] > 128) sumDelta[DOF] = 128;
	else if (sumDelta[DOF] < -128) sumDelta[DOF] = -128;

	//TRACE(_T("%0.3f\n"), sumDelta);

	prevValue[DOF] = Value;

	if (bCollision[DOF] == false) {
		if (sumDelta[DOF] >= 128 || sumDelta[DOF] <= -128) {
			bCollision[DOF] = true;
			sumDelta[DOF] = 0;
			_TimerReset(TimerCollisionEffect[DOF]);
			return sumDelta[DOF] > 0 ? 255 : -255;
		}
	}
	else {
		if (_GetTimer(TimerCollisionEffect[DOF]) > 200) {
			sumDelta[DOF] = 0;
			bCollision[DOF] = false;
			return 0;
		}
		return sumDelta[DOF] > 0 ? 255 : -255;
	}
	return 0;
}
*/