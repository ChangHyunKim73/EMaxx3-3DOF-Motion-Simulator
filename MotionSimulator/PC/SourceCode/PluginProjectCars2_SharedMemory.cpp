#include "stdafx.h"
#include "PluginProjectCars2_SharedMemory.h"


CPluginProjectCars2_SharedMemory::CPluginProjectCars2_SharedMemory()
{
	m_GameName = _GAMENAME_PROJECTCARS2;
	m_bBeginSharedMemory = false;
	m_bConnectGameServer = false;

	m_hMapFile = NULL;
	m_TelemetryFileBuffer = NULL;

	m_MotionFilter.m_CollisionLevel[_DOF_SURGE] = 255;
	m_MotionFilter.m_CollisionLevel[_DOF_HEAVE] = 255;

}


CPluginProjectCars2_SharedMemory::~CPluginProjectCars2_SharedMemory()
{
	while (m_bBeginSharedMemory == true) Sleep(100);
	if (m_TelemetryFileBuffer) UnmapViewOfFile(m_TelemetryFileBuffer);
	if (m_hMapFile) CloseHandle(m_hMapFile);
}


bool CPluginProjectCars2_SharedMemory::ConnectToGame()
{
	// init physics
	TCHAR szName[] = TEXT("$pcars2$");
	m_hMapFile = OpenFileMapping(PAGE_READONLY, FALSE, szName);
	if (!m_hMapFile)
	{
		//MessageBoxA(GetActiveWindow(), "CreateFileMapping failed (Telemetry)", "pCARS2", MB_OK);
		m_bBeginSharedMemory = false;
		m_bConnectGameServer = false;
		return false;
	}
	m_TelemetryFileBuffer = (pCARS2_SharedMemory *)MapViewOfFile(m_hMapFile, PAGE_READONLY, 0, 0, sizeof(pCARS2_SharedMemory));
	if (!m_TelemetryFileBuffer)
	{
		MessageBoxA(GetActiveWindow(), "MapViewOfFile failed (Telemetry)", "pCARS2", MB_OK);
		m_bBeginSharedMemory = false;
		m_bConnectGameServer = false;
		return false;
	}

	m_bBeginSharedMemory = true;
	m_bConnectGameServer = true;
	
	return true;
}

unsigned int CPluginProjectCars2_SharedMemory::ThreadFunction()
{
	int nStep = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		if (m_bConnectGameServer || ConnectToGame()) {
			if (m_bBeginSharedMemory && m_TelemetryFileBuffer) {
				memcpy(&m_TelemetryData, m_TelemetryFileBuffer, sizeof(pCARS2_SharedMemory));
				m_CurrentTime = m_TelemetryData.mCurrentTime;
				if (m_TelemetryData.mVersion != PCARS2_SHARED_MEMORY_VERSION) {
					CString tmp;
					Stop();
					tmp.Format(_T("Shared Memory version is not match (Version = %d)"), m_TelemetryData.mVersion);
					AfxMessageBox(tmp);
					goto exitloop;
				}
				switch (nStep) {
				case 0:
					if (m_TelemetryData.mGameState == GAME_INGAME_PLAYING) {
						_TimerReset(m_Timer);
					}
					if (_GetTimer(m_Timer) < gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
						ConvertRange(3, m_TelemetryData.mWorldAcceleration, 10);//left/right - up/down - front/back
						ConvertRange(3, m_TelemetryData.mLocalAcceleration, 10);//left/right - up/down - front/back
						ConvertRange(3, m_TelemetryData.mAngularVelocity, 10);	// pitch, yaw, roll
						
						m_Geometry.m_Speed = m_TelemetryData.mSpeed;
						m_Geometry.m_EnginRPM = m_TelemetryData.mRpm;

						//m_Geometry.m_Sway = (m_TelemetryData.mLocalAcceleration[0] * 0.3) + //0.2  2020/03/13
						//	m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData.mLocalAcceleration[0] * 0.2);//0.12

						//2020/03/19
						if (fabs(m_TelemetryData.mLocalAcceleration[0]) <= 160.0)//1.6, 22.5
							m_Geometry.m_Sway = (m_TelemetryData.mLocalAcceleration[0] * 0.225) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData.mLocalAcceleration[0] * 0.2);
						else {
							if (m_TelemetryData.mLocalAcceleration[0] >= 0)
								m_Geometry.m_Sway = (36.0 + (m_TelemetryData.mLocalAcceleration[0] - 160.0) * 0.35) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData.mLocalAcceleration[0] * 0.2);
							else
								m_Geometry.m_Sway = (-36.0 + (m_TelemetryData.mLocalAcceleration[0] + 160.0) * 0.35) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData.mLocalAcceleration[0] * 0.2);
						}

						m_Geometry.m_SuspensionPitch = m_MotionFilter.Do_HighPassFilter(_DOF_SURGE,
							(((m_TelemetryData.mSuspensionTravel[0] + m_TelemetryData.mSuspensionTravel[1]) / 2.0) - ((m_TelemetryData.mSuspensionTravel[2] + m_TelemetryData.mSuspensionTravel[3]) / 2.0)) * 10000) * 0.5;
						//double MainPitch = m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData.mLocalAcceleration[2] * 0.7);
						//double MainPitch = m_MotionFilter.Do_WashOutFilter(_DOF_SURGE, m_TelemetryData.mLocalAcceleration[2] * 0.12);//EMAXX3
						//double MainPitch = m_TelemetryData.mLocalAcceleration[2] * 0.7;

						//double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData.mLocalAcceleration[2] * 0.4);
						//m_Geometry.m_Surge = m_TelemetryData.mLocalAcceleration[2] * 0.35 + + CollisionPitch;
						//2020/03/13
						double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData.mLocalAcceleration[2] * 0.2);
						m_Geometry.m_Surge = CollisionPitch + m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData.mLocalAcceleration[2] * 0.4);

						// 경사 또는 비탈길의 느낌처리
						m_Geometry.m_Roll = (m_TelemetryData.mOrientation[2] * _CONVERT_RAD_ROLL);
						m_Geometry.m_Pitch = -(m_TelemetryData.mOrientation[0] * _CONVERT_RAD_PITCH);
						m_Geometry.m_Pitch += m_Geometry.m_SuspensionPitch;
						m_Geometry.m_Yaw = m_TelemetryData.mAngularVelocity[1] * 1.0;

						/*m_Geometry.m_Heave =
							m_MotionFilter.Do_HighPassFilter(_DOF_HEAVE, (((m_TelemetryData.mSuspensionTravel[0] + m_TelemetryData.mSuspensionTravel[2] + m_TelemetryData.mSuspensionTravel[1] + m_TelemetryData.mSuspensionTravel[3]) / 4.0) * 10000) * -1) * 0.5 +
							m_TelemetryData.mLocalAcceleration[1] * 0.2 + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData.mLocalAcceleration[1] * 0.6);
						*/
						//2020/03/13
						m_Geometry.m_Heave =
							m_MotionFilter.Do_HighPassFilter(_DOF_HEAVE, (((m_TelemetryData.mSuspensionTravel[0] + m_TelemetryData.mSuspensionTravel[2] + m_TelemetryData.mSuspensionTravel[1] + m_TelemetryData.mSuspensionTravel[3]) / 4.0) * 10000) * -1) * 0.5 +
							m_TelemetryData.mLocalAcceleration[1] * 0.5 + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData.mLocalAcceleration[1] * 0.2);


						// tacking loss 처리
						m_Geometry.m_TractionLoss = m_MotionFilter.Do_TractionLossFilterTireSlipSpeed(
							(double)(m_TelemetryData.mTyreSlipSpeed[0] + m_TelemetryData.mTyreSlipSpeed[1] + m_TelemetryData.mTyreSlipSpeed[2] + m_TelemetryData.mTyreSlipSpeed[3]) / 6.0, m_TelemetryData.mLocalAcceleration[0] * 0.15);

						// 속도가 60km이상 주행 중일 때 미세한 진동을 발생시켜 도로에 따라 전혀 진동이 발생되지 않는 구간을 처리한다.
						if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing > 0) {
							double speed = _CONVERT_SPEED_MILE_KM(m_TelemetryData.mSpeed);
							if (speed > 60) {
								m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0);
							}
							else {
								m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0 * (speed / 60.0));
							}
						}

						DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);

						
						if (m_CurrentTime > 0 && m_PreviousTime == m_CurrentTime) {
							if (_GetTimer(m_Timer) > gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
								m_bGameStart = false;
								DoEvent(this, PM_GAMEEND, NULL, NULL);
								gMotion->MoveHome();
								gMotion->WaitResponse();
								m_nGameStep = 10;
								//TRACE(_T("\n HOME"));
							}
						}
						else {
							m_PreviousTime = m_CurrentTime;
							if (m_CurrentTime <= 0 && gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle != 0) {//출발전 정지선에서 악셀발을 때 차의 진동을 표현
																													
								if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle > 0) {
									if (m_TelemetryData.mRpm > 0)
										m_Geometry.m_Pitch = (((rand() % 20000) / m_TelemetryData.mRpm * 2.5) - 16) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / 5.0);
									else
										m_Geometry.m_Pitch = 0;
								}
								else {
									if (m_TelemetryData.mRpm > 0) {
										m_Geometry.m_Pitch = (((rand() % (int)m_TelemetryData.mRpm) / 280 - 16.0) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / -5.0));
									}
									else
										m_Geometry.m_Pitch = 0;
								}
								DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
							}
						}
						
					}
					else {
						m_bGameStart = false;
						DoEvent(this, PM_GAMEEND, NULL, NULL);
						gMotion->MoveHome();
						gMotion->WaitResponse();
						nStep++;
						//TRACE(_T("\n HOME"));
					}
					break;
				case 1:
					if (m_TelemetryData.mGameState == GAME_INGAME_PLAYING) {
						DoEvent(this, PM_GAMESTART, NULL, NULL);
						gMotion->MoveIdle();
						gMotion->WaitResponse();
						nStep = 0;
						//TRACE(_T("\n IDLE"));
					}
					break;
				}
			}
		}
		Sleep(10);
	}
exitloop:;
	if (m_TelemetryFileBuffer) UnmapViewOfFile(m_TelemetryFileBuffer);
	if (m_hMapFile) CloseHandle(m_hMapFile);

	m_TelemetryFileBuffer = NULL;
	m_hMapFile = NULL;
	m_bBeginSharedMemory = false;
	m_bConnectGameServer = false;
	m_bExitGame = true;
	return TRUE;
}
