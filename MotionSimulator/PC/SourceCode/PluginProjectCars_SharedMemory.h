#pragma once
#include "PluginGame.h"
#include "pCARS_SharedMemory.h"

class CPluginProjectCars_SharedMemory :
	public CPluginGame
{
public:
	CPluginProjectCars_SharedMemory();
	~CPluginProjectCars_SharedMemory();

	//{{AFX_VIRTUAL(CPluginAssettoCorsa)
	virtual bool ConnectToGame();
	//}}AFX_VIRTUAL

	unsigned int ThreadFunction();

	HANDLE m_hMapFile;
	pCARS_SharedMemory	*m_TelemetryFileBuffer;
	pCARS_SharedMemory	m_TelemetryData;
	bool m_bBeginSharedMemory;
};

