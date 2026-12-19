#pragma once
#include "SerialComm.h"
#include "PluginGame.h"

enum _ENUM_DOF {
	_DOF_ROLL,
	_DOF_PITCH,
	_DOF_YAW,
	_DOF_SWAY,
	_DOF_SURGE,
	_DOF_HEAVE,
	_DOF_TRACTIONLOSS,
	_DOF_WIND,//Wind (FAN Motor)
	_DOF_RESERVED3,
	_DOF_RESERVED4,
	_DOF_RESERVED5,
	_DOF_RESERVED6,
	_DOF_COUNT,
};

class CMotionBase :
	public CSerialComm
{
public:
	enum _MOTIONBASE_NAME {
		_MOTIONBASE_BEGIN,
		_MOTIONBASE_VMAXX3 = _MOTIONBASE_BEGIN,
		_MOTIONBASE_EMAXX3,
		_MOTIONBASE_EMAXX3_2,
		_MOTIONBASE_PMAXX3,
		_MOTIONBASE_UMAXX3,
		_MOTIONBASE_END
	};
	enum _MOTION_TYPE {
		_MOTIONTYPE_ROLL,
		_MOTIONTYPE_PITCH,
		_MOTIONTYPE_YAW,
		_MOTIONTYPE_SURGE,
		_MOTIONTYPE_SWAY,
		_MOTIONTYPE_HEAVE,
		_MOTIONTYPE_TRACTIONLOSS,
		_MOTIONTYPE_WIND_POWER,//Wind (FAN Motor)
		_MOTIONTYPE_RESERVED3,
		_MOTIONTYPE_RESERVED4,
		_MOTIONTYPE_RESERVED5,
		_MOTIONTYPE_RESERVED6,
		_MOTIONTYPE_COUNT,
	};
	enum _MOTION_AXES {
		_MOTION_AXIS1,
		_MOTION_AXIS2,
		_MOTION_AXIS3,
		_MOTION_AXIS4,
		_MOTION_AXIS5,
		_MOTION_AXIS6,
		_MOTION_AXIS7,
		_MOTION_AXIS8,
		_MOTION_AXIS9,
		_MOTION_AXIS10,
		_MOTION_AXES_COUNT = _MOTION_AXIS10,
	};

	struct _MOTION_VALUE {
		double Min;//Minimum motion position on UI
		double Max;//Maximum motion position on UI
		double ScaleMin;//Minimum motion position on hardware
		double ScaleMax;//Maximum motion position on hardware
		double InitialValue;//Initial motion position on UI
		double CurrentValue;//Current motion position on UI
		double ScaleValue;//Current motion position on hardware
		double PrevScaleValue;// Previous motion position on hardware
		bool bEnable;
	};

	CMotionBase();
	~CMotionBase();


	void SetGame(CPluginGame *pGame);

	virtual bool InitialMotion() { return true; }
	virtual bool Open(int CommPort, DWORD Baudrate) { return true; }
	virtual bool Close() { return true; }
	virtual bool IsRunningMotion() { return (IsStopped() == FALSE); }

	virtual void SetRange(_MOTION_VALUE *pMotionValue,double Min, double Max);
	virtual void SetScaleRange(_MOTION_VALUE *pMotionValue, double Min, double Max);
	double Scale(double Value, _MOTION_VALUE *pMotionValue);

	virtual bool WaitResponse() { return true; }
	virtual bool SetMode(int Mode) { return true; }
	virtual bool GetVersion() { return true; }
	virtual bool SetSamplingTime(int SamplingTime) { return true; }//microsecond
	virtual bool GetSamplingTime() { return true; }
	virtual bool SetPIDControlFactor(int UpDOwn, double P, double, double D) { return true; }
	virtual bool SetPIDControlFactorAxis(int AxisNo, int UpDOwn, double P, double, double D) { return true; }
	virtual bool SetJogSpeed(double Speed) { return true; }
	virtual bool SetPowerLimit(int AxisNo,double PowerLimit) { return true; }
	virtual bool MotionHoming() { return true; }
	virtual bool MoveHome() { return true; }
	virtual bool MoveIdle() { return true; }
	virtual bool MovePosition(double Roll, double Pitch, double Yaw, double Surge, double Sway, double Heave, double WindPower) { return true; }
	virtual bool SetMotionInitialPosition(double Roll, double Pitch, double Yaw, double Surge, double Sway, double Heave, double WindPower);
	virtual bool SetMotionPosition(double Roll, double Pitch, double Yaw, double Surge, double Sway, double Heave, double WindPower);
	virtual bool SetMotionPosition(int AxesCount, double *Positions, _MOTION_VALUE *pValue);
	virtual bool SetMotionPosition_Roll(double Value);
	virtual bool SetMotionPosition_Pitch(double Value);
	virtual bool SetMotionPosition_Yaw(double Value);
	virtual bool SetMotionPosition_Surge(double Value);
	virtual bool SetMotionPosition_Sway(double Value);
	virtual bool SetMotionPosition_Heave(double Value);
	virtual bool SetMotionPosition_WindPower(double Value);
	virtual bool ConvertRealPosition() { return true; }
	
	virtual bool SendCommand(CString Command);

	CPluginGame *m_pGame;

	_MOTIONBASE_NAME	m_MotionBaseName;
	_MOTION_VALUE m_MotionValue[_MOTIONTYPE_COUNT];

	_MOTION_VALUE *m_MotionValue_Roll;
	_MOTION_VALUE *m_MotionValue_Pitch;
	_MOTION_VALUE *m_MotionValue_Yaw;
	_MOTION_VALUE *m_MotionValue_Surge;
	_MOTION_VALUE *m_MotionValue_Sway;
	_MOTION_VALUE *m_MotionValue_Heave;
	_MOTION_VALUE *m_MotionValue_TractionLoss;
	_MOTION_VALUE *m_MotionValue_WindPower;

	_MOTION_VALUE m_AxisPosition[_MOTION_AXES_COUNT];

	int				m_Version;
	unsigned long	m_SamplingTime;

	int				m_nStep;
	unsigned long	m_Timer, m_Timer1, m_Timer2;
	int				m_nError;

	bool			m_bProcessingCommand;
	CString			m_SendBuffer;
	CString			m_ReceiveBuffer;
};

