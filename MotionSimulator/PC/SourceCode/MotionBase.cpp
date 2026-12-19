#include "stdafx.h"
#include "MotionBase.h"


CMotionBase::CMotionBase()
{
	m_Version = 1;

	int Index;
	for (Index = 0; Index < _MOTIONTYPE_COUNT; Index++) {
		m_MotionValue[Index].bEnable = false;
		m_MotionValue[Index].Min = 0;
		m_MotionValue[Index].Max = 255;
		m_MotionValue[Index].ScaleMin = 0;
		m_MotionValue[Index].ScaleMax = 255;
		m_MotionValue[Index].InitialValue = 128;
		m_MotionValue[Index].CurrentValue = 128;
		m_MotionValue[Index].ScaleValue = 128;
	}

	m_MotionValue_Roll = &m_MotionValue[_MOTIONTYPE_ROLL];
	m_MotionValue_Pitch = &m_MotionValue[_MOTIONTYPE_PITCH];
	m_MotionValue_Yaw = &m_MotionValue[_MOTIONTYPE_YAW];
	m_MotionValue_Surge = &m_MotionValue[_MOTIONTYPE_SURGE];
	m_MotionValue_Sway = &m_MotionValue[_MOTIONTYPE_SWAY];
	m_MotionValue_Heave = &m_MotionValue[_MOTIONTYPE_HEAVE];
	m_MotionValue_TractionLoss = &m_MotionValue[_MOTIONTYPE_TRACTIONLOSS];
	m_MotionValue_WindPower = &m_MotionValue[_MOTIONTYPE_WIND_POWER];
	
	m_MotionValue_WindPower->InitialValue = 0;
	m_MotionValue_WindPower->CurrentValue = 0;
	m_MotionValue_WindPower->ScaleValue = 0;

	for (Index = 0; Index < _MOTION_AXES_COUNT; Index++) {
		m_AxisPosition[Index].bEnable = false;
		m_AxisPosition[Index].Min = 0;
		m_AxisPosition[Index].Max = 255;
		m_AxisPosition[Index].ScaleMin = 0;
		m_AxisPosition[Index].ScaleMax = 255;
		m_AxisPosition[Index].InitialValue = 128;
		m_AxisPosition[Index].CurrentValue = 128;
		m_AxisPosition[Index].ScaleValue = 128;
		m_AxisPosition[Index].PrevScaleValue = -9999;
	}

	//Initially it must be lowered as far as possible so a person can get on.
	m_MotionValue_Heave->CurrentValue = 0;
	m_AxisPosition[_MOTIONTYPE_HEAVE].CurrentValue = 0;

	m_MotionBaseName = _MOTIONBASE_VMAXX3;

	m_SamplingTime = 1;//1msec
	m_nStep = 0;
	m_nError = 0;

	m_bProcessingCommand = false;

	m_pGame = NULL;
}

CMotionBase::~CMotionBase()
{
	Close();
}

void CMotionBase::SetGame(CPluginGame *pGame)
{
	m_pGame = pGame;
}

bool CMotionBase::SetMotionInitialPosition(double Roll, double Pitch, double Yaw, double Surge, double Sway, double Heave, double WindPower)
{
	Scale(Roll, m_MotionValue_Roll);
	Scale(Pitch, m_MotionValue_Pitch);
	Scale(Yaw, m_MotionValue_Yaw);
	Scale(Surge, m_MotionValue_Surge);
	Scale(Sway, m_MotionValue_Sway);
	Scale(Heave, m_MotionValue_Heave);
	Scale(WindPower, m_MotionValue_WindPower);
	return true;
}

bool CMotionBase::SetMotionPosition(double Roll, double Pitch, double Yaw, double Surge, double Sway, double Heave, double WindPower)
{
	Scale(Roll, m_MotionValue_Roll);
	Scale(Pitch, m_MotionValue_Pitch);
	Scale(Yaw, m_MotionValue_Yaw);
	Scale(Surge, m_MotionValue_Surge);
	Scale(Sway, m_MotionValue_Sway);
	Scale(Heave, m_MotionValue_Heave);
	Scale(WindPower, m_MotionValue_WindPower);
	return true;
}

bool CMotionBase::SetMotionPosition(int AxesCount, double *Positions,_MOTION_VALUE *pValue)
{
	for (int Index = 0; Index < AxesCount; Index++) Scale(Positions[Index], &pValue[Index]);
	return true;
}

bool CMotionBase::SetMotionPosition_Roll(double Value)
{
	Scale(Value, m_MotionValue_Roll);
	return true;
}
bool CMotionBase::SetMotionPosition_Pitch(double Value)
{
	Scale(Value, m_MotionValue_Pitch);
	return true;
}
bool CMotionBase::SetMotionPosition_Yaw(double Value)
{
	Scale(Value, m_MotionValue_Yaw);
	return true;
}
bool CMotionBase::SetMotionPosition_Surge(double Value)
{
	Scale(Value, m_MotionValue_Surge);
	return true;
}
bool CMotionBase::SetMotionPosition_Sway(double Value)
{
	Scale(Value, m_MotionValue_Sway);
	return true;
}
bool CMotionBase::SetMotionPosition_Heave(double Value)
{
	Scale(Value, m_MotionValue_Heave);
	return true;
}
bool CMotionBase::SetMotionPosition_WindPower(double Value)
{
	Scale(Value, m_MotionValue_WindPower);
	return true;
}

void CMotionBase::SetRange(_MOTION_VALUE *pMotionValue, double Min, double Max)
{
	pMotionValue->Min = Min;
	pMotionValue->Max = Max;
	pMotionValue->CurrentValue = (Max - Min) / 2 + Min;
	Scale(pMotionValue->CurrentValue, pMotionValue);
}

void CMotionBase::SetScaleRange(_MOTION_VALUE *pMotionValue, double Min, double Max)
{
	pMotionValue->ScaleMin = Min;
	pMotionValue->ScaleMax = Max;
	Scale(pMotionValue->CurrentValue, pMotionValue);
}

double CMotionBase::Scale(double Value, _MOTION_VALUE *pMotionValue)
{
	if (pMotionValue == NULL) return 0.0;
	if ((pMotionValue->Max - pMotionValue->Min < 0)) {
		Value = max(pMotionValue->Max, Value);
		Value = min(pMotionValue->Min, Value);
	}
	else {
		Value = min(pMotionValue->Max, Value);
		Value = max(pMotionValue->Min, Value);
	}
	pMotionValue->CurrentValue = Value;
	double ratio = (Value - pMotionValue->Min) / (pMotionValue->Max - pMotionValue->Min);
	return (pMotionValue->ScaleValue = (pMotionValue->ScaleMax - pMotionValue->ScaleMin) * ratio + pMotionValue->ScaleMin);
}


bool CMotionBase::SendCommand(CString Command)
{
	if (m_bProcessingCommand == true) return false;
	m_bProcessingCommand = true;
	m_SendBuffer = Command;
	return true;
}