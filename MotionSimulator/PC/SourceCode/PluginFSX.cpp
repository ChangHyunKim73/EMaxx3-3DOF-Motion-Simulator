#include "stdafx.h"
#include "PluginFSX.h"

CPluginFSX::CPluginFSX()
{
	m_GameName = _GAMENAME_FSX;

	m_bConnectGameServer = false;

	m_hSimConnectDll = NULL;
	m_hSimConnect = NULL;
	m_bConnectFSX = false;
	m_bEffectVibration = false;

	
}

CPluginFSX::~CPluginFSX()
{
	if(m_hSimConnect) _SimConnect_Close(m_hSimConnect);
	m_hSimConnect = NULL;

	if(m_hSimConnectDll) FreeLibrary(m_hSimConnectDll);
	m_hSimConnectDll = NULL;
}


bool CPluginFSX::ConnectToGame()
{
	if (m_hSimConnectDll == NULL) {
		m_hSimConnectDll = LoadLibrary(_T("SimConnect.dll"));
		if (m_hSimConnectDll) {
			_SimConnect_Open = (t_SimConnect_Open)GetProcAddress(m_hSimConnectDll, "SimConnect_Open");
			_SimConnect_Close = (t_SimConnect_Close)GetProcAddress(m_hSimConnectDll, "SimConnect_Close");
			_SimConnect_SubscribeToSystemEvent = (t_SimConnect_SubscribeToSystemEvent)GetProcAddress(m_hSimConnectDll, "SimConnect_SubscribeToSystemEvent");
			_SimConnect_CallDispatch = (t_SimConnect_CallDispatch)GetProcAddress(m_hSimConnectDll, "SimConnect_CallDispatch");
			_SimConnect_AddToDataDefinition = (t_SimConnect_AddToDataDefinition)GetProcAddress(m_hSimConnectDll, "SimConnect_AddToDataDefinition");
			_SimConnect_RequestDataOnSimObjectType = (t_SimConnect_RequestDataOnSimObjectType)GetProcAddress(m_hSimConnectDll, "SimConnect_RequestDataOnSimObjectType");
			_SimConnect_GetNextDispatch = (t_SimConnect_GetNextDispatch)GetProcAddress(m_hSimConnectDll, "SimConnect_GetNextDispatch");
		}
		else {
			m_bConnectGameServer = false;
			return false;
		}
	}
	if (m_hSimConnect) _SimConnect_Close(m_hSimConnect);
	m_hSimConnect = NULL;
	m_bConnectFSX = false;
	m_bConnectGameServer = false;

	if (SUCCEEDED(_SimConnect_Open(&m_hSimConnect, "PluginFSX", NULL, 0, NULL, SIMCONNECT_OPEN_CONFIGINDEX_LOCAL)))
	{
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "GROUND VELOCITY", "Knots", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "ACCELERATION BODY X", "Feet per second squared", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "ACCELERATION BODY Y", "Feet per second squared", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "ACCELERATION BODY Z", "Feet per second squared", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "Plane Latitude", "degrees", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "Plane Longitude", "degrees", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "PLANE ALTITUDE", "feet", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "PLANE PITCH DEGREES", "degrees", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "PLANE BANK DEGREES", "degrees", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "GENERAL ENG RPM:1", "Rpm", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "SIM ON GROUND", "Bool", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "RELATIVE WIND VELOCITY BODY X", "feet", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "RELATIVE WIND VELOCITY BODY Y", "feet", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);
		_SimConnect_AddToDataDefinition(m_hSimConnect, DEFINITION_1, "RELATIVE WIND VELOCITY BODY Z", "feet", SIMCONNECT_DATATYPE_FLOAT64, 0, SIMCONNECT_UNUSED);

		_SimConnect_SubscribeToSystemEvent(m_hSimConnect, EVENT_SIM_START, "SimStart");

		m_bConnectFSX = true;
		m_bConnectGameServer = true;
		return true;
	}
	m_bConnectGameServer = false;
	return false;
}

// use call back
/*
unsigned int CPluginFSX::ThreadFunction()
{
	int nStep = 0;
	double WatchdogValue = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		if (m_bConnectFSX == true || ConnectToGame()) {
			_SimConnect_CallDispatch(m_hSimConnect, DispatchProcedure, NULL);
			switch (nStep) {
				case 0:
					if (m_TelemetryData.AccelerationBody[2] != WatchdogValue) {
						_TimerReset(m_Timer);
						WatchdogValue = m_TelemetryData.AccelerationBody[2];
					}
					//if (_GetTimer(m_Timer) < gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) 
					{
						m_Geometry.m_Roll = m_MotionFilter.Do_LowPassFilter(0, -m_TelemetryData.PlaneRoll) + 128;//
						if(m_TelemetryData.PlaneOnGround == 1.0) //이륙전일 떄
							m_Geometry.m_Pitch = m_MotionFilter.Do_LowPassFilter(1, m_TelemetryData.PlanePitch * 1.4 - m_TelemetryData.AccelerationBody[2] * 5) + 128;//90도 일때 최대각도가 되도록 90 * 1.4 = 128
						else //이륙후
							m_Geometry.m_Pitch = m_MotionFilter.Do_LowPassFilter(1, m_TelemetryData.PlanePitch * 1.4 + m_TelemetryData.AccelerationBody[2] * 5) + 128;//90도 일때 최대각도가 되도록 90 * 1.4 = 128
						m_Geometry.m_Pitch = m_MotionFilter.Do_LowPassFilter(1, m_TelemetryData.AccelerationBody[1]) + 128;//90도 일때 최대각도가 되도록 90 * 1.4 = 128
						//m_Geometry.m_Heave = m_MotionFilter.Do_LowPassFilter(2, -m_TelemetryData.AccelerationBody[2] * 5) + m_MotionFilter.Do_HighPassFilter(2, -m_TelemetryData.AccelerationBody[2] * 10000) + 128;
						m_Geometry.m_Heave = m_MotionFilter.Do_LowPassFilter(2, -m_TelemetryData.AccelerationBody[2] * 5) + 128;

						//engin vibration
						if (m_TelemetryData.PlaneOnGround == 1.0 && m_TelemetryData.EnginRPM > 0) {
							if (_GetTimer(m_VibrationTimer) > (36000 / m_TelemetryData.EnginRPM)) {
								_TimerReset(m_VibrationTimer);
								if (m_bEffectVibration == false) {
									double delta = (5 * (m_MotionFilter.m_HighPassFilterLimitScale[2] / 100.0)) * (1000.0 / m_TelemetryData.EnginRPM) * (m_MotionFilter.m_HighPassFilterScale[2] / 100.0) * fabs((gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing + 10.0) / 10.0);
									if (delta == 0) delta = 1;
									if (m_Geometry.m_Heave >= (255 - delta)) m_Geometry.m_Heave = 255 - delta;
									else if (m_Geometry.m_Heave < (delta / 2)) m_Geometry.m_Heave = delta / 2;
									m_VibrationDelta = delta * ((rand() % 2) ? 1 : -1);
								}
								else {
									m_VibrationDelta = 0;
								}
								m_bEffectVibration = !m_bEffectVibration;
							}
							m_Geometry.m_Heave += m_VibrationDelta;
						}
						else {
							m_VibrationDelta = 0;
							_TimerReset(m_VibrationTimer);
						}

						m_Geometry.m_TractionLoss = 128;
						DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
					}
					//else {
					//	m_bGameStart = false;
					//DoEvent(this, PM_GAMEEND, NULL, NULL);
					//	gMotion->MoveHome();
					// gMotion->WaitResponse();
					//	nStep++;
					//}
					break;
				case 1:
					if (abs(m_TelemetryData.Speed - WatchdogValue) > 1) {
						DoEvent(this, PM_GAMESTART, NULL, NULL);
						gMotion->MoveIdle();
						gMotion->WaitResponse();
						nStep = 0;
					}
					break;
			}
		}
		Sleep(10);
	}
	m_bExitGame = true;
	return TRUE;
}
*/

void CALLBACK CPluginFSX::DispatchProcedure(SIMCONNECT_RECV* pData, DWORD cbData, void *pContext)
{
	HRESULT hr;

	switch (pData->dwID){
		case SIMCONNECT_RECV_ID_EVENT:
		{
			SIMCONNECT_RECV_EVENT *evt = (SIMCONNECT_RECV_EVENT*)pData;

			switch (evt->uEventID){
				case EVENT_SIM_START:
					m_bConnectFSX = true;
					hr = _SimConnect_RequestDataOnSimObjectType(m_hSimConnect, REQUEST_1, DEFINITION_1, 0, SIMCONNECT_SIMOBJECT_TYPE_USER);
					break;

				default:
					break;
			}
			break;
		}

		case SIMCONNECT_RECV_ID_SIMOBJECT_DATA_BYTYPE:
		{
			SIMCONNECT_RECV_SIMOBJECT_DATA_BYTYPE *pObjData = (SIMCONNECT_RECV_SIMOBJECT_DATA_BYTYPE*)pData;

			switch (pObjData->dwRequestID) {
				case REQUEST_1:
				{
					DWORD ObjectID = pObjData->dwObjectID;
					sTelemetryData *pS = (sTelemetryData*)&pObjData->dwData;
					m_TelemetryData.Speed = pS->Speed;
					m_TelemetryData.AccelerationBody[0] = pS->AccelerationBody[0];
					m_TelemetryData.AccelerationBody[1] = pS->AccelerationBody[1];
					m_TelemetryData.AccelerationBody[2] = pS->AccelerationBody[2];
					m_TelemetryData.PlaneLatitude = pS->PlaneLatitude;
					m_TelemetryData.PlaneLongitude = pS->PlaneLongitude;
					m_TelemetryData.PlaneAltitude = pS->PlaneAltitude;
					m_TelemetryData.PlanePitch = pS->PlanePitch;
					m_TelemetryData.PlaneRoll = pS->PlaneRoll;
					m_TelemetryData.EnginRPM = pS->EnginRPM;
					m_TelemetryData.PlaneOnGround = pS->PlaneOnGround;
					m_TelemetryData.WindVelocityX = pS->WindVelocityX;
					m_TelemetryData.WindVelocityY = pS->WindVelocityY;
					m_TelemetryData.WindVelocityZ = pS->WindVelocityZ;

					//TRACE(_T("\n%f %f %f"), pS->WindVelocityX, pS->WindVelocityY, pS->WindVelocityZ);
					hr = _SimConnect_RequestDataOnSimObjectType(m_hSimConnect, REQUEST_1, DEFINITION_1, 0, SIMCONNECT_SIMOBJECT_TYPE_USER);
					break;
				}

				default:
					break;
			}
			break;
		}


		case SIMCONNECT_RECV_ID_QUIT:
			m_bConnectFSX = false;
			break;

		default:
			//printf("\nReceived:%d", pData->dwID);
			break;
	}
}

// no use callback
unsigned int CPluginFSX::ThreadFunction()
{
	if (m_hSimConnectDll == NULL) return TRUE;
	SIMCONNECT_RECV* pData;
	DWORD cbData;
	HRESULT hr;
	int nStep = 0;
	double WatchdogValue = -1000;
	double WindVelocity;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		if (m_bConnectFSX == true || ConnectToGame()) {
			hr = _SimConnect_GetNextDispatch(m_hSimConnect, &pData, &cbData);

			if (SUCCEEDED(hr)) DispatchProcedure(pData, cbData,NULL);

			//_SimConnect_CallDispatch(m_hSimConnect, DispatchProcedure, NULL);
			switch (nStep) {
			case 0:
				WindVelocity = m_TelemetryData.WindVelocityX + m_TelemetryData.WindVelocityY + m_TelemetryData.WindVelocityZ;
				//TRACE(_T("%f\n"), WindVelocity);
				//if (WindVelocity != WatchdogValue) {
					_TimerReset(m_Timer);
					WatchdogValue = WindVelocity;
				//}
				if (_GetTimer(m_Timer) < gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) 
				{
					m_Geometry.m_Speed = m_TelemetryData.Speed;
					m_Geometry.m_EnginRPM = m_TelemetryData.EnginRPM;

					m_Geometry.m_Roll = m_MotionFilter.Do_LowPassFilter(0, -m_TelemetryData.PlaneRoll) + 128;//
					if (m_TelemetryData.PlaneOnGround == 1.0) //이륙전일 떄
						m_Geometry.m_Pitch = m_MotionFilter.Do_LowPassFilter(1, m_TelemetryData.PlanePitch * 1.4 - m_TelemetryData.AccelerationBody[2] * 5) + 128;//90도 일때 최대각도가 되도록 90 * 1.4 = 128
					else //이륙후
						m_Geometry.m_Pitch = m_MotionFilter.Do_LowPassFilter(1, m_TelemetryData.PlanePitch * 1.4 + m_TelemetryData.AccelerationBody[2] * 5) + 128;//90도 일때 최대각도가 되도록 90 * 1.4 = 128
					m_Geometry.m_Pitch = m_MotionFilter.Do_LowPassFilter(1, m_TelemetryData.AccelerationBody[1]) + 128;//90도 일때 최대각도가 되도록 90 * 1.4 = 128
																													   //m_Geometry.m_Heave = m_MotionFilter.Do_LowPassFilter(2, -m_TelemetryData.AccelerationBody[2] * 5) + m_MotionFilter.Do_HighPassFilter(2, -m_TelemetryData.AccelerationBody[2] * 10000) + 128;
					m_Geometry.m_Heave = m_MotionFilter.Do_LowPassFilter(2, -m_TelemetryData.AccelerationBody[2] * 5) + 128;

					//engin vibration
					if (m_TelemetryData.PlaneOnGround == 1.0 && m_TelemetryData.EnginRPM > 0) {
						if (_GetTimer(m_VibrationTimer) > (36000 / m_TelemetryData.EnginRPM)) {
							_TimerReset(m_VibrationTimer);
							if (m_bEffectVibration == false) {
								double delta = (5 * (m_MotionFilter.m_HighPassFilterLimitScale[2] / 100.0)) * (1000.0 / m_TelemetryData.EnginRPM) * (m_MotionFilter.m_HighPassFilterScale[2] / 100.0) * fabs((gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing + 10.0) / 10.0);
								if (delta == 0) delta = 1;
								if (m_Geometry.m_Heave >= (255 - delta)) m_Geometry.m_Heave = 255 - delta;
								else if (m_Geometry.m_Heave < (delta / 2)) m_Geometry.m_Heave = delta / 2;
								m_VibrationDelta = delta * ((rand() % 2) ? 1 : -1);
							}
							else {
								m_VibrationDelta = 0;
							}
							m_bEffectVibration = !m_bEffectVibration;
						}
						m_Geometry.m_Heave += m_VibrationDelta;
					}
					else {
						m_VibrationDelta = 0;
						_TimerReset(m_VibrationTimer);
					}

					m_Geometry.m_TractionLoss = 128;
					DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
				}
				else {
					m_bGameStart = false;
					DoEvent(this, PM_GAMEEND, NULL, NULL);
					gMotion->MoveHome();
					gMotion->WaitResponse();
					nStep++;
				}
				break;
			case 1:
				WindVelocity = m_TelemetryData.WindVelocityX + m_TelemetryData.WindVelocityY + m_TelemetryData.WindVelocityZ;
				if (WindVelocity != WatchdogValue) {
					DoEvent(this, PM_GAMESTART, NULL, NULL);
					gMotion->MoveIdle();
					gMotion->WaitResponse();
					nStep = 0;
				}
				break;
			}
		}
		Sleep(10);
	}
	m_bConnectGameServer = false;
	m_bExitGame = true;
	return TRUE;
}

/*
	
	typedef HRESULT (__stdcall *t_SimConnect_Open)(HANDLE * phSimConnect, LPCSTR szName, HWND hWnd, DWORD UserEventWin32, HANDLE hEventHandle, DWORD ConfigIndex);	
	typedef HRESULT (__stdcall *t_SimConnect_Close)(HANDLE hSimConnect);	
	typedef HRESULT (__stdcall *t_SimConnect_SubscribeToSystemEvent)(HANDLE hSimConnect, SIMCONNECT_CLIENT_EVENT_ID EventID, const char * SystemEventName);	
	typedef HRESULT (__stdcall *t_SimConnect_CallDispatch)(HANDLE hSimConnect, DispatchProc pfcnDispatch, void * pContext);	
	typedef HRESULT (__stdcall *t_SimConnect_AddToDataDefinition)(HANDLE hSimConnect, SIMCONNECT_DATA_DEFINITION_ID DefineID, const char * DatumName, const char * UnitsName, SIMCONNECT_DATATYPE DatumType = SIMCONNECT_DATATYPE_FLOAT64, float fEpsilon = 0, DWORD DatumID = SIMCONNECT_UNUSED);
	typedef HRESULT (__stdcall *t_SimConnect_RequestDataOnSimObjectType)(HANDLE hSimConnect, SIMCONNECT_DATA_REQUEST_ID RequestID, SIMCONNECT_DATA_DEFINITION_ID DefineID, DWORD dwRadiusMeters, SIMCONNECT_SIMOBJECT_TYPE type);
	typedef HRESULT (__stdcall *t_SimConnect_GetNextDispatch)(HANDLE hSimConnect, SIMCONNECT_RECV ** ppData, DWORD * pcbData);

	hSimConnectDll = LoadLibrary("SimConnect.dll");	
	if (m_hSimConnectDll)	{ 
		pSimConnect_Open = (t_SimConnect_Open)GetProcAddress(m_hSimConnectDll,"SimConnect_Open");	
		pSimConnect_Close = (t_SimConnect_Close)GetProcAddress(m_hSimConnectDll,"SimConnect_Close");	
		pSimConnect_SubscribeToSystemEvent = (t_SimConnect_SubscribeToSystemEvent)GetProcAddress(m_hSimConnectDll,"SimConnect_SubscribeToSystemEvent");	
		pSimConnect_CallDispatch = (t_SimConnect_CallDispatch)GetProcAddress(m_hSimConnectDll,"SimConnect_CallDispatch");	
		pSimConnect_AddToDataDefinition = (t_SimConnect_AddToDataDefinition)GetProcAddress(m_hSimConnectDll,"SimConnect_AddToDataDefinition");
		pSimConnect_RequestDataOnSimObjectType = (t_SimConnect_RequestDataOnSimObjectType)GetProcAddress(m_hSimConnectDll,"SimConnect_RequestDataOnSimObjectType");
		pSimConnect_GetNextDispatch = (t_SimConnect_GetNextDispatch)GetProcAddress(m_hSimConnectDll,"SimConnect_GetNextDispatch");
			
		FreeLibrary(m_hSimConnectDll);	
		
	*/