#include "stdafx.h"
#include "PluginDirtRally.h"


CPluginDirtRally::CPluginDirtRally()
{
	m_GameName = _GAMENAME_DIRTRALLY;

	m_bConnectGameServer = false;

	m_bPitchEffect = false;
	m_PreviousPitch = 128;

	//for (int Index = 0; Index < 6; Index++) {
		m_MotionFilter.m_CollisionLevel[_DOF_SURGE] = 100;
		m_MotionFilter.m_CollisionLevel[_DOF_SWAY] = 100;
		m_MotionFilter.m_CollisionLevel[_DOF_HEAVE] = 100;
	//}
	m_MotionFilter.m_LowPassFilterRatio[7] = 0.1;//저속 서스펜션 조절 필터
	//m_MotionFilter.m_JumpeffectSuspensionReference = -90;
}


CPluginDirtRally::~CPluginDirtRally()
{

}

bool CPluginDirtRally::ConnectToGame()
{
	m_bConnectGameServer = false;
	BOOL bRet = Create(20777, SOCK_DGRAM, FD_READ);
	if (bRet != TRUE)
	{
		UINT uErr = GetLastError();
		TCHAR szError[256];
		wsprintf(szError, _T("Server Receive Socket Create() failed: %d"), uErr);
		AfxMessageBox(szError);
		return false;
	}
	m_bConnectGameServer = true;
	return true;
}

unsigned int CPluginDirtRally::ThreadFunction()
{
	int nStep = 0;
	m_bExitGame = false;
	while (IsStopped() == FALSE) {
		switch (nStep) {
		case 0:
			if (m_bGameStart == true) {
				_TimerReset(m_Timer);
				nStep++;
			}
			break;
		case 1:
			if (m_bGameStart == false) nStep--;
			else {
				if (_GetTimer(m_Timer) > gINI.m_GameData[gINI.m_PlayMode].DetectStanbyTime) {
					/*
					m_Geometry.m_Pitch = 128;
					m_Geometry.m_Roll = 128;
					m_Geometry.m_Yaw = 128;
					m_Geometry.m_Surge = 128;
					m_Geometry.m_Sway = 128;
					m_Geometry.m_Heave = 0;
					DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)m_TelemetryData, NULL);
					*/
					m_bGameStart = false;
					DoEvent(this, PM_GAMEEND, NULL, NULL);
					gMotion->MoveHome();
					gMotion->WaitResponse();
					m_nGameStep = 0;
					nStep = 0;
				}
			}
			break;
		}
		Sleep(100);
	}
	m_bConnectGameServer = false;
	m_bExitGame = true;
	return TRUE;
}

void CPluginDirtRally::OnReceive(int nErrorCode)
{
	u8 rcvBuffer[_RECEIVE_BUFFER_MAX];
	int recvMsgSize;

	//CString strSendersIp;

	//UINT uSendersPort;

	//recvMsgSize = ReceiveFromEx2(rcvBuffer, _RECEIVE_BUFFER_MAX , strSendersIp, uSendersPort);
	recvMsgSize = Receive(rcvBuffer, _RECEIVE_BUFFER_MAX);

	switch (recvMsgSize)
	{
	case 0:       // Connection was closed.
		Close();
		break;
	case SOCKET_ERROR:
		if (GetLastError() != WSAEWOULDBLOCK)
		{
			AfxMessageBox(_T("Error occurred"));
			Close();
		}
		break;
	default: // Normal case: Receive() returned the # of bytes received.
		rcvBuffer[recvMsgSize] = 0; //terminate the string (assuming a string for this example)
		switch (recvMsgSize) {
		case sTelemetryData::sPacketSize_ext3:
		case sTelemetryData::sPacketSize_ext1:
			m_TelemetryData = (sTelemetryData *)rcvBuffer;
			switch (m_nGameStep) {
			case 0:
				if ((m_PreviousTime = m_TelemetryData->Time) == 0 && m_PreviousTime == m_CurrentTime) return;// Game start
				//m_MotionFilter.m_CollisionEffectDuration[0] = m_MotionFilter.m_CollisionEffectDuration[1] = m_MotionFilter.m_CollisionEffectDuration[2] = 500;
				DoEvent(this, PM_GAMESTART, NULL, NULL);
				gMotion->MoveIdle();
				gMotion->WaitResponse();
				m_bPitchEffect = false;
				m_PreviousPitch = 128;
				m_bGameStart = true;
				_TimerReset(m_CheckHeaveReferenceTimer);
				m_nGameStep++;
				break;
			case 1:
				if (_GetTimer(m_CheckHeaveReferenceTimer) < 1000) goto extfunc;
				m_HeaveReference = ((m_TelemetryData->PositionofSuspensionFrontLeft + m_TelemetryData->PositionofSuspensionRearLeft
					+ m_TelemetryData->PositionofSuspensionFrontRight + m_TelemetryData->PositionofSuspensionRearRight) + 160.0) / 4.0 * -1;
				m_nGameStep++;
				break;
			case 2:
				if (m_TelemetryData->Time != 0) {// Game start
					//차체중심을 기준으로 처리하면 사람이 느끼는 체감과 다르게 느껴진다. 사용하면 안됨
					/*
					m_Geometry.m_Yaw = m_TelemetryData->Yaw * 100.0 + 128;
					m_Geometry.m_Roll = (fabs(m_TelemetryData->Roll) * 180.0 / _PI - 90) / 16.46 * 128.0 + 128;//최대각 16.46
					m_Geometry.m_Pitch = -(m_TelemetryData->Pitch * 180.0 / _PI) / 7.69 * 128.0 * 2 + 128;//최대각 7.69
					m_Geometry.m_Heave = cos(m_TelemetryData->Roll) * m_TelemetryData->Acceleration[1] * 100.0 + 128;
					*/

					m_Geometry.m_Speed = m_TelemetryData->Speed;
					m_Geometry.m_EnginRPM = m_TelemetryData->SpeedofEngine * 10.0;

					m_Yaw[0] = m_TelemetryData->PitchVector[1] * m_TelemetryData->RollVector[2] - m_TelemetryData->PitchVector[2] * m_TelemetryData->RollVector[1];
					m_Yaw[1] = m_TelemetryData->PitchVector[2] * m_TelemetryData->RollVector[0] - m_TelemetryData->PitchVector[0] * m_TelemetryData->RollVector[2];
					m_Yaw[2] = m_TelemetryData->PitchVector[0] * m_TelemetryData->RollVector[1] - m_TelemetryData->PitchVector[1] * m_TelemetryData->RollVector[0];

					/*
					m_Geometry.m_Sway =
						(((m_TelemetryData->PositionofSuspensionFrontLeft + m_TelemetryData->PositionofSuspensionRearLeft) / 2.0) -
						((m_TelemetryData->PositionofSuspensionFrontRight + m_TelemetryData->PositionofSuspensionRearRight) / 2.0)) * -0.5 +
						m_TelemetryData->GForceLateral * 12;
					m_Geometry.m_Sway += m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->GForceLateral * 10);
					*/

					if (fabs(m_TelemetryData->GForceLateral) <= 0.5) {
						m_Geometry.m_Sway =
							//(((m_TelemetryData->PositionofSuspensionFrontLeft + m_TelemetryData->PositionofSuspensionRearLeft) / 2.0) -
							//((m_TelemetryData->PositionofSuspensionFrontRight + m_TelemetryData->PositionofSuspensionRearRight) / 2.0)) * -0.5 +
							m_TelemetryData->GForceLateral * 30;//12
					}
					else {
						if (m_TelemetryData->GForceLateral >= 0) {
							m_Geometry.m_Sway = 15 +
								//(((m_TelemetryData->PositionofSuspensionFrontLeft + m_TelemetryData->PositionofSuspensionRearLeft) / 2.0) -
								//((m_TelemetryData->PositionofSuspensionFrontRight + m_TelemetryData->PositionofSuspensionRearRight) / 2.0)) * -0.5 +
								(m_TelemetryData->GForceLateral - 0.5) * 15;
						}
						else {
							m_Geometry.m_Sway = -15 +
								//(((m_TelemetryData->PositionofSuspensionFrontLeft + m_TelemetryData->PositionofSuspensionRearLeft) / 2.0) -
								//((m_TelemetryData->PositionofSuspensionFrontRight + m_TelemetryData->PositionofSuspensionRearRight) / 2.0)) * -0.5 +
								(m_TelemetryData->GForceLateral + 0.5) * 15;
						}
					}
					m_Geometry.m_Sway += m_MotionFilter.Do_CollisionFilter(_DOF_SWAY, m_TelemetryData->GForceLateral * 10);
					
					m_Geometry.m_SuspensionPitch = m_MotionFilter.Do_HighPassFilter(_DOF_SURGE, (((m_TelemetryData->PositionofSuspensionFrontLeft + m_TelemetryData->PositionofSuspensionFrontRight) / 2.0) -
						((m_TelemetryData->PositionofSuspensionRearLeft + m_TelemetryData->PositionofSuspensionRearRight) / 2.0)) * 5);//0.2
					//if (m_TelemetryData->Speed < 60) m_Geometry.m_SuspensionPitch *= (m_TelemetryData->Speed / 60);//저속일 때 너무 달가닥 거려 속도가 느릴수록 서스펜션 적용안함
					double CollisionPitch = m_MotionFilter.Do_CollisionFilter(_DOF_SURGE, m_TelemetryData->GForceLongitudinal * -20);
					//m_Geometry.m_Surge = m_Geometry.m_SuspensionPitch + m_TelemetryData->GForceLongitudinal * -40 + CollisionPitch;
					//m_Geometry.m_Surge = m_Geometry.m_SuspensionPitch + m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData->GForceLongitudinal * -60) + CollisionPitch;
					m_Geometry.m_Surge = m_MotionFilter.Do_LowPassFilter(_DOF_SURGE, m_TelemetryData->GForceLongitudinal * -60) + CollisionPitch;
					
					// 경사 또는 비탈길의 느낌처리   - (m_TelemetryData->PitchVector[1] * _CONVERT_RAD_PITCH)
					//TRACE(_T("\n %f %f %f "), m_TelemetryData->RollVector[0] * _CONVERT_RAD_ROLL, m_TelemetryData->RollVector[1] * _CONVERT_RAD_ROLL, m_TelemetryData->RollVector[2] * _CONVERT_RAD_ROLL);
					m_Geometry.m_Roll = -(m_TelemetryData->RollVector[1] * _CONVERT_RAD_ROLL_HALF);
					m_Geometry.m_Pitch = -(m_TelemetryData->PitchVector[1] * _CONVERT_RAD_PITCH);
					m_Geometry.m_Pitch += m_Geometry.m_SuspensionPitch;
					m_Geometry.m_Yaw = -(m_TelemetryData->RollVector[2] * _CONVERT_RAD_ROLL);
					//m_Geometry.m_Yaw = atan2(m_TelemetryData->PitchVector[0] , m_TelemetryData->PitchVector[1]) * 50.0;

					m_Geometry.m_Heave = ((m_TelemetryData->PositionofSuspensionFrontLeft + m_TelemetryData->PositionofSuspensionRearLeft
						+ m_TelemetryData->PositionofSuspensionFrontRight + m_TelemetryData->PositionofSuspensionRearRight) + 160.0) / 4.0 * -1 - m_HeaveReference;
					m_Geometry.m_Heave += m_MotionFilter.Do_CollisionFilter(_DOF_HEAVE, m_Geometry.m_Heave);

					if (m_TelemetryData->Speed < 1 && gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle != 0) {
						if (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle > 0) {

							if (m_TelemetryData->SpeedofEngine > 0)
								m_Geometry.m_Pitch += (((rand() % 20000) / (m_TelemetryData->SpeedofEngine * 10.0) * 2.5) - 16) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / 5.0);
							else
								m_Geometry.m_Pitch += 0;
						}
						else {
							if (m_TelemetryData->SpeedofEngine > 0)
								m_Geometry.m_Pitch += (((rand() % int(m_TelemetryData->SpeedofEngine * 10.0)) / 280 - 16.0) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInIdle / -5.0));
							else
								m_Geometry.m_Pitch += 0;
						}
					}

					// tacking loss 처리
					m_Geometry.m_TractionLoss = m_MotionFilter.Do_TractionLossFilterSway(m_TelemetryData->GForceLateral, m_TelemetryData->GForceLongitudinal, m_TelemetryData->GForceLateral * 6);
					// jump시 Heave에 대한 차량 높이 처리
					double jumpvector = m_MotionFilter.Do_JumpFilter(
						(m_TelemetryData->PositionofSuspensionFrontLeft + m_TelemetryData->PositionofSuspensionRearLeft
							+ m_TelemetryData->PositionofSuspensionFrontRight + m_TelemetryData->PositionofSuspensionRearRight) / 4, m_TelemetryData->Position[1], m_TelemetryData->RollVector[1], m_TelemetryData->PitchVector[1]);
					m_Geometry.m_Heave += jumpvector;
					//m_Geometry.m_Pitch -= (jumpvector < 0 ? (jumpvector / 1.5) : 0);//앞으로 꺽이는것만처리
					if (m_MotionFilter.m_bJumpEffect == true) {
						//TRACE(_T("\n %lu %f %f "), clock(), m_Geometry.m_Pitch, (m_MotionFilter.m_JumpCarPositionPitchReference - m_TelemetryData->PitchVector[1]) * _CONVERT_RAD_PITCH);
						m_Geometry.m_Roll += (m_MotionFilter.m_JumpCarPositionRollReference - m_TelemetryData->RollVector[1]) * _CONVERT_RAD_ROLL_HALF;
						// 경사 또는 비탈길의 느낌처리를 이미 했으므로 삭제
						//m_Geometry.m_Pitch += (m_MotionFilter.m_JumpCarPositionPitchReference - m_TelemetryData->PitchVector[1]) * 300;
						if (m_Geometry.m_Heave < (50 - 127)) m_Geometry.m_Heave = (50 - 127);//착지 중에 아래까지 완전히 내려가 있으면 땅에 닿을 때의 충격표현이 안될 수 있어 제한해야한다. 
					}

					// 속도가 60km이상 주행 중일 때 미세한 진동을 발생시켜 도로에 따라 전혀 진동이 발생되지 않는 구간을 처리한다.
					// 점프 중에는 노면에 닿아 있지 않으므로 진동처리를 하지 않는다.
					if (m_MotionFilter.m_bJumpEffect == false && gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing > 0) {
						double speed = _CONVERT_SPEED_MILE_KM(m_TelemetryData->Speed);
						if (speed > 60) {
							m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0);
						}
						else {
							m_Geometry.m_Pitch += ((rand() % 50) - 25) * (gINI.m_GameData[gINI.m_PlayMode].VibrationRateInRacing / 10.0 * (speed / 60.0));
						}
					}

					DoEvent(this, CPluginGame::PM_TELEMETRYDATA, (LPARAM)m_TelemetryData, NULL);
					_TimerReset(m_Timer);
				}
				else {
					m_bGameStart = false;
					DoEvent(this, PM_GAMEEND, NULL, NULL);
					gMotion->MoveHome();
					gMotion->WaitResponse();
					m_nGameStep = 0;
				}
				break;
			}
			break;
		}
	}
extfunc:;
	CAsyncSocket::OnReceive(nErrorCode);
}

/*
double CPluginDirtRally::Do_HighPassFilter(double Value)
{
#define _FILTER_LIMIT 10
	static double prevValue = 0, sumDelta = 0;
	double delta;

	delta = Value - prevValue;

	sumDelta += delta;

	if (sumDelta > _FILTER_LIMIT) sumDelta = _FILTER_LIMIT;
	else if (sumDelta < -_FILTER_LIMIT) sumDelta = -_FILTER_LIMIT;

	prevValue = Value;

	return sumDelta;
}


double CPluginDirtRally::Do_LowPassFilter(double Value)
{
	static double prevValue = 0;

	double _LF_K1 = 0.4;
	double LPF;

	LPF = prevValue * (1.0 - _LF_K1) + Value * _LF_K1;
	prevValue = LPF;
	return LPF;
}

double CPluginDirtRally::Do_CollisionFilter(int DOF, double Value)
{
	static double prevValue[3] = { 0,0,0 }, sumDelta[3] = { 0,0,0 };
	static bool bCollision[3] = { false,false,false };
	static long TimerCollisionEffect[3];
	double delta;

	delta = Value - prevValue[DOF];

	sumDelta[DOF] += delta;

	if (sumDelta[DOF] > 128) sumDelta[DOF] = 128;
	else if (sumDelta[DOF] < -128) sumDelta[DOF] = -128;

	//TRACE(_T("%0.3f\n"), sumDelta);

	prevValue[DOF] = Value;

	if (bCollision[DOF] == false) {
		if (sumDelta[DOF] >= 128 || sumDelta[DOF] <= -128) {
			bCollision[DOF] = true;
			sumDelta[DOF] = 0;
			_TimerReset(TimerCollisionEffect[DOF]);
			return sumDelta[DOF] > 0 ? 255 : -255;
		}
	}
	else {
		if (_GetTimer(TimerCollisionEffect[DOF]) > 200) {
			sumDelta[DOF] = 0;
			bCollision[DOF] = false;
			return 0;
		}
		return sumDelta[DOF] > 0 ? 255 : -255;
	}
	return 0;
}
*/

/*
void CPluginDirtRally::accel_limit(float *x, float *y, float *y_out, float limit, int size)
{
	float v1, v2, a;
	int i, state;

	y_out[0] = y[0];
	y_out[1] = y[1];

	for (i = 2; i < size; i++)
	{
		v1 = (y[i - 1] - y[i - 2]) / (x[i - 1] - x[i - 2]);
		v2 = (y[i] - y[i - 1]) / (x[i] - x[i - 1]);
		a = (v2 - v1) / (x[i] - x[i - 1]);
		if (a > 0 && a > limit)
		{
			y_out[i] = limit * (x[i - 1] - x[i - 2]) * (x[i] - x[i - 1]) + 2 * y[i - 1] - y[i - 2];
			y[i] = y_out[i];
			state = 1;
		}
		else if (a < 0 && a < -limit)
		{
			y_out[i] = -limit * (x[i - 1] - x[i - 2]) * (x[i] - x[i - 1]) + 2 * y[i - 1] - y[i - 2];
			y[i] = y_out[i];
			state = 2;
		}
		else
		{
			y_out[i] = y[i];
			state = 3;
		}
		//printf ("%d, %10.1f, %10.1f, %10.1f, %10.1f, %10.1f\n", state, v1, v2, a, y[i], y_out[i]);
	}
}

void CPluginDirtRally::vel_limit(float *x, float *y, float *y_out, float limit, int size)
{
	float a;
	int i, state;

	y_out[0] = y[0];

	for (i = 1; i < size; i++)
	{
		a = (y[i] - y[i - 1]) / (x[i] - x[i - 1]);
		if (a > 0 && a > limit)
		{
			y_out[i] = limit * (x[i] - x[i - 1]) + y[i - 1];
			y[i] = y_out[i];
			state = 1;
		}
		else if (a < 0 && a < -limit)
		{
			y_out[i] = -limit * (x[i] - x[i - 1]) + y[i - 1];
			y[i] = y_out[i];
			state = 2;
		}
		else
		{
			y_out[i] = y[i];
			state = 3;
		}
		//printf ("%d, %10.1f, %10.1f, %10.1f\n", state, a, y[i], y_out[i]);
	}
}
*/

/*

int time;
ioBuffer.ReadInt(time);
ioBuffer.ReadFloat(pInfo->angularVelocityX);
ioBuffer.ReadFloat(pInfo->angularVelocityY);
ioBuffer.ReadFloat(pInfo->angularVelocityZ);
ioBuffer.ReadFloat(pInfo->heading);
ioBuffer.ReadFloat(pInfo->pitch);
ioBuffer.ReadFloat(pInfo->roll);
ioBuffer.ReadFloat(pInfo->accelerationX);
ioBuffer.ReadFloat(pInfo->accelerationY);
ioBuffer.ReadFloat(pInfo->accelerationZ);
ioBuffer.ReadFloat(pInfo->velocityX);
ioBuffer.ReadFloat(pInfo->velocityY);
ioBuffer.ReadFloat(pInfo->velocityZ);
ioBuffer.ReadInt(pInfo->posX);
ioBuffer.ReadInt(pInfo->posY);
ioBuffer.ReadInt(pInfo->posZ);

int id;
ioBuffer.ReadInt(id);

double CodeMasterTelemetryInfo::GetYaw()
{
return heading * 180 / PI;
}

double CodeMasterTelemetryInfo::GetPitch()
{
return pitch * 180 / PI;
}

double CodeMasterTelemetryInfo::GetRoll()
{
if (roll > 0)
return (roll * 180 / PI - 90);
else
return (-roll * 180 / PI - 90);
}

double CodeMasterTelemetryInfo::GetSurge()
{
return (cos(heading) * accelerationY - sin(heading) * accelerationX);
}

double CodeMasterTelemetryInfo::GetSway()
{
return -(cos(heading) * accelerationX + sin(heading) * accelerationY);
}

double CodeMasterTelemetryInfo::GetHeave()
{
return -cos(roll) * accelerationZ;
}
*/