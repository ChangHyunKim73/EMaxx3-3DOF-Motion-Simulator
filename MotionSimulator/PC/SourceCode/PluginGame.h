#pragma once
#include "CbyThread.h"
#include "Geometry.h"
#include "MotionFilter.h"

class CPluginGame :
	public CbyThread
{
public:
	enum _GAME_NAME {
		_GAMENAME_NONE,
		_GAMENAME_BEGIN,
		_GAMENAME_PROJECTCARS = _GAMENAME_BEGIN,
		_GAMENAME_DIRTRALLY,
		_GAMENAME_ASSETTOCORSA,
		_GAMENAME_NOLIMITS2,
		_GAMENAME_GRIDAUTOSPORT,
		_GAMENAME_IRACING,
		_GAMENAME_FSX,
		_GAMENAME_DIRT2,
		_GAMENAME_PROJECTCARS2,
		_GAMENAME_RFACTOR2,
		_GAMENAME_GTA5,
		_GAMENAME_F1_2015,
		_GAMENAME_DIRTRALLY2,
		_GAMENAME_FORZA_HORIZON4,
		_GAMENAME_KARTKRAFT,
		_GAMENAME_SIMTOOLS,
		_GAMENAME_END
	};
	enum _PLUG_MSG {
		PM_TELEMETRYDATA,
		PM_GAMESTART,
		PM_GAMEEND,
	};
	CPluginGame();
	~CPluginGame();

	void SetEventHandler(int(*func)(CPluginGame*, _PLUG_MSG, LPARAM, LPARAM));
	int	DoEvent(CPluginGame *pGame, _PLUG_MSG Message, LPARAM L1, LPARAM L2, unsigned long SamplingTime = 0UL);
	void SetParent(CWnd *pWnd) { m_pParentWnd = pWnd; }
	CWnd *GetParent() { return m_pParentWnd; }
	virtual unsigned int ThreadFunction() { return TRUE; };
	virtual bool ConnectToGame() { return TRUE; };
	void ConvertRange(int count, double *Values, double Scale);
	void ConvertRange(int count, FLOAT *Values, double Scale);

	_GAME_NAME	m_GameName;
	CGeometry	m_Geometry;
	int			m_GameStatus;

	CString		m_GameServerIP;
	bool		m_bConnectGameServer;
	bool		m_bExitGame;

	bool		m_bGameStart;
	int			m_nGameStep;
	float		m_CurrentTime;
	float		m_PreviousTime;
	unsigned long m_Timer,m_Timer1,m_Timer2;
	unsigned long	m_SamplingTimer;

	CMotionFilter m_MotionFilter;

private:
	int(*m_pfnEventHandler)(CPluginGame *pGame, _PLUG_MSG Message, LPARAM, LPARAM);
	CWnd *m_pParentWnd;

	/*
	| Type | Description | Values |
		| ------------ - | ------------ - | ------------ - |
		| X, Y, Z | Position tracking | 0.000 (in meters) |
		| Yaw, Pitch, Roll | Rotation tracking | Between - 180 and 180 (in degrees) |

		If you prefer to use a quaternion, you can get it from Yaw, Pitch, Roll.
		```c
		double qW, qX, qY, qZ;
	myYaw = yaw * (3.14159265358979323846 / 180); //degrees to radians
	myRoll = roll * (3.14159265358979323846 / 180); //degrees to radians
	myPitch = pitch * (3.14159265358979323846 / 180); //degrees to radians
	qW = cos(myYaw * 0.5) * cos(myRoll * 0.5) * cos(myPitch * 0.5) + sin(myYaw * 0.5) * sin(myRoll * 0.5) * sin(myPitch * 0.5);
	qX = cos(myYaw * 0.5) * sin(myRoll * 0.5) * cos(myPitch * 0.5) - sin(myYaw * 0.5) * cos(myRoll * 0.5) * sin(myPitch * 0.5);
	qY = cos(myYaw * 0.5) * cos(myRoll * 0.5) * sin(myPitch * 0.5) + sin(myYaw * 0.5) * sin(myRoll * 0.5) * cos(myPitch * 0.5);
	qZ = sin(myYaw * 0.5) * cos(myRoll * 0.5) * cos(myPitch * 0.5) - cos(myYaw * 0.5) * sin(myRoll * 0.5) * sin(myPitch * 0.5);
	```

#### Return value
		If the headset is connected and the function succeeded, the return value is 1, otherwise 0.

		
		#define RowX	0
		#define RowY	1
		#define RowZ	2
		
		yaw = atan2(m_TelemetryData->mOri[RowZ].x, m_TelemetryData->mOri[RowZ].z);

		pitch = atan2(-m_TelemetryData->mOri[RowY].z,sqrt(m_TelemetryData->mOri[RowX].z * m_TelemetryData->mOri[RowX].z + m_TelemetryData->mOri[RowZ].z * m_TelemetryData->mOri[RowZ].z));

		roll = atan2(m_TelemetryData->mOri[RowY].x,sqrt(m_TelemetryData->mOri[RowX].x * m_TelemetryData->mOri[RowX].x + m_TelemetryData->mOri[RowZ].x * m_TelemetryData->mOri[RowZ].x));

		// https://www.raspberrypi.org/forums/viewtopic.php?t=109069

		// https://www.gamedev.net/forums/topic/415144-get-forward-right-up-vectors-from-pitch-yaw-roll/

		// https://www.researchgate.net/post/Convert_a_3D_direction_vector_to_yaw_and_pitch

		// https://en.wikipedia.org/wiki/Conversion_between_quaternions_and_Euler_angles
		Quaterniond toQuaternion( double yaw, double pitch, double roll) // yaw (Z), pitch (Y), roll (X)
		{
			// Abbreviations for the various angular functions
			double cy = cos(yaw * 0.5);
			double sy = sin(yaw * 0.5);
			double cp = cos(pitch * 0.5);
			double sp = sin(pitch * 0.5);
			double cr = cos(roll * 0.5);
			double sr = sin(roll * 0.5);

			Quaterniond q;
			q.w() = cy * cp * cr + sy * sp * sr;
			q.x() = cy * cp * sr - sy * sp * cr;
			q.y() = sy * cp * sr + cy * sp * cr;
			q.z() = sy * cp * cr - cy * sp * sr;
			return q;
		}

		static void toEulerAngle(const Quaterniond& q, double& roll, double& pitch, double& yaw)
		{
			// roll (x-axis rotation)
			double sinr_cosp = +2.0 * (q.w() * q.x() + q.y() * q.z());
			double cosr_cosp = +1.0 - 2.0 * (q.x() * q.x() + q.y() * q.y());
			roll = atan2(sinr_cosp, cosr_cosp);

			// pitch (y-axis rotation)
			double sinp = +2.0 * (q.w() * q.y() - q.z() * q.x());
			if (fabs(sinp) >= 1)
			pitch = copysign(M_PI / 2, sinp); // use 90 degrees if out of range
			else
			pitch = asin(sinp);

			// yaw (z-axis rotation)
			double siny_cosp = +2.0 * (q.w() * q.z() + q.x() * q.y());
			double cosy_cosp = +1.0 - 2.0 * (q.y() * q.y() + q.z() * q.z());
			yaw = atan2(siny_cosp, cosy_cosp);
		}
		*/
};

