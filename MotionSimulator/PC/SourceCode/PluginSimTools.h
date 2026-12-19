#pragma once
#include "PluginGame.h"
class CPluginSimTools :
	public CPluginGame
{
public:
	CPluginSimTools();
	~CPluginSimTools();

	CString m_PluginFileName;
	HINSTANCE m_hPluginInstance;

	unsigned int ThreadFunction();
	virtual bool ConnectToGame();
};

