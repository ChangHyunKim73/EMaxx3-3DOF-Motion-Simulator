#include "stdafx.h"
#include "PluginSimTools.h"


// plugin information
//void Startup(long version)
//void Shutdown()
//void StartSession()
//void EndSession()
//void UpdateInRealtimeFC(bool inRealTime)

CPluginSimTools::CPluginSimTools()
{
	m_GameName = _GAMENAME_SIMTOOLS;

	m_bConnectGameServer = false;

}


CPluginSimTools::~CPluginSimTools()
{
}

bool CPluginSimTools::ConnectToGame()
{
	m_bConnectGameServer = false;

	CString FileName = gWorkingDirectory;
	FileName += _T("\\Plugin\\") + m_PluginFileName;
	
	m_hPluginInstance = LoadLibrary(FileName);


	m_bConnectGameServer = true;
	return true;
}

unsigned int CPluginSimTools::ThreadFunction()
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
