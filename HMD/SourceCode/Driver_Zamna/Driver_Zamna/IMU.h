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

// 참고사이트 http://x-io.co.uk/open-source-imu-and-ahrs-algorithms/  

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
		float   accel[3];
		UINT8   ac8[12];
		INT16   iaccel[3];
	};
	union
	{
		float   gyro[3];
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
	float a[3];
	float b[3];
	float ct[3][3];

	INT16 gyro_base[3];
}CAL_INFO;

#define HIST_DEPTH      4

typedef struct
{
	float   yPre[3];
	float   xHist[HIST_DEPTH][3];
	UINT8   bAct;
	UINT8   histIndex;
}FILTER;


typedef struct
{
	float   quaternion[4];
	float   eulerAngle[3];
	float   gravity[3];
	float   preGravity[10][3];
	float   accelLinear[4];
	float   accelWorld[3];
	float   accelWorld_hpf[3];
	float   preAccelWorld[3];
	float   velWorld[3];
	float   velWorld_hpf[3];
	float   preVelWorld[3];
	float   posWorld[3];
	UINT8   delayCnt;

	FILTER  accelFilter;
	float   preGyro[3];
}IMU_CNTX;

class CIMU
{
public:
	CIMU();
	~CIMU();

	IMU_CNTX    m_imu_cntx;
	CAL_INFO    m_cal_info;

	float _2q0mx, _2q0my, _2q0mz, _2q1mx, _2bx, _2bz, _4bx, _4bz, _2q0, _2q1, _2q2, _2q3, _2q0q2, _2q2q3, q0q0, q0q1, q0q2, q0q3, q1q1, q1q2, q1q3, q2q2, q2q3, q3q3;
	float _4q0, _4q1, _4q2, _8q1, _8q2;
	
	float m_fdata[MAX_DATA_TYPE][3];

	LARGE_INTEGER m_tmr_freq, m_tmr_start, m_tmr_end;

	float invSqrt(float x);
	void vectorProduct(float *qo, float *qi1, float *qi2);
	void curveFitting(float *x, float *y, int n, float *a, float *b);
	float getCaledValue(int type, float in);

	float getCalValue(int type, float x);
	void setCalValue(int type, float *x, float *y, int n);
	void setCrossTalk(float in[3][3], float out[3][3]);
	void getCrossTalkedValue(float *in, float *out);
	void getCalCrossTalkedValue(float *in, float *out);
	void getHistoryDataAndFilter(float *data);
	void getRotateVectorFromQuaternion(float *vInOut, float *qIn);
	void matPrint3x3(char *str, float in[3][3]);
	int matInverse3x3(float a[3][3], float invA[3][3]);
	void matMultiply3x3(float a[3][3], float b[3][3], float c[3][3]);

	void Init(void);
	void ResetSamplingTime();
	double GetSamplingTime();
	void UpdateGyroSensor6DOF(float *Gyro, float *Accel);
	void UpdateGyroSensor9DOF(float *Gyro, float *Accel, float*Compass);
	void Update6DOF(float sampleTime);// UINT16 timerCnt);
	void Update9DOF(float sampleTime);// UINT16 timerCnt);
	void GetLinearAccel(float *accelReal, float *accelSensor, float *gravity);
	void GetLinearAccelInWorld(float *accelWorld, float *accelReal);
	void GetGravity(float *gravity);
	void GetEuler(float *data);
	void GetVelocity(float *data);
	void GetPosistion(float *data);
	//void GetYawPitchRoll(float *data, float *gravity);
	void GetAccelWorld(float *wdata);
	void GetAccelLinear(float *ldata);
	float HPF(float pre_hpf, float cur, float pre, float cof);
	void GetAttitudeAndAccelerationInWorldCoord(void);
	float DoLPF(UINT8 idx, float val);
	void AccelHPF(void);
	void VellHPF(void);
	void GetVelocityAndPositionInWorldCoord(float sampleTime);

	//
	// Reference link site : https://gist.github.com/cooperaj/10965258
	// https://github.com/kriswiner/LSM9DS0/blob/master/SFE_LSM9DS0.cpp
	#define GyroMeasError PI * (40.0f / 180.0f)       // gyroscope measurement error in rads/s (shown as 3 deg/s)
	#define GyroMeasDrift PI * (0.0f / 180.0f)      // gyroscope measurement drift in rad/s/s (shown as 0.0 deg/s/s)
	#define beta sqrt(3.0f / 4.0f) * GyroMeasError   // compute beta
	#define zeta sqrt(3.0f / 4.0f) * GyroMeasDrift   // compute zeta, the other free parameter in the Madgwick scheme usually set to a small or zero value
	float g[4];
	float eInt[3];
	float m_Roll, m_Pitch, m_Yaw;
	void MadgwickQuaternionUpdate(float samplingTime, float ax, float ay, float az, float gx, float gy, float gz, float mx, float my, float mz);
	void MahonyQuaternionUpdate(float samplingTime, float ax, float ay, float az, float gx, float gy, float gz, float mx, float my, float mz);

	static double m_Bias_Accel[3];
	static double m_Bias_Gyro[3];
	static double m_Bias_Mag[3];
	static double m_Scale_Mag[3];
	static double m_MagValue_Max[3], m_MagValue_Min[3];

	static double m_bCalibrationMode;
	static bool m_bIsCalibrated;
	static int m_CalStep;

	static double m_CalSum_Accel[3];
	static double m_CalSum_Gyro[3];
	static double m_CalSum_Mag[3];
	bool DoCalibration(float *Gyro, float*Accel, float*Mag);
	void StartCalibration();

	bool m_bCentering;
	double m_Roll_Ref, m_Pitch_Ref, m_Yaw_Ref;
	unsigned long m_CenteringTimer;
};

