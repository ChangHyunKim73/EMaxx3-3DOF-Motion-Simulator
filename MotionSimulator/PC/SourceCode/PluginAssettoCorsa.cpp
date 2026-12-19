#include "stdafx.h"
#include "PluginAssettoCorsa.h"


CPluginAssettoCorsa::CPluginAssettoCorsa()
{
	m_GameName = _GAMENAME_ASSETTOCORSA;
	m_bBeginSharedMemory = false;
	m_bConnectGameServer = false;

	m_physics.hMapFile = NULL;
	m_physics.mapFileBuffer = NULL;
	m_static.hMapFile = NULL;
	m_static.mapFileBuffer = NULL;
}


CPluginAssettoCorsa::~CPluginAssettoCorsa()
{
	while (m_bBeginSharedMemory == true) Sleep(100);
	if(m_physics.mapFileBuffer) UnmapViewOfFile(m_physics.mapFileBuffer);
	if(m_physics.hMapFile) CloseHandle(m_physics.hMapFile);

	if (m_static.mapFileBuffer) UnmapViewOfFile(m_static.mapFileBuffer);
	if (m_static.hMapFile) CloseHandle(m_static.hMapFile);
}

bool CPluginAssettoCorsa::ConnectToGame()
{
	/*if(!m_physics.hMapFile)
		m_physics.hMapFile = OpenFileMapping(FILE_MAP_READ, FALSE, _T("Local\\acpmf_physics"));

	if (m_physics.hMapFile) {
		if(!m_physics.mapFileBuffer)
			m_physics.mapFileBuffer = (unsigned char*)MapViewOfFile(m_physics.hMapFile, FILE_MAP_READ, 0, 0, sizeof(sTelemetryData));
		if (m_physics.mapFileBuffer) {
			if (!m_static.hMapFile)
				m_static.hMapFile = OpenFileMapping(FILE_MAP_READ, FALSE, _T("Local\\acpmf_static"));

			if (m_static.hMapFile) {
				if (!m_static.mapFileBuffer)
					m_static.mapFileBuffer = (unsigned char*)MapViewOfFile(m_physics.hMapFile, FILE_MAP_READ, 0, 0, sizeof(SPageFileStatic));
				if (m_static.mapFileBuffer) {
					m_bBeginSharedMemory = true;
					m_bConnectGameServer = true;
					return true;
				}
			}
		}
	}
	m_bBeginSharedMemory = false;
	m_bConnectGameServer = false;
	return false;
	*/
	// init physics
	TCHAR szName[] = TEXT("Local\\acpmf_physics");
	m_physics.hMapFile = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(sTelemetryData), szName);//
	if (!m_physics.hMapFile)
	{
		MessageBoxA(GetActiveWindow(), "CreateFileMapping failed (Telemetry)", "ACS", MB_OK);
		m_bBeginSharedMemory = false;
		m_bConnectGameServer = false;
		return false;
	}
	m_physics.mapFileBuffer = (unsigned char*)MapViewOfFile(m_physics.hMapFile, FILE_MAP_READ, 0, 0, sizeof(sTelemetryData));
	if (!m_physics.mapFileBuffer)
	{
		MessageBoxA(GetActiveWindow(), "MapViewOfFile failed (Telemetry)", "ACS", MB_OK);
		m_bBeginSharedMemory = false;
		m_bConnectGameServer = false;
		return false;
	}

	// "Local\\acpmf_graphics"

	m_static.hMapFile = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(SPageFileStatic), _T("Local\\acpmf_static"));
	if (!m_static.hMapFile)
	{
		MessageBoxA(GetActiveWindow(), "CreateFileMapping failed (StaticInfo)", "ACS", MB_OK);
		m_bBeginSharedMemory = false;
		m_bConnectGameServer = false;
		return false;
	}
	m_static.mapFileBuffer = (unsigned char*)MapViewOfFile(m_static.hMapFile, FILE_MAP_READ, 0, 0, sizeof(SPageFileStatic));
	if (!m_static.mapFileBuffer)
	{
		MessageBoxA(GetActiveWindow(), "MapViewOfFile failed (StaticInfo)", "ACS", MB_OK);
		m_bBeginSharedMemory = false;
		m_bConnectGameServer = false;
		return false;
	}

	m_bBeginSharedMemory = true;
	m_bConnectGameServer = true;
	/*
	//initGraphics()
{
	TCHAR szName[] = TEXT("Local\\acpmf_graphics");
	m_graphics.hMapFile = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(SPageFileGraphic), szName);
	if (!m_graphics.hMapFile)
	{
		MessageBoxA(GetActiveWindow(), "CreateFileMapping failed", "ACS", MB_OK);
	}
	m_graphics.mapFileBuffer = (unsigned char*)MapViewOfFile(m_graphics.hMapFile, FILE_MAP_READ, 0, 0, sizeof(SPageFileGraphic));
	if (!m_graphics.mapFileBuffer)
	{
		MessageBoxA(GetActiveWindow(), "MapViewOfFile failed", "ACS", MB_OK);
	}
	
	//initStatic()
	{
	TCHAR szName[] = TEXT("Local\\acpmf_static");
	m_static.hMapFile = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(SPageFileStatic), szName);
	if (!m_static.hMapFile)
	{
	MessageBoxA(GetActiveWindow(), "CreateFileMapping failed", "ACS", MB_OK);
	}
	m_static.mapFileBuffer = (unsigned char*)MapViewOfFile(m_static.hMapFile, FILE_MAP_READ, 0, 0, sizeof(SPageFileStatic));
	if (!m_static.mapFileBuffer)
	{
	MessageBoxA(GetActiveWindow(), "MapViewOfFile failed", "ACS", MB_OK);
	}
	
	*/
	return true;
}

unsigned int CPluginAssettoCorsa::ThreadFunction()
{
	int nStep = 0;
	int WatchdogValue = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		if (m_bConnectGameServer || ConnectToGame()) {
			m_TelemetryData = (sTelemetryData*)m_physics.mapFileBuffer;
			m_StaticInfoData = (SPageFileStatic*)m_static.mapFileBuffer;
			if (m_bBeginSharedMemory && m_TelemetryData && m_StaticInfoData) {

				switch (nStep) {
				case 0:
					if (m_TelemetryData->rpms != WatchdogValue) {
						_TimerReset(m_Timer);
						WatchdogValue = m_TelemetryData->rpms;
					}
					if (_GetTimer(m_Timer) < gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
						m_Geometry.m_Speed = m_TelemetryData->speedKmh;
						m_Geometry.m_EnginRPM = m_TelemetryData->rpms;

						if (fabs(m_TelemetryData->accG[0]) <= 1.6) {
							m_Geometry.m_Sway = (m_TelemetryData->accG[0] * 22.5) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->accG[0] * 20);
						}
						/*else if (fabs(m_TelemetryData->accG[0]) <= 0.5){
							//m_Geometry.m_Sway = (m_TelemetryData->accG[0] * 60.0) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->accG[0] * 20);
							if (m_TelemetryData->accG[0] >= 0)
								m_Geometry.m_Sway = (3.0 + (m_TelemetryData->accG[0] - 0.2) * 57) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->accG[0] * 20);
							else
								m_Geometry.m_Sway = (-3.0 + (m_TelemetryData->accG[0] + 0.2) * 57) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->accG[0] * 20);
						}*/
						else {
							if (m_TelemetryData->accG[0] >= 0)
								m_Geometry.m_Sway = (36.0 + (m_TelemetryData->accG[0] - 1.6) * 35) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->accG[0] * 20);
							else
								m_Geometry.m_Sway = (-36.0 + (m_TelemetryData->accG[0] + 1.6) * 35) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->accG[0] * 20);
						}
						
						m_Geometry.m_SuspensionPitch = (((m_TelemetryData->suspensionTravel[0] + m_TelemetryData->suspensionTravel[1]) / 2.0) -
							((m_TelemetryData->suspensionTravel[2] + m_TelemetryData->suspensionTravel[3]) / 2.0));
						m_Geometry.m_SuspensionPitch = m_MotionFilter.Do_HighPassFilter(_DOF_SURGE, m_Geometry.m_SuspensionPitch * 15000.0) * 0.4;
						double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData->accG[2] * 20);

						//m_Geometry.m_Surge = m_Geometry.m_SuspensionPitch + CollisionPitch + m_MotionFilter.Do_WashOutFilter(_DOF_SURGE, m_TelemetryData->accG[2] * -90);//m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, (m_TelemetryData->accG[2] * -90)); 
						//m_Geometry.m_Surge = m_Geometry.m_SuspensionPitch + CollisionPitch + m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, (m_TelemetryData->accG[2] * -90));

						//m_Geometry.m_Surge = m_Geometry.m_SuspensionPitch + CollisionPitch + m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_MotionFilter.Do_WashOutFilter(_DOF_SURGE, m_TelemetryData->accG[2] * -40));
						//if(m_Geometry.m_Speed < 60)
							//m_Geometry.m_Surge = m_Geometry.m_SuspensionPitch + CollisionPitch + m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, (m_TelemetryData->accG[2] * -40)) * (m_Geometry.m_Speed / 100.0 + 0.4);
						//else
							//m_Geometry.m_Surge = m_Geometry.m_SuspensionPitch + CollisionPitch + m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, (m_TelemetryData->accG[2] * -40));
						m_Geometry.m_Surge = CollisionPitch + m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, (m_TelemetryData->accG[2] * -40));
						
						// 경사 또는 비탈길의 느낌처리   - (m_TelemetryData->pitch * 300)
						m_Geometry.m_Roll = -(m_TelemetryData->roll * _CONVERT_RAD_ROLL);//_CONVERT_RAD_ROLL_HALF  2020/03/13
						m_Geometry.m_Pitch = -(m_TelemetryData->pitch * _CONVERT_RAD_PITCH);
						m_Geometry.m_Pitch += m_Geometry.m_SuspensionPitch;
						//if (m_Geometry.m_Speed < 60) m_Geometry.m_Pitch += (m_Geometry.m_SuspensionPitch * (m_Geometry.m_Speed / 60.0));
						//else m_Geometry.m_Pitch += m_Geometry.m_SuspensionPitch;
						m_Geometry.m_Yaw = m_TelemetryData->velocity[1] * 20;

						/*
						m_Geometry.m_Heave = ((m_TelemetryData->suspensionTravel[0] + m_TelemetryData->suspensionTravel[2]
							+ m_TelemetryData->suspensionTravel[1] + m_TelemetryData->suspensionTravel[3])) * -10.0 + //10.0
							m_TelemetryData->accG[1] * 50 + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData->accG[1] * 20);
							*/
						//2020/03/13
						m_Geometry.m_Heave = ((m_TelemetryData->suspensionTravel[0] + m_TelemetryData->suspensionTravel[2]
							+ m_TelemetryData->suspensionTravel[1] + m_TelemetryData->suspensionTravel[3]) / 4.0) * -10.0 + //10.0
							m_TelemetryData->accG[1] * 50 + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData->accG[1] * 20);

						//m_Geometry.m_Heave += (m_TelemetryData->accG[2] * 90 * 0.2);//브레이킹 시 아래로 다운되는 느낌을 주기위해

						// tacking loss 처리
						m_Geometry.m_TractionLoss = m_MotionFilter.Do_TractionLossFilterTireSlipSpeed(
							(double)(m_TelemetryData->wheelSlip[0] + m_TelemetryData->wheelSlip[1] + m_TelemetryData->wheelSlip[2] + m_TelemetryData->wheelSlip[3]) / 4.0, (int)(m_TelemetryData->accG[0] * 80));

						// 속도가 60km이상 주행 중일 때 미세한 진동을 발생시켜 도로에 따라 전혀 진동이 발생되지 않는 구간을 처리한다.
						if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing > 0) {
							double speed = m_TelemetryData->speedKmh;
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
					//TRACE(_T("\n%d "), m_StaticInfoData->numberOfSessions);	
					if (abs(m_TelemetryData->rpms - WatchdogValue) > 10) {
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

	if (m_physics.mapFileBuffer) UnmapViewOfFile(m_physics.mapFileBuffer);
	if (m_physics.hMapFile) CloseHandle(m_physics.hMapFile);

	if (m_static.mapFileBuffer) UnmapViewOfFile(m_static.mapFileBuffer);
	if (m_static.hMapFile) CloseHandle(m_static.hMapFile);

	m_physics.mapFileBuffer = NULL;
	m_physics.hMapFile = NULL;
	m_static.hMapFile = NULL;
	m_static.mapFileBuffer = NULL;
	m_bBeginSharedMemory = false;
	m_bConnectGameServer = false;
	m_bExitGame = true;
	return TRUE;
}

/*
double CPluginAssettoCorsa::Do_HighPassFilter(int DOF, double Value)
{
#define _FILTER_LIMIT 10
	static double prevValue[3] = { 0,0,0 }, sumDelta[3] = { 0,0,0 };
	double delta;

	delta = Value - prevValue[DOF];

	sumDelta[DOF] += delta;

	if (sumDelta[DOF] > _FILTER_LIMIT) sumDelta[DOF] = _FILTER_LIMIT;
	else if (sumDelta[DOF] < -_FILTER_LIMIT) sumDelta[DOF] = -_FILTER_LIMIT;

	prevValue[DOF] = Value;

	return sumDelta[DOF];
}


double CPluginAssettoCorsa::Do_LowPassFilter(int DOF, double Value)
{
	static double prevValue[3] = { 0,0,0 };

	double _LF_K1 = 0.4;
	double LPF;

	LPF = prevValue[DOF] * (1.0 - _LF_K1) + Value * _LF_K1;
	prevValue[DOF] = LPF;
	return LPF;
}


double CPluginAssettoCorsa::Do_CollisionFilter(int DOF, double Value)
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