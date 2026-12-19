#include "stdafx.h"
#include "ArduinoMotionBase.h"


CArduinoMotionBase::CArduinoMotionBase()
{
	m_bFrontTwoAxes = false;
	m_bRollInverse = false;
	m_nBaudrate = CBR_115200;
	m_MotionValue_Roll->bEnable = true;
	m_MotionValue_Pitch->bEnable = true;
	m_MotionValue_Heave->bEnable = true;
	m_MotionValue_WindPower->bEnable = true;

	m_AxisPosition[0].bEnable = true;
	m_AxisPosition[1].bEnable = true;
	m_AxisPosition[2].bEnable = true;
	m_AxisPosition[3].bEnable = true;

	m_bMoveIdleDone = false;
	m_FadeInStep = 0;

	m_MotionBaseName = _MOTIONBASE_VMAXX3;

	InitialMotion();
}

CArduinoMotionBase::~CArduinoMotionBase()
{
	Close();
}

bool CArduinoMotionBase::InitialMotion()
{
	switch (m_MotionBaseName) {
	case _MOTIONBASE_VMAXX3:
		SetScaleRange(m_MotionValue_Roll, 0, 255);// 50, 205);// 100, 165);// 5, 245);
		SetScaleRange(m_MotionValue_Pitch, 0, 255);// 50, 205);
		SetScaleRange(m_MotionValue_Heave, 0, 255);
		SetScaleRange(m_MotionValue_WindPower, 0, 255);

		SetScaleRange(&m_AxisPosition[0], 0, 255);//220 //#1호기의 +리미트가 255가 되었을 때 너무 많이 올라가는 문제로 220으로 제약을 걸어 놓음
		SetScaleRange(&m_AxisPosition[1], 0, 255);
		SetScaleRange(&m_AxisPosition[2], 0, 255);
		SetScaleRange(&m_AxisPosition[3], 0, 127);
		break;
	case _MOTIONBASE_EMAXX3:
	case _MOTIONBASE_EMAXX3_2:
		SetScaleRange(m_MotionValue_Roll, 0, 255);
		SetScaleRange(m_MotionValue_Pitch, 0, 255);
		SetScaleRange(m_MotionValue_Heave, 0, 255);
		SetScaleRange(m_MotionValue_WindPower, 0, 255);

		SetScaleRange(&m_AxisPosition[0], 0, 255);
		SetScaleRange(&m_AxisPosition[1], 0, 255);
		SetScaleRange(&m_AxisPosition[2], 0, 255);
		SetScaleRange(&m_AxisPosition[3], 0, 127);
		break;
	}


	m_CorrectionTable[0] = 0;
	m_CorrectionTable[10] = 11.549;
	m_CorrectionTable[20] = 22.534;
	m_CorrectionTable[30] = 33.044;
	m_CorrectionTable[40] = 43.138;
	m_CorrectionTable[50] = 52.935;
	m_CorrectionTable[60] = 62.436;
	m_CorrectionTable[70] = 71.877;
	m_CorrectionTable[80] = 80.754;
	m_CorrectionTable[90] = 89.690;
	m_CorrectionTable[100] = 98.508;
	m_CorrectionTable[110] = 107.237;
	m_CorrectionTable[120] = 115.936;
	m_CorrectionTable[130] = 124.605;
	m_CorrectionTable[140] = 133.334;
	m_CorrectionTable[150] = 142.092;
	m_CorrectionTable[160] = 150.939;
	m_CorrectionTable[170] = 159.935;
	m_CorrectionTable[180] = 169.109;
	m_CorrectionTable[190] = 178.550;
	m_CorrectionTable[200] = 188.289;
	m_CorrectionTable[210] = 198.471;
	m_CorrectionTable[220] = 209.190;
	m_CorrectionTable[230] = 220.650;
	m_CorrectionTable[240] = 233.119;
	m_CorrectionTable[250] = 247.132;
	m_CorrectionTable[255] = 255;

	int x1, x2;
	double ratio;
	for (x1 = 0; x1 <= 240; x1 += 10) {
		ratio = (m_CorrectionTable[x1 + 10] - m_CorrectionTable[x1]) / 10.0;
		for (x2 = 1; x2 < 10; x2++) {
			m_CorrectionTable[x2 + x1] = (double)x2 * ratio + m_CorrectionTable[x1];
		}
	}

	ratio = (m_CorrectionTable[255] - m_CorrectionTable[250]) / 5;
	for (x2 = 1; x2 < 5; x2++) {
		m_CorrectionTable[x2 + 250] = (double)x2 * ratio + m_CorrectionTable[250];
	}

	SetMotionPosition(128, 128, 0, 0);
	//MoveHome();
	SetMode(2);//auto run
	return true;
}

bool CArduinoMotionBase::Open(int CommPort, DWORD Baudrate)
{
	m_nCommPort = CommPort;
	m_nBaudrate = Baudrate;
	//if (PortOpen(CommPort, Baudrate) == false) return false;
	if (!PortOpen(CommPort, Baudrate)) return false;
	Start();
	return true;
}

bool CArduinoMotionBase::Close()
{
	Stop();
	PortClose();
	return true;
}

bool CArduinoMotionBase::WaitResponse()
{
	long timer;
	_TimerReset(timer);
	while (m_bProcessingCommand && m_nError == 0) {
		if (_GetTimer(timer) > 1000) return false;
		Sleep(10);
	}
	return true;
}

bool CArduinoMotionBase::SetMode(int Mode)
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}

	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer.Format(_T("X!R%03d000000000E"), Mode);
	return true;
}

bool CArduinoMotionBase::GetVersion()
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}

	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer = _T("X?V000000000000E");
	return true;
}

bool CArduinoMotionBase::SetSamplingTime(int SamplingTime)
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}

	m_nError = 0;
	m_bProcessingCommand = true;
	SamplingTime /= 1000;//convert microsecond -> milisecond
	m_SendBuffer.Format(_T("X!S%03d000000000E"),SamplingTime);
	return true;
}

bool CArduinoMotionBase::GetSamplingTime()
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}

	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer = _T("X?S000000000000E");
	return true;
}

bool CArduinoMotionBase::SetPIDControlFactor(int UpDown, double P, double I, double D)
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}

	//{UP/DOWN 0~1} {0000} {0000} {0000}
	//Up/Down: 0-UP, 1:DOWN
	P *= 100;
	I *= 100;
	D *= 100;
	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer.Format(_T("X!P%03d%03d%03d%03dE"), UpDown, (int)P, (int)I, (int)D);
	return true;
}

bool CArduinoMotionBase::SetPIDControlFactorAxis(int AxisNo, int UpDown, double P, double I, double D)
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}
	// 각 축별 PID값을 설정한다. (기본적으론 한개의 PID로 3축을 모두 제어하지만 각축별 설정하면 개별제어모드로 전환된다.)
	// {AxisNo-UP/DOWN 0~5} {0000} {0000} {0000}
	// AxisNo : 0 ~ 2
	// Up/Down: 0-UP, 1:DOWN
	// Axis0-Up:0, Axis0-Down:1, Axis1-Up:2, Axis1-Down:3 , Axis2-Up:4, Axis2-Down:5
	P *= 100;
	I *= 100;
	D *= 100;
	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer.Format(_T("X!Q%03d%03d%03d%03dE"), UpDown, (int)P, (int)I, (int)D);
	return true;
}

bool CArduinoMotionBase::SetJogSpeed(double Speed)
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}

	//JOG Speed : 5 ~ 40
	if (Speed < 1) Speed = 1;
	else if (Speed > 40) Speed = 40;
	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer.Format(_T("X!J%03d000000000E"), (int)Speed);
	return true;
}

bool CArduinoMotionBase::SetPowerLimit(int AxisNo, double LimitValue)
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}

	// Power Limit: 10 ~ 128
	// {Axis#0 Power}{Axis#1 Power}{Axis#2 Power}
	if (LimitValue < 10) LimitValue = 10;
	else if (LimitValue > 128) LimitValue = 128;

	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer.Format(_T("X!L%03d%03d000000E"), AxisNo, (int)LimitValue);
	return true;
}

bool CArduinoMotionBase::MotionHoming()
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}

	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer = _T("X!H000000000000E");

	for(int Index = 0;Index < CMotionBase::_MOTIONTYPE_COUNT;Index++)
		Scale(m_MotionValue[Index].InitialValue, &m_MotionValue[Index]);

	ConvertRealPosition();

	return true;
}

bool CArduinoMotionBase::MoveHome()
{
	if (m_bProcessingCommand == true) {
		m_bMovingCommand = true;
		m_MovingCommandString = _T("X!M000000000020E");
		m_nError = 99;
		return false;
	}

	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer = _T("X!M000000000020E");//moving speed 10mm/sec

	SetMotionPosition(128, 128, 0, 0);

	return true;
}

bool CArduinoMotionBase::MoveIdle()
{
	if (m_bProcessingCommand == true) {
		m_bMovingCommand = true;
		m_MovingCommandString = _T("X!M128128128030E");
		m_nError = 99;
		return false;
	}

	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer = _T("X!M128128128030E");

	SetMotionPosition(128, 128, 128, 0);

	m_bMoveIdleDone = true;

	return true;
}

bool CArduinoMotionBase::MovePosition(double Roll, double Pitch, double Heave, double WindPower)
{
	CString buff;
	buff.Format(_T("X!M%03d%03d%03d030E"), (int)Roll, (int)Pitch, (int)Heave);
	if (m_bProcessingCommand == true) {
		m_bMovingCommand = true;
		m_MovingCommandString = buff;
		m_nError = 99;
		return false;
	}

	m_nError = 0;
	m_bProcessingCommand = true;
	m_SendBuffer = buff;

	SetMotionPosition(Roll, Pitch, Heave, 0);

	return true;
}

bool CArduinoMotionBase::SetMotionInitialPosition(double Roll, double Pitch, double Heave, double WindPower)
{
	if (m_bProcessingCommand == true) {
		m_nError = 99;
		return false;
	}

	m_nError = 0;
	m_bProcessingCommand = true;
	Roll = Scale(Roll, m_MotionValue_Roll);
	Pitch = Scale(Pitch, m_MotionValue_Pitch);
	Heave = Scale(Heave, m_MotionValue_Heave);
	WindPower = Scale(WindPower, m_MotionValue_WindPower);

	ConvertRealPosition();

	m_SendBuffer.Format(_T("X!I%03d%03d%03d000E"), (int)Roll, (int)Pitch, (int)Heave);
	return true;
}

bool CArduinoMotionBase::SetMotionPosition(double Roll, double Pitch, double Heave, double WindPower)
{
	// idle위치로 이동 후 처음 데이터가 Idle위치로부터 멀 경우 모션의 충격이 크므로 천천히 그 위치까지 위동하도록 처리한다.
	if (m_bMoveIdleDone) {
		switch (m_FadeInStep) {
		case 0:
			_TimerReset(m_FadeInTimer);
			m_Filter.m_LowPassFilterRatio[0] = m_Filter.m_LowPassFilterRatio[1] = m_Filter.m_LowPassFilterRatio[2] = 0.0002;
			m_Filter.m_prevValue_LowPass[0] = 128;
			m_Filter.m_prevValue_LowPass[1] = 128;
			m_Filter.m_prevValue_LowPass[2] = 128;
			m_FadeInStep++;
			break;
		case 1:
			if (_GetTimer(m_FadeInTimer) < 1500) return true;
			if (fabs(Roll - 128) <= 10 && fabs(Pitch - 128) <= 10) {// 급격한 변화가 없으면 부드러운처리를 하지 않고 바로 처리한다.
				m_bMoveIdleDone = false;
				m_FadeInStep = 0;
			}
			else {
				_TimerReset(m_FadeInTimer);
				m_FadeInStep++;
			}
			break;
		case 2:
			if (_GetTimer(m_FadeInTimer) > 2500) {
				m_bMoveIdleDone = false;
				m_FadeInStep = 0;
			}
			if (m_Filter.m_LowPassFilterRatio[0] < 1) {
				m_Filter.m_LowPassFilterRatio[0] += 0.0025;
				m_Filter.m_LowPassFilterRatio[1] += 0.0025;
				m_Filter.m_LowPassFilterRatio[2] += 0.0025;
			}
			break;
		}
		Roll = m_Filter.Do_LowPassFilter(0, Roll);
		Pitch = m_Filter.Do_LowPassFilter(1, Pitch);
		Heave = m_Filter.Do_LowPassFilter(2, Heave);
		//TRACE(_T("\n%03d - pitch : %0.3f "), m_FadeInStep,Pitch);
	}
	//if (m_bProcessingCommand == true) return false;

	//m_nError = 0;
	//m_bProcessingCommand = true;
	Roll = Scale(Roll, m_MotionValue_Roll);
	Pitch = Scale(Pitch, m_MotionValue_Pitch);
	Heave = Scale(Heave, m_MotionValue_Heave);
	WindPower = Scale(WindPower, m_MotionValue_WindPower);
	ConvertRealPosition();
	//m_SendBuffer.Format(_T("X!T%03d%03d%03d000E"), (int)Roll, (int)Pitch, (int)Heave);
	
	return true;
}

bool CArduinoMotionBase::ConvertRealPosition()
{
#define _MOVING_SCALE	1
	//Dead zone 문제로 
	//if (m_MotionValue_Pitch->ScaleValue < 55 && m_MotionValue_Heave->ScaleValue > 150) m_MotionValue_Pitch->ScaleValue = 55;
	//else if (m_MotionValue_Pitch->ScaleValue > 200 && m_MotionValue_Heave->ScaleValue < 105) m_MotionValue_Pitch->ScaleValue = 200;

	if (m_bFrontTwoAxes) {
		Scale((m_MotionValue_Pitch->ScaleValue * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[2]);//Back

		if (m_bRollInverse == false) {
			Scale(((128 - m_MotionValue_Pitch->ScaleValue) * 1.0 + m_MotionValue_Roll->ScaleValue * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[0]);//Front Left
			Scale(((128 - m_MotionValue_Pitch->ScaleValue) * 1.0 + (255 - m_MotionValue_Roll->ScaleValue) * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[1]);//front right
		}
		else {
			Scale(((128 - m_MotionValue_Pitch->ScaleValue) * 1.0 + m_MotionValue_Roll->ScaleValue * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[1]);//Front Left
			Scale(((128 - m_MotionValue_Pitch->ScaleValue) * 1.0 + (255 - m_MotionValue_Roll->ScaleValue) * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[0]);//front right
		}
	}
	else {
		Scale(((255 - m_MotionValue_Pitch->ScaleValue) * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[2]);//Front
		if (m_bRollInverse == false) {
			Scale(((m_MotionValue_Pitch->ScaleValue - 128) * 1.0 + m_MotionValue_Roll->ScaleValue * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[0]);//Rear LEFT
			Scale(((m_MotionValue_Pitch->ScaleValue - 128) * 1.0 + (255 - m_MotionValue_Roll->ScaleValue) * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[1]);//Rear RIGHT
		}
		else {
			Scale(((m_MotionValue_Pitch->ScaleValue - 128) * 1.0 + m_MotionValue_Roll->ScaleValue * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[1]);//Rear LEFT
			Scale(((m_MotionValue_Pitch->ScaleValue - 128) * 1.0 + (255 - m_MotionValue_Roll->ScaleValue) * 1.0 + (m_MotionValue_Heave->ScaleValue - 128) * 1.0), &m_AxisPosition[0]);//Rear RIGHT
		}
	}

	Scale(m_MotionValue_WindPower->ScaleValue, &m_AxisPosition[3]);

	int Index,position;
	for (Index = 0; Index < 3; Index++) {
		position = (int)(m_AxisPosition[Index].ScaleValue + 0.5);
		//m_AxisPosition[Index].ScaleValue = m_CorrectionTable[position];
		m_AxisPosition[Index].ScaleValue = position;
	}
	return true;
}

unsigned int CArduinoMotionBase::ThreadFunction(void)
{
	while (IsStopped() == FALSE) {
		Process();
		CommProcess();
		Sleep(1);
	}
	return TRUE;
}

void CArduinoMotionBase::Process()
{
	switch (m_nStep) {
		case 0:
			if(m_bProcessingCommand == false){
				if (m_bMovingCommand == false){
					// Target위치가 바뀌었을 경우에만 위치데이터를 보내도록 한다.
					// 게임을 하지 않고 있을 경우 파워세이브모드로 빠지기위해
					double sum = 0;
					for (int Index = 0; Index < 3; Index++) {
						if(m_AxisPosition[Index].PrevScaleValue != -9999) sum += fabs(m_AxisPosition[Index].ScaleValue - m_AxisPosition[Index].PrevScaleValue);
						m_AxisPosition[Index].PrevScaleValue = m_AxisPosition[Index].ScaleValue;
					}
					if (sum > 0) {
						_TimerReset(m_Timer);
						m_nStep = 100;
					}
					return;
				}
				m_SendBuffer = m_MovingCommandString;
				m_bProcessingCommand = true;
				m_bMovingCommand = false;
			}
			break;
		case 1:
			SendString(m_SendBuffer);
			_TimerReset(m_Timer1);
			break;

		case 2:
			if (isEOC('E') == false) {
				if (_GetTimer(m_Timer1) > 1000) {
					m_nError = 1;
					m_bProcessingCommand = false;
					m_nStep = 0;
				}
				return;
			}
			GetString(m_ReceiveBuffer, 'E');
			if (m_ReceiveBuffer[0] != 'X') {
				m_nError = 2;
				m_bProcessingCommand = false;
				m_nStep = 0;
				return;
			}
			if (m_ReceiveBuffer[1] == '!') {
				switch (m_ReceiveBuffer[2]) {
					case 'P'://PID
					case 'T'://Target position
					case 'I'://Initialposition
					case 'S'://Sampling
					case 'H'://Initialize Motion Base 
					case 'M'://move position
						//X!HE
						break;
				}
			}
			else if (m_ReceiveBuffer[1] == '?') {
				switch (m_ReceiveBuffer[2]) {
					case 'P'://PID
						//X?P{AxisNo 000~005}{P 000~255}{I 000~255}{D 000~255}
					case 'T'://Target
						//X?T{Target#1 000~255}{Target#2 000~255}{Target#3 000~255}
					case 'I'://Initial
						break;
					case 'S'://Sampling  X?S{000000000000}E
						m_SamplingTime = _ttol(m_ReceiveBuffer.Mid(3, 12));
						break;
					case 'V'://Version X?V{XXXX}{00000000}E
						m_Version = _ttoi(m_ReceiveBuffer.Mid(3, 4));
						break;
				}
			}
			else if (m_ReceiveBuffer[1] == '@') {//error  X@T00E
				m_nError = _ttoi(m_ReceiveBuffer.Mid(3,2));
			}
			m_bProcessingCommand = false;
			m_nStep = 0;
			return;

		case 100:
			if (_GetTimer(m_Timer) < 1) {//sampling time : 1msec
				if (m_bProcessingCommand == true)  m_nStep = 0;
				return;
			}
			_TimerReset(m_Timer);
			{
				CString msg;
				msg.Format(_T("X!T%03d%03d%03d%03dE"), (int)m_AxisPosition[0].ScaleValue, (int)m_AxisPosition[1].ScaleValue, (int)m_AxisPosition[2].ScaleValue, (int)m_MotionValue_WindPower->ScaleValue);
				//TRACE(_T("%d , %d , %d \n"), (int)m_AxisPosition[0].ScaleValue, (int)m_AxisPosition[1].ScaleValue, (int)m_AxisPosition[2].ScaleValue);
				ClearBuffer();
				SendString(msg);
				_TimerReset(m_Timer1);
			}
			break;
	
		case 101:
			if (isEOC('E') == false) {
				if (_GetTimer(m_Timer1) > 1000) {
					m_nError = 1;
					GetString(m_ReceiveBuffer, 'E');
					m_nStep = 0;
				}
				return;
			}
			GetString(m_ReceiveBuffer, 'E');
			if (m_ReceiveBuffer[0] != 'X') {
				m_nError = 2;
				m_nStep = 0;
				return;
			}
			if (m_ReceiveBuffer[1] == '!') {
				switch (m_ReceiveBuffer[2]) {
					case 'P'://PID
					case 'T'://Target position
					case 'I'://Initialposition
					case 'S'://Sampling
					case 'H'://Initialize Motion Base 
						break;
				}
			}else if (m_ReceiveBuffer[1] == '?'){
				switch (m_ReceiveBuffer[2]) {
					case 'P'://PID
					case 'T'://Target
					case 'I'://Initial
					case 'S'://Sampling
					case 'H'://Initialize Motion Base 
						break;
				}
			}
			m_nStep = 0;
			return;
	}
	m_nStep++;
}