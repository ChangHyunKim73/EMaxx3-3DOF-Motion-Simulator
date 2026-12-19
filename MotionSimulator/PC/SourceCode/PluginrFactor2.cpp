#include "stdafx.h"
#include "PluginrFactor2.h"


CPluginrFactor2::CPluginrFactor2()
{
	m_GameName = _GAMENAME_RFACTOR2;
	m_GameStatus = 1;

	m_bBeginSharedMemory = false;
	m_bConnectGameServer = false;

	m_hMapFile = NULL;
	m_pBuffer = NULL;
}


CPluginrFactor2::~CPluginrFactor2()
{
	while (m_bBeginSharedMemory == true) Sleep(100);
	if (m_pBuffer) UnmapViewOfFile(m_pBuffer);
	if (m_hMapFile) CloseHandle(m_hMapFile);
}

bool CPluginrFactor2::ConnectToGame()
{
	TCHAR szName[] = _T("$rFactor2SMMP_Telemetry$"); 
	m_hMapFile = OpenFileMapping(PAGE_READONLY, FALSE, szName);
	if (!m_hMapFile)
	{
		//게임 실행 중이 아니면 계속 에러메세지가 뜨므로 
		//MessageBoxA(GetActiveWindow(), "OpenFileMapping failed (Telemetry)", "rFactor2", MB_OK);
		m_bBeginSharedMemory = false;
		m_bConnectGameServer = false;
		return false;
	}
	m_pBuffer = MapViewOfFile(m_hMapFile, PAGE_READONLY, 0, 0, sizeof(rF2Telemetry));
	if (!m_pBuffer)
	{
		CloseHandle(m_hMapFile);
		//게임 실행 중이 아니면 계속 에러메세지가 뜨므로 
		//MessageBoxA(GetActiveWindow(), "MapViewOfFile failed (Telemetry)", "rFactor2", MB_OK);
		m_bBeginSharedMemory = false;
		m_bConnectGameServer = false;
		return false;
	}
	m_bBeginSharedMemory = true;
	m_bConnectGameServer = true;
	return true;
}

unsigned int CPluginrFactor2::ThreadFunction()
{
	int nStep = 0;
	double WatchdogValue = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		if (m_bConnectGameServer || ConnectToGame()) {
			if (m_bBeginSharedMemory && m_pBuffer) {
				memcpy(&m_TelemetryDataAll, m_pBuffer, sizeof(rF2Telemetry));
				m_TelemetryData = &m_TelemetryDataAll.mVehicles[0];// m_TelemetryDataAll.mNumVehicles];
				/*
				if (m_TelemetryData.mVersion != PCARS2_SHARED_MEMORY_VERSION) {
					CString tmp;
					Stop();
					tmp.Format(_T("Shared Memory version is not match (Version = %d)"), m_TelemetryData.mVersion);
					AfxMessageBox(tmp);
					goto exitloop;
				}
				*/
				switch (nStep) {
				case 0:
					//TRACE(_T("\n%d "), m_StaticInfoData->numberOfSessions);
					if (m_TelemetryData->mEngineRPM != WatchdogValue) {
						_TimerReset(m_Timer);
						WatchdogValue = m_TelemetryData->mEngineRPM;
					}
#define RowX	0
#define RowY	1
#define RowZ	2
					if (_GetTimer(m_Timer) < gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
						double yaw = atan2(m_TelemetryData->mOri[RowZ].x, m_TelemetryData->mOri[RowZ].z);

						double pitch = atan2(-m_TelemetryData->mOri[RowY].z,
							sqrt(m_TelemetryData->mOri[RowX].z * m_TelemetryData->mOri[RowX].z + m_TelemetryData->mOri[RowZ].z * m_TelemetryData->mOri[RowZ].z));

						double roll = atan2(m_TelemetryData->mOri[RowY].x,
							sqrt(m_TelemetryData->mOri[RowX].x * m_TelemetryData->mOri[RowX].x + m_TelemetryData->mOri[RowZ].x * m_TelemetryData->mOri[RowZ].x));

						m_Geometry.m_Speed = _CONVERT_SPEED_MILE_KM(sqrt((m_TelemetryData->mLocalVel.x * m_TelemetryData->mLocalVel.x)
							+ (m_TelemetryData->mLocalVel.y * m_TelemetryData->mLocalVel.y)
							+ (m_TelemetryData->mLocalVel.z * m_TelemetryData->mLocalVel.z)));
						
						m_Geometry.m_EnginRPM = m_TelemetryData->mEngineRPM;

						m_Geometry.m_Sway = (m_TelemetryData->mLocalAccel.x * 2) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->mLocalAccel.x * 1);

						m_Geometry.m_SuspensionPitch = (((m_TelemetryData->mWheels[0].mRideHeight + m_TelemetryData->mWheels[1].mRideHeight) / 2.0) -
							((m_TelemetryData->mWheels[2].mRideHeight + m_TelemetryData->mWheels[3].mRideHeight) / 2.0));
						m_Geometry.m_SuspensionPitch = m_MotionFilter.Do_HighPassFilter(_DOF_SURGE, m_Geometry.m_SuspensionPitch * 15000.0) * 0.4;
						double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData->mLocalAccel.z * 2);

						m_Geometry.m_Surge = CollisionPitch;
						if (m_Geometry.m_Speed < 60) // 게임자체에서 거의 멈추는 시점에서 너무 덜러거림이 심해지는 문제를 보완
							m_Geometry.m_Surge = m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData->mLocalAccel.z * 2.5) * (m_Geometry.m_Speed / 60.0);
						else
							m_Geometry.m_Surge = m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData->mLocalAccel.z * 2.5);

						// 경사 또는 비탈길의 느낌처리   - (m_TelemetryData->pitch * 300)

						m_Geometry.m_Roll = -(roll * _CONVERT_RAD_ROLL_HALF);
						m_Geometry.m_Pitch = -(pitch * _CONVERT_RAD_PITCH);
						m_Geometry.m_Pitch  += m_Geometry.m_SuspensionPitch;
						m_Geometry.m_Yaw = yaw * 20;

						m_Geometry.m_Heave = ((m_TelemetryData->mWheels[0].mRideHeight + m_TelemetryData->mWheels[2].mRideHeight
							+ m_TelemetryData->mWheels[1].mRideHeight + m_TelemetryData->mWheels[3].mRideHeight)) * -10.0 +
							m_TelemetryData->mLocalAccel.y * 2.5 + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData->mLocalAccel.y * 1);
						//m_Geometry.m_Heave += (m_TelemetryData->accG[2] * 90 * 0.2);//브레이킹 시 아래로 다운되는 느낌을 주기위해

						// tacking loss 처리
						m_Geometry.m_TractionLoss = m_MotionFilter.Do_TractionLossFilterTireSlipSpeed(
							(double)(m_TelemetryData->mWheels[0].mGripFract + m_TelemetryData->mWheels[1].mGripFract + m_TelemetryData->mWheels[2].mGripFract + m_TelemetryData->mWheels[3].mGripFract) / 4.0, (int)(m_TelemetryData->mLocalAccel.x * 8));

						// 속도가 60km이상 주행 중일 때 미세한 진동을 발생시켜 도로에 따라 전혀 진동이 발생되지 않는 구간을 처리한다.
						if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing > 0) {
							double speed = _CONVERT_SPEED_MILE_KM(sqrt((m_TelemetryData->mLocalVel.x * m_TelemetryData->mLocalVel.x)
								+ (m_TelemetryData->mLocalVel.y * m_TelemetryData->mLocalVel.y)
								+ (m_TelemetryData->mLocalVel.z * m_TelemetryData->mLocalVel.z)));

							if (speed > 60) {
								m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0);
							}
							else {
								m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0 * (speed / 60.0));
							}
						}

						DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)m_TelemetryData, NULL);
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
						nStep++;
					}
					break;
				case 1:
					//TRACE(_T("\n%f "), m_TelemetryData->mEngineRPM);
					if (abs(m_TelemetryData->mEngineRPM - WatchdogValue) > 10) {
						DoEvent(this, PM_GAMESTART, NULL, NULL);
						gMotion->MoveIdle();
						gMotion->WaitResponse();
						nStep = 0;
					}
					break;
				}
			}
		}
		Sleep(10);
	}

	if (m_pBuffer) UnmapViewOfFile(m_pBuffer);
	if (m_hMapFile) CloseHandle(m_hMapFile);

	m_pBuffer = NULL;
	m_hMapFile = NULL;
	m_bBeginSharedMemory = false;
	m_bConnectGameServer = false;
	m_bExitGame = true;
	return TRUE;
}
