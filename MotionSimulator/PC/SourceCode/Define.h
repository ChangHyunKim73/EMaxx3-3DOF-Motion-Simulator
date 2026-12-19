#ifndef _TWOWIGGLE_DEFINE
#define _TWOWIGGLE_DEFINE


#include <vector>
using namespace std;

struct _Offset{
	double X;
	double Y;
};

struct _XY{
	double X;
	double Y;
};

struct _XY2{
	double X1;
	double Y1;
	double X2;
	double Y2;
};

struct _XYZ{
	double X;
	double Y;
	double Z;
};

struct _XYZT{
	double X;
	double Y;
	double Z;
	double T;
};

struct _IXY{
	int X;
	int Y;
};

struct _IXYZ{
	int X;
	int Y;
	int	Z;
};

struct _IXYZT{
	int X;
	int Y;
	int	Z;
	int	T;
};

#define _RECEIVE_BUFFER_MAX	4096
#define s16	INT16
#define u16	UINT16
#define s8	INT8
#define u8	UINT8
#define f32	FLOAT
#define s32 INT32
#define u32	UINT32

#define WM_UPDATE_LOG_DATA		WM_USER + 100
#define WM_TELEMETRYDATA		WM_USER + 101

#define _PI	3.14159265358979
#define DEC2RAD(A)	(A * _PI / 180.0)
#define RAD2DEC(A)	(A * 180.0 / _PI)
//#define _SIMULATOR_SPEC_ROLL	30.0	//30 deg
//#define _SIMULATOR_SPEC_PITCH	18.0	//18 deg
//#define _SIMULATOR_SPEC_HEAVE	120		//120mm
#define _SIMULATOR_SPEC_DOF_RESOLUTION	128	// +/- 128STEP

//Convert the angle (radians) to fit the actual scroll bar (0~128) input
#define _CONVERT_RAD_ROLL (180 / _PI * _SIMULATOR_SPEC_DOF_RESOLUTION / _SIMULATOR_SPEC_ROLL)
#define _CONVERT_RAD_PITCH (180 / _PI * _SIMULATOR_SPEC_DOF_RESOLUTION / _SIMULATOR_SPEC_PITCH)
#define _CONVERT_SPEED_MILE_KM(MILE)	(MILE * 3.6)

#define _CONVERT_RAD_ROLL_HALF	(_CONVERT_RAD_ROLL / 2.0)
#define _CONVERT_RAD_PITCH_HALF	(_CONVERT_RAD_PITCH / 2.0)

#endif