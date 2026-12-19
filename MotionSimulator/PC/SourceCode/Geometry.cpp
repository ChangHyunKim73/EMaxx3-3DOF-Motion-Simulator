#include "stdafx.h"
#include "Geometry.h"


CGeometry::CGeometry()
{
	m_filteralpha = 0.5;
	m_Accelerationfactor.X = m_Accelerationfactor.Y = m_Accelerationfactor.Z = 0;
	m_Pitch = m_Roll = m_Yaw = m_Surge = m_Sway = m_Heave = 0;
	m_TractionLoss = 0;
	m_SuspensionPitch = 0;
	m_Speed = 0;
	m_EnginRPM = 0;
}


CGeometry::~CGeometry()
{
}


void CGeometry::SetLowpassFilterAlpha(double alpha)
{
	m_filteralpha = alpha;
}

void CGeometry::AccelerationToPitchRoll(double Xg, double Yg, double Zg)
{
	//Low Pass Filter
	m_Accelerationfactor.X = Xg * m_filteralpha + (m_Accelerationfactor.X * (1.0 - m_filteralpha));
	m_Accelerationfactor.Y = Yg * m_filteralpha + (m_Accelerationfactor.Y * (1.0 - m_filteralpha));
	m_Accelerationfactor.Z = Zg * m_filteralpha + (m_Accelerationfactor.Z * (1.0 - m_filteralpha));

	// http://forum.arduino.cc/index.php?topic=42057.0
	//Roll & Pitch Equations
	//m_Roll = (atan2(-m_Accelerationfactor.Y, m_Accelerationfactor.Z) * 180.0) / _PI;
	//m_Pitch = (atan2(m_Accelerationfactor.X, sqrt(m_Accelerationfactor.Y * m_Accelerationfactor.Y + m_Accelerationfactor.Z * m_Accelerationfactor.Z)) * 180.0) / _PI;
	m_Roll	= 180.0 * atan(m_Accelerationfactor.Y / sqrt(m_Accelerationfactor.X * m_Accelerationfactor.X + m_Accelerationfactor.Z * m_Accelerationfactor.Z)) / _PI;
	m_Pitch = 180.0 * atan(m_Accelerationfactor.X / sqrt(m_Accelerationfactor.Y * m_Accelerationfactor.Y + m_Accelerationfactor.Z * m_Accelerationfactor.Z)) / _PI;
	m_Yaw	= 180.0 * atan(sqrt(m_Accelerationfactor.X * m_Accelerationfactor.X + m_Accelerationfactor.Z * m_Accelerationfactor.Z) / m_Accelerationfactor.Z) / _PI;
	/*
	accelerationX = (signed int)(((signed int)rawData_X) * 3.9);
	accelerationY = (signed int)(((signed int)rawData_Y) * 3.9);
	accelerationZ = (signed int)(((signed int)rawData_Z) * 3.9);
	
	roll = 180 * atan(accelerationY / sqrt(accelerationX*accelerationX + accelerationZ*accelerationZ)) / M_PI;
	pitch = 180 * atan(accelerationX / sqrt(accelerationY*accelerationY + accelerationZ*accelerationZ)) / M_PI;

	m_Yaw = 180.0 * atan(accelerationZ / sqrt(accelerationX*accelerationX + accelerationZ*accelerationZ)) / _PI;
	*/
}