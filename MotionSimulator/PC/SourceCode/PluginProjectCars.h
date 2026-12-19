#pragma once
#include "PluginGame.h"

class CPluginProjectCars :
	public CPluginGame , public CAsyncSocket
{
public:
	struct sParticipantInfo
	{
		s16   sWorldPosition[3];           // 0
		u16   sCurrentLapDistance;         // 6
		u8    sRacePosition;               // 8
		u8    sLapsCompleted;              // 9
		u8    sCurrentLap;                 // 10
		u8    sSector;                     // 11
		f32   sLastSectorTime;             // 14
										   // 16
	};

	struct sParticipantInfoStrings
	{
		static const	u32 sPacketSize = 1347;
		u16	sBuildVersionNumber;	// 0
		u8	sPacketType;	// 2
		char	sCarName[64];	// 3
		char	sCarClassName[64];	// 67
		char	sTrackLocation[64];	// 131
		char	sTrackVariation[64];	// 195
		char	sName[16][64];	// 259
		f32	sFastestLapTime[16];	// 1283
									// 1347
	};

	struct sParticipantInfoStringsAdditional
	{
		static const             u32 sPacketSize = 1028;
		u16   sBuildVersionNumber;         // 0
		u8    sPacketType;                 // 2
		u8    sOffset;                     // 3
		char  sName[16][64];               // 4				
										   // 1028
	};

	struct sTelemetryData
	{
		static const            u32 sPacketSize = 1367;
		u16   sBuildVersionNumber;	     // 0
		u8    sPacketType;                  // 2

											// Game states
		u8    sGameSessionState;            // 3   - GameState(Low 8bit), SessionState(High 8bit)  >= 80: Compatition game, >= 90 : Time Trial Game

											// Participant info
		s8    sViewedParticipantIndex;      // 4
		s8    sNumParticipants;             // 5

											// Unfiltered input
		u8    sUnfilteredThrottle;          // 6	(u8)(Clamp(pMemory->mUnfilteredThrottle, 0.0f, 1.0f)*255.0f);									
		u8    sUnfilteredBrake;             // 7	(u8)(Clamp(pMemory->mUnfilteredBrake, 0.0f, 1.0f)*255.0f);									
		s8    sUnfilteredSteering;          // 8	(s8)(Clamp(pMemory->mUnfilteredSteering, -1.0f, 1.0f)*127.0f);								
		u8    sUnfilteredClutch;            // 9	(u8)(Clamp(pMemory->mUnfilteredClutch, 0.0f, 1.0f)*255.0f);									
		u8    sRaceStateFlags;              // 10
											/*
											((u8)pMemory->mRaceState) |			// (enum 3 bits)->u8
											(pMemory->mLapInvalidated?8:0) |
											(pMemory->mAntiLockActive?16:0)|
											(pMemory->mBoostActive?32:0);		// (bool/bool/bool)->u8*/

											// Event information
		u8    sLapsInEvent;                 // 11	(u8)min(pMemory->mLapsInEvent,255);	

											// Timings
		f32   sBestLapTime;                 // 12
		f32   sLastLapTime;                 // 16
		f32   sCurrentTime;                 // 20
		f32   sSplitTimeAhead;              // 24
		f32   sSplitTimeBehind;             // 28
		f32   sSplitTime;                   // 32
		f32   sEventTimeRemaining;          // 36
		f32   sPersonalFastestLapTime;      // 40
		f32   sWorldFastestLapTime;         // 44
		f32   sCurrentSector1Time;          // 48
		f32   sCurrentSector2Time;          // 52
		f32   sCurrentSector3Time;          // 56
		f32   sFastestSector1Time;          // 60
		f32   sFastestSector2Time;          // 64
		f32   sFastestSector3Time;          // 68
		f32   sPersonalFastestSector1Time;  // 72
		f32   sPersonalFastestSector2Time;  // 76
		f32   sPersonalFastestSector3Time;  // 80
		f32   sWorldFastestSector1Time;     // 84
		f32   sWorldFastestSector2Time;     // 88
		f32   sWorldFastestSector3Time;     // 92

		u16   sJoyPad;                      // 96	(u16)JOYPAD BUTTON MASK 0-15

											// Flags
		u8    sHighestFlag;                 // 98	((u8)pMemory->mHighestFlagColour) | (((u8)pMemory->mHighestFlagReason)<<4);	// (enum 3 bits/enum 2 bits)

											// Pit info
		u8    sPitModeSchedule;             // 99	((u8)pMemory->mPitMode) | (((u8)pMemory->mPitSchedule)<<4);	// (enum 3 bits/enum 2 bits)

											// Car state
		s16   sOilTempCelsius;              // 100
		u16   sOilPressureKPa;              // 102
		s16   sWaterTempCelsius;            // 104
		u16   sWaterPressureKpa;            // 106
		u16   sFuelPressureKpa;             // 108
		u8    sCarFlags;                    // 110
		u8    sFuelCapacity;                // 111
		u8    sBrake;                       // 112		(u8)(Clamp(pMemory->mBrake, 0.0f, 1.0f)*255.0f);
		u8    sThrottle;                    // 113		(u8)(Clamp(pMemory->mThrottle, 0.0f, 1.0f)*255.0f);
		u8    sClutch;                      // 114		(u8)(Clamp(pMemory->mClutch, 0.0f, 1.0f)*255.0f);
		s8    sSteering;                    // 115		(s8)(Clamp(pMemory->mSteering, -1.0f, 1.0f)*127.0f);
		f32   sFuelLevel;                   // 116
		f32   sSpeed;                       // 120
		u16   sRpm;                         // 124
		u16   sMaxRpm;                      // 126
		u8    sGearNumGears;                // 128
											/*
											u8 gear=pMemory->mGear<0?0x0f:min((u8)(pMemory->mGear&0xff), 7);
											u8 numGears=max((u8)(pMemory->mNumGears&0xff), 0);
											mTelemetryData.sGearNumGears=(gear&0x0f)|((numGears&0x0f)<<4);																
											*/

		u8    sBoostAmount;                 // 129
		s8    sEnforcedPitStopLap;          // 130
		u8    sCrashState;                  // 131

		f32   sOdometerKM;                  // 132
		f32   sOrientation[3];              // 136
		f32   sLocalVelocity[3];            // 148
		f32   sWorldVelocity[3];            // 160
		f32   sAngularVelocity[3];          // 172
		f32   sLocalAcceleration[3];        // 184
		f32   sWorldAcceleration[3];        // 196
		f32   sExtentsCentre[3];            // 208

											// Wheels / Tyres
		u8    sTyreFlags[4];                // 220
		u8    sTerrain[4];                  // 224
		f32   sTyreY[4];                    // 228
		f32   sTyreRPS[4];                  // 244
		f32   sTyreSlipSpeed[4];            // 260
		u8    sTyreTemp[4];                 // 276		(u8)Clamp(pMemory->mTyreTemp[i], 0.0f, 255.0f);
		u8    sTyreGrip[4];                 // 280		(u8)Clamp(pMemory->mTyreGrip[i], 0.0f, 1.0f)*255.0f);
		f32   sTyreHeightAboveGround[4];    // 284
		f32   sTyreLateralStiffness[4];     // 300
		u8    sTyreWear[4];                 // 316		(u8)(Clamp(pMemory->mTyreWear[i], 0.0f, 1.0f)*255.0f);
		u8    sBrakeDamage[4];              // 320		(u8)(Clamp(pMemory->mBrakeDamage[i], 0.0f, 1.0f)*255.0f);
		u8    sSuspensionDamage[4];         // 324		(u8)(Clamp(pMemory->mSuspensionDamage[i], 0.0f, 1.0f)*255.0f);
		s16   sBrakeTempCelsius[4];         // 328
		u16   sTyreTreadTemp[4];            // 336
		u16   sTyreLayerTemp[4];            // 344
		u16   sTyreCarcassTemp[4];          // 352
		u16   sTyreRimTemp[4];              // 360
		u16   sTyreInternalAirTemp[4];      // 368
		f32   sWheelLocalPositionY[4];      // 376
		f32   sRideHeight[4];               // 392
		f32   sSuspensionTravel[4];         // 408
		f32   sSuspensionVelocity[4];       // 424
		u16   sAirPressure[4];              // 440

											// Extras
		f32   sEngineSpeed;                 // 448
		f32   sEngineTorque;                // 452

											// Car damage
		u8    sAeroDamage;                  // 456		(u8)(Clamp(pMemory->mAeroDamage, 0.0f, 1.0f)*255.0f);
		u8    sEngineDamage;                // 457		(u8)(Clamp(pMemory->mEngineDamage, 0.0f, 1.0f)*255.0f);

											// Weather
		s8    sAmbientTemperature;          // 458		(s8)Clamp(pMemory->mAmbientTemperature, -127.0f, 127.0f);
		s8    sTrackTemperature;            // 459		(s8)Clamp(pMemory->mTrackTemperature, -127.0f, 127.0f);
		u8    sRainDensity;                 // 460		(u8)(Clamp(pMemory->mRainDensity, 0.0f, 1.0f)*255.0f);
		s8    sWindSpeed;                   // 461		(u8)(Clamp(pMemory->mWindSpeed*0.5f, 0.0f, 255.0f));
		s8    sWindDirectionX;              // 462		(s8)Clamp(pMemory->mWindDirectionX*127.0f, -127.0f, 127.0f);
		s8    sWindDirectionY;              // 463		(s8)Clamp(pMemory->mWindDirectionY*127.0f, -127.0f, 127.0f);	

		sParticipantInfo sParticipantInfo[56];  // 464
												// 56*16=896
											/*
											mTelemetryData.sParticipantInfo[i].sWorldPosition[0]=(s16)Clamp(pMemory->mParticipantInfo[i].mWorldPosition[0], -32768.0f, 32767.0f);	// f32->s16
											mTelemetryData.sParticipantInfo[i].sWorldPosition[1]=(s16)Clamp(pMemory->mParticipantInfo[i].mWorldPosition[1], -32768.0f, 32767.0f);	// f32->s16
											mTelemetryData.sParticipantInfo[i].sWorldPosition[2]=(s16)Clamp(pMemory->mParticipantInfo[i].mWorldPosition[2], -32768.0f, 32767.0f);	// f32->s16
											mTelemetryData.sParticipantInfo[i].sCurrentLapDistance=(u16)min(pMemory->mParticipantInfo[i].mCurrentLapDistance, 65535.0f);			// f32->u16
											mTelemetryData.sParticipantInfo[i].sRacePosition=((u8)pMemory->mParticipantInfo[i].mRacePosition)|(pMemory->mParticipantInfo[i].mIsActive?128:0);	// u32+bool->u8 (top bit is active)
											mTelemetryData.sParticipantInfo[i].sLapsCompleted=((u8)min(pMemory->mParticipantInfo[i].mLapsCompleted, 127))|(pMemoryExtras->mLapInvalidated[i]?128:0);	// u32+bool->u8 (top bit is lap invalidated)
											mTelemetryData.sParticipantInfo[i].sCurrentLap=(u8)min(pMemory->mParticipantInfo[i].mCurrentLap, 255);								// u32->u8
											mTelemetryData.sParticipantInfo[i].sSector=(u8)pMemory->mParticipantInfo[i].mCurrentSector;											// (enum 3 bits)->u8
											// Extra accuracy bits for x/z
											u32 x=((u32)floorf(pMemory->mParticipantInfo[i].mWorldPosition[0]*4.0f))&3;
											u32 z=((u32)floorf(pMemory->mParticipantInfo[i].mWorldPosition[2]*4.0f))&3;
											mTelemetryData.sParticipantInfo[i].sSector=((u8)pMemory->mParticipantInfo[i].mCurrentSector)|((u8)x<<6)|((u8)z<<4)|(pMemoryExtras->mSameClass[i]?8:0); // (enum 3 bits)+(x 2 bits, z 2 bits)+(1 bit same class)->u8
											mTelemetryData.sParticipantInfo[i].sLastSectorTime=pMemoryExtras->mLastSectorTime[i];
											*/
		f32   sTrackLength;                 // 1360
		u8    sWings[2];                    // 1364
		u8    sDPad;                        // 1366			(u8)JOYPAD DPAD MASK (button mask 16-19 <<4)			
											// 1368	struct is padded to
	};

	CPluginProjectCars();
	~CPluginProjectCars();

	void Close() { CAsyncSocket::Close(); };
	//{{AFX_VIRTUAL(CPluginProjectCars)
	virtual void OnReceive(int nErrorCode);
	virtual bool ConnectToGame();
	//}}AFX_VIRTUAL

	unsigned int ThreadFunction();

	sTelemetryData	*m_TelemetryData;
	double m_PrevDeltaZPosition;
	double m_PrevWorldPositionZ;
	double m_PitchDeltaSum;
};

