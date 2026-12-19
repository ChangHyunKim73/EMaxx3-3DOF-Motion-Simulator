#include "stdafx.h"
#include "PluginProjectCars_SharedMemory.h"


CPluginProjectCars_SharedMemory::CPluginProjectCars_SharedMemory()
{
	m_GameName = _GAMENAME_PROJECTCARS;
	m_bBeginSharedMemory = false;

	m_hMapFile = NULL;
	m_TelemetryFileBuffer = NULL;
}


CPluginProjectCars_SharedMemory::~CPluginProjectCars_SharedMemory()
{
	while (m_bBeginSharedMemory == true) Sleep(100);
	if (m_TelemetryFileBuffer) UnmapViewOfFile(m_TelemetryFileBuffer);
	if (m_hMapFile) CloseHandle(m_hMapFile);
}


bool CPluginProjectCars_SharedMemory::ConnectToGame()
{
	// init physics
	TCHAR szName[] = TEXT("$pcars$");
	m_hMapFile = OpenFileMapping(PAGE_READONLY, FALSE, szName);
	if (!m_hMapFile)
	{
		//MessageBoxA(GetActiveWindow(), "CreateFileMapping failed (Telemetry)", "pCARS", MB_OK);
		return false;
	}
	m_TelemetryFileBuffer = (pCARS_SharedMemory *)MapViewOfFile(m_hMapFile, PAGE_READONLY, 0, 0, sizeof(pCARS_SharedMemory));
	if (!m_TelemetryFileBuffer)
	{
		MessageBoxA(GetActiveWindow(), "MapViewOfFile failed (Telemetry)", "pCARS", MB_OK);
		return false;
	}

	m_bBeginSharedMemory = true;
	m_bConnectGameServer = true;

	return true;
}

unsigned int CPluginProjectCars_SharedMemory::ThreadFunction()
{
	int nStep = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		if (m_bConnectGameServer || ConnectToGame()) {
			if (m_bBeginSharedMemory && m_TelemetryFileBuffer) {
				memcpy(&m_TelemetryData, m_TelemetryFileBuffer, sizeof(pCARS_SharedMemory));
				m_CurrentTime = m_TelemetryData.mCurrentTime;
				//TRACE(_T("\n %d "), m_TelemetryData.mGameState);
				switch (nStep) {
				case 0:
					if (m_TelemetryData.mGameState == GAME_INGAME_PLAYING) {
						_TimerReset(m_Timer);
					}
					if (_GetTimer(m_Timer) < gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
						ConvertRange(3, m_TelemetryData.mWorldAcceleration, 10);//left/right - up/down - front/back
						ConvertRange(3, m_TelemetryData.mLocalAcceleration, 10);//left/right - up/down - front/back
						ConvertRange(3, m_TelemetryData.mAngularVelocity, 10);	// pitch, yaw, roll

						m_Geometry.m_Roll =
							m_TelemetryData.mLocalAcceleration[0] * 0.2 +
							m_MotionFilter.Do_CollisionFilter(0, m_TelemetryData.mLocalAcceleration[0] * 0.2) + 128;//0.12
						double sus_pitch = m_MotionFilter.Do_HighPassFilter(1,
							(((m_TelemetryData.mSuspensionTravel[0] + m_TelemetryData.mSuspensionTravel[1]) / 2.0) - ((m_TelemetryData.mSuspensionTravel[2] + m_TelemetryData.mSuspensionTravel[3]) / 2.0)) * 10000);
						double MainPitch = m_MotionFilter.Do_LowPassFilter(1, m_TelemetryData.mLocalAcceleration[2] * 0.7);
						double CollisionPitch = m_MotionFilter.Do_CollisionFilter(1, m_TelemetryData.mLocalAcceleration[2] * 0.4);
						m_Geometry.m_Pitch = sus_pitch + MainPitch + CollisionPitch + 128;

						// 경사 또는 비탈길의 느낌처리
						m_Geometry.m_Roll += (m_TelemetryData.mOrientation[2] * _CONVERT_RAD_ROLL);
						m_Geometry.m_Pitch -= (m_TelemetryData.mOrientation[0] * _CONVERT_RAD_PITCH);

						// 충돌상황이 아닐 때 급브레이크를 밟으면 최대의 피치로 처리되어 잔진동처리가 묻히는 문제를 보완
						if (fabs(CollisionPitch) < 64) {
							if (m_Geometry.m_Pitch > 255) m_Geometry.m_Pitch = 255 - (m_MotionFilter.GetHighPassFilterActualLimit(1) * 2) + sus_pitch;
							else if (m_Geometry.m_Pitch < 0) m_Geometry.m_Pitch = 0 + (m_MotionFilter.GetHighPassFilterActualLimit(1) * 2) + sus_pitch;
						}
						m_Geometry.m_Heave =
							m_MotionFilter.Do_HighPassFilter(2, (((m_TelemetryData.mSuspensionTravel[0] + m_TelemetryData.mSuspensionTravel[2] + m_TelemetryData.mSuspensionTravel[1] + m_TelemetryData.mSuspensionTravel[3]) / 4.0) * 10000) * -1) +
							m_TelemetryData.mLocalAcceleration[1] * 0.1 + m_MotionFilter.Do_CollisionFilter(2, m_TelemetryData.mLocalAcceleration[1] * 0.6) + 128;

						//TRACE(_T("\n %f "), (double)(m_TelemetryData.mTyreSlipSpeed[0] + m_TelemetryData.mTyreSlipSpeed[1] + m_TelemetryData.mTyreSlipSpeed[2] + m_TelemetryData.mTyreSlipSpeed[3]) / 4.0);
						// tacking loss 처리
						m_Geometry.m_TractionLoss = m_MotionFilter.Do_TractionLossFilterTireSlipSpeed(
							(double)(m_TelemetryData.mTyreSlipSpeed[0] + m_TelemetryData.mTyreSlipSpeed[1] + m_TelemetryData.mTyreSlipSpeed[2] + m_TelemetryData.mTyreSlipSpeed[3]) / 4.0, m_Geometry.m_Roll) + 128;


						DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);


						if (m_CurrentTime > 0 && m_PreviousTime == m_CurrentTime) {
							if (_GetTimer(m_Timer) > gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
								m_bGameStart = false;
								gMotion->MoveHome();
								gMotion->WaitResponse();
								m_nGameStep = 10;
								//TRACE(_T("\n HOME"));
							}
						}
						else {
							m_PreviousTime = m_CurrentTime;
							if (m_CurrentTime <= 0 && gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle != 0) {//출발전 정지선에서 악셀발을 때 차의 진동을 표현
																												  //m_Geometry.m_Roll = 128 + (m_TelemetryData.sRpm - 1000.0) / 2000.0;
								if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle > 0) {
									if (m_TelemetryData.mRpm > 0)
										m_Geometry.m_Pitch = 128 +
										(((rand() % 20000) / m_TelemetryData.mRpm * 2.5) - 16) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / 5.0);
									else
										//m_Geometry.m_Heave = 128;
										m_Geometry.m_Pitch = 128;
								}
								else {
									if (m_TelemetryData.mRpm > 0) {
										m_Geometry.m_Pitch = 128 +
											(((rand() % (int)m_TelemetryData.mRpm) / 280 - 16.0) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / -5.0));
									}
									else
										//m_Geometry.m_Heave = 128;
										m_Geometry.m_Pitch = 128;
								}
								DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
							}
						}

					}
					else {
						m_bGameStart = false;
						gMotion->MoveHome();
						gMotion->WaitResponse();
						nStep++;
						//TRACE(_T("\n HOME"));
					}
					break;
				case 1:
					if (m_TelemetryData.mGameState == GAME_INGAME_PLAYING) {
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

	if (m_TelemetryFileBuffer) UnmapViewOfFile(m_TelemetryFileBuffer);
	if (m_hMapFile) CloseHandle(m_hMapFile);

	m_TelemetryFileBuffer = NULL;
	m_hMapFile = NULL;
	m_bBeginSharedMemory = false;
	m_bExitGame = true;
	return TRUE;
}
