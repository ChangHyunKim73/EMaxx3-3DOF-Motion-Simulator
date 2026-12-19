#pragma once
#include "PluginGame.h"

//
// PATCH
//

class CPluginIRacing :
	public CPluginGame
{
public:
#define IRSDK_MAX_BUFS			4
	#define IRSDK_MAX_STRING	32
	// descriptions can be longer than max_string!
	#define IRSDK_MAX_DESC		64

	enum irsdk_StatusField
	{
		irsdk_stConnected = 1
	};

	enum irsdk_VarType
	{
		// 1 byte
		irsdk_char = 0,
		irsdk_bool,

		// 4 bytes
		irsdk_int,
		irsdk_bitField,
		irsdk_float,

		// 8 bytes
		irsdk_double,

		//index, don't use
		irsdk_ETCount
	};

	const int irsdk_VarTypeBytes[irsdk_ETCount] =
	{
		1,		// irsdk_char
		1,		// irsdk_bool

		4,		// irsdk_int
		4,		// irsdk_bitField
		4,		// irsdk_float

		8		// irsdk_double
	};

	// bit fields
	enum irsdk_EngineWarnings
	{
		irsdk_waterTempWarning = 0x01,
		irsdk_fuelPressureWarning = 0x02,
		irsdk_oilPressureWarning = 0x04,
		irsdk_engineStalled = 0x08,
		irsdk_pitSpeedLimiter = 0x10,
		irsdk_revLimiterActive = 0x20,
	};

	// global flags
	enum irsdk_Flags
	{
		// global flags
		irsdk_checkered = 0x00000001,
		irsdk_white = 0x00000002,
		irsdk_green = 0x00000004,
		irsdk_yellow = 0x00000008,
		irsdk_red = 0x00000010,
		irsdk_blue = 0x00000020,
		irsdk_debris = 0x00000040,
		irsdk_crossed = 0x00000080,
		irsdk_yellowWaving = 0x00000100,
		irsdk_oneLapToGreen = 0x00000200,
		irsdk_greenHeld = 0x00000400,
		irsdk_tenToGo = 0x00000800,
		irsdk_fiveToGo = 0x00001000,
		irsdk_randomWaving = 0x00002000,
		irsdk_caution = 0x00004000,
		irsdk_cautionWaving = 0x00008000,

		// drivers black flags
		irsdk_black = 0x00010000,
		irsdk_disqualify = 0x00020000,
		irsdk_servicible = 0x00040000, // car is allowed service (not a flag)
		irsdk_furled = 0x00080000,
		irsdk_repair = 0x00100000,

		// start lights
		irsdk_startHidden = 0x10000000,
		irsdk_startReady = 0x20000000,
		irsdk_startSet = 0x40000000,
		irsdk_startGo = 0x80000000,
	};


	// status 
	enum irsdk_TrkLoc
	{
		irsdk_NotInWorld = -1,
		irsdk_OffTrack,
		irsdk_InPitStall,
		irsdk_AproachingPits,
		irsdk_OnTrack
	};

	enum irsdk_SessionState
	{
		irsdk_StateInvalid,
		irsdk_StateGetInCar,
		irsdk_StateWarmup,
		irsdk_StateParadeLaps,
		irsdk_StateRacing,
		irsdk_StateCheckered,
		irsdk_StateCoolDown
	};

	enum irsdk_CameraState
	{
		irsdk_IsSessionScreen = 0x0001, // the camera tool can only be activated if viewing the session screen (out of car)
		irsdk_IsScenicActive = 0x0002, // the scenic camera is active (no focus car)

									   //these can be changed with a broadcast message
									   irsdk_CamToolActive = 0x0004,
									   irsdk_UIHidden = 0x0008,
									   irsdk_UseAutoShotSelection = 0x0010,
									   irsdk_UseTemporaryEdits = 0x0020,
									   irsdk_UseKeyAcceleration = 0x0040,
									   irsdk_UseKey10xAcceleration = 0x0080,
									   irsdk_UseMouseAimMode = 0x0100
	};


	//----
	// Remote controll the sim by sending these windows messages
	enum irsdk_BroadcastMsg
	{
		irsdk_BroadcastCamSwitchPos = 0,      // car position, group, camera
		irsdk_BroadcastCamSwitchNum,	      // driver #, group, camera
		irsdk_BroadcastCamSetState,           // irsdk_CameraState, unused, unused 
		irsdk_BroadcastReplaySetPlaySpeed,    // speed, slowMotion, unused
		irskd_BroadcastReplaySetPlayPosition, // irsdk_RpyPosMode, Frame Number (high, low)
		irsdk_BroadcastReplaySearch,          // irsdk_RpySrchMode, unused, unused
		irsdk_BroadcastReplaySetState,        // irsdk_RpyStateMode, unused, unused
		irsdk_BroadcastReloadTextures,        // unused, unused, unused
		irsdk_BroadcastLast                   // unused placeholder
	};

	enum irsdk_RpyStateMode
	{
		irsdk_RpyState_EraseTape = 0,		// clear any data in the replay tape
		irsdk_RpyState_Last					// unused place holder
	};

	// Search replay tape for events
	enum irsdk_RpySrchMode
	{
		irsdk_RpySrch_ToStart = 0,
		irsdk_RpySrch_ToEnd,
		irsdk_RpySrch_PrevSession,
		irsdk_RpySrch_NextSession,
		irsdk_RpySrch_PrevLap,
		irsdk_RpySrch_NextLap,
		irsdk_RpySrch_PrevFrame,
		irsdk_RpySrch_NextFrame,
		irsdk_RpySrch_PrevIncident,
		irsdk_RpySrch_NextIncident,
		irsdk_RpySrch_Last                   // unused placeholder
	};

	enum irsdk_RpyPosMode
	{
		irsdk_RpyPos_Begin = 0,
		irsdk_RpyPos_Current,
		irsdk_RpyPos_End,
		irsdk_RpyPos_Last                   // unused placeholder
	};

	// irsdk_BroadcastCamSwitchPos or irsdk_BroadcastCamSwitchNum camera focus defines
	// pass these in for the first parameter to select the 'focus at' types in the camera system.
	enum irsdk_csMode
	{
		irsdk_csFocusAtIncident = -3,
		irsdk_csFocusAtLeader = -2,
		irsdk_csFocusAtExiting = -1,
		// ctFocusAtDriver + car number...
		irsdk_csFocusAtDriver = 0
	};

	//----
	//

	struct irsdk_varHeader
	{
		int type;			// irsdk_VarType
		int offset;			// offset fron start of buffer row
		int count;			// number of entrys (array)
							// so length in bytes would be irsdk_VarTypeBytes[type] * count
		int pad[1];			// (16 byte align)

		char name[IRSDK_MAX_STRING];
		char desc[IRSDK_MAX_DESC];
		char unit[IRSDK_MAX_STRING];	// something like "kg/m^2"
	};

	struct irsdk_varBuf
	{
		int tickCount;		// used to detect changes in data
		int bufOffset;		// offset from header
		int pad[2];			// (16 byte align)
	};

	struct irsdk_header
	{
		int ver;				// api version 1 for now
		int status;				// bitfield using irsdk_StatusField	, iRacing connection status, etc.
		int tickRate;			// ticks per second (60 or 360 etc) ,number of updates per second

								// session information, updated periodicaly
		int sessionInfoUpdate;	// Incremented when session info changes
		int sessionInfoLen;		// Length in bytes of session info string
		int sessionInfoOffset;	// Session info, encoded in YAML format

								// State data, output at tickRate

		int numVars;			// length of arra pointed to by varHeaderOffset		// Total number of Telemetry Data entries
		int varHeaderOffset;	// offset to irsdk_varHeader[numVars] array, Describes the variables recieved in varBuf  , the first Telemetry Data entry is located at this offset from the start of the data.

		int numBuf;				// <= IRSDK_MAX_BUFS (3 for now)  , total number of arrays stored in the varBuf variable
		int bufLen;				// length in bytes for one line
		int pad1[2];			// (16 byte align)
		irsdk_varBuf varBuf[IRSDK_MAX_BUFS]; // buffers of data being written to	, iRacing stores real-time Telemetry Data in arrays like a double buffer.
	};

	// sub header used when writing telemetry to disk
	struct irsdk_diskSubHeader
	{
		time_t sessionStartDate;
		double sessionStartTime;
		double sessionEndTime;
		int sessionLapCount;
		int sessionRecordCount;
	};

	struct sTelemetryData {
		int CamCameraNumber;
		int CamCarIdx;
		int CamGroupNumber;
		int RaceLaps;
		int ReplayFrameNum;
		int ReplayFrameNumEnd;
		int ReplayPlaySpeed;
		int ReplaySessionNum;
		int Gear;
		int Lap;
		int LapBestLap;
		int SessionLapsRemain;
		int SessionNum;
		int SessionState;
		int SessionUniqueID;

		float Brake;
		float Clutch;
		float FuelLevel;
		float FuelLevelPct;
		float FuelPress;
		float LapBestLapTime;
		float LapCurrentLapTime;
		float LapDeltaToBestLap;
		float LapDeltaToBestLap_DD;
		float LapDeltaToOptimalLap;
		float LapDeltaToOptimalLap_DD;
		float LapDeltaToSessionBestLap;
		float LapDeltaToSessionBestLap_DD;
		float LapDeltaToSessionOptimalLap;
		float LapDeltaToSessionOptimalLap_DD;
		float LapDist;
		float LapDistPct;
		float LapLastLapTime;
		float LatAccel;
		float LFshockDefl;
		float LongAccel;
		float LRshockDefl;
		float ManifoldPress;
		float OilLevel;
		float OilPress;
		float OilTemp;
		float Pitch;
		float PitchRate;
		float PitOptRepairLeft;
		float PitRepairLeft;
		float RFshockDefl;
		float Roll;
		float RollRate;
		float RPM;
		float RRshockDefl;
		float ShiftGrindRPM;
		float ShiftIndicatorPct;
		float ShiftPowerPct;
		float Speed;
		float SteeringWheelAngle;
		float SteeringWheelPctTorque;
		float SteeringWheelTorque;
		float Throttle;
		float VelocityX;
		float VelocityY;
		float VelocityZ;
		float VertAccel;
		float Voltage;
		float WaterLevel;
		float WaterTemp;
		float Yaw;
		float YawRate;
		float Alt;
		float LFpressure;
		float LFrideHeight;
		float LFspeed;
		float LFtempL;
		float LFtempM;
		float LFtempR;
		float LRpressure;
		float LRrideHeight;
		float LRspeed;
		float LRtempL;
		float LRtempM;
		float LRtempR;
		float RFpressure;
		float RFrideHeight;
		float RFspeed;
		float RFtempL;
		float RFtempM;
		float RFtempR;
		float RRpressure;
		float RRrideHeight;
		float RRspeed;
		float RRtempL;
		float RRtempM;
		float RRtempR;


		double ReplaySessionTime;
		double SessionTime;
		double SessionTimeRemain;
		double Lat;
		double Lon;

		bool IsInGarage;
		bool IsReplayPlaying;
		bool ReplayPlaySlowMotion;
		bool DriverMarker;
		bool IsOnTrack;
		bool LapDeltaToOptimalLap_OK;
		bool LapDeltaToSessionBestLap_OK;
		bool LapDeltaToSessionOptimalLap_OK;
		bool OnPitRoad;
	};

	int m_TelemetryDataIndexInfo[110];//106 entries


	CPluginIRacing();
	~CPluginIRacing();

	virtual bool ConnectToGame();

	unsigned int ThreadFunction();


	bool UpdateTelemetryIndexInfo();
	bool UpdateTelemetry();
	bool irsdk_getNewData(char *data);
	bool irsdk_waitForDataReady(int timeOut, char *data);
	bool irsdk_isConnected();

	const irsdk_header *irsdk_getHeader();
	const char *irsdk_getData(int index);
	const char *irsdk_getSessionInfoStr();
	const irsdk_varHeader *irsdk_getVarHeaderPtr();
	const irsdk_varHeader *irsdk_getVarHeaderEntry(int index);
	int irsdk_varNameToIndex(const char *name);
	int irsdk_varNameToOffset(const char *name);

	
	// Local memory

	sTelemetryData m_TelemetryData;
	char *m_TempTelemetryData;
	int m_TelemetryDataLength;
	HANDLE m_hMapFile;
	char* m_mapFileBuffer;
	HANDLE m_hDataValidEvent;
	irsdk_header *m_pHeader;

	INT	m_lastTickCount;
	time_t m_lastValidTime;

};

