#pragma once

class CINI : public CINIManager
{
public:
#define _INI_VERSION	1.1
#define _MOTION_PROFILE_VERSION 1.1
	struct _AXIS_DATA {
		//일반사용자가 설정가능
		double P[2];		// UP/DOWN에 대한 PID
		double I[2];
		double D[2];
		double PowerLimit;	// 모터파워제한 0~128
		double LowPassFilterRatio;	// 0 ~ 100% (PID제어에 영향을 주므로 사용하지 않음)

		//하드웨어레벨사용자만 접근 가능
		double NegativeLimit;	// 회전시작위치 0~50
		double PositiveLimit;	// 회전끝위치	200~255
		double OriginOffset;	// 가변저항 설치에 따라 초기위치가 달라질 수 있는데 Offset을 조정하여 위치를 조정한다. 0 ~ 40
		int MotorDirection;			// 모터 회전방향 (1:정방향, -1:역방향)
		//int EncoderDirection;		// 엔코더 회전방향 (0:정방향, 1:역방향) - 본기능은 하드웨어내부에서 처리해야 할 항목이라 제외
	};

	struct _DOF_DATA {
		double Scale;		// DOF출력에 Scale을 곱하여 이동폭을 조정한다. 0 ~ 200%
		double Smooth;		// Low pass filter를 적용하여 부드러운 정도를 설정 , 0 ~ 100

		double Weight_Minus;// 가속, 감속을 다루는 Surge와 Sway의 경우 +방향과 -방향에 대해 게임에 따라 다른 가중치를 줘야하는 경우도 있다.
		double Weight_Plus;	// 예를들어 브레이크를 밝을 때 유난히 크게 움직인다고 할 때 가중치 값을 0.5(50%)로 설정되면 그 효과를 반으로 줄인다.

		unsigned long HighForceEffectTime;
							// 순간적인 충격은 모션이 표현하기전에 값이 바뀌므로 표현하지 못하고 넘어가는 문제가 발생할 수 있다.
							// 이문제를 해결하기 위해 순간 충격이 발생하면 모션이 인식할 수 있는 시간동안 최대값을 유지시켜주고
							// 원래모션으로 돌아온다. 이 기느은 DirRally에서 점프한 후 착지할 때 순간적인 충격이 발생되는데 이때 사용한다.
		double prevFilter;	// smooth filter 시 내부적으로 사용하는 변수
	};

	struct _MOTION_FILTER {
		double RoadSurfaceSensitivity;			// 노면상태를 모션으로 재현할 때 민감성을 설정한다. (노면상태의 섬세한 표현정도를 %비율로 조절한다. 너무 과하면 충격이 심할 수 있다.) 
		double RoadSurfaceSensitivityScale;		// RoadSurfaceSensitivity를 통해 얻어진 노면진동의  Scale을 조정한다.
		double CollisionEffectScale;			// 충돌로 인해 충격파가 발생된 값의 Scale을 조정한다.
		long CollisionEffectDuration;				// 충격파가 발생돌 때 설정된 시간동안 유지한다. 모션처리가 느릴 경우 시간을 늘려 표현될 시간을 줘야한다. 단위:msec
	};

	struct _WIND_EFFECT_DATA {
		double MaximumPower;
		double MinimumPower;
		double SpeedForMaximumPower;//최대 바람세기가 전달 될 때의 속도 m/sec
		double SpeedForMinimumPower;//설정 속도까지 최소 바람세기가 전달된다. 이후 부터 점점씩 바람의 세기가 증가한다.
		double Reserved_double1;
		double Reserved_double2;
		int	Reserved_int1;
		int	Reserved_int2;
		long Reserved_long1;
		long Reserved_long2;
	};

	struct _GAME_DATA {
		double P[2];
		double I[2];
		double D[2];
		double PowerLimit;

		bool bIndividualPID;//각 축별 PID를 설정할 지

		_AXIS_DATA Axis[3];

		// 정지 시 엔진진동	
		// 0 ~ 10	: RPM이 증가할 수록 진동이 줄어들고 차량이 한쪽으로 기운다
		// -10 ~ 0	: RPM이 감소할 수록 진동이 줄어들고 차량이 한쪽으로 기운다
		double VibrationRateInIdle;	
		// 움직일 때 진동 (롤러코스터의 레일진동)
		// 0 ~ 10	: 속도가 증가할 수록 진동이 커진다.
		// -10 ~ 0	: 속도가 감소할 수록 진동이 커진다.
		double VibrationRateInRacing;

		_DOF_DATA DOF[6];//0:Roll, 1:Pitch, 2:Sway , 3:Surge , 4:Yaw , 5:Heave

		_MOTION_FILTER MotionFilter;

		// 설정 시간 동안 게임으로 부터 응답이 없거나 게임이 끝나면 Standby 모드로 전환된다. 
		// 이 때 모션은 최대한 아래로 내려간다.
		unsigned long DetectStanbyTime;

		_WIND_EFFECT_DATA WindEffect;
	};

	struct _GAME_PROFILE {
		CPluginGame::_GAME_NAME GameType;
		CString MotionProfileName;
	};

	struct _MOTION_SIMULATOR {
		int SimulatorType;
		int CommPortNo;
		int Baudrate;
		CMotionBase *pMotionBase;
	};

	struct _MOTION_SYNC_INFO {
		bool bHostMode;
		CString IPAddress;//slave ip
		int PortNo;//slave port no
	};

	CINI();
	virtual			~CINI();
	bool			Load(bool bLoadProfile = true);
	void			Save(bool bSaveProfile = true);
	bool			LoadMotionProfile(CString sFileName = _T(""));
	void			SaveMotionProfile(CString sFileName = _T(""));
	void			UpdateMotionProfile();
	int				GetUserLevel();
	void			SetUserLevel(int Level);
	bool			SendParameters();

	double			Do_DOFFilter(int DOFno, double Value);
	double			Do_DOFScale(int DOFno, double Value);
	double			Do_DOFSmooth(int DOFno, double Value);
	double			Do_DOFWeight(int DOFno, double Value);
	double			Do_WindEffect(double Speed);

	double			m_Version;
	double			m_MotionProfileVersion;
	CString			m_strPath;
	CString			m_strLanguage;
	bool			m_bExerciseMode;

	CString			m_strHardwareManagerPassword;
	CString			m_strMasterPassword;
	CString			m_strEngineerPassword;

	int				m_nCurrentPasswordLevel;//현사용자의 사용권한	0:Operator , 1:Engineer , 2:Master , 3:super

	int				m_GameType;
	int				m_PlayMode;//0:Soft , 1:Normal ,2:Hard Extreme
	
	_GAME_DATA		m_GameData[3];//Beginner/Standard/Extreme
	_GAME_PROFILE	m_GameProfile[CPluginGame::_GAMENAME_END];
	_MOTION_SIMULATOR	m_MotionSimulator;
	_MOTION_SYNC_INFO	m_MotionSyncInfo;

	long			m_GameCount;//2020/03/06
};
