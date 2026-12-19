#include "stdafx.h"
#include "PluginKartKraft.h"


CPluginKartKraft::CPluginKartKraft()
{
	m_GameName = _GAMENAME_KARTKRAFT;
	m_WatchdogValue = 0;
	m_bConnectGameServer = false;
}


CPluginKartKraft::~CPluginKartKraft()
{
}

bool CPluginKartKraft::ConnectToGame()
{
	m_bConnectGameServer = false;
	BOOL bRet = Create(5000, SOCK_DGRAM, FD_READ);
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

unsigned int CPluginKartKraft::ThreadFunction()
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

void CPluginKartKraft::OnReceive(int nErrorCode)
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
		{
			rcvBuffer[recvMsgSize] = 0; //terminate the string (assuming a string for this example)
			const KartKraft::Frame * frame = KartKraft::GetFrame(rcvBuffer);
			if (frame)
			{

				const KartKraft::Motion * motion = frame->motion();
				const KartKraft::Dashboard * dash = frame->dash();
				const KartKraft::Session * session = frame->session();

				if (motion) {
					m_TelemetryData.Roll = -DEC2RAD(motion->roll());
					m_TelemetryData.Pitch = DEC2RAD(motion->pitch());
					m_TelemetryData.Yaw = DEC2RAD(motion->yaw());
					m_TelemetryData.AccelerationX = motion->accelerationX();
					m_TelemetryData.AccelerationY = -motion->accelerationY();
					m_TelemetryData.AccelerationZ = motion->accelerationZ();
					m_TelemetryData.AccelerationX = motion->accelerationX();
					m_TelemetryData.TractionLoss = motion->tractionLoss();
				}
				if (dash) {
					m_TelemetryData.Speed = dash->speed();
					m_TelemetryData.Rpm = dash->rpm();
					m_TelemetryData.Steer = dash->steer();
					m_TelemetryData.Throttle = dash->throttle();
					m_TelemetryData.Brake = dash->brake();
					m_TelemetryData.Gear = dash->gear();
					m_TelemetryData.Pos = dash->pos();
					m_TelemetryData.BestLap = dash->bestLap();
				}
				if (session) {
					m_TelemetryData.Time = (f32)session->totalTime();
				}
			}
		}

		switch (m_nGameStep) {
		case 0:
			if (fabs(m_TelemetryData.Rpm - m_WatchdogValue) > 20) {
				_TimerReset(m_Timer);
				m_WatchdogValue = m_TelemetryData.Rpm;
			}
			if (_GetTimer(m_Timer) < gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
				m_Geometry.m_Speed = m_TelemetryData.Speed;
				m_Geometry.m_EnginRPM = m_TelemetryData.Rpm;

				m_Geometry.m_Sway = m_TelemetryData.AccelerationY * 1.6;
				m_Geometry.m_Sway += m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData.AccelerationY * 1.6);

				double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData.AccelerationX * -5);
				m_Geometry.m_Surge = m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData.AccelerationX * -5) + CollisionPitch;

				m_Geometry.m_Roll = -(m_TelemetryData.Roll * _CONVERT_RAD_ROLL_HALF);
				m_Geometry.m_Pitch = -(m_TelemetryData.Pitch * _CONVERT_RAD_PITCH);
				m_Geometry.m_Yaw = -(m_TelemetryData.Yaw * _CONVERT_RAD_ROLL);

				m_Geometry.m_Heave = m_TelemetryData.AccelerationZ * 2 + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData.AccelerationZ * 2);
				
				if (m_TelemetryData.Speed < 1 && gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle != 0) {
					if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle > 0) {

						if (m_TelemetryData.Rpm > 0)
							m_Geometry.m_Pitch += (((rand() % 20000) / m_TelemetryData.Rpm) * 2.5 - 16) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / 5.0);
						else
							m_Geometry.m_Pitch += 0;
					}
					else {
						if (m_TelemetryData.Rpm > 0)
							m_Geometry.m_Pitch += (((rand() % int(m_TelemetryData.Rpm)) / 280 - 16.0) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / -5.0));
						else
							m_Geometry.m_Pitch += 0;
					}
				}

				// tracking loss handling
				m_Geometry.m_TractionLoss = m_TelemetryData.TractionLoss * _CONVERT_RAD_ROLL;

				// While driving at 60 km or more, generate fine vibration to handle sections of road where no vibration occurs at all
				// Do not apply vibration while jumping since the car is not touching the road surface
				if (m_MotionFilter.m_bJumpEffect == false && gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing > 0) {
					double speed = _CONVERT_SPEED_MILE_KM(m_TelemetryData.Speed);
					if (speed > 60) {
						m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0);
					}
					else {
						m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0 * (speed / 60.0));
					}
				}

				DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL, 10);
			}
			else {
				m_bGameStart = false;
				DoEvent(this, PM_GAMEEND, NULL, NULL);
				gMotion->MoveHome();
				gMotion->WaitResponse();
				m_nGameStep++;
			}
			break;
		case 1:
			if (fabs(m_TelemetryData.Rpm - m_WatchdogValue) > 20) {
				DoEvent(this, PM_GAMESTART, NULL, NULL);
				gMotion->MoveIdle();
				gMotion->WaitResponse();
				m_nGameStep = 0;
			}
			break;
		}
		break;
	}
	CAsyncSocket::OnReceive(nErrorCode);
}
