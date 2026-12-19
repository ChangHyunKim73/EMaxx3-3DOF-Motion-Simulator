#pragma once
class CGeometry
{
public:
	CGeometry();
	~CGeometry();

	void SetLowpassFilterAlpha(double alpha);
	void AccelerationToPitchRoll(double Xg, double Yg, double Zg);

	double m_Pitch;
	double m_Roll;
	double m_Yaw;
	double m_Surge;	//longitudinal , front back movement
	double m_Sway;	//lateral  left right movement
	double m_Heave;//up & down
	double m_TractionLoss;

	double m_SuspensionPitch;
	double m_Speed;
	double m_EnginRPM;

private:
	_XYZ m_Accelerationfactor;
	double m_filteralpha;
};

