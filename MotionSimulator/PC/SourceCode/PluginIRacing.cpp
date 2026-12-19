#include "stdafx.h"
#include "PluginIRacing.h"


CPluginIRacing::CPluginIRacing()
{
	m_GameName = _GAMENAME_IRACING;

	m_bConnectGameServer = false;

	m_TempTelemetryData = NULL;
	m_TelemetryDataLength = 0;

	m_hMapFile = NULL;
	m_mapFileBuffer = NULL;
	m_hDataValidEvent = NULL;

	m_pHeader = NULL;
	m_lastTickCount = INT_MAX;
	m_lastValidTime = 0;

	for (int Index = 0; Index < 6; Index++) {
		m_MotionFilter.m_HighPassFilterLimit[Index] = 15;
		m_MotionFilter.m_CollisionLevel[Index] = 200;
	}
	m_MotionFilter.m_TractionLossHomingSpeed = 0.8;
}


CPluginIRacing::~CPluginIRacing()
{
	if (m_hDataValidEvent) CloseHandle(m_hDataValidEvent);
	if (m_mapFileBuffer) UnmapViewOfFile(m_mapFileBuffer);
	if (m_hMapFile) CloseHandle(m_hMapFile);
}

bool CPluginIRacing::ConnectToGame()
{
	if (!m_hMapFile) {
		m_hMapFile = OpenFileMapping(FILE_MAP_READ, FALSE, _T("Local\\IRSDKMemMapFileName"));
	}
	if (m_hMapFile) {
		if (!m_mapFileBuffer) {
			m_mapFileBuffer = (char*)MapViewOfFile(m_hMapFile, FILE_MAP_READ, 0, 0, 0);
			m_pHeader = (irsdk_header *)m_mapFileBuffer;
		}
		if (m_mapFileBuffer) {
			if (!m_hDataValidEvent) {
				m_hDataValidEvent = OpenEvent(SYNCHRONIZE, false, _T("Local\\IRSDKDataValidEvent"));
			}
			if (m_hDataValidEvent) {
				m_bConnectGameServer = true;
				return true;
			}
		}
	}
	m_bConnectGameServer = false;
	return false;
}


unsigned int CPluginIRacing::ThreadFunction()
{
	int nStep = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		switch (nStep) {
			case 0:
				if (UpdateTelemetry()) {
					m_Geometry.m_Speed = m_TelemetryData.Speed;
					m_Geometry.m_EnginRPM = m_TelemetryData.RPM;

					//m_Geometry.m_Sway = m_MotionFilter.Do_LowPassFilter(_DOF_SWAY, m_TelemetryData.LatAccel * 4) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData.LatAccel * 2);
					m_Geometry.m_Sway = m_MotionFilter.Do_LowPassFilter(_DOF_SWAY, m_TelemetryData.LatAccel * 4) + m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData.LatAccel * 2);

					m_Geometry.m_SuspensionPitch = (((m_TelemetryData.LFshockDefl + m_TelemetryData.LRshockDefl) / 2.0) -
						((m_TelemetryData.RFshockDefl + m_TelemetryData.RRshockDefl) / 2.0));
					m_Geometry.m_SuspensionPitch = m_MotionFilter.Do_HighPassFilter(_DOF_SURGE, m_Geometry.m_SuspensionPitch * -10000 - 8);
					double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData.LongAccel * 5);
					m_Geometry.m_Surge = m_Geometry.m_SuspensionPitch + CollisionPitch + m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData.LongAccel * -10);

					// 경사 또는 비탈길의 느낌처리   + (m_TelemetryData->Pitch * _CONVERT_RAD_PITCH)
					m_Geometry.m_Roll = (m_TelemetryData.Roll * _CONVERT_RAD_ROLL_HALF);
					m_Geometry.m_Pitch =  (m_TelemetryData.Pitch * _CONVERT_RAD_PITCH);
					m_Geometry.m_Yaw = m_TelemetryData.Yaw * 10;

					m_TelemetryData.VertAccel -= (float)9.8;
					m_Geometry.m_Heave = m_MotionFilter.Do_HighPassFilter(_DOF_HEAVE, (((m_TelemetryData.LFshockDefl + m_TelemetryData.RFshockDefl
						+ m_TelemetryData.LRshockDefl + m_TelemetryData.RRshockDefl) / 4 - 0.00594) * 20000.0)) +
						m_MotionFilter.Do_LowPassFilter(_DOF_HEAVE, m_TelemetryData.VertAccel * 2) + m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_TelemetryData.VertAccel * 2);

					// tacking loss 처리
					m_Geometry.m_TractionLoss = m_MotionFilter.Do_TractionLossFilterYaw(m_TelemetryData.YawRate);
					DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
				}
				else {
					_TimerReset(m_Timer);
					nStep++;
				}
				break;
			case 1:
				if (_GetTimer(m_Timer) > gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
					/*
					m_Geometry.m_Pitch = 128;
					m_Geometry.m_Roll = 128;
					m_Geometry.m_Yaw = 128;
					m_Geometry.m_Surge = 128;
					m_Geometry.m_Sway = 128;
					m_Geometry.m_Heave = 0;
					DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)&m_TelemetryData, NULL);
					*/
					m_bGameStart = false;
					DoEvent(this, PM_GAMEEND, NULL, NULL);
					gMotion->MoveHome();
					gMotion->WaitResponse();
					nStep++;
				}
				else {
					if (UpdateTelemetry()) nStep = 0;
				}
				break;
			case 2:
				if (UpdateTelemetry()) {
					DoEvent(this, PM_GAMESTART, NULL, NULL);
					gMotion->MoveIdle();
					gMotion->WaitResponse();
					nStep = 0;
				}
				break;
		}
		Sleep(1);
	}

	if (m_hDataValidEvent) CloseHandle(m_hDataValidEvent);
	if (m_mapFileBuffer) UnmapViewOfFile(m_mapFileBuffer);
	if (m_hMapFile) CloseHandle(m_hMapFile);

	m_hMapFile = NULL;
	m_mapFileBuffer = NULL;
	m_hDataValidEvent = NULL;

	m_bConnectGameServer = false;
	m_bExitGame = true;
	return TRUE;
}

bool CPluginIRacing::UpdateTelemetryIndexInfo()
{
	int Offset;
	if ((Offset = irsdk_varNameToOffset("CamCameraNumber")) >= 0) m_TelemetryDataIndexInfo[0] = Offset;
	if ((Offset = irsdk_varNameToOffset("CamCarIdx")) >= 0) m_TelemetryDataIndexInfo[1] = Offset;
	if ((Offset = irsdk_varNameToOffset("CamGroupNumber")) >= 0) m_TelemetryDataIndexInfo[2] = Offset;
	if ((Offset = irsdk_varNameToOffset("RaceLaps")) >= 0) m_TelemetryDataIndexInfo[3] = Offset;
	if ((Offset = irsdk_varNameToOffset("ReplayFrameNum")) >= 0) m_TelemetryDataIndexInfo[4] = Offset;
	if ((Offset = irsdk_varNameToOffset("ReplayFrameNumEnd")) >= 0) m_TelemetryDataIndexInfo[5] = Offset;
	if ((Offset = irsdk_varNameToOffset("ReplayPlaySpeed")) >= 0) m_TelemetryDataIndexInfo[6] = Offset;
	if ((Offset = irsdk_varNameToOffset("ReplaySessionNum")) >= 0) m_TelemetryDataIndexInfo[7] = Offset;
	if ((Offset = irsdk_varNameToOffset("Gear")) >= 0) m_TelemetryDataIndexInfo[8] = Offset;
	if ((Offset = irsdk_varNameToOffset("Lap")) >= 0) m_TelemetryDataIndexInfo[9] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapBestLap")) >= 0) m_TelemetryDataIndexInfo[10] = Offset;
	if ((Offset = irsdk_varNameToOffset("SessionLapsRemain")) >= 0) m_TelemetryDataIndexInfo[11] = Offset;
	if ((Offset = irsdk_varNameToOffset("SessionNum")) >= 0) m_TelemetryDataIndexInfo[12] = Offset;
	if ((Offset = irsdk_varNameToOffset("SessionState")) >= 0) m_TelemetryDataIndexInfo[13] = Offset;
	if ((Offset = irsdk_varNameToOffset("SessionUniqueID")) >= 0) m_TelemetryDataIndexInfo[14] = Offset;

	if ((Offset = irsdk_varNameToOffset("Brake")) >= 0) m_TelemetryDataIndexInfo[15] = Offset;
	if ((Offset = irsdk_varNameToOffset("Clutch")) >= 0) m_TelemetryDataIndexInfo[16] = Offset;
	if ((Offset = irsdk_varNameToOffset("FuelLevel")) >= 0) m_TelemetryDataIndexInfo[17] = Offset;
	if ((Offset = irsdk_varNameToOffset("FuelLevelPct")) >= 0) m_TelemetryDataIndexInfo[18] = Offset;
	if ((Offset = irsdk_varNameToOffset("FuelPress")) >= 0) m_TelemetryDataIndexInfo[19] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapBestLapTime")) >= 0) m_TelemetryDataIndexInfo[20] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapCurrentLapTime")) >= 0) m_TelemetryDataIndexInfo[21] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToBestLap")) >= 0) m_TelemetryDataIndexInfo[22] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToBestLap_DD")) >= 0) m_TelemetryDataIndexInfo[23] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToOptimalLap")) >= 0) m_TelemetryDataIndexInfo[24] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToOptimalLap_DD")) >= 0) m_TelemetryDataIndexInfo[25] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToSessionBestLap")) >= 0) m_TelemetryDataIndexInfo[26] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToSessionBestLap_DD")) >= 0) m_TelemetryDataIndexInfo[27] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToSessionOptimalLap")) >= 0) m_TelemetryDataIndexInfo[28] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToSessionOptimalLap_DD")) >= 0) m_TelemetryDataIndexInfo[29] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDist")) >= 0) m_TelemetryDataIndexInfo[30] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDistPct")) >= 0) m_TelemetryDataIndexInfo[31] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapLastLapTime")) >= 0) m_TelemetryDataIndexInfo[32] = Offset;
	if ((Offset = irsdk_varNameToOffset("LatAccel")) >= 0) m_TelemetryDataIndexInfo[33] = Offset;
	if ((Offset = irsdk_varNameToOffset("LFshockDefl")) >= 0) m_TelemetryDataIndexInfo[34] = Offset;
	if ((Offset = irsdk_varNameToOffset("LongAccel")) >= 0) m_TelemetryDataIndexInfo[35] = Offset;
	if ((Offset = irsdk_varNameToOffset("LRshockDefl")) >= 0) m_TelemetryDataIndexInfo[36] = Offset;
	if ((Offset = irsdk_varNameToOffset("ManifoldPress")) >= 0) m_TelemetryDataIndexInfo[37] = Offset;
	if ((Offset = irsdk_varNameToOffset("OilLevel")) >= 0) m_TelemetryDataIndexInfo[38] = Offset;
	if ((Offset = irsdk_varNameToOffset("OilPress")) >= 0) m_TelemetryDataIndexInfo[39] = Offset;
	if ((Offset = irsdk_varNameToOffset("OilTemp")) >= 0) m_TelemetryDataIndexInfo[40] = Offset;
	if ((Offset = irsdk_varNameToOffset("Pitch")) >= 0) m_TelemetryDataIndexInfo[41] = Offset;
	if ((Offset = irsdk_varNameToOffset("PitchRate")) >= 0) m_TelemetryDataIndexInfo[42] = Offset;
	if ((Offset = irsdk_varNameToOffset("PitOptRepairLeft")) >= 0) m_TelemetryDataIndexInfo[43] = Offset;
	if ((Offset = irsdk_varNameToOffset("PitRepairLeft")) >= 0) m_TelemetryDataIndexInfo[44] = Offset;
	if ((Offset = irsdk_varNameToOffset("RFshockDefl")) >= 0) m_TelemetryDataIndexInfo[45] = Offset;
	if ((Offset = irsdk_varNameToOffset("Roll")) >= 0) m_TelemetryDataIndexInfo[46] = Offset;
	if ((Offset = irsdk_varNameToOffset("RollRate")) >= 0) m_TelemetryDataIndexInfo[47] = Offset;
	if ((Offset = irsdk_varNameToOffset("RPM")) >= 0) m_TelemetryDataIndexInfo[48] = Offset;
	if ((Offset = irsdk_varNameToOffset("RRshockDefl")) >= 0) m_TelemetryDataIndexInfo[49] = Offset;
	if ((Offset = irsdk_varNameToOffset("ShiftGrindRPM")) >= 0) m_TelemetryDataIndexInfo[50] = Offset;
	if ((Offset = irsdk_varNameToOffset("ShiftIndicatorPct")) >= 0) m_TelemetryDataIndexInfo[51] = Offset;
	if ((Offset = irsdk_varNameToOffset("ShiftPowerPct")) >= 0) m_TelemetryDataIndexInfo[52] = Offset;
	if ((Offset = irsdk_varNameToOffset("Speed")) >= 0) m_TelemetryDataIndexInfo[53] = Offset;
	if ((Offset = irsdk_varNameToOffset("SteeringWheelAngle")) >= 0) m_TelemetryDataIndexInfo[54] = Offset;
	if ((Offset = irsdk_varNameToOffset("SteeringWheelPctTorque")) >= 0) m_TelemetryDataIndexInfo[55] = Offset;
	if ((Offset = irsdk_varNameToOffset("SteeringWheelTorque")) >= 0) m_TelemetryDataIndexInfo[56] = Offset;
	if ((Offset = irsdk_varNameToOffset("Throttle")) >= 0) m_TelemetryDataIndexInfo[57] = Offset;
	if ((Offset = irsdk_varNameToOffset("VelocityX")) >= 0) m_TelemetryDataIndexInfo[58] = Offset;
	if ((Offset = irsdk_varNameToOffset("VelocityY")) >= 0) m_TelemetryDataIndexInfo[59] = Offset;
	if ((Offset = irsdk_varNameToOffset("VelocityZ")) >= 0) m_TelemetryDataIndexInfo[60] = Offset;
	if ((Offset = irsdk_varNameToOffset("VertAccel")) >= 0) m_TelemetryDataIndexInfo[61] = Offset;
	if ((Offset = irsdk_varNameToOffset("Voltage")) >= 0) m_TelemetryDataIndexInfo[62] = Offset;
	if ((Offset = irsdk_varNameToOffset("WaterLevel")) >= 0) m_TelemetryDataIndexInfo[63] = Offset;
	if ((Offset = irsdk_varNameToOffset("WaterTemp")) >= 0) m_TelemetryDataIndexInfo[64] = Offset;
	if ((Offset = irsdk_varNameToOffset("Yaw")) >= 0) m_TelemetryDataIndexInfo[65] = Offset;
	if ((Offset = irsdk_varNameToOffset("YawRate")) >= 0) m_TelemetryDataIndexInfo[66] = Offset;
	if ((Offset = irsdk_varNameToOffset("Alt")) >= 0) m_TelemetryDataIndexInfo[67] = Offset;
	if ((Offset = irsdk_varNameToOffset("LFpressure")) >= 0) m_TelemetryDataIndexInfo[68] = Offset;
	if ((Offset = irsdk_varNameToOffset("LFrideHeight")) >= 0) m_TelemetryDataIndexInfo[69] = Offset;
	if ((Offset = irsdk_varNameToOffset("LFspeed")) >= 0) m_TelemetryDataIndexInfo[70] = Offset;
	if ((Offset = irsdk_varNameToOffset("LFtempL")) >= 0) m_TelemetryDataIndexInfo[71] = Offset;
	if ((Offset = irsdk_varNameToOffset("LFtempM")) >= 0) m_TelemetryDataIndexInfo[72] = Offset;
	if ((Offset = irsdk_varNameToOffset("LFtempR")) >= 0) m_TelemetryDataIndexInfo[73] = Offset;
	if ((Offset = irsdk_varNameToOffset("LRpressure")) >= 0) m_TelemetryDataIndexInfo[74] = Offset;
	if ((Offset = irsdk_varNameToOffset("LRrideHeight")) >= 0) m_TelemetryDataIndexInfo[75] = Offset;
	if ((Offset = irsdk_varNameToOffset("LRspeed")) >= 0) m_TelemetryDataIndexInfo[76] = Offset;
	if ((Offset = irsdk_varNameToOffset("LRtempL")) >= 0) m_TelemetryDataIndexInfo[77] = Offset;
	if ((Offset = irsdk_varNameToOffset("LRtempM")) >= 0) m_TelemetryDataIndexInfo[78] = Offset;
	if ((Offset = irsdk_varNameToOffset("LRtempR")) >= 0) m_TelemetryDataIndexInfo[79] = Offset;
	if ((Offset = irsdk_varNameToOffset("RFpressure")) >= 0) m_TelemetryDataIndexInfo[80] = Offset;
	if ((Offset = irsdk_varNameToOffset("RFrideHeight")) >= 0) m_TelemetryDataIndexInfo[81] = Offset;
	if ((Offset = irsdk_varNameToOffset("RFspeed")) >= 0) m_TelemetryDataIndexInfo[82] = Offset;
	if ((Offset = irsdk_varNameToOffset("RFtempL")) >= 0) m_TelemetryDataIndexInfo[83] = Offset;
	if ((Offset = irsdk_varNameToOffset("RFtempM")) >= 0) m_TelemetryDataIndexInfo[84] = Offset;
	if ((Offset = irsdk_varNameToOffset("RFtempR")) >= 0) m_TelemetryDataIndexInfo[85] = Offset;
	if ((Offset = irsdk_varNameToOffset("RRpressure")) >= 0) m_TelemetryDataIndexInfo[86] = Offset;
	if ((Offset = irsdk_varNameToOffset("RRrideHeight")) >= 0) m_TelemetryDataIndexInfo[87] = Offset;
	if ((Offset = irsdk_varNameToOffset("RRspeed")) >= 0) m_TelemetryDataIndexInfo[88] = Offset;
	if ((Offset = irsdk_varNameToOffset("RRtempL")) >= 0) m_TelemetryDataIndexInfo[89] = Offset;
	if ((Offset = irsdk_varNameToOffset("RRtempM")) >= 0) m_TelemetryDataIndexInfo[90] = Offset;
	if ((Offset = irsdk_varNameToOffset("RRtempR")) >= 0) m_TelemetryDataIndexInfo[91] = Offset;

	if ((Offset = irsdk_varNameToOffset("ReplaySessionTime")) >= 0) m_TelemetryDataIndexInfo[92] = Offset;
	if ((Offset = irsdk_varNameToOffset("SessionTime")) >= 0) m_TelemetryDataIndexInfo[93] = Offset;
	if ((Offset = irsdk_varNameToOffset("SessionTimeRemain")) >= 0) m_TelemetryDataIndexInfo[94] = Offset;
	if ((Offset = irsdk_varNameToOffset("Lat")) >= 0) m_TelemetryDataIndexInfo[95] = Offset;
	if ((Offset = irsdk_varNameToOffset("Lon")) >= 0) m_TelemetryDataIndexInfo[96] = Offset;

	if ((Offset = irsdk_varNameToOffset("IsInGarage")) >= 0) m_TelemetryDataIndexInfo[97] = Offset;
	if ((Offset = irsdk_varNameToOffset("IsReplayPlaying")) >= 0) m_TelemetryDataIndexInfo[98] = Offset;
	if ((Offset = irsdk_varNameToOffset("ReplayPlaySlowMotion")) >= 0) m_TelemetryDataIndexInfo[99] = Offset;
	if ((Offset = irsdk_varNameToOffset("DriverMarker")) >= 0) m_TelemetryDataIndexInfo[100] = Offset;
	if ((Offset = irsdk_varNameToOffset("IsOnTrack")) >= 0) m_TelemetryDataIndexInfo[101] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToOptimalLap_OK")) >= 0) m_TelemetryDataIndexInfo[102] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToSessionBestLap_OK")) >= 0) m_TelemetryDataIndexInfo[103] = Offset;
	if ((Offset = irsdk_varNameToOffset("LapDeltaToSessionOptimalLap_OK")) >= 0) m_TelemetryDataIndexInfo[104] = Offset;
	if ((Offset = irsdk_varNameToOffset("OnPitRoad")) >= 0) m_TelemetryDataIndexInfo[105] = Offset;

	return true;
}

bool CPluginIRacing::UpdateTelemetry()
{
	bool result = irsdk_waitForDataReady(100, m_TempTelemetryData);

	if (result) {
		const irsdk_header *header = irsdk_getHeader();

		if (!m_TempTelemetryData || m_TelemetryDataLength != header->bufLen) {
			if (m_TempTelemetryData) delete[] m_TempTelemetryData;

			m_TelemetryDataLength = header->bufLen;
			m_TempTelemetryData = new char[m_TelemetryDataLength];

			result = irsdk_waitForDataReady(100, m_TempTelemetryData);
			//if (result) UpdateTelemetryIndexInfo();
		}
		if (result) {
			int Offset;
			if ((Offset = irsdk_varNameToOffset("Gear")) >= 0) m_TelemetryData.Gear = *((int *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("Lap")) >= 0) m_TelemetryData.Lap = *((int *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("SessionState")) >= 0) m_TelemetryData.SessionState = *((int *)(m_TempTelemetryData + Offset));

			if ((Offset = irsdk_varNameToOffset("LatAccel")) >= 0) m_TelemetryData.LatAccel = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("LongAccel")) >= 0) m_TelemetryData.LongAccel = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("Pitch")) >= 0) m_TelemetryData.Pitch = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("PitchRate")) >= 0) m_TelemetryData.PitchRate = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("Roll")) >= 0) m_TelemetryData.Roll = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("RollRate")) >= 0) m_TelemetryData.RollRate = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("RPM")) >= 0) m_TelemetryData.RPM = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("Speed")) >= 0) m_TelemetryData.Speed = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("VertAccel")) >= 0) m_TelemetryData.VertAccel = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("Yaw")) >= 0) m_TelemetryData.Yaw = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("YawRate")) >= 0) m_TelemetryData.YawRate = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("LFshockDefl")) >= 0) m_TelemetryData.LFshockDefl = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("LRshockDefl")) >= 0) m_TelemetryData.LRshockDefl = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("RFshockDefl")) >= 0) m_TelemetryData.RFshockDefl = *((float *)(m_TempTelemetryData + Offset));
			if ((Offset = irsdk_varNameToOffset("RRshockDefl")) >= 0) m_TelemetryData.RRshockDefl = *((float *)(m_TempTelemetryData + Offset));

			if ((Offset = irsdk_varNameToOffset("SessionTime")) >= 0) m_TelemetryData.SessionTime = *((double *)(m_TempTelemetryData + Offset));
			return true;
		}
	}
	return false;
}


bool CPluginIRacing::irsdk_getNewData(char *data)
{
	if (m_bConnectGameServer || ConnectToGame())
	{
		_ASSERTE(NULL != m_pHeader);

		// if sim is not active, then no new data
		if (!(m_pHeader->status & irsdk_stConnected))
		{
			m_lastTickCount = INT_MAX;
			return false;
		}

		int latest = 0;
		for (int i = 1; i< m_pHeader->numBuf; i++)
			if (m_pHeader->varBuf[latest].tickCount < m_pHeader->varBuf[i].tickCount) latest = i;

		// if newer than last recieved, than report new data
		if (m_lastTickCount < m_pHeader->varBuf[latest].tickCount)
		{
			// if asked to retrieve the data
			if (data)
			{
				// try twice to get the data out
				for (int count = 0; count < 2; count++)
				{
					int curTickCount = m_pHeader->varBuf[latest].tickCount;
					memcpy(data, m_mapFileBuffer + m_pHeader->varBuf[latest].bufOffset, m_pHeader->bufLen);
					if (curTickCount == m_pHeader->varBuf[latest].tickCount)
					{
						m_lastTickCount = curTickCount;
						m_lastValidTime = time(NULL);
						return true;
					}
				}
				// if here, the data changed out from under us.
				return false;
			}
			else
			{
				m_lastTickCount = m_pHeader->varBuf[latest].tickCount;
				m_lastValidTime = time(NULL);
				return true;
			}
		}
		// if older than last recieved, than reset, we probably disconnected
		else if (m_lastTickCount >  m_pHeader->varBuf[latest].tickCount)
		{
			m_lastTickCount = m_pHeader->varBuf[latest].tickCount;
			return false;
		}
		// else the same, and nothing changed this tick
	}

	return false;
}

bool CPluginIRacing::irsdk_waitForDataReady(int timeOut, char *data)
{
	_ASSERTE(timeOut >= 0);

	if (m_bConnectGameServer || ConnectToGame())
	{
		// just to be sure, check before we sleep
		if (irsdk_getNewData(data)) return true;

		// sleep till signaled
		WaitForSingleObject(m_hDataValidEvent, timeOut);

		// we woke up, so check for data
		if (irsdk_getNewData(data)) return true;
		else
			return false;
	}

	// sleep if error
	if (timeOut > 0) Sleep(timeOut);

	return false;
}

bool CPluginIRacing::irsdk_isConnected()
{
	if (m_bConnectGameServer)
	{
		int elapsed = (int)difftime(time(NULL), m_lastValidTime);
		return (m_pHeader->status & irsdk_stConnected) > 0 && elapsed < 30;//30second
	}

	return false;
}


const CPluginIRacing::irsdk_header *CPluginIRacing::irsdk_getHeader()
{
	if (m_bConnectGameServer)
	{
		return m_pHeader;
	}

	return NULL;
}

// direct access to the data buffer
// Warnign! This buffer is volitile so read it out fast!
// Use the cached copy from irsdk_waitForDataReady() or irsdk_getNewData() instead
const char *CPluginIRacing::irsdk_getData(int index)
{
	if (m_bConnectGameServer)
	{
		return m_mapFileBuffer + m_pHeader->varBuf[index].bufOffset;
	}

	return NULL;
}

const char *CPluginIRacing::irsdk_getSessionInfoStr()
{
	if (m_bConnectGameServer)
	{
		return m_mapFileBuffer + m_pHeader->sessionInfoOffset;
	}
	return NULL;
}

const CPluginIRacing::irsdk_varHeader *CPluginIRacing::irsdk_getVarHeaderPtr()
{
	if (m_bConnectGameServer)
	{
		return ((irsdk_varHeader*)(m_mapFileBuffer + m_pHeader->varHeaderOffset));
	}
	return NULL;
}

const CPluginIRacing::irsdk_varHeader *CPluginIRacing::irsdk_getVarHeaderEntry(int index)
{
	if (m_bConnectGameServer)
	{
		if (index >= 0 && index < m_pHeader->numVars)
		{
			return &((irsdk_varHeader*)(m_mapFileBuffer + m_pHeader->varHeaderOffset))[index];
		}
	}
	return NULL;
}

// Note: this is a linear search, so cache the results
int CPluginIRacing::irsdk_varNameToIndex(const char *name)
{
	const irsdk_varHeader *pVar;

	if (name)
	{
		for (int index = 0; index < m_pHeader->numVars; index++)
		{
			pVar = irsdk_getVarHeaderEntry(index);
			if (pVar && 0 == strncmp(name, pVar->name, IRSDK_MAX_STRING))
			{
				return index;
			}
		}
	}

	return -1;
}

int CPluginIRacing::irsdk_varNameToOffset(const char *name)
{
	const irsdk_varHeader *pVar;

	if (name)
	{
		for (int index = 0; index < m_pHeader->numVars; index++)
		{
			pVar = irsdk_getVarHeaderEntry(index);
			if (pVar && 0 == strncmp(name, pVar->name, IRSDK_MAX_STRING))
			{
				return pVar->offset;
			}
		}
	}

	return -1;
}

