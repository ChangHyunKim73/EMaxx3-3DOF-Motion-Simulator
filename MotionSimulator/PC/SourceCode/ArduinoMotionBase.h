#pragma once
#include "MotionBase.h"

class CArduinoMotionBase :
	public CMotionBase
{
public:
	CArduinoMotionBase();
	~CArduinoMotionBase();

	bool InitialMotion();
	bool Open(int CommPort, DWORD Baudrate);
	bool Close();

	bool WaitResponse();
	bool SetMode(int Mode);
	bool GetVersion();
	bool SetSamplingTime(int SamplingTime);//microsecond
	bool GetSamplingTime();
	bool SetPIDControlFactor(int UpDOwn, double P, double, double D);
	bool SetPIDControlFactorAxis(int AxisNo, int UpDOwn, double P, double, double D);
	bool SetJogSpeed(double Speed);
	bool SetPowerLimit(int AxisNo,double LimitValue);
	bool MotionHoming();
	bool MoveHome();
	bool MoveIdle();
	bool MovePosition(double Roll, double Pitch, double Heave, double WindPower);
	bool SetMotionInitialPosition(double Roll, double Pitch, double Heave, double WindPower);
	bool SetMotionPosition(double Roll, double Pitch, double Heave, double WindPower);
	bool ConvertRealPosition();

	unsigned int ThreadFunction(void);
	void Process();

	bool	m_bFrontTwoAxes;//Structure with two axes placed at the front
	bool	m_bRollInverse;//Whether to invert the motion of the two axes..
	double m_CorrectionTable[256];

	bool m_bMovingCommand;
	CString m_MovingCommandString;
	bool m_bMoveIdleDone;
	int  m_FadeInStep;
	unsigned long m_FadeInTimer;
	CMotionFilter m_Filter;
};

