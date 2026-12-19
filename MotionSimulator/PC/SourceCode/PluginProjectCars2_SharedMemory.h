#pragma once
#include "PluginGame.h"
#include "pCARS2_SharedMemory.h"

class CPluginProjectCars2_SharedMemory :
	public CPluginGame
{
public:
	CPluginProjectCars2_SharedMemory();
	~CPluginProjectCars2_SharedMemory();

	//{{AFX_VIRTUAL(CPluginAssettoCorsa)
	virtual bool ConnectToGame();
	//}}AFX_VIRTUAL

	unsigned int ThreadFunction();

	HANDLE m_hMapFile;
	pCARS2_SharedMemory	*m_TelemetryFileBuffer;
	pCARS2_SharedMemory	m_TelemetryData;
	bool m_bBeginSharedMemory;
};

