#pragma once
#include "PluginGame.h"

//
// Patch
// "c:\Users\NoteChang2\Documents\My Games\F1 2015\hardwaresettings\hardware_settings_config.xml" 파일안에서 다음과 같이 수정
//	<motion_platform>
//		<udp enabled = "true" ip = "127.0.0.1" port = "20777"  / >
// 
//

class CPluginF12015 :
	public CPluginGame , public CAsyncSocket
{
public:

	struct sTelemetryData {//extradata = "3"
		static const   u32 sPacketSize = 280;
		//f32 Lap;							// The number of laps since the session began. Restarting a Session in the game will set this back to 0.
		f32	Time;							// Time in seconds since this telemetry session began, Restarting a Session in the game will set this back to 0.
		f32	TimeofCurrentLap;				// Time in seconds since the lap began. F1 2012 has a capture/send rate of 60 telemetry packets per second.  This is 0 for an 'out lap'
		f32	DistanceDrivenonCurrentLap;		// The distance in meters since the lap began.  This can be negative for 'out' laps.  
											// If you cross the start finish line and then reverse back over it the LapDistance will shoot back up buytbut the Lap will stay the same

		f32	DistanceDrivenOverall;			// The laps and percent of laps covered since the session began.
											// he value is negative when you first enter a practice session.  
											//	After you cross the start finish line for the first time it becomes positive (0).  
											//	A value of 1.5 would indicate you're halfway through your second lap.  1.995 would indicate you're almost finished your second lap.

		f32	Position[3];					// The X,Y,Z position of the car in the world
		f32	Speed;							// The car speed at this point in time.  To get km/hr, multiply this value by 3.6 (I’m not sure why codemasters uses this scale).
		f32	Velocity[3];					// Velocity X,Y,Z in world space
		f32	RollVector[3];					// X,Y,Z World space right direction
		f32	PitchVector[3];					// X,Y,Z World space forward direction
		f32	PositionofSuspensionRearLeft;	// The position of the rear left suspension
		f32	PositionofSuspensionRearRight;
		f32	PositionofSuspensionFrontLeft;
		f32	PositionofSuspensionFrontRight;
		f32	VelocityofSuspensionRearLeft;	// The speed of travel of the rear left suspension
		f32	VelocityofSuspensionRearRight;
		f32	VelocityofSuspensionFrontLeft;
		f32	VelocityofSuspensionFrontRight;
		f32	VelocityofWheelRearLeft;		// The speed the rear left wheel is travelling.  I assume this value with Speed subtracted gives wheelspin.  
											// Although it’s a good 6 km/hr faster than the front, if that’s the case!
		f32	VelocityofWheelRearRight;
		f32	VelocityofWheelFrontLeft;
		f32	VelocityofWheelFrontRight;
		f32	PositionThrottle;				// The percent of throttle applied.  1 = full throttle and 0 = no throttle
		f32	PositionSteer;					// The amount of left/right (-/+) input into steering. 0 = straight ahead.
		f32	PositionBrake;					// The percent of brake applied. 1 = full brake and 0 = no brake
		f32	PositionClutch;					// This value will always be 0
		f32	Gear;							// [0 = Neutral, 1 = 1, 2 = 2, ..., 10 = Reverse];
		f32	GForceLateral;					// The amount of gforces being generated due to turning
		f32	GForceLongitudinal;				// The amount of gforces being generated due to acceleration or braking
		f32	CurrentLap;						// The current Lap.  0 = first lap across the start/finish line.
		f32	SpeedofEngine;// [rpm / 10];	// The RPM of the engine. This value needs to be multiplied by 10 to get the real RPM, so it would seen.
		f32	Sli_pro_native_support;			// SLI Pro support
		f32 car_position;   // car race position
		f32 kers_level;    // kers energy left
		f32 kers_max_level;   // kers maximum energy
		f32 drs;     // 0 = off, 1 = on
		f32 traction_control;  // 0 (off) - 2 (high)
		f32 anti_lock_brakes;  // 0 (off) - 1 (on)
		f32 fuel_in_tank;   // current fuel mass
		f32 fuel_capacity;   // fuel capacity
		f32 in_pits;    // 0 = none, 1 = pitting, 2 = in pit area
		f32 sector;     // 0 = sector1, 1 = sector2; 2 = sector3
		f32 sector1_time;   // time of sector1 (or 0)
		f32 sector2_time;   // time of sector2 (or 0)
		f32 brakes_temp[4];   // brakes temperature (centigrade)
		f32 wheels_pressure[4];  // wheels pressure PSI
		f32 teainfo;    // team ID 
		f32 total_laps;    // total number of laps in this race
		f32 track_size;    // track size meters
		f32 last_lap_time;   // last lap time
		f32 max_rpm;    // cars max RPM, at which point the rev limiter will kick in
		f32 idle_rpm;    // cars idle RPM
		f32 max_gears;    // maximum number of gears
		f32 sessionType;   // 0 = unknown, 1 = practice, 2 = qualifying, 3 = race
		f32 drsAllowed;    // 0 = not allowed, 1 = allowed, -1 = invalid / unknown
		f32 track_number;   // -1 for unknown, 0-21 for tracks
		f32 vehicleFIAFlags;  // -1 = invalid/unknown, 0 = none, 1 = green, 2 = blue, 3 = yellow, 4 = red
	};

	/*
	struct sTelemetryData {//extradata = "0"
	static const   u32 sPacketSize = 68;
	u32 Time;					// amount of time since the race session begun, (seconds)
	float AngularVelocity[3];	// x,z,y world space angular velocity  (radians/s)
	float Yaw;					// yaw (radians)
	float Pitch;				// pitch (radians)
	float Roll;					// roll (radians)
	float Acceleration[3];		// x,z,y world space acceleration m/s2
	float Velocity[3];			// x,z,y the linear velocity of the car in world space (metres)
	float Position[3];			// x,z,y world space position of car (metres)
	u8 ToCa;					// Text 'ToCA'
	};
	*/

	CPluginF12015();
	~CPluginF12015();

	void Close() { CAsyncSocket::Close(); };
	//{{AFX_VIRTUAL(CPluginGridAutoSport)
	virtual void OnReceive(int nErrorCode);
	virtual bool ConnectToGame();
	//}}AFX_VIRTUAL

	unsigned int ThreadFunction();

	sTelemetryData	*m_TelemetryData;
	bool m_bPitchEffect;
	unsigned long m_TimerEffect;
	double m_PreviousPitch;
	long m_CheckHeaveReferenceTimer;
	double m_HeaveReference;
};

