#pragma once
#include "PluginGame.h"
#include "plugin/rfactor2/rF2State.h"

class CPluginrFactor2 :
	public CPluginGame
{
public:
	

	CPluginrFactor2();
	~CPluginrFactor2();

	//{{AFX_VIRTUAL(CPluginProjectCars)
	virtual bool ConnectToGame();
	//}}AFX_VIRTUAL

	unsigned int ThreadFunction();

	HANDLE m_hMapFile;
	LPVOID m_pBuffer;
	bool m_bBeginSharedMemory;

	rF2Telemetry m_TelemetryDataAll;
	rF2VehicleTelemetry *m_TelemetryData;
};

