#include "stdafx.h"
#include "PluginGame.h"


CPluginGame::CPluginGame()
{
	m_pParentWnd = NULL;
	m_pfnEventHandler = (int(__cdecl *)(CPluginGame*, _PLUG_MSG, LPARAM, LPARAM))NULL;
	m_GameName = _GAMENAME_NONE;
	m_bGameStart = false;
	m_nGameStep = 0;
	m_GameServerIP = _T("127.0.0.1");
	m_PreviousTime = m_CurrentTime = 0;
	m_GameStatus = 0;
	m_bConnectGameServer = false;
	m_bExitGame = true;
	_TimerReset(m_SamplingTimer);
}


CPluginGame::~CPluginGame()
{
}

void CPluginGame::SetEventHandler(int(*func)(CPluginGame *pGame, _PLUG_MSG,  LPARAM, LPARAM))
{
	m_pfnEventHandler = func;
}

int	CPluginGame::DoEvent(CPluginGame *pGame, _PLUG_MSG Message, LPARAM L1, LPARAM L2, unsigned long SamplingTime)
{
	if (m_pfnEventHandler) {
		if (_GetTimer(m_SamplingTimer) >= SamplingTime) {
			_TimerReset(m_SamplingTimer);
			return m_pfnEventHandler(pGame, Message, L1, L2);
		}
		else return 1;
	}
	return -1;
}

void CPluginGame::ConvertRange(int count,double *Values, double Scale)
{
	int Index;
	for (Index = 0; Index < count; Index++) {
		//Values[Index] = double(int(Values[Index] * Scale));
		Values[Index] = double(Values[Index] * Scale);
	}
}

void CPluginGame::ConvertRange(int count, FLOAT *Values, double Scale)
{
	int Index;
	for (Index = 0; Index < count; Index++) {
		//Values[Index] = FLOAT(int(Values[Index] * Scale));
		Values[Index] = FLOAT(Values[Index] * Scale);
	}
}
