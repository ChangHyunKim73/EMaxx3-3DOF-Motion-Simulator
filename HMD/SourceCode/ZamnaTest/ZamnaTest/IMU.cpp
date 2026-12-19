#include "stdafx.h"
#include "IMU.h"
#include <math.h>
#include <memory.h>

#define TIMER_CNT_PER_SECf  (64000000.0f/4.0f/256.0f)
#define BETA_DEF_INIT        1.0f //0.1f     /* 2 * proportional gain, Kp */
#define BETA_DEF_RUN        0.05f //0.1f     /* 2 * proportional gain, Kp */

#define q0  m_imu_cntx.quaternion[0]
#define q1  m_imu_cntx.quaternion[1]
#define q2  m_imu_cntx.quaternion[2]
#define q3  m_imu_cntx.quaternion[3]

#define DPRINT(A)
#define Deg2Rad(Angle)	(Angle * 3.14159265358979 / 180.0)

/*
OUTPUT_READABLE_REALACCEL
-> display real acceleration, adjusted to remove gravity

GetQuaternion   (&q);
GetAccel        (&accelSensor);
GetGravity      (&gravity, &q);
GetLinearAccel  (&accelReal, &accelSensor, &gravity);

OUTPUT_READABLE_WORLDACCEL
-> display initial world-frame acceleration, adjusted to remove gravity
and rotated based on known orientation from quaternion

GetQuaternion   (&q);
GetAccel        (&accelSensor);
GetGravity      (&gravity, &q);
GetLinearAccel  (&accelReal, &accelSensor, &gravity);
GetLinearAccelInWorld(&accelWorld, &accelReal, &q);
*/
//LARGE_INTEGER freq2, start2, start3, end2;

CIMU::CIMU()
{
	g[0] = 1.0;
	g[1] = g[2] = g[3] = 0;
	m_Roll_Base = m_Pitch_Base = m_Yaw_Base = 0;
}

CIMU::~CIMU()
{
}


float CIMU::invSqrt(float x)
{
	float halfx = 0.5f * x;
	float y = x;
	long i = *(long*)&y;
	i = 0x5f3759df - (i >> 1);
	y = *(float*)&i;
	y = y * (1.5f - (halfx * y * y));
	return y;
}

void CIMU::vectorProduct(double *qo, double *qi1, double *qi2)
{
	/*
	Quaternion multiplication is defined by:
	(Q1 * Q2).w = (w1w2 - x1x2 - y1y2 - z1z2)
	(Q1 * Q2).x = (w1x2 + x1w2 + y1z2 - z1y2)
	(Q1 * Q2).y = (w1y2 - x1z2 + y1w2 + z1x2)
	(Q1 * Q2).z = (w1z2 + x1y2 - y1x2 + z1w2
	*/

	qo[0] = qi1[0] * qi2[0] - qi1[1] * qi2[1] - qi1[2] * qi2[2] - qi1[3] * qi2[3];
	qo[1] = qi1[0] * qi2[1] + qi1[1] * qi2[0] + qi1[2] * qi2[3] - qi1[3] * qi2[2];
	qo[2] = qi1[0] * qi2[2] - qi1[1] * qi2[3] + qi1[2] * qi2[0] + qi1[3] * qi2[1];
	qo[3] = qi1[0] * qi2[3] + qi1[1] * qi2[2] - qi1[3] * qi2[1] + qi1[3] * qi2[0];
}

int CIMU::matInverse3x3(double a[3][3], double invA[3][3])
{
	double det;
	det = a[0][0] * a[1][1] * a[2][2] + a[1][0] * a[2][1] * a[0][2] + a[2][0] * a[0][1] * a[1][2]
		- a[0][0] * a[2][1] * a[1][2] - a[2][0] * a[1][1] * a[0][2] - a[1][0] * a[0][1] * a[2][2];

	if (det == 0) {
		//DPRINT("det is zero. inverse failed\n");
		return 0;
	}
	det = 1 / det;

	invA[0][0] = det * (a[1][1] * a[2][2] - a[1][2] * a[2][1]);
	invA[0][1] = det * (a[0][2] * a[2][1] - a[0][1] * a[2][2]);
	invA[0][2] = det * (a[0][1] * a[1][2] - a[0][2] * a[1][1]);

	invA[1][0] = det * (a[1][2] * a[2][0] - a[1][0] * a[2][2]);
	invA[1][1] = det * (a[0][0] * a[2][2] - a[0][2] * a[2][0]);
	invA[1][2] = det * (a[0][2] * a[1][0] - a[0][0] * a[1][2]);

	invA[2][0] = det * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
	invA[2][1] = det * (a[0][1] * a[2][0] - a[0][0] * a[2][1]);
	invA[2][2] = det * (a[0][0] * a[1][1] - a[0][1] * a[1][0]);
	return 1;
}

void CIMU::matMultiply3x3(double a[3][3], double b[3][3], double c[3][3])
{
	c[0][0] = a[0][0] * b[0][0] + a[0][1] * b[1][0] + a[0][2] * b[2][0];
	c[0][1] = a[0][0] * b[0][1] + a[0][1] * b[1][1] + a[0][2] * b[2][1];
	c[0][2] = a[0][0] * b[0][2] + a[0][1] * b[1][2] + a[0][2] * b[2][2];

	c[1][0] = a[1][0] * b[0][0] + a[1][1] * b[1][0] + a[1][2] * b[2][0];
	c[1][1] = a[1][0] * b[0][1] + a[1][1] * b[1][1] + a[1][2] * b[2][1];
	c[1][2] = a[1][0] * b[0][2] + a[1][1] * b[1][2] + a[1][2] * b[2][2];

	c[2][0] = a[2][0] * b[0][0] + a[2][1] * b[1][0] + a[2][2] * b[2][0];
	c[2][1] = a[2][0] * b[0][1] + a[2][1] * b[1][1] + a[2][2] * b[2][1];
	c[2][2] = a[2][0] * b[0][2] + a[2][1] * b[1][2] + a[2][2] * b[2][2];
}

void CIMU::matPrint3x3(char *str, double in[3][3])
{
	int i, j;

	//DPRINT("%s\n", str);
	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < 3; j++)
		{
			//DPRINT("%.3f ", in[i][j]);
		}
		//DPRINT("\n");
	}
}

void CIMU::curveFitting(double *x, double *y, int n, double *a, double *b)
{
	int i;
	double sum_x, sum_x_2, sum_y, sum_xy;
	double det;

	sum_x = sum_x_2 = sum_y = sum_xy = 0;
	for (i = 0; i < n; i++)
	{
		sum_x += x[i];
		sum_x_2 += x[i] * x[i];
		sum_y += y[i];
		sum_xy += x[i] * y[i];
	}

	det = 1 / (n*sum_x_2 - sum_x*sum_x);
	*a = det * (-sum_x * sum_y + n * sum_xy);
	*b = det * (sum_x_2 * sum_y - sum_x * sum_xy);
}

double CIMU::getCaledValue(int type, double in)
{
	return m_cal_info.a[type] * in + m_cal_info.b[type];
}

double CIMU::getCalValue(int type, double x)
{
	return m_cal_info.a[type] * x + m_cal_info.b[type];
}

void CIMU::setCalValue(int type, double *x, double *y, int n)
{
	curveFitting(x, y, n, &m_cal_info.a[type], &m_cal_info.b[type]);
	//DPRINT("cal type%d, a=%f, b=%f\n", type, m_cal_info.a[type], m_cal_info.b[type]);
}

/*
Cross talk matrix generation
[CT][OUT]=[IN]
[CT] = [IN]([OUT]^-1)
*/
void CIMU::setCrossTalk(double in[3][3], double out[3][3])
{
	double invOut[3][3];
	int i, j;

	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < 3; j++)
		{
			out[i][j] = getCaledValue(i, out[i][j]);
		}
	}

	if (!matInverse3x3(out, invOut))
	{
		//DPRINT("Cannot create inverse matrix !\n");
		return;
	}

	matMultiply3x3(in, invOut, m_cal_info.ct);

	matPrint3x3("Cross Talk Matrix", m_cal_info.ct);
}

void CIMU::getCrossTalkedValue(double *in, double *out)
{
#define M m_cal_info.ct

	out[0] = M[0][0] * in[0] + M[0][1] * in[1] + M[0][2] * in[2];
	out[1] = M[1][0] * in[0] + M[1][1] * in[1] + M[1][2] * in[2];
	out[2] = M[2][0] * in[0] + M[2][1] * in[1] + M[2][2] * in[2];
}

void CIMU::getCalCrossTalkedValue(double *in, double *out)
{
	int i;

	for (i = 0; i < 3; i++)
	{
		in[i] = getCalValue(i, in[i]);
	}
	getCrossTalkedValue(in, out);
}


void CIMU::getHistoryDataAndFilter(double *data)
{
	FILTER  *pFlt = &m_imu_cntx.accelFilter;
	UINT8   i, j;

	memcpy(pFlt->xHist[pFlt->histIndex], m_fdata[ACCEL_S], 3 * 4);

	if (pFlt->histIndex == (HIST_DEPTH - 1))
	{
		pFlt->bAct = 1;
	}

	pFlt->histIndex = (pFlt->histIndex + 1) & (HIST_DEPTH - 1);

	if (pFlt->bAct)
	{
		for (j = 0; j < 3; j++)
		{
			data[j] = 0;

			for (i = 0; i < HIST_DEPTH; i++)
			{
				data[j] += pFlt->xHist[i][j];
			}
			data[j] = data[j] * 0.25f * (1.0f - 0.3f) + pFlt->yPre[j] * (0.3f);
			pFlt->yPre[j] = data[j];
		}
		memcpy(&data[3], m_imu_cntx.preGyro, 3 * 4);
	}
	else
	{
		memcpy(data, m_fdata[ACCEL_S], 3 * 4);
		memcpy(&data[3], m_fdata[GYRO], 3 * 4);
	}

	memcpy(m_imu_cntx.preGyro, m_fdata[GYRO], 3 * 4);
}

void CIMU::getRotateVectorFromQuaternion(double *vInOut, double *qIn)
{
	/*
	http://www.cprogramming.com/tutorial/3d/quaternions.html
	http://www.euclideanspace.com/maths/algebra/realNormedAlgebra/quaternions/transforms/index.htm
	http://content.gpwiki.org/index.php/OpenGL:Tutorials:Using_Quaternions_to_represent_rotation
	^ or: http://webcache.googleusercontent.com/search?q=cache:xgJAp3bDNhQJ:content.gpwiki.org/index.php/OpenGL:Tutorials:Using_Quaternions_to_represent_rotation&hl=en&gl=us&strip=1

	P_out = q * P_in * conj(q)
	- P_out is the output vector
	- q is the orientation quaternion
	- P_in is the input vector (a*aReal)
	- conj(q) is the conjugate of the orientation quaternion (q=[w,x,y,z], q*=[w,-x,-y,-z])
	*/

	double qP[4] = { 0, vInOut[0], vInOut[1], vInOut[2] }, qPo[4], qConj[4];

	vectorProduct(qPo, qIn, qP);

	qConj[0] = qIn[0];
	qConj[1] = -qIn[1];
	qConj[2] = -qIn[2];
	qConj[3] = -qIn[3];

	vectorProduct(qP, qPo, qConj);

	vInOut[0] = qP[1];
	vInOut[1] = qP[2];
	vInOut[2] = qP[3];
}

void CIMU::GetLinearAccel(double *vAccelReal, double *vAccelSensor, double *vGravity)
{
	vAccelReal[0] = vAccelSensor[0] - vGravity[0];
	vAccelReal[1] = vAccelSensor[1] - vGravity[1];
	vAccelReal[2] = vAccelSensor[2] - vGravity[2];
}

void CIMU::GetLinearAccelInWorld(double *vAccelWorld, double *vAccelReal)
{
	/* rotate measured 3D acceleration vector into original state
	frame of reference based on orientation quaternion */
	memcpy((void*)vAccelWorld, (void*)vAccelReal, sizeof(double) * 3);
	getRotateVectorFromQuaternion(vAccelWorld, m_imu_cntx.quaternion);
}

void CIMU::GetGravity(double *gravity)
{
	gravity[0] = 2 * (q1*q3 - q0*q2);
	gravity[1] = 2 * (q0*q1 + q2*q3);
	gravity[2] = q0*q0 - q1*q1 - q2*q2 + q3*q3;
}

void CIMU::GetEuler(double *data)
{
	m_Yaw = data[0] = atan2(2 * (q1*q2 + q0*q3), q0*q0 + q1*q1 - q2*q2 - q3*q3);    /* yaw */
	m_Pitch = data[1] = asin(-2 * (q1*q3 - q0*q2));                             /* pitch */
	m_Roll = data[2] = atan2(2 * (q2*q3 + q0*q1), q0*q0 - q1*q1 - q2*q2 + q3*q3);// -(90.0 * 3.141592 / 180.0);;    /* roll */
}

void CIMU::GetPosistion(double *data)
{
	data[0] = m_imu_cntx.posWorld[0];
	data[1] = m_imu_cntx.posWorld[1];
	data[2] = m_imu_cntx.posWorld[2];
}

void CIMU::GetVelocity(double *data)
{
	data[0] = m_imu_cntx.velWorld[0];
	data[1] = m_imu_cntx.velWorld[1];
	data[2] = m_imu_cntx.velWorld[2];
}

void CIMU::GetAccelWorld(double *wdata)
{
	wdata[0] = m_imu_cntx.accelWorld[0];
	wdata[1] = m_imu_cntx.accelWorld[1];
	wdata[2] = m_imu_cntx.accelWorld[2];
}

void CIMU::GetAccelLinear(double *ldata)
{
	ldata[0] = m_imu_cntx.accelLinear[0];
	ldata[1] = m_imu_cntx.accelLinear[1];
	ldata[2] = m_imu_cntx.accelLinear[2];
}


double CIMU::HPF(double pre_hpf, double cur, double pre, double cof)
{
	return (pre_hpf + (cur - pre))*cof;
}

void CIMU::GetAttitudeAndAccelerationInWorldCoord(void)
{
	GetEuler(m_imu_cntx.eulerAngle);
	GetGravity(m_imu_cntx.gravity);

#if 1
	GetLinearAccel(m_imu_cntx.accelLinear, m_fdata[ACCEL_S], m_imu_cntx.gravity);
	GetLinearAccelInWorld(m_imu_cntx.accelWorld, m_imu_cntx.accelLinear);
#else
	UINT8 i;

	if (m_imu_cntx.delayCnt)
	{
		m_imu_cntx.delayCnt--;
	}
	else
	{
		GetLinearAccel(m_imu_cntx.accelLinear, m_fdata[ACCEL_S], m_imu_cntx.preGravity[DELAY_NO]);
		GetLinearAccelInWorld(m_imu_cntx.accelWorld, m_imu_cntx.accelLinear);
	}

	for (i = DELAY_NO; i > 0; i--)
	{
		m_imu_cntx.preGravity[i][0] = m_imu_cntx.preGravity[i - 1][0];
		m_imu_cntx.preGravity[i][1] = m_imu_cntx.preGravity[i - 1][1];
		m_imu_cntx.preGravity[i][2] = m_imu_cntx.preGravity[i - 1][2];
	}
	m_imu_cntx.preGravity[0][0] = m_imu_cntx.gravity[0];
	m_imu_cntx.preGravity[0][1] = m_imu_cntx.gravity[1];
	m_imu_cntx.preGravity[0][2] = m_imu_cntx.gravity[2];
#endif    
}

double CIMU::DoLPF(UINT8 idx, double val)
{
	return val;
#define FIX_P   8

	static UINT8 flag[9] = { 1,1,1,1,1,1,1,1,1 };
	static double preVal[9];
	double curVal = val;

	if (flag[idx])
	{
		flag[idx] = 0;
		preVal[idx] = curVal;
		return val;
	}
	//curVal = (preVal[idx] * (10 - 1) + curVal * 1) / 10;
	curVal = preVal[idx] * (1.0 - 0.001) + curVal * 0.001;
	preVal[idx] = curVal;
	return curVal;
}

void CIMU::AccelHPF(void)
{
	UINT8 i;
	for (i = 0; i < 3; i++)
	{
		m_imu_cntx.accelWorld_hpf[i] = (m_imu_cntx.accelWorld_hpf[i] +
			(m_imu_cntx.accelWorld[i] - m_imu_cntx.preAccelWorld[i]))* 1.0f;

		m_imu_cntx.preAccelWorld[i] = m_imu_cntx.accelWorld[i];
	}
}

void CIMU::VellHPF(void)
{
	UINT8 i;
	for (i = 0; i < 3; i++)
	{
		m_imu_cntx.velWorld_hpf[i] = (m_imu_cntx.velWorld_hpf[i] +
			(m_imu_cntx.velWorld - m_imu_cntx.preVelWorld))* 1.0f;

		m_imu_cntx.preVelWorld[i] = m_imu_cntx.velWorld[i];
	}
}

void CIMU::GetVelocityAndPositionInWorldCoord(double sampleTime)
{
	double abs_accel;
	UINT8 i;

#if 0
#define FA0    m_imu_cntx.accelWorld_hpf[0]
#define FA1    m_imu_cntx.accelWorld_hpf[1]
#define FA2    m_imu_cntx.accelWorld_hpf[2]   

	for (i = 0; i < 3; i++)
	{
		//CIMU::DoLPF (i, m_imu_cntx.accelWorld[i]);
		m_imu_cntx.accelWorld_hpf[i] = CIMU::HPF(m_imu_cntx.accelWorld_hpf[i], m_imu_cntx.accelWorld[i], m_imu_cntx.preAccelWorld[i], 0.995);
		m_imu_cntx.preAccelWorld[i] = m_imu_cntx.accelWorld[i];
	}

#else
#define FA0    m_imu_cntx.accelWorld[0]
#define FA1    m_imu_cntx.accelWorld[1]
#define FA2    m_imu_cntx.accelWorld[2]   
#endif

	abs_accel = (double)sqrt(FA0*FA0 + FA1*FA1 + FA2*FA2);

	if (abs_accel > 0.1)
	{
		m_imu_cntx.velWorld[0] += FA0 * sampleTime * GRAVITY;
		m_imu_cntx.velWorld[1] += FA1 * sampleTime * GRAVITY;
		m_imu_cntx.velWorld[2] += FA2 * sampleTime * GRAVITY;
	}
	else
	{
		m_imu_cntx.velWorld[0] = 0;
		m_imu_cntx.velWorld[1] = 0;
		m_imu_cntx.velWorld[2] = 0;
	}

	for (i = 0; i < 3; i++)
	{
		m_imu_cntx.velWorld_hpf[i] = CIMU::HPF(m_imu_cntx.velWorld_hpf[i], m_imu_cntx.velWorld[i], m_imu_cntx.preVelWorld[i], 0.2f);
	}

#if 0
#define FV0    m_imu_cntx.velWorld_hpf[0]
#define FV1    m_imu_cntx.velWorld_hpf[1]
#define FV2    m_imu_cntx.velWorld_hpf[2]   
#else
#define FV0    m_imu_cntx.velWorld[0]
#define FV1    m_imu_cntx.velWorld[1]
#define FV2    m_imu_cntx.velWorld[2]   
#endif

	m_imu_cntx.posWorld[0] += FV0 * sampleTime;
	m_imu_cntx.posWorld[1] += FV1 * sampleTime;
	m_imu_cntx.posWorld[2] += FV2 * sampleTime;
}

void CIMU::Init(void)
{
	//QueryPerformanceFrequency(&m_tmr_freq);
	//QueryPerformanceCounter(&m_tmr_start);
	//QueryPerformanceFrequency(&freq2);
	//QueryPerformanceCounter(&start2);

	memset(&m_imu_cntx, 0x00, sizeof(m_imu_cntx));
	q0 = 1.0f;
	q1 = 0.0f;
	q2 = 0.0f;
	q3 = 0.0f;

	m_imu_cntx.delayCnt = DELAY_NO;

	_2q0mx = _2q0my = _2q0mz = _2q1mx = _2bx = _2bz = _4bx = _4bz = _2q0 = _2q1 =
		_2q2 = _2q3 = _2q0q2 = _2q2q3 = q0q0 = q0q1 = q0q2 = q0q3 = q1q1 = q1q2 = q1q3 =
		q2q2 = q2q3 = q3q3 = _4q0 = _4q1 = _4q2 = _8q1 = _8q2 = 0;
}


void CIMU::UpdateGyroSensor6DOF(double *Gyro,double *Accel)
{
	Gyro[0] = DoLPF(0, Gyro[0]);
	Gyro[1] = DoLPF(1, Gyro[1]);
	Gyro[2] = DoLPF(2, Gyro[2]);

	Accel[0] = DoLPF(3, Accel[0]);
	Accel[1] = DoLPF(4, Accel[1]);
	Accel[2] = DoLPF(5, Accel[2]);

	m_fdata[GYRO][0] = Gyro[0] * 3.1415926535 / 180.0;
	m_fdata[GYRO][1] = Gyro[1] * 3.1415926535 / 180.0;
	m_fdata[GYRO][2] = Gyro[2] * 3.1415926535 / 180.0;
	m_fdata[ACCEL_S][0] = Accel[0];
	m_fdata[ACCEL_S][1] = Accel[1];
	m_fdata[ACCEL_S][2] = Accel[2];

	Update6DOF(0.002);
}

void CIMU::UpdateGyroSensor9DOF(double *Gyro, double *Accel, double *Compass)
{
	//QueryPerformanceCounter(&m_tmr_end);
	//TRACE(_T("sTime:%lu nsec\n"),((m_tmr_end.QuadPart - m_tmr_start.QuadPart) * 1000000L / m_tmr_freq.QuadPart));
	//QueryPerformanceCounter(&m_tmr_start);
	//QueryPerformanceCounter(&end2);
	//start3 = start2;
	//QueryPerformanceCounter(&start2);
	//TRACE(_T("%lu usec\n"), (end2.QuadPart - start3.QuadPart) * 1000000L / freq2.QuadPart);

	Gyro[0] = DoLPF(0, Gyro[0]);
	Gyro[1] = DoLPF(1, Gyro[1]);
	Gyro[2] = DoLPF(2, Gyro[2]);

	Accel[0] = DoLPF(3, Accel[0]);
	Accel[1] = DoLPF(4, Accel[1]);
	Accel[2] = DoLPF(5, Accel[2]);

	Compass[0] = DoLPF(6, Compass[0]);
	Compass[1] = DoLPF(7, Compass[1]);
	Compass[2] = DoLPF(8, Compass[2]);

	m_fdata[GYRO][0] = Gyro[0] * 3.1415926535 / 180.0;
	m_fdata[GYRO][1] = Gyro[1] * 3.1415926535 / 180.0;
	m_fdata[GYRO][2] = Gyro[2] * 3.1415926535 / 180.0;
	m_fdata[ACCEL_S][0] = Accel[0];
	m_fdata[ACCEL_S][1] = Accel[1];
	m_fdata[ACCEL_S][2] = Accel[2];
	m_fdata[COMPASS][0] = Compass[0];
	m_fdata[COMPASS][1] = Compass[1];
	m_fdata[COMPASS][2] = Compass[2];

	Update9DOF(0.002);
}
/*********************  Madgwick algorithm ***************************/

/* use static keyword to prevent for stack overflow */

//void CIMU::Update6DOF(UINT16 timerCnt)
void CIMU::Update6DOF(double sampleTime)
{
	double recipNorm;
	double s0, s1, s2, s3;
	double qDot1, qDot2, qDot3, qDot4;
	double ax, ay, az, gx, gy, gz;
	//double sampleTime = ((double)timerCnt) / TIMER_CNT_PER_SECf;

#if 0
	double temp[6];
	getHistoryDataAndFilter(temp);
	gx = temp[3];
	gy = temp[4];
	gz = temp[5];
	ax = temp[0];
	ay = temp[1];
	az = temp[2];
#else
	gx = m_fdata[GYRO][0];
	gy = m_fdata[GYRO][1];
	gz = m_fdata[GYRO][2];
	ax = m_fdata[ACCEL_S][0];
	ay = m_fdata[ACCEL_S][1];
	az = m_fdata[ACCEL_S][2];
#endif

	/* Rate of change of quaternion from gyroscope */
	qDot1 = 0.5f * (-q1 * gx - q2 * gy - q3 * gz);
	qDot2 = 0.5f * (q0 * gx + q2 * gz - q3 * gy);
	qDot3 = 0.5f * (q0 * gy - q1 * gz + q3 * gx);
	qDot4 = 0.5f * (q0 * gz + q1 * gy - q2 * gx);

	/* Compute feedback only if accelerometer measurement valid (avoids NaN in accelerometer normalisation) */
	if (!((ax == 0.0f) && (ay == 0.0f) && (az == 0.0f)))
	{
		/* Normalise accelerometer measurement */
		recipNorm = invSqrt(ax * ax + ay * ay + az * az);
		ax *= recipNorm;
		ay *= recipNorm;
		az *= recipNorm;

		/* Auxiliary variables to avoid repeated arithmetic */
		_2q0 = 2.0f * q0;
		_2q1 = 2.0f * q1;
		_2q2 = 2.0f * q2;
		_2q3 = 2.0f * q3;
		_4q0 = 4.0f * q0;
		_4q1 = 4.0f * q1;
		_4q2 = 4.0f * q2;
		_8q1 = 8.0f * q1;
		_8q2 = 8.0f * q2;
		q0q0 = q0 * q0;
		q1q1 = q1 * q1;
		q2q2 = q2 * q2;
		q3q3 = q3 * q3;

		/* Gradient decent algorithm corrective step */
		s0 = _4q0 * q2q2 + _2q2 * ax + _4q0 * q1q1 - _2q1 * ay;
		s1 = _4q1 * q3q3 - _2q3 * ax + 4.0f * q0q0 * q1 - _2q0 * ay - _4q1 + _8q1 * q1q1 + _8q1 * q2q2 + _4q1 * az;
		s2 = 4.0f * q0q0 * q2 + _2q0 * ax + _4q2 * q3q3 - _2q3 * ay - _4q2 + _8q2 * q1q1 + _8q2 * q2q2 + _4q2 * az;
		s3 = 4.0f * q1q1 * q3 - _2q1 * ax + 4.0f * q2q2 * q3 - _2q2 * ay;

		/* normalise step magnitude */
		recipNorm = invSqrt(s0 * s0 + s1 * s1 + s2 * s2 + s3 * s3);
		s0 *= recipNorm;
		s1 *= recipNorm;
		s2 *= recipNorm;
		s3 *= recipNorm;

		/* Apply feedback step */
		qDot1 -= BETA_DEF_INIT * s0;
		qDot2 -= BETA_DEF_INIT * s1;
		qDot3 -= BETA_DEF_INIT * s2;
		qDot4 -= BETA_DEF_INIT * s3;

	}

	/* Integrate rate of change of quaternion to yield quaternion */
	q0 += qDot1 * sampleTime;
	q1 += qDot2 * sampleTime;
	q2 += qDot3 * sampleTime;
	q3 += qDot4 * sampleTime;

	/* Normalise quaternion */
	recipNorm = invSqrt(q0 * q0 + q1 * q1 + q2 * q2 + q3 * q3);

	q0 *= recipNorm;
	q1 *= recipNorm;
	q2 *= recipNorm;
	q3 *= recipNorm;

	GetAttitudeAndAccelerationInWorldCoord();
	GetVelocityAndPositionInWorldCoord(sampleTime);
}

//void CIMU::Update9DOF(UINT16 timerCnt)
void CIMU::Update9DOF(double sampleTime)
{
	static long init_count = 0;
	double recipNorm;
	double s0, s1, s2, s3;
	double qDot1, qDot2, qDot3, qDot4;
	double hx, hy;
	double ax, ay, az, gx, gy, gz, mx, my, mz;
	//double sampleTime = ((double)timerCnt) / TIMER_CNT_PER_SECf;

	gx = m_fdata[GYRO][0];
	gy = m_fdata[GYRO][1];
	gz = m_fdata[GYRO][2];
	ax = m_fdata[ACCEL_S][0];
	ay = m_fdata[ACCEL_S][1];
	az = m_fdata[ACCEL_S][2];
	mx = m_fdata[COMPASS][0];
	my = m_fdata[COMPASS][1];
	mz = m_fdata[COMPASS][2];

	/* Rate of change of quaternion from gyroscope */
	qDot1 = 0.5f * (-q1 * gx - q2 * gy - q3 * gz);
	qDot2 = 0.5f * (q0 * gx + q2 * gz - q3 * gy);
	qDot3 = 0.5f * (q0 * gy - q1 * gz + q3 * gx);
	qDot4 = 0.5f * (q0 * gz + q1 * gy - q2 * gx);

	/* Compute feedback only if accelerometer measurement valid (avoids NaN in accelerometer normalisation) */
	if (!((ax == 0.0f) && (ay == 0.0f) && (az == 0.0f)))
	{
		/* Normalise accelerometer measurement */
		recipNorm = invSqrt(ax * ax + ay * ay + az * az);
		ax *= recipNorm;
		ay *= recipNorm;
		az *= recipNorm;

		/* Normalise magnetometer measurement */
		recipNorm = invSqrt(mx * mx + my * my + mz * mz);
		mx *= recipNorm;
		my *= recipNorm;
		mz *= recipNorm;

		/* Auxiliary variables to avoid repeated arithmetic */
		_2q0mx = 2.0f * q0 * mx;
		_2q0my = 2.0f * q0 * my;
		_2q0mz = 2.0f * q0 * mz;
		_2q1mx = 2.0f * q1 * mx;
		_2q0 = 2.0f * q0;
		_2q1 = 2.0f * q1;
		_2q2 = 2.0f * q2;
		_2q3 = 2.0f * q3;
		_2q0q2 = 2.0f * q0 * q2;
		_2q2q3 = 2.0f * q2 * q3;
		q0q0 = q0 * q0;
		q0q1 = q0 * q1;
		q0q2 = q0 * q2;
		q0q3 = q0 * q3;
		q1q1 = q1 * q1;
		q1q2 = q1 * q2;
		q1q3 = q1 * q3;
		q2q2 = q2 * q2;
		q2q3 = q2 * q3;
		q3q3 = q3 * q3;

		/* Reference direction of Earth's magnetic field */
		hx = mx * q0q0 - _2q0my * q3 + _2q0mz * q2 + mx * q1q1 + _2q1 * my * q2 + _2q1 * mz * q3 - mx * q2q2 - mx * q3q3;
		hy = _2q0mx * q3 + my * q0q0 - _2q0mz * q1 + _2q1mx * q2 - my * q1q1 + my * q2q2 + _2q2 * mz * q3 - my * q3q3;
		_2bx = (double)sqrt(hx * hx + hy * hy);
		_2bz = -_2q0mx * q2 + _2q0my * q1 + mz * q0q0 + _2q1mx * q3 - mz * q1q1 + _2q2 * my * q3 - mz * q2q2 + mz * q3q3;
		_4bx = 2.0f * _2bx;
		_4bz = 2.0f * _2bz;

		/* Gradient decent algorithm corrective step */
		s0 = -_2q2 * (2.0f * q1q3 - _2q0q2 - ax) + _2q1 * (2.0f * q0q1 + _2q2q3 - ay) - _2bz * q2 * (_2bx * (0.5f - q2q2 - q3q3) + _2bz * (q1q3 - q0q2) - mx) + (-_2bx * q3 + _2bz * q1) * (_2bx * (q1q2 - q0q3) + _2bz * (q0q1 + q2q3) - my) + _2bx * q2 * (_2bx * (q0q2 + q1q3) + _2bz * (0.5f - q1q1 - q2q2) - mz);
		s1 = _2q3 * (2.0f * q1q3 - _2q0q2 - ax) + _2q0 * (2.0f * q0q1 + _2q2q3 - ay) - 4.0f * q1 * (1 - 2.0f * q1q1 - 2.0f * q2q2 - az) + _2bz * q3 * (_2bx * (0.5f - q2q2 - q3q3) + _2bz * (q1q3 - q0q2) - mx) + (_2bx * q2 + _2bz * q0) * (_2bx * (q1q2 - q0q3) + _2bz * (q0q1 + q2q3) - my) + (_2bx * q3 - _4bz * q1) * (_2bx * (q0q2 + q1q3) + _2bz * (0.5f - q1q1 - q2q2) - mz);
		s2 = -_2q0 * (2.0f * q1q3 - _2q0q2 - ax) + _2q3 * (2.0f * q0q1 + _2q2q3 - ay) - 4.0f * q2 * (1 - 2.0f * q1q1 - 2.0f * q2q2 - az) + (-_4bx * q2 - _2bz * q0) * (_2bx * (0.5f - q2q2 - q3q3) + _2bz * (q1q3 - q0q2) - mx) + (_2bx * q1 + _2bz * q3) * (_2bx * (q1q2 - q0q3) + _2bz * (q0q1 + q2q3) - my) + (_2bx * q0 - _4bz * q2) * (_2bx * (q0q2 + q1q3) + _2bz * (0.5f - q1q1 - q2q2) - mz);
		s3 = _2q1 * (2.0f * q1q3 - _2q0q2 - ax) + _2q2 * (2.0f * q0q1 + _2q2q3 - ay) + (-_4bx * q3 + _2bz * q1) * (_2bx * (0.5f - q2q2 - q3q3) + _2bz * (q1q3 - q0q2) - mx) + (-_2bx * q0 + _2bz * q2) * (_2bx * (q1q2 - q0q3) + _2bz * (q0q1 + q2q3) - my) + _2bx * q1 * (_2bx * (q0q2 + q1q3) + _2bz * (0.5f - q1q1 - q2q2) - mz);

		/* normalise step magnitude */
		recipNorm = invSqrt(s0 * s0 + s1 * s1 + s2 * s2 + s3 * s3);

		s0 *= recipNorm;
		s1 *= recipNorm;
		s2 *= recipNorm;
		s3 *= recipNorm;

		/* Apply feedback step */
		if (init_count > 2000) {
			qDot1 -= BETA_DEF_RUN * s0;
			qDot2 -= BETA_DEF_RUN * s1;
			qDot3 -= BETA_DEF_RUN * s2;
			qDot4 -= BETA_DEF_RUN * s3;
		}
		else {
			qDot1 -= BETA_DEF_INIT * s0;
			qDot2 -= BETA_DEF_INIT * s1;
			qDot3 -= BETA_DEF_INIT * s2;
			qDot4 -= BETA_DEF_INIT * s3;
			init_count++;
		}
	}

	/* Integrate rate of change of quaternion to yield quaternion */
	q0 += qDot1 * sampleTime;
	q1 += qDot2 * sampleTime;
	q2 += qDot3 * sampleTime;
	q3 += qDot4 * sampleTime;

	/* Normalise quaternion */
	recipNorm = invSqrt(q0 * q0 + q1 * q1 + q2 * q2 + q3 * q3);

	q0 *= recipNorm;
	q1 *= recipNorm;
	q2 *= recipNorm;
	q3 *= recipNorm;

	GetAttitudeAndAccelerationInWorldCoord();
	GetVelocityAndPositionInWorldCoord(sampleTime);

	if (init_count == 2000) {
		m_Roll_Base = m_Roll;
		m_Pitch_Base = m_Pitch;
		m_Yaw_Base = m_Yaw;
	}

	if (init_count > 2000) {
		m_Roll -= m_Roll_Base;
		m_Pitch -= m_Pitch_Base;
		m_Yaw -= m_Yaw_Base;
		m_imu_cntx.eulerAngle[0] = m_Yaw;
		m_imu_cntx.eulerAngle[1] = m_Pitch;
		m_imu_cntx.eulerAngle[2] = m_Roll;
	}
}


// ax,ay,az : Acceleration [G]
// gx,gy,gz : Gyro [degree/sec] -> conert to Radian
// mx,my,mz : Magnetometer [Gauss]  0.1uT(Tesla)->1mG(Gauss), Tesla값에 100을 나누면 Gauss 단위로 바뀐다.
void CIMU::MadgwickQuaternionUpdate(double samplingTime, double ax, double ay, double az, double gx, double gy, double gz, double mx, double my, double mz)
{
	double g1 = g[0], g2 = g[1], g3 = g[2], g4 = g[3];   // short name local variable for readability
	double norm;
	double hx, hy, _2bx, _2bz;
	double s1, s2, s3, s4;
	double qDot1, qDot2, qDot3, qDot4;

	// Auxiliary variables to avoid repeated arithmetic
	double _2g1mx;
	double _2g1my;
	double _2g1mz;
	double _2g2mx;
	double _4bx;
	double _4bz;
	double _2g1 = 2.0f * g1;
	double _2g2 = 2.0f * g2;
	double _2g3 = 2.0f * g3;
	double _2g4 = 2.0f * g4;
	double _2g1g3 = 2.0f * g1 * g3;
	double _2g3g4 = 2.0f * g3 * g4;
	double g1g1 = g1 * g1;
	double g1g2 = g1 * g2;
	double g1g3 = g1 * g3;
	double g1g4 = g1 * g4;
	double g2g2 = g2 * g2;
	double g2g3 = g2 * g3;
	double g2g4 = g2 * g4;
	double g3g3 = g3 * g3;
	double g3g4 = g3 * g4;
	double g4g4 = g4 * g4;

	gx *= (3.141592 / 180.0);
	gy *= (3.141592 / 180.0);
	gz *= (3.141592 / 180.0);

	// Normalise accelerometer measurement
	norm = sqrt(ax * ax + ay * ay + az * az);
	if (norm == 0.0f) return; // handle NaN
	norm = 1.0f / norm;
	ax *= norm;
	ay *= norm;
	az *= norm;

	// Normalise magnetometer measurement
	norm = sqrt(mx * mx + my * my + mz * mz);
	if (norm == 0.0f) return; // handle NaN
	norm = 1.0f / norm;
	mx *= norm;
	my *= norm;
	mz *= norm;

	// Reference direction of Earth's magnetic field
	_2g1mx = 2.0f * g1 * mx;
	_2g1my = 2.0f * g1 * my;
	_2g1mz = 2.0f * g1 * mz;
	_2g2mx = 2.0f * g2 * mx;
	hx = mx * g1g1 - _2g1my * g4 + _2g1mz * g3 + mx * g2g2 + _2g2 * my * g3 + _2g2 * mz * g4 - mx * g3g3 - mx * g4g4;
	hy = _2g1mx * g4 + my * g1g1 - _2g1mz * g2 + _2g2mx * g3 - my * g2g2 + my * g3g3 + _2g3 * mz * g4 - my * g4g4;
	_2bx = sqrt(hx * hx + hy * hy);
	_2bz = -_2g1mx * g3 + _2g1my * g2 + mz * g1g1 + _2g2mx * g4 - mz * g2g2 + _2g3 * my * g4 - mz * g3g3 + mz * g4g4;
	_4bx = 2.0f * _2bx;
	_4bz = 2.0f * _2bz;

	// Gradient decent algorithm corrective step
	s1 = -_2g3 * (2.0f * g2g4 - _2g1g3 - ax) + _2g2 * (2.0f * g1g2 + _2g3g4 - ay) - _2bz * g3 * (_2bx * (0.5f - g3g3 - g4g4) + _2bz * (g2g4 - g1g3) - mx) + (-_2bx * g4 + _2bz * g2) * (_2bx * (g2g3 - g1g4) + _2bz * (g1g2 + g3g4) - my) + _2bx * g3 * (_2bx * (g1g3 + g2g4) + _2bz * (0.5f - g2g2 - g3g3) - mz);
	s2 = _2g4 * (2.0f * g2g4 - _2g1g3 - ax) + _2g1 * (2.0f * g1g2 + _2g3g4 - ay) - 4.0f * g2 * (1.0f - 2.0f * g2g2 - 2.0f * g3g3 - az) + _2bz * g4 * (_2bx * (0.5f - g3g3 - g4g4) + _2bz * (g2g4 - g1g3) - mx) + (_2bx * g3 + _2bz * g1) * (_2bx * (g2g3 - g1g4) + _2bz * (g1g2 + g3g4) - my) + (_2bx * g4 - _4bz * g2) * (_2bx * (g1g3 + g2g4) + _2bz * (0.5f - g2g2 - g3g3) - mz);
	s3 = -_2g1 * (2.0f * g2g4 - _2g1g3 - ax) + _2g4 * (2.0f * g1g2 + _2g3g4 - ay) - 4.0f * g3 * (1.0f - 2.0f * g2g2 - 2.0f * g3g3 - az) + (-_4bx * g3 - _2bz * g1) * (_2bx * (0.5f - g3g3 - g4g4) + _2bz * (g2g4 - g1g3) - mx) + (_2bx * g2 + _2bz * g4) * (_2bx * (g2g3 - g1g4) + _2bz * (g1g2 + g3g4) - my) + (_2bx * g1 - _4bz * g3) * (_2bx * (g1g3 + g2g4) + _2bz * (0.5f - g2g2 - g3g3) - mz);
	s4 = _2g2 * (2.0f * g2g4 - _2g1g3 - ax) + _2g3 * (2.0f * g1g2 + _2g3g4 - ay) + (-_4bx * g4 + _2bz * g2) * (_2bx * (0.5f - g3g3 - g4g4) + _2bz * (g2g4 - g1g3) - mx) + (-_2bx * g1 + _2bz * g3) * (_2bx * (g2g3 - g1g4) + _2bz * (g1g2 + g3g4) - my) + _2bx * g2 * (_2bx * (g1g3 + g2g4) + _2bz * (0.5f - g2g2 - g3g3) - mz);
	norm = sqrt(s1 * s1 + s2 * s2 + s3 * s3 + s4 * s4);    // normalise step magnitude
	norm = 1.0f / norm;
	s1 *= norm;
	s2 *= norm;
	s3 *= norm;
	s4 *= norm;

	// Compute rate of change of quaternion
	qDot1 = 0.5f * (-g2 * gx - g3 * gy - g4 * gz) - beta * s1;
	qDot2 = 0.5f * (g1 * gx + g3 * gz - g4 * gy) - beta * s2;
	qDot3 = 0.5f * (g1 * gy - g2 * gz + g4 * gx) - beta * s3;
	qDot4 = 0.5f * (g1 * gz + g2 * gy - g3 * gx) - beta * s4;

	// Integrate to yield quaternion
	g1 += qDot1 * samplingTime;
	g2 += qDot2 * samplingTime;
	g3 += qDot3 * samplingTime;
	g4 += qDot4 * samplingTime;
	norm = sqrt(g1 * g1 + g2 * g2 + g3 * g3 + g4 * g4);    // normalise quaternion
	norm = 1.0f / norm;
	g[0] = g1 * norm;
	g[1] = g2 * norm;
	g[2] = g3 * norm;
	g[3] = g4 * norm;

	m_Yaw = atan2(2.0f * (g[1] * g[2] + g[0] * g[3]), g[0] * g[0] + g[1] * g[1] - g[2] * g[2] - g[3] * g[3]);
	m_Pitch = -asin(2.0f * (g[1] * g[3] - g[0] * g[2]));
	m_Roll = atan2(2.0f * (g[0] * g[1] + g[2] * g[3]), g[0] * g[0] - g[1] * g[1] - g[2] * g[2] + g[3] * g[3]);// -(90.0 * 3.141592 / 180.0);;

	//pitch *= 180.0f / PI;
	//yaw   *= 180.0f / PI;
	//roll  *= 180.0f / PI;
}