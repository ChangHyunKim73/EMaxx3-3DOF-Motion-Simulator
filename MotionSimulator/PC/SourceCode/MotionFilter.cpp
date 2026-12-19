#include "stdafx.h"
#include "MotionFilter.h"

#define _USE_MATH_DEFINES
#include <math.h>

CMotionFilter::CMotionFilter()
{
	InitializeFilter();
}


CMotionFilter::~CMotionFilter()
{
}

void CMotionFilter::InitializeFilter()
{
	for (int Index = 0; Index < _MAX_DOF; Index++) {
		m_prevValue_HighPass[Index] = 0;
		m_prevValue_LowPass[Index] = 0;
		m_prevValue_Collision[Index] = 0;;

		m_SumDelta_HighPass[Index] = 0;
		m_SumDelta_Collision[Index] = 0;;

		m_bCollisionEffect[Index] = false;
		m_CollisionEffectTimer[Index] = 0;
		m_CollisionEffectDuration[Index] = 200;
		m_CollisionFilterScale[Index] = 100.0;

		m_CollisionLevel[Index] = 128;

		m_HighPassFilterLimit[Index] = _DEFAULT_HIGHPASSFILTER_LIMIT;
		m_HighPassFilterLimitScale[Index] = 100.0;
		m_HighPassFilterScale[Index] = 100.0;
		m_LowPassFilterRatio[Index] = _DEFAULT_LOWPASSFILTER_RATIO;
		m_LowPassFilterScale[Index] = 100.0;

		m_WashoutStep[Index] = 10;
		m_WashoutLevel[Index] = 64;
		m_WashoutSum[Index] = 0;
	}

	m_bTractionLossEffect = false;
	m_TractionLossDirection = _TRACTION_LOSS_DIR_CENTER;
	m_TractionLossPosition = 0;
	m_TractionLossHomingSpeed = 0.4;//3초안에 원점이동 128(총 이동거리) / (3000msec (이동시간) / 10msec (sampling time))

	m_bJumpEffect = false;
	m_JumpCheckCount = 0;
	m_JumpPrevSuspensionPosition = -9999;
	m_JumpeffectSuspensionReference = -80;// -140;// dirt rally 기준
	m_JumpCarPositionZReference = 0;
	m_JumpCarPositionRollReference = 0;
	m_JumpCarPositionPitchReference = 0;
}

double CMotionFilter::Do_HighPassFilter(int DOF, double Value)
{
	double delta;
	double Limit = GetHighPassFilterActualLimit(DOF);// m_HighPassFilterLimit[DOF] * (m_HighPassFilterLimitScale[DOF] / 100.0);

	delta = Value - m_prevValue_HighPass[DOF];

	m_SumDelta_HighPass[DOF] += delta;

	if (m_SumDelta_HighPass[DOF] > Limit) m_SumDelta_HighPass[DOF] = Limit;
	else if (m_SumDelta_HighPass[DOF] < -Limit) m_SumDelta_HighPass[DOF] = -Limit;

	m_prevValue_HighPass[DOF] = Value;

	return m_SumDelta_HighPass[DOF] * (m_HighPassFilterScale[DOF] / 100.0);
}


double CMotionFilter::Do_LowPassFilter(int DOF, double Value)
{
	m_prevValue_LowPass[DOF] = m_prevValue_LowPass[DOF] * (1.0 - m_LowPassFilterRatio[DOF]) + Value * m_LowPassFilterRatio[DOF];
	return m_prevValue_LowPass[DOF] * (m_LowPassFilterScale[DOF] / 100.0);
}

double CMotionFilter::Do_CollisionFilter(int DOF, double Value)
{
	double delta;
	double EffectForce = 128 * (m_CollisionFilterScale[DOF] / 100.0);

	delta = Value - m_prevValue_Collision[DOF];

	m_SumDelta_Collision[DOF] += delta;

	if (m_SumDelta_Collision[DOF] > 255) m_SumDelta_Collision[DOF] = 255;
	else if (m_SumDelta_Collision[DOF] < -255) m_SumDelta_Collision[DOF] = -255;

	m_prevValue_Collision[DOF] = Value;

	//if (DOF == _DOF_HEAVE) {
	//	TRACE(_T("\n%d, %f"), m_bCollisionEffect[DOF] ? 1 : 0, m_SumDelta_Collision[DOF]);
	//}

	if (m_bCollisionEffect[DOF] == false) {
		if (m_SumDelta_Collision[DOF] >= m_CollisionLevel[DOF] || m_SumDelta_Collision[DOF] <= -m_CollisionLevel[DOF]) {
			// Heave의 경우 점핑 후 착지시에만 충돌처리함
			if (DOF == _DOF_HEAVE && m_SumDelta_Collision[DOF] >= m_CollisionLevel[DOF]) {
				m_SumDelta_Collision[DOF] = 0;
				return 0;
			}
			m_SumDelta_Collision[DOF] = 0;
			m_bCollisionEffect[DOF] = true;
			_TimerReset(m_CollisionEffectTimer[DOF]);
			//TRACE(_T("Collision effect begin %d\n"),DOF);
			return m_SumDelta_Collision[DOF] > 0 ? EffectForce : -EffectForce;
		}
	}
	else {
		if (_GetTimer(m_CollisionEffectTimer[DOF]) > m_CollisionEffectDuration[DOF]) {
			m_SumDelta_Collision[DOF] = 0;
			m_bCollisionEffect[DOF] = false;
			//TRACE(_T("Collision effect end\n"));
			return 0;
		}
		return m_SumDelta_Collision[DOF] > 0 ? EffectForce : -EffectForce;
	}
	return 0;
}

double CMotionFilter::GetHighPassFilterActualLimit(int DOF)
{
	return  m_HighPassFilterLimit[DOF] * (m_HighPassFilterLimitScale[DOF] / 100.0);
}

double CMotionFilter::Do_TractionLossFilterSway(double GForceLateral, double GForceLongitudinal, double Sway)
{
	double VectorAccel = sqrt(pow(GForceLateral, 2) + pow(GForceLongitudinal, 2));

	//TRACE(_T("\n%3.3f , %d"), VectorAccel, Sway);

	if (fabs(GForceLateral) > fabs(GForceLongitudinal / 1.5) && // 직선미끄럼보다 회전미끄럼이 커야  traction loss 로 본다
		VectorAccel > 2.5 && VectorAccel < 6 && m_bCollisionEffect[0] == false && m_bCollisionEffect[1] == false && m_bCollisionEffect[2] == false && fabs(Sway) > 20) {
		m_bTractionLossEffect = true;
		m_TractionLossDirection = Sway > 0 ? _TRACTION_LOSS_DIR_RIGHT : _TRACTION_LOSS_DIR_LEFT;
		if (fabs(m_TractionLossPosition) < 127) {
			m_TractionLossPosition += (((VectorAccel - 2.5) + fabs(Sway - 128) - 20) * 30.0);
			if (m_TractionLossPosition > 127) m_TractionLossPosition = 127;
		}
	}
	else {
		if (m_TractionLossPosition > 0)	m_TractionLossPosition -= m_TractionLossHomingSpeed;
		if (m_TractionLossPosition <= 0) {
			m_TractionLossPosition = 0;
			m_bTractionLossEffect = false;
		}
	}
	return m_TractionLossPosition * (m_TractionLossDirection == _TRACTION_LOSS_DIR_LEFT ? -1 : 1);
}

double CMotionFilter::Do_TractionLossFilterYaw(double YawAcceleration)
{
	double VectorAccel = fabs(YawAcceleration);

	if (VectorAccel > 1 && m_bCollisionEffect[0] == false && m_bCollisionEffect[1] == false && m_bCollisionEffect[2] == false) {
		m_bTractionLossEffect = true;
		m_TractionLossDirection = YawAcceleration >= 0 ? _TRACTION_LOSS_DIR_RIGHT : _TRACTION_LOSS_DIR_LEFT;
		if (fabs(m_TractionLossPosition) < 127) {
			m_TractionLossPosition += (VectorAccel - 0.6) * 30.0;
			if (m_TractionLossPosition > 127) m_TractionLossPosition = 127;
		}
	}
	else {
		if (m_TractionLossPosition > 0)	m_TractionLossPosition -= m_TractionLossHomingSpeed;
		if (m_TractionLossPosition <= 0) {
			m_TractionLossPosition = 0;
			m_bTractionLossEffect = false;
		}
	}
	return m_TractionLossPosition * (m_TractionLossDirection == _TRACTION_LOSS_DIR_LEFT ? -1 : 1);
}

// GripAverage 0 : 완전 미끄러짐
// GripAverage 255 : 온전히 마찰됨
double CMotionFilter::Do_TractionLossFilterTireGrip(double GripAverage,double Sway)
{
	GripAverage = (255.0 - fabs(GripAverage)) / 255.0 * 100.0;
	//TRACE(_T("\n %0.3f , %0.3f"), GripAverage,Sway);

	if (GripAverage > 80 && m_bCollisionEffect[0] == false && m_bCollisionEffect[1] == false && m_bCollisionEffect[2] == false && fabs(Sway) > 20) {
		m_bTractionLossEffect = true;
		m_TractionLossDirection = Sway > 0 ? _TRACTION_LOSS_DIR_RIGHT : _TRACTION_LOSS_DIR_LEFT;
		if (fabs(m_TractionLossPosition) < 127) {
			m_TractionLossPosition += (GripAverage - 80);
			if (m_TractionLossPosition > 127) m_TractionLossPosition = 127;
		}
	}
	else {
		if (m_TractionLossPosition > 0)	m_TractionLossPosition -= m_TractionLossHomingSpeed;
		if (m_TractionLossPosition <= 0) {
			m_TractionLossPosition = 0;
			m_bTractionLossEffect = false;
		}
	}
	return m_TractionLossPosition * (m_TractionLossDirection == _TRACTION_LOSS_DIR_LEFT ? -1 : 1);
}

double CMotionFilter::Do_TractionLossFilterTireSlipSpeed(double SlipAverage, double Sway)
{
	//TRACE(_T("Slip %0.3f , Sway %d\n"), SlipAverage, Sway);
	if (SlipAverage > 5 && m_bCollisionEffect[0] == false && m_bCollisionEffect[1] == false && m_bCollisionEffect[2] == false && fabs(Sway) > 20) {
		m_bTractionLossEffect = true;
		m_TractionLossDirection = Sway > 0 ? _TRACTION_LOSS_DIR_RIGHT : _TRACTION_LOSS_DIR_LEFT;
		if (fabs(m_TractionLossPosition) < 127) {
			m_TractionLossPosition += (SlipAverage - 5) * 5;
			if (m_TractionLossPosition > 127) m_TractionLossPosition = 127;
		}
	}
	else {
		if (m_TractionLossPosition > 0)	m_TractionLossPosition -= m_TractionLossHomingSpeed;
		if (m_TractionLossPosition <= 0) {
			m_TractionLossPosition = 0;
			m_bTractionLossEffect = false;
		}
	}
	return m_TractionLossPosition * (m_TractionLossDirection == _TRACTION_LOSS_DIR_LEFT ? -1 : 1);
}

double CMotionFilter::Do_JumpFilter(double SuspensionPosition, double CurrentCarPositionZ,double CurrentCarPositionRoll,double CurrentCarPositionPitch)
{
	//TRACE(_T("\n%d , %0.3f [%0.3f %0.3f %0.3f] "), m_bJumpEffect ? 1 : 0,SuspensionPosition, CurrentCarPositionZ, CurrentCarPositionRoll, CurrentCarPositionPitch);
	if (m_bJumpEffect == false) {
		if (SuspensionPosition <= m_JumpeffectSuspensionReference && fabs(SuspensionPosition - m_JumpPrevSuspensionPosition) < 5){
			m_JumpPrevSuspensionPosition = SuspensionPosition;
			if (++m_JumpCheckCount > 1) {
				m_bJumpEffect = true;
				m_JumpCarPositionZReference = CurrentCarPositionZ;
				m_JumpCarPositionRollReference = CurrentCarPositionRoll;
				m_JumpCarPositionPitchReference = CurrentCarPositionPitch;
			}
			return 0;
		}
		m_JumpPrevSuspensionPosition = SuspensionPosition;
		m_JumpCheckCount = 0;
	}
	else {
		if (SuspensionPosition > m_JumpeffectSuspensionReference || (fabs(SuspensionPosition - m_JumpPrevSuspensionPosition) > 10)) {
			m_JumpPrevSuspensionPosition = SuspensionPosition;
			m_JumpCheckCount = 0;
			m_bJumpEffect = false;
			return 0;
		}
		else {
			m_JumpPrevSuspensionPosition = SuspensionPosition;
			double height = CurrentCarPositionZ - m_JumpCarPositionZReference;
			//TRACE(_T("\n Jump %0.3f , %0.3f "), height * (height > 0 ? 100 : 50), CurrentCarPositionZ);
			return height * (height > 0 ? 100 : 50);
		}
	}
	return 0;
}

double CMotionFilter::Do_WashOutFilter(int DOF, double Value)
{
	/*
	switch (m_WashoutStep[DOF]) {
	case 0:
		if (Value - m_Washout_PrevValue[DOF] < m_WashoutLevel[DOF]) goto extfunc;
		m_WashoutStep[DOF]++;
		break;
	case 1:
		if (m_Washout_PrevValue[DOF] - Value < m_WashoutLevel[DOF]) {
			m_WashoutStep[DOF] = 0;
			goto extfunc;
		}
		_TimerReset(m_WashoutTimer[DOF]);
		m_WashoutStep[DOF]++;
		return m_Washout_PrevValue[DOF];
	case 2:
		if (_GetTimer(m_WashoutTimer[DOF]) < 100) return m_Washout_PrevValue[DOF];
		m_WashoutStep[DOF] = 0;
		break;
	case 10:
		m_WashoutStep[DOF] = 0;
		break;
	}
extfunc:;
	m_Washout_PrevValue[DOF] = Value;
	return Value;
	*/
	switch (m_WashoutStep[DOF]) {
	case 0:
		m_WashoutDiff[DOF] = Value - m_Washout_PrevValue[DOF];
		if (m_WashoutDiff[DOF] <= 0) goto extfunc;
		_TimerReset(m_WashoutTimer[DOF]);
		m_WashoutSum[DOF] = m_WashoutDiff[DOF];
		m_WashoutStep[DOF]++;
		break;
	case 1:
		m_WashoutDiff[DOF] = Value - m_Washout_PrevValue[DOF];
		if (m_WashoutDiff[DOF] >= 0) {
			m_WashoutSum[DOF] += m_WashoutDiff[DOF];
			//TRACE(_T("\nTimer:%lu - %f"), _GetTimer(m_WashoutTimer[DOF]), m_WashoutSum[DOF]);
			goto extfunc;
		}
		if (_GetTimer(m_WashoutTimer[DOF]) > 30 || m_WashoutSum[DOF] < 50) {
			//TRACE(_T("\nTimer:%lu - %f"), _GetTimer(m_WashoutTimer[DOF]),m_WashoutSum[DOF]);
			m_WashoutSum[DOF] = 0;
			m_WashoutStep[DOF] = 0;
			goto extfunc;
		}
		m_WashoutTargetValue[DOF] = m_Washout_PrevValue[DOF];
		m_WashoutSum[DOF] = 0;
		m_WashoutSum[DOF] -= m_WashoutDiff[DOF];
		_TimerReset(m_WashoutTimer[DOF]);
		m_WashoutStep[DOF]++;
		break;
	case 2:
		m_WashoutDiff[DOF] = m_Washout_PrevValue[DOF] - Value;
		if (m_WashoutDiff[DOF] >= 0) {
			m_WashoutSum[DOF] += m_WashoutDiff[DOF];
			goto extfunc;
		}
		if (_GetTimer(m_WashoutTimer[DOF]) > 30 || m_WashoutSum[DOF] < 50) {
			m_WashoutSum[DOF] = 0;
			m_WashoutStep[DOF] = 0;
			goto extfunc;
		}
		m_Washout_PrevValue[DOF] = Value;
		_TimerReset(m_WashoutTimer[DOF]);
		m_WashoutStep[DOF]++;
		//TRACE(_T("\n%d-Washout!!!!"),rand());
		return m_WashoutTargetValue[DOF];
	case 3:
		m_Washout_PrevValue[DOF] = Value;
		//if (_GetTimer(m_WashoutTimer[DOF]) < (m_WashoutSum[DOF] * 1.5)) return m_WashoutTargetValue[DOF];
		switch(gINI.m_MotionSimulator.SimulatorType){
		case CMotionBase::_MOTIONBASE_VMAXX3:
			if (_GetTimer(m_WashoutTimer[DOF]) < 50) return m_WashoutTargetValue[DOF];//VMAXX:0.1sec, EMAxx3:0.06sec
			break;
		default:
		//case CMotionBase::_MOTIONBASE_EMAXX3:
			if (_GetTimer(m_WashoutTimer[DOF]) < 60) return m_WashoutTargetValue[DOF];//VMAXX:0.1sec, EMAxx3:0.06sec
			break;
		}
		m_WashoutSum[DOF] = 0;
		m_WashoutStep[DOF] = 0;
		break;
	case 10:
		m_WashoutStep[DOF] = 0;
		break;
	}
extfunc:;
	m_Washout_PrevValue[DOF] = Value;
	return Value;
}

void CMotionFilter::ConvertQuaternion(double yaw, double pitch, double roll,double &w,double &x,double &y,double &z) // yaw (Z), pitch (Y), roll (X)
{
	// Abbreviations for the various angular functions
	double cy = cos(yaw * 0.5);
	double sy = sin(yaw * 0.5);
	double cp = cos(pitch * 0.5);
	double sp = sin(pitch * 0.5);
	double cr = cos(roll * 0.5);
	double sr = sin(roll * 0.5);

	w = cy * cp * cr + sy * sp * sr;
	x = cy * cp * sr - sy * sp * cr;
	y = sy * cp * sr + cy * sp * cr;
	z = sy * cp * cr - cy * sp * sr;
}



void CMotionFilter::ConvertEulerAngle(double w,double x,double y,double z, double& roll, double& pitch, double& yaw)
{
	double sqw = w * w;
	double sqx = x * x;
	double sqy = y * y;
	double sqz = z * z;
	pitch = asin(2.0f * (w * x - y * z)); // rotation about x-axis
	yaw = atan2(2.0f * (x * z + w * y), (-sqx - sqy + sqz + sqw)); // rotation about y-axis
	roll = atan2(2.0f * (x * y + w * z), (-sqx + sqy - sqz + sqw)); // rotation about z-axis

	if (pitch != 0 && isnormal(pitch) == false) pitch = 0;
	if (yaw != 0 && isnormal(yaw) == false) yaw = 0;
	if (roll != 0 && isnormal(roll) == false) roll = 0;

	/*
	// roll (x-axis rotation)
	double sinr_cosp = +2.0 * (w * x + y * z);
	double cosr_cosp = +1.0 - 2.0 * (x * x + y * y);
	roll = atan2(sinr_cosp, cosr_cosp);

	// pitch (y-axis rotation)
	double sinp = +2.0 * (w * y - z * x);
	if (fabs(sinp) >= 1)
		pitch = copysign(M_PI / 2, sinp); // use 90 degrees if out of range
	else
		pitch = asin(sinp);

	// yaw (z-axis rotation)
	double siny_cosp = +2.0 * (w * z + x * y);
	double cosy_cosp = +1.0 - 2.0 * (y * y + z * z);
	yaw = atan2(siny_cosp, cosy_cosp);
	*/
}