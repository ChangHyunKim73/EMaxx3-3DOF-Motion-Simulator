#pragma once
#include "PluginGame.h"
#include "Plugin/KartKraft/Flatbuffers/flatbuffers.h"
#include "Plugin/KartKraft/KartKraft/Frame_generated.h"

class CPluginKartKraft :
	public CPluginGame , public CAsyncSocket
{
public:
	struct TelemetryData {
		double Roll;
		double Pitch;
		double Yaw;
		double AccelerationX;
		double AccelerationY;
		double AccelerationZ;
		double TractionLoss;
		
		double Speed;
		double Rpm;
		double Steer;
		double Throttle;
		double Brake;
		s32 Gear;
		s32 Pos;
		double BestLap;

		double Time;
	};

	CPluginKartKraft();
	~CPluginKartKraft();

	double	m_WatchdogValue;
	TelemetryData m_TelemetryData;

	void Close() { CAsyncSocket::Close(); };
	virtual void OnReceive(int nErrorCode);
	virtual bool ConnectToGame();

	unsigned int ThreadFunction();
};

