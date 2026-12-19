#pragma once
class CMotionFilter
{
public:
#define _MAX_DOF 10
#define _DEFAULT_LOWPASSFILTER_RATIO	0.4
#define _DEFAULT_HIGHPASSFILTER_LIMIT	10
	enum _TRACTIONLOSS_DIRECTTION
	{
		_TRACTION_LOSS_DIR_LEFT,
		_TRACTION_LOSS_DIR_CENTER,
		_TRACTION_LOSS_DIR_RIGHT
	};
	CMotionFilter();
	~CMotionFilter();

	void InitializeFilter();

	double Do_HighPassFilter(int DOF, double Value);
	double Do_LowPassFilter(int DOF, double Value);
	double Do_CollisionFilter(int DOF, double Value);
	double Do_TractionLossFilterSway(double RollAcceleration, double PitchAcceleration, double Sway);
	double Do_TractionLossFilterYaw(double YawAcceleration);
	double Do_TractionLossFilterTireGrip(double GripAverage, double Sway);
	double Do_TractionLossFilterTireSlipSpeed(double SlipAverage, double Sway);
	double Do_JumpFilter(double SuspensionPosition, double CurrentCarPositionZ,double CurrentCarPositionRoll = 0,double CurrentCarPositionPitch = 0);
	double Do_WashOutFilter(int DOF, double Value);

	double GetHighPassFilterActualLimit(int DOF);

	void ConvertQuaternion(double yaw, double pitch, double roll, double &w, double &x, double &y, double &z); // yaw (Z), pitch (Y), roll (X)
	void ConvertEulerAngle(double w, double x, double y, double z, double& roll, double& pitch, double& yaw);

	double m_prevValue_HighPass[_MAX_DOF];
	double m_prevValue_LowPass[_MAX_DOF];
	double m_prevValue_Collision[_MAX_DOF];

	double m_SumDelta_HighPass[_MAX_DOF];
	double m_SumDelta_Collision[_MAX_DOF];

	bool m_bCollisionEffect[_MAX_DOF];
	unsigned long m_CollisionEffectTimer[_MAX_DOF];
	double m_CollisionFilterScale[_MAX_DOF];
	unsigned long m_CollisionEffectDuration[_MAX_DOF];

	double m_CollisionLevel[_MAX_DOF];
	double	m_HighPassFilterLimit[_MAX_DOF];
	double	m_HighPassFilterLimitScale[_MAX_DOF];
	double	m_HighPassFilterScale[_MAX_DOF];
	double	m_LowPassFilterRatio[_MAX_DOF];
	double	m_LowPassFilterScale[_MAX_DOF];

	bool m_bTractionLossEffect;				// Traction loss가 발생했나?
	int m_TractionLossDirection;			// 발생방향 
	double m_TractionLossPosition;			// Traction loss 모터축 이동위치
	double m_TractionLossHomingSpeed;		// Traction loss 해제로 인해 원점으로 돌아갈 때 속도

	bool m_bJumpEffect;
	double m_JumpPrevSuspensionPosition;	// 4개의 서스펜션 평균위치 이전값
	int	m_JumpCheckCount;
	double m_JumpeffectSuspensionReference;	// 점프 시 4개의 Suspension이 최대로 길어진 상태의 평균값	
	double m_JumpCarPositionZReference;		// 점프 시작 시 차의 높이값
	double m_JumpCarPositionRollReference;	// 점프 시작 시 롤각도
	double m_JumpCarPositionPitchReference;	// 점프 시작 시 피치각도

	//Washout filter
	int m_WashoutStep[_MAX_DOF];
	double m_Washout_PrevValue[_MAX_DOF];
	long m_WashoutTimer[_MAX_DOF];
	double m_WashoutLevel[_MAX_DOF];
	double m_WashoutSum[_MAX_DOF];
	double m_WashoutDiff[_MAX_DOF];
	double m_WashoutTargetValue[_MAX_DOF];
};

