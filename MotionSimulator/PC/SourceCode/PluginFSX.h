#pragma once
#include "PluginGame.h"

#include "FSX\SimConnect.h"

//
// Patch
//

//#pragma comment( lib , "FSX/SimConnect.lib")

typedef HRESULT(__stdcall *t_SimConnect_Open)(HANDLE * phSimConnect, LPCSTR szName, HWND hWnd, DWORD UserEventWin32, HANDLE hEventHandle, DWORD ConfigIndex);
typedef HRESULT(__stdcall *t_SimConnect_Close)(HANDLE hSimConnect);
typedef HRESULT(__stdcall *t_SimConnect_SubscribeToSystemEvent)(HANDLE hSimConnect, SIMCONNECT_CLIENT_EVENT_ID EventID, const char * SystemEventName);
typedef HRESULT(__stdcall *t_SimConnect_CallDispatch)(HANDLE hSimConnect, DispatchProc pfcnDispatch, void * pContext);
//typedef HRESULT(__stdcall *t_SimConnect_AddToDataDefinition)(HANDLE hSimConnect, SIMCONNECT_DATA_DEFINITION_ID DefineID, const char * DatumName, const char * UnitsName, SIMCONNECT_DATATYPE DatumType = SIMCONNECT_DATATYPE_FLOAT64, float fEpsilon = 0, DWORD DatumID = SIMCONNECT_UNUSED);
typedef HRESULT(__stdcall *t_SimConnect_AddToDataDefinition)(HANDLE hSimConnect, SIMCONNECT_DATA_DEFINITION_ID DefineID, const char * DatumName, const char * UnitsName, SIMCONNECT_DATATYPE DatumType, float fEpsilon, DWORD DatumID);
typedef HRESULT(__stdcall *t_SimConnect_RequestDataOnSimObjectType)(HANDLE hSimConnect, SIMCONNECT_DATA_REQUEST_ID RequestID, SIMCONNECT_DATA_DEFINITION_ID DefineID, DWORD dwRadiusMeters, SIMCONNECT_SIMOBJECT_TYPE type);
typedef HRESULT(__stdcall *t_SimConnect_GetNextDispatch)(HANDLE hSimConnect, SIMCONNECT_RECV ** ppData, DWORD * pcbData);

class CPluginFSX :
	public CPluginGame
{
public:
	enum EVENT_ID {
		EVENT_SIM_START,
	};

	enum DATA_DEFINE_ID	{
		DEFINITION_1
	};

	enum DATA_REQUEST_ID {
		REQUEST_1,
	};

	struct sTelemetryData {
		double Speed;// Total World Velocity
		double AccelerationBody[3];
		double PlaneLatitude;
		double PlaneLongitude;
		double PlaneAltitude;
		double PlanePitch;
		double PlaneRoll;//bank angle
		double EnginRPM;
		double PlaneOnGround;//현재 땅위에 있는가?
		double WindVelocityX;
		double WindVelocityY;
		double WindVelocityZ;
	};

	CPluginFSX();
	~CPluginFSX();

	virtual bool ConnectToGame();
	unsigned int ThreadFunction();
	void CALLBACK DispatchProcedure(SIMCONNECT_RECV* pData, DWORD cbData, void *pContext);

	HMODULE m_hSimConnectDll;

	HANDLE m_hSimConnect;
	bool m_bConnectFSX;
	sTelemetryData m_TelemetryData;

	bool   m_bEffectVibration;
	unsigned long m_VibrationTimer;
	double m_VibrationDelta;

	t_SimConnect_Open _SimConnect_Open;
	t_SimConnect_Close _SimConnect_Close;
	t_SimConnect_SubscribeToSystemEvent _SimConnect_SubscribeToSystemEvent;
	t_SimConnect_CallDispatch _SimConnect_CallDispatch;
	t_SimConnect_AddToDataDefinition _SimConnect_AddToDataDefinition;
	t_SimConnect_RequestDataOnSimObjectType _SimConnect_RequestDataOnSimObjectType;
	t_SimConnect_GetNextDispatch _SimConnect_GetNextDispatch;
};

