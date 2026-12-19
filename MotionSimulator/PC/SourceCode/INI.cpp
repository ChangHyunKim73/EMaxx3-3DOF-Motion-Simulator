#include "stdafx.h"
#include "INI.h"
#include "TwoWiggleDlg.h"

CINI::CINI()
{
	WCHAR tPath[512];
	GetCurrentDirectory(512,tPath);
	m_strPath = tPath;
	m_strLanguage = _T("english");

	m_Version = _INI_VERSION;
	m_MotionProfileVersion = _MOTION_PROFILE_VERSION;

	m_strHardwareManagerPassword = _T("SUPER1234");
	m_strMasterPassword = _T("MASTER");
	m_strEngineerPassword = _T("ENG");
	m_nCurrentPasswordLevel = 0;

	m_bExerciseMode = false;

	m_GameType = CPluginGame::_GAMENAME_PROJECTCARS;
	m_PlayMode = 1;//standard

	int Index, iAxis, iDOF;

	for (Index = 0; Index < 3; Index++) {// Soft  / Normal  / Hard Extreme
		m_GameData[Index].P[0] = 2.0;
		m_GameData[Index].P[1] = 1.0;
		m_GameData[Index].I[0] = m_GameData[Index].I[1] = 0.1;
		m_GameData[Index].D[0] = m_GameData[Index].D[1] = 0.0;
		m_GameData[Index].PowerLimit = 70;

		m_GameData[Index].bIndividualPID		= false;
		m_GameData[Index].VibrationRateInIdle	= 0;
		m_GameData[Index].VibrationRateInRacing	= 0;
		m_GameData[Index].DetectStanbyTime = 1000;

		for (iAxis = 0; iAxis < 3; iAxis++) {
			m_GameData[Index].Axis[iAxis].P[0] = 2.0;
			m_GameData[Index].Axis[iAxis].P[1] = 1.0;
			m_GameData[Index].Axis[iAxis].I[0] = m_GameData[Index].Axis[iAxis].I[1] = 0.1;
			m_GameData[Index].Axis[iAxis].D[0] = m_GameData[Index].Axis[iAxis].D[1] = 0;
			m_GameData[Index].Axis[iAxis].PowerLimit = 70;
			m_GameData[Index].Axis[iAxis].NegativeLimit = 0;
			m_GameData[Index].Axis[iAxis].PositiveLimit = 255;
			m_GameData[Index].Axis[iAxis].LowPassFilterRatio = 0;
			m_GameData[Index].Axis[iAxis].MotorDirection = 1;	
		}
		for (iDOF = 0; iDOF < 6; iDOF++) {
			m_GameData[Index].DOF[iDOF].Scale = 100.0;
			m_GameData[Index].DOF[iDOF].Smooth = 0;
			m_GameData[Index].DOF[iDOF].HighForceEffectTime = 0;
			m_GameData[Index].DOF[iDOF].prevFilter = 0;
			m_GameData[Index].DOF[iDOF].Weight_Minus = 1.0;
			m_GameData[Index].DOF[iDOF].Weight_Plus = 1.0;
		}

		m_GameData[Index].MotionFilter.RoadSurfaceSensitivity = 100;
		m_GameData[Index].MotionFilter.RoadSurfaceSensitivityScale = 100;
		m_GameData[Index].MotionFilter.CollisionEffectScale = 100;
		m_GameData[Index].MotionFilter.CollisionEffectDuration = 200;//100msec

		m_GameData[Index].WindEffect.MaximumPower = 255;
		m_GameData[Index].WindEffect.MinimumPower = 0;
		m_GameData[Index].WindEffect.SpeedForMaximumPower = 150;
		m_GameData[Index].WindEffect.SpeedForMinimumPower = 0;
		m_GameData[Index].WindEffect.Reserved_double1 = 0;
		m_GameData[Index].WindEffect.Reserved_double2 = 0;
		m_GameData[Index].WindEffect.Reserved_int1 = 0;
		m_GameData[Index].WindEffect.Reserved_int2 = 0;
		m_GameData[Index].WindEffect.Reserved_long1 = 0;
		m_GameData[Index].WindEffect.Reserved_long2 = 0;
	}

	for (Index = CPluginGame::_GAMENAME_NONE; Index < CPluginGame::_GAMENAME_END; Index++) {
		m_GameProfile[Index].GameType = (CPluginGame::_GAME_NAME)Index;
	}
	m_GameProfile[CPluginGame::_GAMENAME_NONE].MotionProfileName = _T("none.mot");
	m_GameProfile[CPluginGame::_GAMENAME_PROJECTCARS].MotionProfileName = _T("ProjectCars.mot");
	m_GameProfile[CPluginGame::_GAMENAME_DIRTRALLY].MotionProfileName = _T("DirtRally.mot");
	m_GameProfile[CPluginGame::_GAMENAME_ASSETTOCORSA].MotionProfileName = _T("AssettoCorsa.mot");
	m_GameProfile[CPluginGame::_GAMENAME_NOLIMITS2].MotionProfileName = _T("NoLimits2.mot");
	m_GameProfile[CPluginGame::_GAMENAME_GRIDAUTOSPORT].MotionProfileName = _T("GridAutoSport.mot");
	m_GameProfile[CPluginGame::_GAMENAME_IRACING].MotionProfileName = _T("IRacing.mot");
	m_GameProfile[CPluginGame::_GAMENAME_FSX].MotionProfileName = _T("FSX.mot");
	m_GameProfile[CPluginGame::_GAMENAME_DIRT2].MotionProfileName = _T("Dirt2.mot");
	m_GameProfile[CPluginGame::_GAMENAME_PROJECTCARS2].MotionProfileName = _T("ProjectCars2.mot");
	m_GameProfile[CPluginGame::_GAMENAME_RFACTOR2].MotionProfileName = _T("rFactor2.mot");
	m_GameProfile[CPluginGame::_GAMENAME_GTA5].MotionProfileName = _T("GTA5.mot");
	m_GameProfile[CPluginGame::_GAMENAME_F1_2015].MotionProfileName = _T("F1_2015.mot");
	m_GameProfile[CPluginGame::_GAMENAME_DIRTRALLY2].MotionProfileName = _T("DirtRally2.mot");
	m_GameProfile[CPluginGame::_GAMENAME_FORZA_HORIZON4].MotionProfileName = _T("ForzaHorizon4.mot");
	m_GameProfile[CPluginGame::_GAMENAME_KARTKRAFT].MotionProfileName = _T("KartKraft.mot");
	m_GameProfile[CPluginGame::_GAMENAME_SIMTOOLS].MotionProfileName = _T("Simtools.mot");

	m_MotionSimulator.SimulatorType = CMotionBase::_MOTIONBASE_VMAXX3;
	m_MotionSimulator.CommPortNo = 1;
	m_MotionSimulator.Baudrate = 115200;
	m_MotionSimulator.pMotionBase = NULL;

	m_MotionSyncInfo.bHostMode = false;
	m_MotionSyncInfo.IPAddress = _T("127.0.0.1");
	m_MotionSyncInfo.PortNo = 5555;

	_SIMULATOR_SPEC_ROLL = 30.0;
	_SIMULATOR_SPEC_PITCH = 18.0;
	_SIMULATOR_SPEC_HEAVE = 120;

	m_GameCount = 0;//2020/03/06
}

CINI::~CINI()
{
}

bool CINI::Load(bool bLoadProfile)
{
	CString sSection,tmpbuf;
	if(Open(m_strPath + _T("\\default.ini"))){
		while(!EOF_Data()){
			sSection = GetSection();
			if (sSection == _T("MOTION_PROFILE")) {
				m_GameProfile[CPluginGame::_GAMENAME_PROJECTCARS].GameType = CPluginGame::_GAMENAME_PROJECTCARS;
				m_GameProfile[CPluginGame::_GAMENAME_PROJECTCARS].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_DIRTRALLY].GameType = CPluginGame::_GAMENAME_DIRTRALLY;
				m_GameProfile[CPluginGame::_GAMENAME_DIRTRALLY].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_ASSETTOCORSA].GameType = CPluginGame::_GAMENAME_ASSETTOCORSA;
				m_GameProfile[CPluginGame::_GAMENAME_ASSETTOCORSA].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_NOLIMITS2].GameType = CPluginGame::_GAMENAME_NOLIMITS2;
				m_GameProfile[CPluginGame::_GAMENAME_NOLIMITS2].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_GRIDAUTOSPORT].GameType = CPluginGame::_GAMENAME_GRIDAUTOSPORT;
				m_GameProfile[CPluginGame::_GAMENAME_GRIDAUTOSPORT].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_IRACING].GameType = CPluginGame::_GAMENAME_IRACING;
				m_GameProfile[CPluginGame::_GAMENAME_IRACING].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_FSX].GameType = CPluginGame::_GAMENAME_FSX;
				m_GameProfile[CPluginGame::_GAMENAME_FSX].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_DIRT2].GameType = CPluginGame::_GAMENAME_DIRT2;
				m_GameProfile[CPluginGame::_GAMENAME_DIRT2].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_PROJECTCARS2].GameType = CPluginGame::_GAMENAME_PROJECTCARS2;
				m_GameProfile[CPluginGame::_GAMENAME_PROJECTCARS2].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_RFACTOR2].GameType = CPluginGame::_GAMENAME_RFACTOR2;
				m_GameProfile[CPluginGame::_GAMENAME_RFACTOR2].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_GTA5].GameType = CPluginGame::_GAMENAME_GTA5;
				m_GameProfile[CPluginGame::_GAMENAME_GTA5].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_F1_2015].GameType = CPluginGame::_GAMENAME_F1_2015;
				m_GameProfile[CPluginGame::_GAMENAME_F1_2015].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_DIRTRALLY2].GameType = CPluginGame::_GAMENAME_DIRTRALLY2;
				m_GameProfile[CPluginGame::_GAMENAME_DIRTRALLY2].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_FORZA_HORIZON4].GameType = CPluginGame::_GAMENAME_FORZA_HORIZON4;
				m_GameProfile[CPluginGame::_GAMENAME_FORZA_HORIZON4].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_KARTKRAFT].GameType = CPluginGame::_GAMENAME_KARTKRAFT;
				m_GameProfile[CPluginGame::_GAMENAME_KARTKRAFT].MotionProfileName = GetData_String();
				m_GameProfile[CPluginGame::_GAMENAME_SIMTOOLS].GameType = CPluginGame::_GAMENAME_SIMTOOLS;
				m_GameProfile[CPluginGame::_GAMENAME_SIMTOOLS].MotionProfileName = GetData_String();
			}
			else if (sSection == _T("GAME")) {
				m_GameType = GetData_int();
				if (m_GameType <= CPluginGame::_GAMENAME_NONE || m_GameType >= CPluginGame::_GAMENAME_END) m_GameType = CPluginGame::_GAMENAME_PROJECTCARS;
				m_PlayMode = GetData_int();
				switch (m_GameType) {
				case CPluginGame::_GAMENAME_PROJECTCARS:
					gGame = &gGame_ProjectCars;
					break;
				case CPluginGame::_GAMENAME_DIRTRALLY:
					gGame = &gGame_DirtRally;
					break;
				case CPluginGame::_GAMENAME_ASSETTOCORSA:
					gGame = &gGame_AssettoCorsa;
					break;
				case CPluginGame::_GAMENAME_NOLIMITS2:
					gGame = &gGame_NoLimits2;
					break;
				case CPluginGame::_GAMENAME_GRIDAUTOSPORT:
					gGame = &gGame_GridAutoSport;
					break;
				case CPluginGame::_GAMENAME_IRACING:
					gGame = &gGame_IRacing;
					break;
				case CPluginGame::_GAMENAME_FSX:
					gGame = &gGame_FSX;
					break;
				case CPluginGame::_GAMENAME_DIRT2:
					gGame = &gGame_Dirt2;
					break;
				case CPluginGame::_GAMENAME_PROJECTCARS2:
					gGame = &gGame_ProjectCars2;
					break;
				case CPluginGame::_GAMENAME_RFACTOR2:
					gGame = &gGame_rFactor2;
					break;
				case CPluginGame::_GAMENAME_GTA5:
					gGame = &gGame_GTA5;
					break;
				case CPluginGame::_GAMENAME_F1_2015:
					gGame = &gGame_F12015;
					break;
				case CPluginGame::_GAMENAME_DIRTRALLY2:
					gGame = &gGame_DirtRally2;
					break;
				case CPluginGame::_GAMENAME_FORZA_HORIZON4:
					gGame = &gGame_ForzaHorizon4;
					break;
				case CPluginGame::_GAMENAME_KARTKRAFT:
					gGame = &gGame_KartKraft;
					break;
				case CPluginGame::_GAMENAME_SIMTOOLS:
					gGame = &gGame_SimTools;
					break;
				}
				
				if (m_PlayMode < 0 || m_PlayMode > 2) m_PlayMode = 1;
			}else if(sSection == _T("MOTION_SIMULATOR")){
				m_MotionSimulator.SimulatorType = GetData_int();
				m_MotionSimulator.CommPortNo = GetData_int();
				if (m_MotionSimulator.CommPortNo < 0) m_MotionSimulator.CommPortNo = 0;
				m_MotionSimulator.Baudrate = GetData_int();
				gMotion = &gMotion_Arduino;
				switch (m_MotionSimulator.SimulatorType) {
					case CMotionBase::_MOTIONBASE_VMAXX3:
						gMotion_Arduino.m_MotionBaseName = CMotionBase::_MOTIONBASE_VMAXX3;
						gMotion_Arduino.m_bFrontTwoAxes = false; 
						_SIMULATOR_SPEC_ROLL = 30.0;
						_SIMULATOR_SPEC_PITCH = 18.0;
						_SIMULATOR_SPEC_HEAVE = 120;
						break;
					case CMotionBase::_MOTIONBASE_EMAXX3:
						gMotion_Arduino.m_MotionBaseName = CMotionBase::_MOTIONBASE_EMAXX3;
						gMotion_Arduino.m_bFrontTwoAxes = true; 
						_SIMULATOR_SPEC_ROLL = 24.0;
						_SIMULATOR_SPEC_PITCH = 30.0;
						_SIMULATOR_SPEC_HEAVE = 110;
						break;
					case CMotionBase::_MOTIONBASE_EMAXX3_2:
						gMotion_Arduino.m_MotionBaseName = CMotionBase::_MOTIONBASE_EMAXX3_2;
						gMotion_Arduino.m_bFrontTwoAxes = false;
						gMotion_Arduino.m_bRollInverse = true;
						_SIMULATOR_SPEC_ROLL = 24.0;
						_SIMULATOR_SPEC_PITCH = 30.0;
						_SIMULATOR_SPEC_HEAVE = 110;
						break;
				}
				m_MotionSimulator.pMotionBase = gMotion;
				gMotion->InitialMotion();
			}else if (sSection == _T("MOTION_SYNC_INFO")) {
				m_MotionSyncInfo.bHostMode = GetData_int() ? true : false;
				m_MotionSyncInfo.IPAddress = GetData_String();
				m_MotionSyncInfo.PortNo = GetData_int();
			}
			else if (sSection == _T("SCRIPT")) {
				gScript[0].SetScriptFile(GetData_String());
				gScript[1].SetScriptFile(GetData_String());
				gScript[2].SetScriptFile(GetData_String());
				gScript[3].SetScriptFile(GetData_String());
			}else if(sSection == _T("GAME_COUNT")){
				m_GameCount = GetData_long();
			}else if(sSection == _T("VER")) m_Version = GetData_double();
		}
		Close();
	}else{
		Close();
		return false;
	}
	return bLoadProfile ? LoadMotionProfile() : true;
}


void CINI::Save(bool bSaveProfile)
{
	CString sSection,tmpbuf,tmpbuf2;	
	int Index;
	if(Open(m_strPath + _T("\\default.ini"),true)){
		WriteData(_T("//"));
		WriteData(_T("// TwoWigglePlayer MAEULSOFT Inc."));
		WriteData(_T("// INI DATA"));
		WriteData(_T("//"));
		WriteData(_T("VER:%0.1f"),_INI_VERSION);
		WriteData(_T("MOTION_SIMULATOR:%d,%d,%d"), gINI.m_MotionSimulator.SimulatorType, gINI.m_MotionSimulator.CommPortNo, gINI.m_MotionSimulator.Baudrate);
		WriteData(_T("MOTION_SYNC_INFO:%d,%s,%d"), m_MotionSyncInfo.bHostMode ? 1 : 0, m_MotionSyncInfo.IPAddress, m_MotionSyncInfo.PortNo);
		tmpbuf = _T("MOTION_PROFILE:");
		for (Index = CPluginGame::_GAMENAME_BEGIN; Index < CPluginGame::_GAMENAME_END; Index++) {
			tmpbuf2.Format(_T("%s,"), m_GameProfile[Index].MotionProfileName);
			tmpbuf += tmpbuf2;
		}
		WriteData(tmpbuf);
		WriteData(_T("GAME:%d,%d"),m_GameType,m_PlayMode);
		WriteData(_T("SCRIPT:%s,%s,%s,%s"), gScript[0].m_strScriptFileName, gScript[1].m_strScriptFileName, gScript[2].m_strScriptFileName, gScript[3].m_strScriptFileName);
		WriteData(_T("GAME_COUNT:%ld"), m_GameCount);
	}
	Close();
	if(bSaveProfile) SaveMotionProfile();
}


bool CINI::LoadMotionProfile(CString sFileName)
{
	CString sSection, tmpbuf,sFilePath;
	int Index, iAxis, iDOF;
	if (sFileName == _T("")) {
		for (Index = CPluginGame::_GAMENAME_BEGIN; Index < CPluginGame::_GAMENAME_END; Index++) {
			if (m_GameProfile[Index].GameType == m_GameType && m_GameType != CPluginGame::_GAMENAME_NONE) {
				sFilePath = m_strPath + _T("\\MotionProfile\\") + m_GameProfile[Index].MotionProfileName;
				break;
			}
		}
		if (Index == CPluginGame::_GAMENAME_END) {
			gMsgBox.MsgBox(_T("Load Motion Profile"), _T("Invaild Game Type!!!"));
			return false;
		}
	}
	else {
		sFilePath = m_strPath + _T("\\MotionProfile\\") + sFileName;
	}
	if (Open(sFilePath)) {
		while (!EOF_Data()) {
			sSection = GetSection();
			if (sSection == _T("GAME_DATA")) {
				for (Index = 0; Index < 3; Index++) {
					m_GameData[Index].P[0] = GetData_double();
					m_GameData[Index].I[0] = GetData_double();
					m_GameData[Index].D[0] = GetData_double();
					m_GameData[Index].P[1] = GetData_double();
					m_GameData[Index].I[1] = GetData_double();
					m_GameData[Index].D[1] = GetData_double();
					m_GameData[Index].PowerLimit = GetData_double();
					m_GameData[Index].bIndividualPID = GetData_int() ? true : false;
					m_GameData[Index].VibrationRateInIdle = (double)GetData_int();
					m_GameData[Index].VibrationRateInRacing = (double)GetData_int();
					m_GameData[Index].DetectStanbyTime = GetData_long();
				}
			}
			else if (sSection == _T("AXIS_DATA")) {
				for (Index = 0; Index < 3; Index++) {
					for (iAxis = 0; iAxis < 3; iAxis++) {
						m_GameData[Index].Axis[iAxis].P[0] = GetData_double();
						m_GameData[Index].Axis[iAxis].I[0] = GetData_double();
						m_GameData[Index].Axis[iAxis].D[0] = GetData_double();
						m_GameData[Index].Axis[iAxis].P[1] = GetData_double();
						m_GameData[Index].Axis[iAxis].I[1] = GetData_double();
						m_GameData[Index].Axis[iAxis].D[1] = GetData_double();
						m_GameData[Index].Axis[iAxis].PowerLimit = GetData_double();
						m_GameData[Index].Axis[iAxis].NegativeLimit = GetData_double();
						m_GameData[Index].Axis[iAxis].PositiveLimit = GetData_double();
						m_GameData[Index].Axis[iAxis].LowPassFilterRatio = GetData_double();
						m_GameData[Index].Axis[iAxis].MotorDirection = GetData_int();
					}
				}
			}
			else if (sSection == _T("DOF_DATA")) {
				for (Index = 0; Index < 3; Index++) {
					for (iDOF = 0; iDOF < 6; iDOF++) {
						m_GameData[Index].DOF[iDOF].Scale = GetData_double();
						m_GameData[Index].DOF[iDOF].Smooth = GetData_double();
						m_GameData[Index].DOF[iDOF].HighForceEffectTime = GetData_long();

						if (m_MotionProfileVersion > 1.0) {
							m_GameData[Index].DOF[iDOF].Weight_Minus = GetData_double();
							m_GameData[Index].DOF[iDOF].Weight_Plus = GetData_double();
						}
						else {
							m_GameData[Index].DOF[iDOF].Weight_Minus = 1.0;
							m_GameData[Index].DOF[iDOF].Weight_Plus = 1.0;
						}
					}
				}
			}
			else if (sSection == _T("MOTION_FILTER")) {
				for (Index = 0; Index < 3; Index++) {
					m_GameData[Index].MotionFilter.RoadSurfaceSensitivity = GetData_double();
					m_GameData[Index].MotionFilter.RoadSurfaceSensitivityScale = GetData_double();
					m_GameData[Index].MotionFilter.CollisionEffectScale = GetData_double();
					m_GameData[Index].MotionFilter.CollisionEffectDuration = GetData_long();
				}
			}
			else if (sSection == _T("WIND_EFFECT")) {
				for (Index = 0; Index < 3; Index++) {
					m_GameData[Index].WindEffect.MaximumPower = GetData_double();
					m_GameData[Index].WindEffect.MinimumPower = GetData_double();
					m_GameData[Index].WindEffect.SpeedForMaximumPower = GetData_double();
					m_GameData[Index].WindEffect.SpeedForMinimumPower = GetData_double();
					m_GameData[Index].WindEffect.Reserved_double1 = GetData_double();
					m_GameData[Index].WindEffect.Reserved_double2 = GetData_double();
					m_GameData[Index].WindEffect.Reserved_int1 = GetData_int();
					m_GameData[Index].WindEffect.Reserved_int2 = GetData_int();
					m_GameData[Index].WindEffect.Reserved_long1 = GetData_long();
					m_GameData[Index].WindEffect.Reserved_long2 = GetData_long();
				}
			}
			else if (sSection == _T("VER")) m_MotionProfileVersion = GetData_double();
		}
		Close();
	}
	else {
		Close();
		return false;
	}

	UpdateMotionProfile();

	return true;
}

void CINI::SaveMotionProfile(CString sFileName)
{
	CString sSection, tmpbuf, tmpbuf2,sFilePath;
	int Index, iAxis, iDOF;
	if (sFileName == _T("")) {
		for (Index = CPluginGame::_GAMENAME_BEGIN; Index < CPluginGame::_GAMENAME_END; Index++) {
			if (m_GameProfile[Index].GameType == m_GameType && m_GameType != CPluginGame::_GAMENAME_NONE) {
				sFilePath = m_strPath + _T("\\MotionProfile\\") + m_GameProfile[Index].MotionProfileName;
				break;
			}
		}
		if (Index == CPluginGame::_GAMENAME_END) {
			gMsgBox.MsgBox(_T("Save Motion Profile"), _T("Invaild Game Type!!!"));
			return;
		}
	}
	else {
		sFilePath = m_strPath + _T("\\MotionProfile\\") + sFileName;
	}
	if (Open(sFilePath, true)) {
		WriteData(_T("//"));
		WriteData(_T("// MAEULSOFT Inc."));
		WriteData(_T("// MOTION PROFILE"));
		WriteData(_T("//"));
		WriteData(_T("VER:%0.1f"), _MOTION_PROFILE_VERSION);
		WriteData(_T("GAME_DATA:%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%d,%d,%d,%lu,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%d,%d,%d,%lu,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%d,%d,%d,%lu"),
			m_GameData[0].P[0], m_GameData[0].I[0], m_GameData[0].D[0], m_GameData[0].P[1], m_GameData[0].I[1], m_GameData[0].D[1], m_GameData[0].PowerLimit,
			m_GameData[0].bIndividualPID ? 1 : 0, (int)m_GameData[0].VibrationRateInIdle,(int)m_GameData[0].VibrationRateInRacing, m_GameData[0].DetectStanbyTime,

			m_GameData[1].P[0], m_GameData[1].I[0], m_GameData[1].D[0], m_GameData[1].P[1], m_GameData[1].I[1], m_GameData[1].D[1], m_GameData[1].PowerLimit,
			m_GameData[1].bIndividualPID ? 1 : 0, (int)m_GameData[1].VibrationRateInIdle, (int)m_GameData[1].VibrationRateInRacing, m_GameData[1].DetectStanbyTime,

			m_GameData[2].P[0], m_GameData[2].I[0], m_GameData[2].D[0], m_GameData[2].P[1], m_GameData[2].I[1], m_GameData[2].D[1], m_GameData[2].PowerLimit,
			m_GameData[2].bIndividualPID ? 1 : 0, (int)m_GameData[2].VibrationRateInIdle, (int)m_GameData[2].VibrationRateInRacing, m_GameData[2].DetectStanbyTime
		);
		tmpbuf = _T("AXIS_DATA:");
		for (Index = 0; Index < 3; Index++) {
			for (iAxis = 0; iAxis < 3; iAxis++) {
				tmpbuf2.Format(_T("%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%d,"),
					m_GameData[Index].Axis[iAxis].P[0],
					m_GameData[Index].Axis[iAxis].I[0],
					m_GameData[Index].Axis[iAxis].D[0],
					m_GameData[Index].Axis[iAxis].P[1],
					m_GameData[Index].Axis[iAxis].I[1],
					m_GameData[Index].Axis[iAxis].D[1],
					m_GameData[Index].Axis[iAxis].PowerLimit,
					m_GameData[Index].Axis[iAxis].NegativeLimit,
					m_GameData[Index].Axis[iAxis].PositiveLimit,
					m_GameData[Index].Axis[iAxis].LowPassFilterRatio,
					m_GameData[Index].Axis[iAxis].MotorDirection
				);
				tmpbuf += tmpbuf2;
			}
		}
		WriteData(tmpbuf);


		tmpbuf = _T("DOF_DATA:");
		for (Index = 0; Index < 3; Index++) {
			for (iDOF = 0; iDOF < 6; iDOF++) {
				tmpbuf2.Format(_T("%0.3f,%0.3f,%lu,%0.3f,%0.3f,"),
					m_GameData[Index].DOF[iDOF].Scale,
					m_GameData[Index].DOF[iDOF].Smooth,
					m_GameData[Index].DOF[iDOF].HighForceEffectTime,
					m_GameData[Index].DOF[iDOF].Weight_Minus,
					m_GameData[Index].DOF[iDOF].Weight_Plus
				);
				tmpbuf += tmpbuf2;
			}
		}
		WriteData(tmpbuf);

		tmpbuf = _T("MOTION_FILTER:");
		for (Index = 0; Index < 3; Index++) {
			tmpbuf2.Format(_T("%0.3f,%0.3f,%0.3f,%ld,"),
				m_GameData[Index].MotionFilter.RoadSurfaceSensitivity,
				m_GameData[Index].MotionFilter.RoadSurfaceSensitivityScale,
				m_GameData[Index].MotionFilter.CollisionEffectScale,
				m_GameData[Index].MotionFilter.CollisionEffectDuration
			);
			tmpbuf += tmpbuf2;
		}
		WriteData(tmpbuf);

		tmpbuf = _T("WIND_EFFECT:");
		for (Index = 0; Index < 3; Index++) {
			tmpbuf2.Format(_T("%0.3f,%0.3f,%0.3f,%0.3f,%0.3f,%0.3f,%d,%d,%ld,%ld,"),
				m_GameData[Index].WindEffect.MaximumPower,
				m_GameData[Index].WindEffect.MinimumPower,
				m_GameData[Index].WindEffect.SpeedForMaximumPower,
				m_GameData[Index].WindEffect.SpeedForMinimumPower,
				m_GameData[Index].WindEffect.Reserved_double1,
				m_GameData[Index].WindEffect.Reserved_double2,
				m_GameData[Index].WindEffect.Reserved_int1,
				m_GameData[Index].WindEffect.Reserved_int2,
				m_GameData[Index].WindEffect.Reserved_long1,
				m_GameData[Index].WindEffect.Reserved_long2
			);
			tmpbuf += tmpbuf2;
		}
		WriteData(tmpbuf);

	}

	UpdateMotionProfile();

	Close();
}

void CINI::UpdateMotionProfile()
{
	if (gGame) {
		for (int Index = 0; Index < 6; Index++) {
			gGame->m_MotionFilter.m_HighPassFilterLimitScale[Index] = m_GameData[m_PlayMode].MotionFilter.RoadSurfaceSensitivity;
			gGame->m_MotionFilter.m_HighPassFilterScale[Index] = m_GameData[m_PlayMode].MotionFilter.RoadSurfaceSensitivityScale;
			gGame->m_MotionFilter.m_CollisionFilterScale[Index] = m_GameData[m_PlayMode].MotionFilter.CollisionEffectScale;
			gGame->m_MotionFilter.m_CollisionEffectDuration[Index] = m_GameData[m_PlayMode].MotionFilter.CollisionEffectDuration;
		}
	}
}

int CINI::GetUserLevel()
{
	CMSKeyboard kb;
	CString strPassword;
	int pLevel = m_nCurrentPasswordLevel;
	kb.m_strTitle = _T("Input Password...");
	kb.m_bPasswordMode = true;
	if(kb.GetValue(strPassword)){
		strPassword.MakeUpper();
		if(strPassword == m_strHardwareManagerPassword) m_nCurrentPasswordLevel = 3;
		else if(strPassword == m_strMasterPassword) m_nCurrentPasswordLevel = 2;
		else if(strPassword == m_strEngineerPassword) m_nCurrentPasswordLevel = 1;
		else if(strPassword == _T("")) m_nCurrentPasswordLevel = 0;
		else{
			gMsgBox.MsgBox(_T("User Level"),_T("Password not matched"));
			return -1;
		}
	}else
		return -1;

	/*
	CString tmpstr,strPrevLevel,strNewLevel;
	switch(pLevel){
		case 0:strPrevLevel = _T("Operator");break;
		case 1:strPrevLevel = _T("Engineer");break;
		case 2:strPrevLevel = _T("Master");break;
		case 3:strPrevLevel = _T("Supervisor");break;
		default:strPrevLevel = _T("Unknow Level");break;
	}
	switch(m_nCurrentPasswordLevel){
		case 0:strNewLevel = _T("Operator");break;
		case 1:strNewLevel = _T("Engineer");break;
		case 2:strNewLevel = _T("Master");break;
		case 3:strNewLevel = _T("Supervisor");break;
		default:strNewLevel = _T("Unknow Level");break;
	}
	tmpstr.Format(_T("Change User Level [%s] to [%s]"),strPrevLevel,strNewLevel);
	*/
	return m_nCurrentPasswordLevel;
}

void CINI::SetUserLevel(int Level)
{
	CString strPassword;
	switch(Level){
		case 3:
			strPassword = _T("Hardware Manager");
			break;
		case 2:
			strPassword = _T("Master");
			break;
		case 1:
			strPassword = _T("Engineer");
			break;
		case 0:
			strPassword = _T("Operator");
		default:
			return;
	}
	int pLevel = m_nCurrentPasswordLevel;
	m_nCurrentPasswordLevel = Level;
	//gMsgBox.MsgBox("User Level"),strPassword + " Level changed");
	//((CTwoWiggleDlg *)AfxGetMainWnd())->m_lblLevel.SetText(gLang.GetString(1045)+ " : " + strPassword);
}


bool CINI::SendParameters()
{
	int Mode = m_PlayMode;
	
	gMotion->WaitResponse();

	if (m_GameData[Mode].bIndividualPID == false) {
		gMotion->SetPIDControlFactor(0, m_GameData[Mode].P[0], m_GameData[Mode].I[0], m_GameData[Mode].D[0]);
		while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
		if (gMotion->m_nError > 0) goto err;
		gMotion->SetPIDControlFactor(1, m_GameData[Mode].P[1], m_GameData[Mode].I[1], m_GameData[Mode].D[1]);
		while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
		if (gMotion->m_nError > 0) goto err;

		for (int Index = 0; Index < 3; Index++) {
			gMotion->SetPowerLimit(Index, m_GameData[Mode].PowerLimit);
			while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
			if (gMotion->m_nError > 0) goto err;
		}
	}
	else {
		for (int Index = 0; Index < 3; Index++) {
			gMotion->SetPIDControlFactorAxis(Index, 0, m_GameData[Mode].Axis[Index].P[0], m_GameData[Mode].Axis[Index].I[0], m_GameData[Mode].Axis[Index].D[0]);
			while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
			if (gMotion->m_nError > 0) goto err;
			gMotion->SetPIDControlFactorAxis(Index, 1, m_GameData[Mode].Axis[Index].P[1], m_GameData[Mode].Axis[Index].I[1], m_GameData[Mode].Axis[Index].D[1]);
			while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
			if (gMotion->m_nError > 0) goto err;
			gMotion->SetPowerLimit(Index, m_GameData[Mode].Axis[Index].PowerLimit);
			while (gMotion->m_bProcessingCommand && gMotion->m_nError == 0) Sleep(10);
			if (gMotion->m_nError > 0) goto err;
		}
	}
	return true;
err:;
	AfxMessageBox(_T("Communication Error"));
	return false;
}

double CINI::Do_DOFFilter(int DOFno, double Value)
{
	return Do_DOFWeight(DOFno, Do_DOFScale(DOFno, Do_DOFSmooth(DOFno, Value)));
}

double CINI::Do_DOFScale(int DOFno, double Value)
{
	return Value * m_GameData[m_PlayMode].DOF[DOFno].Scale / 100.0;
}

double CINI::Do_DOFSmooth(int DOFno, double Value)
{
#define _LF_K2  1.0
	double _LF_K1 = (100.0 - m_GameData[m_PlayMode].DOF[DOFno].Smooth) / 100.0;	//0.15	
	double LPF;

	LPF = m_GameData[m_PlayMode].DOF[DOFno].prevFilter * (1.0 - _LF_K1) + Value * _LF_K1;
	m_GameData[m_PlayMode].DOF[DOFno].prevFilter = LPF;
	return LPF;
}

double CINI::Do_DOFWeight(int DOFno, double Value)
{
	if (Value < 0) {
		return m_GameData[m_PlayMode].DOF[DOFno].Weight_Minus * Value;
	}
	return m_GameData[m_PlayMode].DOF[DOFno].Weight_Plus * Value;
}

double CINI::Do_WindEffect(double Speed)
{
	double PowerRange = m_GameData[m_PlayMode].WindEffect.MaximumPower - m_GameData[m_PlayMode].WindEffect.MinimumPower;
	double SpeedRange = m_GameData[m_PlayMode].WindEffect.SpeedForMaximumPower - m_GameData[m_PlayMode].WindEffect.SpeedForMinimumPower;
	return (Speed - m_GameData[m_PlayMode].WindEffect.SpeedForMinimumPower) / SpeedRange * PowerRange + m_GameData[m_PlayMode].WindEffect.MinimumPower;
}

