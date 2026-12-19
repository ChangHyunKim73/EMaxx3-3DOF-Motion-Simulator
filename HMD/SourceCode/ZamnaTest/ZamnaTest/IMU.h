#pragma once

/*------------------------------------------------------------------------------

[[ AHRS VERSION 1.0 ]]

DATE            : 2013-09-22
AUTHOR          : COPYRIGHT(C) KIM DAE HYUN
FILENAME        : imu.h
FILE DESC       :
COMPILER        : MPLAB C18 V3.36
PROCESSOR       : PIC18F25K80 I/SO (FLASH 32, RAM 3200, EEPROM 1024)

REVISION HISTORY
2013-09-22  : created
2019-07-30  : Porting to C++ class by KIM CHANG HYUN
------------------------------------------------------------------------------*/

typedef unsigned char   UINT8;
typedef unsigned short  UINT16;
typedef signed short    INT16;

typedef enum
{
	ACCEL_S,
	ACCEL_L,
	ACCEL_W,
	GRAVITY,
	GYRO,
	EULER,
	VEL,
	POS,
	COMPASS,
	MAX_DATA_TYPE
}DATA_TYPE;

typedef struct
{
	UINT16   dt;
	union
	{
		double   accel[3];
		UINT8   ac8[12];
		INT16   iaccel[3];
	};
	union
	{
		double   gyro[3];
		UINT8   gy8[12];
		INT16   igyro[3];
	};
}RAW_DATA;


typedef enum {
	ROLL,
	PITCH,
	YAW
}ROT_AXIS;

#define DELAY_NO    5

#define PI              3.1415927f
#define R2D(a)          ((a)/PI*180.0f)
#define D2R(a)          ((a)/180.0f*PI)

#define GYRO_RANGE_1000DEG

/* (rad/s) / adc, sens = 131adc/(deg/s) */
#if defined (GYRO_RANGE_250DEG)
#define GYRO_RANGE      MPU6050_GYRO_FS_250
#define GYRO_SENS       D2R(1.0f / 131.0f)
#elif defined (GYRO_RANGE_500DEG)
#define GYRO_RANGE      MPU6050_GYRO_FS_500
#define GYRO_SENS       D2R(1.0f / 65.5f)
#elif defined (GYRO_RANGE_1000DEG)
#define GYRO_RANGE      MPU6050_GYRO_FS_1000
#define GYRO_SENS       D2R(1.0f / 32.8f)
#else
#define GYRO_RANGE      MPU6050_GYRO_FS_2000
#define GYRO_SENS       D2R(1.0f / 16.4f) 
#endif

typedef struct
{
	double a[3];
	double b[3];
	double ct[3][3];

	INT16 gyro_base[3];
}CAL_INFO;

#define HIST_DEPTH      4

typedef struct
{
	double   yPre[3];
	double   xHist[HIST_DEPTH][3];
	UINT8   bAct;
	UINT8   histIndex;
}FILTER;


typedef struct
{
	double   quaternion[4];
	double   eulerAngle[3];
	double   gravity[3];
	double   preGravity[10][3];
	double   accelLinear[4];
	double   accelWorld[3];
	double   accelWorld_hpf[3];
	double   preAccelWorld[3];
	double   velWorld[3];
	double   velWorld_hpf[3];
	double   preVelWorld[3];
	double   posWorld[3];
	UINT8   delayCnt;

	FILTER  accelFilter;
	double   preGyro[3];
}IMU_CNTX;

class CIMU
{
public:
	CIMU();
	~CIMU();

	IMU_CNTX    m_imu_cntx;
	CAL_INFO    m_cal_info;

	double _2q0mx, _2q0my, _2q0mz, _2q1mx, _2bx, _2bz, _4bx, _4bz, _2q0, _2q1, _2q2, _2q3, _2q0q2, _2q2q3, q0q0, q0q1, q0q2, q0q3, q1q1, q1q2, q1q3, q2q2, q2q3, q3q3;
	double _4q0, _4q1, _4q2, _8q1, _8q2;
	
	double m_fdata[MAX_DATA_TYPE][3];

	LARGE_INTEGER m_tmr_freq, m_tmr_start, m_tmr_end;

	float invSqrt(float x);
	void vectorProduct(double *qo, double *qi1, double *qi2);
	void curveFitting(double *x, double *y, int n, double *a, double *b);
	double getCaledValue(int type, double in);

	double getCalValue(int type, double x);
	void setCalValue(int type, double *x, double *y, int n);
	void setCrossTalk(double in[3][3], double out[3][3]);
	void getCrossTalkedValue(double *in, double *out);
	void getCalCrossTalkedValue(double *in, double *out);
	void getHistoryDataAndFilter(double *data);
	void getRotateVectorFromQuaternion(double *vInOut, double *qIn);
	void matPrint3x3(char *str, double in[3][3]);
	int matInverse3x3(double a[3][3], double invA[3][3]);
	void matMultiply3x3(double a[3][3], double b[3][3], double c[3][3]);

	void Init(void);
	void UpdateGyroSensor6DOF(double *Gyro, double *Accel);
	void UpdateGyroSensor9DOF(double *Gyro, double *Accel, double*Compass);
	void Update6DOF(double sampleTime);// UINT16 timerCnt);
	void Update9DOF(double sampleTime);// UINT16 timerCnt);
	void GetLinearAccel(double *accelReal, double *accelSensor, double *gravity);
	void GetLinearAccelInWorld(double *accelWorld, double *accelReal);
	void GetGravity(double *gravity);
	void GetEuler(double *data);
	void GetVelocity(double *data);
	void GetPosistion(double *data);
	//void GetYawPitchRoll(double *data, double *gravity);
	void GetAccelWorld(double *wdata);
	void GetAccelLinear(double *ldata);
	double HPF(double pre_hpf, double cur, double pre, double cof);
	void GetAttitudeAndAccelerationInWorldCoord(void);
	double DoLPF(UINT8 idx, double val);
	void AccelHPF(void);
	void VellHPF(void);
	void GetVelocityAndPositionInWorldCoord(double sampleTime);

	//
	// Reference link site : https://gist.github.com/cooperaj/10965258
	// https://github.com/kriswiner/LSM9DS0/blob/master/SFE_LSM9DS0.cpp
#define GyroMeasError PI * (40.0f / 180.0f)       // gyroscope measurement error in rads/s (shown as 3 deg/s)
#define GyroMeasDrift PI * (0.0f / 180.0f)      // gyroscope measurement drift in rad/s/s (shown as 0.0 deg/s/s)
#define beta sqrt(3.0f / 4.0f) * GyroMeasError   // compute beta
#define zeta sqrt(3.0f / 4.0f) * GyroMeasDrift   // compute zeta, the other free parameter in the Madgwick scheme usually set to a small or zero value
	double g[4];
	double m_Roll, m_Pitch, m_Yaw;
	void MadgwickQuaternionUpdate(double samplingTime, double ax, double ay, double az, double gx, double gy, double gz, double mx, double my, double mz);
	double m_Roll_Base, m_Pitch_Base, m_Yaw_Base;
};

