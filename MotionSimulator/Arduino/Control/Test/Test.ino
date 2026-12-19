// MAEUL SOFT Inc.
// TwoWigglePlayer Motion Simulator
// Arduino Version 1.00
// 2017.4.13

//#define _SABERTOOTH_2_32    //if not define, Sabertooth2X25 packet mode
//#define _SERIAL_DEBUG
#define _MAX_AXES  3

#ifdef _SABERTOOTH_2_32
  #include <USBSabertooth.h>
#else
  #include <Sabertooth.h>
#endif

enum _IO_LIST{
  _IO_SERIAL_RX,
  _IO_SERIAL_TX,
  _IO_BUZZER,
  _IO_MODE_SW,
  _IO_START_SW,
  _IO_STOP_SW,
  _IO_JOG_UP_SW,
  _IO_JOG_DOWN_SW,
  _IO_ENTER_SW,
  _IO_ESC_SW,
  _IO_AUTO_LAMP,
  _IO_RUN_LAMP,
  _IO_ERROR_LAMP,
};
/*
#define _PID_INIT_P 0.1
#define _PID_INIT_I 0.002  //0.02
#define _PID_INIT_D 0.001 //1
*/
#define _PID_INIT_P 2
#define _PID_INIT_I 0.1  //0.02
#define _PID_INIT_D 0.4

#define _BEEP_INTRO   1000
#define _BEEP_SETUP   500
#define _BEEP_CLICK   100
#define _BEEP_ERROR   100

#define _HARDWARE_AXIS_LIMIT_MINUS  10
#define _HARDWARE_AXIS_LIMIT_PLUS   500

#define SetBuzzer(Duration)  bBuzzerOn = true;BuzzerDuration = Duration;
#define SetAutoLamp(Value)  digitalWrite(_IO_AUTO_LAMP,Value ? HIGH : LOW)
#define SetRunLamp(Value)   digitalWrite(_IO_RUN_LAMP,Value ? HIGH : LOW)
#define SetErrorLamp(Value)   digitalWrite(_IO_ERROR_LAMP,Value ? HIGH : LOW)

#define GetModeSwitch()     (digitalRead(_IO_MODE_SW) == LOW ? true : false)
#define GetStartSwitch()     (digitalRead(_IO_START_SW) == LOW ? true : false)
#define GetStopSwitch()     (digitalRead(_IO_STOP_SW) == LOW ? true : false)
#define GetJogUpSwitch()     (digitalRead(_IO_JOG_UP_SW) == LOW ? true : false)
#define GetJogDownSwitch()     (digitalRead(_IO_JOG_DOWN_SW) == LOW ? true : false)
#define GetEnterSwitch()     (digitalRead(_IO_ENTER_SW) == LOW ? true : false)
#define GetESCSwitch()     (digitalRead(_IO_ESC_SW) == LOW ? true : false)

double _PID_RUN_P = 2;//5
double _PID_RUN_I = 0.1;//0.9   위치결정시간
double _PID_RUN_D = 0.4;//0.6 , 응답성
double _PID_DT    = 0.01;//0.01  제어주기

class Machine{
  public:
    int m_nMachineNo;
};

/*
double _PID_RUN_P = 0.5;
double _PID_RUN_I = 0.01;
double _PID_RUN_D = 0.01;
double _PID_DT    = 0.01;//0.01  제어주기
*/

#define _TimerReset(ReferenceTime)  ReferenceTime = millis()
#define _GetTimer(ReferenceTime)  (unsigned long)(millis() - (unsigned long)ReferenceTime)
/*
// 사용방법
case 0:
  _TimerReset(ReferenceTime);
  break;
case 1:
  if(_GetTimer(ReferenceTime) < 1000) return;
  break;
*/

#ifdef _SABERTOOTH_2_32
  USBSabertoothSerial C; // Use the Arduino TX pin. It connects to S1.
  USBSabertooth ST(C, 128); // The USB Sabertooth is on address 128 (unless you've changed it with DEScribe).
  USBSabertooth ST2(C, 129); // The USB Sabertooth is on address 128 (unless you've changed it with DEScribe).
  USBSabertooth ST3(C, 130); // The USB Sabertooth is on address 128 (unless you've changed it with DEScribe).
#else
  Sabertooth ST(128);
  Sabertooth ST2(129);
  Sabertooth ST3(130);
#endif

// MODE버튼을 누른채 전원이 ON되면 SETUP MODE로 전환된다.
// 정산적인 전원 ON시 MANUAL MODE로 진입한다.
// MODE버튼을 계속 누르면 MANUAL MODE <-> AUTO-MODE로 전환된다. 단 AUTO-MODE에서 RUN중일 때 MODE전환이 안된다.
// -- MANUAL MODE --
// 1. RUN램프가 현재 선택된 축을 지시한다. 모든축:램프 ON, #1축:주기적으로 램프 1번점멸, #2축:주기적으로 램프2번 점멸, #3축:주기적으로 램프3번 점멸
// 2. 축의 선택은 ENTER키를 누를 때 마다 모든축->#1->#2->#3->모든축 으로 순환된다.
// 3. Up/Down키는 현재 선택된 축을 올리거나 내린다.
// 4. START+STOP버튼을 2초간 계속 누르면 모든축이 대기위치로 이동한다.
// -- AUTO MODE --
// 1. AUTO-LAMP가 켜진다.
// 2. START버튼을 누르면 RUN램프가 ON되어 RUN상태가 되며 대기위치로 이동하고 게임PC로 부터 데이터를 받아 모션처리를 수행한다.
// 3. STOP버튼을 누르면 모션처리를 정지하고 대기위치로 이동한다.
// -- SETUP-MODE --
// 1. AUTO LAMP가 0.5초간격으로 점멸하여 SETUP MODE임을 알린다.
// 2. RUN램프가 현재 선택된 축을 지시한다. #1축:주기적으로 램프 1번점멸, #2축:주기적으로 램프2번 점멸, #3축:주기적으로 램프3번 점멸
// 2. 축의 선택은 ENTER키를 누를 때 마다 모든축->#1->#2->#3->모든축 으로 순환된다.
// 3. Up/Down키는 현재 선택된 축을 올리거나 내린다.
// 4. SETUP MODE로 진입하면 각 축의 이동영역을 설정한다. 
// 5. -LIMIT -> +LIMIT -> 대기위치의 순서로 설정하며 각 단계의 상태는 ERROR램프로 확인할 수 있다. -LIMIT:1번점멸, +LIMIT:2번점멸 , 대기위치:3번점멸
// 6. 각 단계의 전환을 위해 ESC버튼을 사용한다.
// 7. SETUP모드에서 영역설정할 때 엔코더를 사용한 PID제어는 하지 않고 조그버튼 누르는 동안만 모터를 천천히 동작시킨다.
//    이동이 멈췄을 때 엔코더값을 읽어 위치설정을 한다.


int nStep,nStepKP,nStepSW,nStepLP,nStepLP2,nStepBZ;  //Sequence control Step number
unsigned long Timer1,TimerMotion,TimerKP,TimerSW,TimerLP,TimerLP2,TimerBZ,TimerFlag100,TimerFlag200,TimerFlag500,TimerFlag1000;
int Index;
bool bFlag100msec,bFlag200msec,bFlag500msec,bFlag1000msec,bFlagSelectAxisStatus,bFlagTeachingIndexStatus;
int nErrorNumber,nProcessMode;//0:Manual Mode , 1:Auto-Stop, 2:Auto-Run , 10:Setup-Mode
bool bError;
int nCurrentSelectAxis,nAxisCount;
int nCurrentTeachingIndex,nTeachingCount;//0:-LIMIT, 1:+LIMIT , 2:IDLE POSITION
bool bEnablePIDControl;// PID제어 여부
bool bBuzzerOn;
unsigned long BuzzerDuration;

//serial communication
int _commbuffercount = -1;
byte _commbuffer[20];
char _commsendbuffer[80];

struct _PID_STRUCT{
  double P,I,D;
  double Error,LastError;
  double ErrorSum;
  double Initial;   // 대기위치 (Idle Position)
  double Current;   // 논리적 목표위치 (Logical Target position)
  double Target;    // 물리적 목표위치 (Physical Target Position)
  double Encoder;   // 물리적 현재위치 (Physical Current Position)
  double Output;    // 모터 실출력값
  double Max,Min;   // 모터출력값의 최대/최소
};

struct _AXIS_CONFIG{
  double LimitMin;        // 소프트웨어 -리미트
  double LimitMax;        // 소프트웨어 +리미트
  int EncoderDirection;   // 1:정방향 , 0:역방향
  int MotorDirection;     // 1:정방향 , 0:역방향
};

struct _AXIS_TRAPEZOID_MOVE{
  int nStep;              // 모션시퀜스번호
  double TargetPosition;  // 목표위치
  double Speed;           // 등속 시 순간 이동값
  double Accel;           // 가감속 시 순간이동값
  double Distance;        // 이동거리(부호포함)
  double DecelPosition;   // 감속시작위치
  double MovingFactor;    // 가감속 현재순간값
  int MovingDirection;    // 이동방향 1:Plus , -1:Minus
  bool bRun;              // 이동시작
};

_PID_STRUCT _PID[_MAX_AXES];
_AXIS_CONFIG _AxesConfig[_MAX_AXES];
_AXIS_TRAPEZOID_MOVE _AxesMove[_MAX_AXES];

unsigned long  SamplingTime = 1;      // 1 mSec.
double OutputRatio = 1;

double AnalogValue[_MAX_AXES];
bool bMotorInitializeDone[_MAX_AXES];

void MotionInitialize();
void StartMove(int Axis,double Position,double Speed,double Accel);
bool isAxisBusy(int Axis);
void MotionProcess();

#define _LF_K1  150.0
#define _LF_K2  1000.0
double preVal_filter[_MAX_AXES];
double preVal_filter2[_MAX_AXES];

double lowpassfilter (int MotorNo,double Value)
{
  double curVal = Value;
  double LPF;

  LPF = preVal_filter[MotorNo] * (_LF_K2 - _LF_K1) / _LF_K2  + curVal * _LF_K1;
  preVal_filter[MotorNo] = LPF;
  return (double)(LPF / _LF_K2);
}

double lowpassfilter2 (int MotorNo,double Value)
{
  double curVal = Value;
  double LPF;

  LPF = preVal_filter2[MotorNo] * (_LF_K2 - _LF_K1) / _LF_K2  + curVal * _LF_K1;
  preVal_filter2[MotorNo] = LPF;
  return (double)(LPF / _LF_K2);
}

void SetError(int ErrorCode)
{
  nErrorNumber = ErrorCode;
  bError = ErrorCode > 0 ? true : false;
  if(nProcessMode == 2 && bError == true) nProcessMode = 1;
}

void ResetError()
{
   nErrorNumber = 0;
   bError = false;
}

double ScaleMap(double Value,double SourceMin,double SourceMax,double TargetMin,double TargetMax)
{
  double swap;
  if(TargetMin > TargetMax){
    swap = TargetMin;
    TargetMin = TargetMax;
    TargetMax = swap;
    swap = SourceMin;
    SourceMin = SourceMax;
    SourceMax = swap;
  }
  
  double SourceRange = SourceMax - SourceMin;
  double TargetRange = TargetMax - TargetMin;
  double ratio = (Value - SourceMin) / SourceRange;
  double TargetValue = ratio * TargetRange + TargetMin;
  
  return TargetValue;
}

void BuzzerProcess()
{
  switch(nStepBZ){
    case 0:
      if(bError){
        nStepBZ = 10;
        return;
      }
      if(bBuzzerOn == false) return;
      bBuzzerOn = false;
      analogWrite(_IO_BUZZER,100);
      _TimerReset(TimerBZ);
      break;
    case 1:
      if(_GetTimer(TimerBZ) > BuzzerDuration){
        analogWrite(_IO_BUZZER,0);
        nStepBZ = 0;
      }
      return;
    case 10:
      analogWrite(_IO_BUZZER,100);
      _TimerReset(TimerBZ);
      break;
    case 11:
      if(GetEnterSwitch() || GetESCSwitch()){
        analogWrite(_IO_BUZZER,0);
        bError = false;
        nErrorNumber = 0;
        nStepBZ = 0;
        return;
      }
      if(_GetTimer(TimerBZ) < _BEEP_ERROR) return;
      analogWrite(_IO_BUZZER,0);
      _TimerReset(TimerBZ);
      break;
    case 12:
      if(_GetTimer(TimerBZ) > 100) nStepBZ = 10;
      return;
  }
  nStepBZ++;
}

void EncoderProcess()
{
  // reading data range 0 ~ 1023
  AnalogValue[0] = lowpassfilter(0,analogRead(A0));
  AnalogValue[1] = lowpassfilter(1,analogRead(A1));
  AnalogValue[2] = lowpassfilter(2,analogRead(A2));
  if(_MAX_AXES > 3){
      AnalogValue[3] = lowpassfilter(3,analogRead(A3));
      if(_MAX_AXES > 4){
        AnalogValue[4] = lowpassfilter(4,analogRead(A4));
        if(_MAX_AXES > 5){
          AnalogValue[5] = lowpassfilter(5,analogRead(A5));
        }
      }
  }
  for(Index = 0;Index < _MAX_AXES;Index++){
//#ifdef _SABERTOOTH_2_32
    //AnalogValue[Index] = (AnalogValue[Index] - 7) / 323.4029;
    //CurrentAnalogValue[Index] = (2047 * cos(AnalogValue[Index])) + 2047;        // conversion linéaire et transformation de 0 - 4095
//#else
    //_PID[Index].Encoder = map(AnalogValue[Index],7,1023,0,255);
    if(_AxesConfig[Index].EncoderDirection == 0)
      _PID[Index].Encoder = ScaleMap(1023 - AnalogValue[Index],_AxesConfig[Index].LimitMin,_AxesConfig[Index].LimitMax,0,255);
     else
      _PID[Index].Encoder = ScaleMap(AnalogValue[Index],_AxesConfig[Index].LimitMin,_AxesConfig[Index].LimitMax,0,255);
//#endif
  }
}

// 0~1023
double GetEncoderPosition(int Axis)
{
  if(Axis >= 0 && Axis < _MAX_AXES)  return (_AxesConfig[Axis].EncoderDirection == 0) ? (1023 - AnalogValue[Axis]) : AnalogValue[Axis];
  return 0;
}

// 0~255
double GetPosition(int Axis)
{
  if(Axis >= 0 && Axis < _MAX_AXES)  return _PID[Axis].Encoder;
  return 0;
}

void PIDControlProcess()
{
  if(bEnablePIDControl == true){
    for(Index = 0;Index < _MAX_AXES;Index++){
      _PID[Index].Error = _PID[Index].Target - _PID[Index].Encoder;
      if(fabs(_PID[Index].ErrorSum) < 50) _PID[Index].ErrorSum += (_PID[Index].Error * _PID_DT);
      _PID[Index].Output = (_PID[Index].P * _PID[Index].Error) + (_PID[Index].I * _PID[Index].ErrorSum) + (_PID[Index].D * (_PID[Index].Error - _PID[Index].LastError) / _PID_DT);
      if(_PID[Index].Output > _PID[Index].Max) _PID[Index].Output = _PID[Index].Max;
      else if(_PID[Index].Output < _PID[Index].Min) _PID[Index].Output = _PID[Index].Min;
      _PID[Index].LastError = _PID[Index].Error;
      _PID[Index].Output = lowpassfilter2(Index,_PID[Index].Output);
    }
  }
}


int NormalizeMotorPower(int AxisNo)
{
  if(AxisNo < 0 || AxisNo >= _MAX_AXES) return 0;
  int Output =  (int)(_PID[AxisNo].Output * OutputRatio);

  if(_AxesConfig[AxisNo].MotorDirection == 0){//역방향
    if(Output > 64) Output = 64;//아래로 내려갈 때 무게하중에 의해 힘을 약하게 해야함,
  }else{
    if(Output < -64) Output = -64;//아래로 내려갈 때 무게하중에 의해 힘을 약하게 해야함,
  }
  return Output;
}

void SetTargetPosition(int AxisNo,int Position)
{
  if(AxisNo < 0 || AxisNo >= _MAX_AXES) return;
  if(Position < 0) Position = 0;
  else if(Position > 255) Position = 255;
  _PID[AxisNo].Current = Position;
  if(_AxesConfig[AxisNo].MotorDirection == 0) Position = 255 - Position;//역방향
  _PID[AxisNo].Target = Position;
}

int _gStringToInteger(byte *pString)
{
  int IntValue = 0,retVal,sign;
  if(*pString == '-'){
    pString++;
    sign = -1;
  }else sign = 1;
  while(*pString){
    IntValue *= 10;
    retVal = _gCharToDigit(*pString++);
    if(retVal < 0) return 0;
    IntValue += retVal;
  }
  return (sign == 1 ? IntValue : -IntValue);
}

int _gStringToIntegerWithLength(byte *String,int Length)
{
  int IntValue = 0;
  while(Length-- > 0){
    IntValue *= 10;
    IntValue += _gCharToDigit(*String++);
  }
  return IntValue;
}

int _gCharToDigit(byte  ch)
{
  int v;
  if(ch >= '0' && ch <= '9') v = ch - '0';
  else if(ch >= 'A' && ch <= 'F') v = ch - 'A' + 10;
  else return -1;
  return v;
}

int _gHexToInteger(byte *String)
{
  int IntValue = 0;
  while(*String){
    IntValue <<= 4;
    IntValue += _gCharToDigit(*String++);
  }
  return IntValue;
}

int _gHexToIntegerWithLength(byte *String,int Length)
{
  int IntValue = 0;
  while(Length-- > 0){
    IntValue <<= 4;
    IntValue += _gCharToDigit(*String++);
  }
  return IntValue;
}

void ParseCommand()
{
  switch(_commbuffer[0]){
    case '!':
      switch(_commbuffer[1]){
        case 'T':
        //set target position
        //X!T{Target1}{Target2}{Target3}{Target4}E    Target Range 000~255
          if(nProcessMode == 2){//only Running
            SetTargetPosition(0,_gStringToIntegerWithLength(&_commbuffer[2],3));              // target must be between 0-255 (only 1 byte)
            SetTargetPosition(1,_gStringToIntegerWithLength(&_commbuffer[5],3));
            SetTargetPosition(2,_gStringToIntegerWithLength(&_commbuffer[8],3));
            if(_MAX_AXES > 3) SetTargetPosition(3,_gStringToIntegerWithLength(&_commbuffer[11],3));
            SerialUSB.print("X!TE");
          }else{
            SerialUSB.print("X@T05E");//Error!!!. current mode is not running.
          }
          break;
          
        case 'I':
        //set Initial position
        //X!I{Initial Position1}{Initial Position2}{Initial Position3}{Initial Position4}E    Target Range 000~255
          SetTargetPosition(0,_gStringToIntegerWithLength(&_commbuffer[2],3));              // target must be between 0-255 (only 1 byte)
          SetTargetPosition(1,_gStringToIntegerWithLength(&_commbuffer[5],3));
          SetTargetPosition(2,_gStringToIntegerWithLength(&_commbuffer[8],3));
          _PID[0].Initial = _PID[0].Target;
          _PID[1].Initial = _PID[1].Target;
          _PID[2].Initial = _PID[2].Target;
          if(_MAX_AXES > 3){
            SetTargetPosition(3,_gStringToIntegerWithLength(&_commbuffer[11],3));
            _PID[3].Initial = _PID[3].Target;
          }
          SerialUSB.print("X!IE");
          break;
          
        case 'P':
         //set PID values & sampling time
         //X!P{Motor No.}{P Value}{I Value}{D Value}E   Motor_No.:000 ~ 005 , PID Range : 000 ~ 255
          Index = _gStringToIntegerWithLength(&_commbuffer[2],3);
          if(Index >= 0 && Index < _MAX_AXES){
            //_PID_RUN_P = _gStringToIntegerWithLength(&_commbuffer[5],3);
            //_PID_RUN_I = _gStringToIntegerWithLength(&_commbuffer[8],3);
            //_PID_RUN_D = _gStringToIntegerWithLength(&_commbuffer[11],3);
            _PID[Index].P = _gStringToIntegerWithLength(&_commbuffer[5],3) / 100.0;
            _PID[Index].I = _gStringToIntegerWithLength(&_commbuffer[8],3) / 100.0;
            _PID[Index].D = _gStringToIntegerWithLength(&_commbuffer[11],3) / 100.0;
            SerialUSB.print("X!PE");
          }else{
            SerialUSB.print("X@P00E");
          }
          break;

        case 'S':
         //set sampling time
         //X!S{SamplingTime}000000000E   Sampling Time Range : 000 ~ 255 (millisecond)
          SamplingTime = _gStringToIntegerWithLength(&_commbuffer[2],3);
          SerialUSB.print("X!SE");
          break;

        case 'H':
        // Initialize Motion Base 
          for(Index = 0;Index < _MAX_AXES;Index++){
            SetTargetPosition(Index,128);
            _PID[Index].Initial = _PID[Index].Target;
            _PID[Index].P = _PID_INIT_P;
            _PID[Index].I = _PID_INIT_I;
            _PID[Index].D = _PID_INIT_D;
            bMotorInitializeDone[Index] = false;
          }
          SerialUSB.print("X!HE");
          break;
      }
      break;
    case '?':
      switch(_commbuffer[1]){
        // get target position
        //X?T000000000000E
        case 'T':
          sprintf(_commsendbuffer,"X?T%03d%03d%03d",(int)_PID[0].Target,(int)_PID[1].Target,(int)_PID[2].Target);
          SerialUSB.print(_commsendbuffer);
          if(_MAX_AXES > 3){
            sprintf(_commsendbuffer,"%03d",(int)_PID[3].Target);
            SerialUSB.print(_commsendbuffer);
            if(_MAX_AXES > 4){
              sprintf(_commsendbuffer,"%03d",(int)_PID[4].Target);
              SerialUSB.print(_commsendbuffer);
              if(_MAX_AXES > 5){
                sprintf(_commsendbuffer,"%03d",(int)_PID[5].Target);
                SerialUSB.print(_commsendbuffer);
              }              
            }
          }
          SerialUSB.print("E");
          break;

        // get Initial position
        //X?I000000000000E
        case 'I':
          sprintf(_commsendbuffer,"X?I%03d%03d%03d",(int)_PID[0].Initial,(int)_PID[1].Initial,(int)_PID[2].Initial);
          SerialUSB.print(_commsendbuffer);
          if(_MAX_AXES > 3){
            sprintf(_commsendbuffer,"%03d",(int)_PID[3].Initial);
            SerialUSB.print(_commsendbuffer);
            if(_MAX_AXES > 4){
              sprintf(_commsendbuffer,"%03d",(int)_PID[4].Initial);
              SerialUSB.print(_commsendbuffer);
              if(_MAX_AXES > 5){
                sprintf(_commsendbuffer,"%03d",(int)_PID[5].Initial);
                SerialUSB.print(_commsendbuffer);
              }              
            }
          }
          SerialUSB.print("E");
          break;
          
        // get PID value
        //X?P{Motor No.}000000000E
        case 'P':
          Index = _gStringToIntegerWithLength(&_commbuffer[2],3);
          if(Index >= 0 && Index < _MAX_AXES){
            sprintf(_commsendbuffer,"X?P%03d%03d%03d%03dE",Index,(int)_PID[Index].P,(int)_PID[Index].I,(int)_PID[Index].D);
            SerialUSB.print(_commsendbuffer);
          }else{
            SerialUSB.println("X@P01E");
          }
          break;

        // get Encoder position value
        //X?C{Motor No.}000000000E
        case 'C':
          Index = _gStringToIntegerWithLength(&_commbuffer[2],3);
          if(Index >= 0 && Index < _MAX_AXES){
            sprintf(_commsendbuffer,"X?C%03d%03d000000E",Index,(int)_PID[Index].Encoder);
            SerialUSB.print(_commsendbuffer);
          }else{
            SerialUSB.println("X@C01E");
          }
          break;

        // Get Status Initialize Motion Base
        // H:1,1,1,1
        case 'H':
          sprintf(_commsendbuffer,"X?H%d%d%d",bMotorInitializeDone[0] ? 1 : 0,bMotorInitializeDone[1] ? 1 : 0,bMotorInitializeDone[2] ? 1 : 0);
          SerialUSB.print(_commsendbuffer);
          if(_MAX_AXES > 3){
            sprintf(_commsendbuffer,"%d",bMotorInitializeDone[3] ? 1 : 0);
            SerialUSB.print(_commsendbuffer);
            if(_MAX_AXES > 4){
              sprintf(_commsendbuffer,"%d",bMotorInitializeDone[4] ? 1 : 0);
              SerialUSB.print(_commsendbuffer);
              if(_MAX_AXES > 5){
                sprintf(_commsendbuffer,"%d",bMotorInitializeDone[5] ? 1 : 0);
                SerialUSB.print(_commsendbuffer);
              }              
            }
          }
          SerialUSB.print("E");
          break;
      }
      break;
  }
}

bool CheckChecksum()                  // Check for "E" as the packet end byte
{
    byte checksum = _commbuffer[14];
    if(checksum =='E'){
        return true;
    }
    return false;
}

void SerialProcess()
{
  while(SerialUSB.available()){
    if(_commbuffercount == -1){
      if(SerialUSB.read() != 'X'){
        digitalWrite(LED_BUILTIN, LOW); 
        _commbuffercount = -1;
      }else{
        digitalWrite(LED_BUILTIN, HIGH); 
        _commbuffercount = 0;
      }
    }else{
      _commbuffer[_commbuffercount] = SerialUSB.read();
      _commbuffercount++;
      if(_commbuffercount > 14){
        if(CheckChecksum() == true){
          ParseCommand();
        }
        _commbuffercount = -1;
        digitalWrite(LED_BUILTIN, LOW); 
      }
    }
  }
}

void setup()
{
  bEnablePIDControl = false;
  nProcessMode = 0;//Manual Mode
  nErrorNumber = 0;
  bError = false;
  nCurrentSelectAxis = 0;//전체축
  nStep = nStepKP = nStepLP = nStepBZ = 0;
  nStepSW = 1000;
  bBuzzerOn = false;
  BuzzerDuration = 0;
  bFlag100msec = bFlag200msec = bFlag500msec = bFlag1000msec = bFlagSelectAxisStatus = bFlagTeachingIndexStatus = false;
  _TimerReset(TimerFlag100);
  TimerFlag200 = TimerFlag500 = TimerFlag1000 = TimerFlag100;
  
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(_IO_BUZZER,OUTPUT);
  pinMode(_IO_MODE_SW,INPUT);
  pinMode(_IO_START_SW,INPUT);
  pinMode(_IO_STOP_SW,INPUT);
  pinMode(_IO_JOG_UP_SW,INPUT);
  pinMode(_IO_JOG_DOWN_SW,INPUT);
  pinMode(_IO_ENTER_SW,INPUT);
  pinMode(_IO_ESC_SW,INPUT);
  pinMode(_IO_AUTO_LAMP,OUTPUT);
  pinMode(_IO_RUN_LAMP,OUTPUT);
  pinMode(_IO_ERROR_LAMP,OUTPUT);
  
  digitalWrite(LED_BUILTIN, LOW); 

  SetAutoLamp(true);

  #ifdef _SABERTOOTH_2_32
    Serial1.begin(115200); // This is the baud rate you chose with the DIP switches.
  #else
    Serial1.begin(38400); // This is the baud rate you chose with the DIP switches.
  #endif
  
  SerialUSB.begin(250000);//115200);

  #ifdef _SABERTOOTH_2_32
    OutputRatio = 16;
  #else
    OutputRatio = 1;
    //ST.autobaud();
    //if(_MAX_AXES > 2) ST2.autobaud();
    //if(_MAX_AXES > 4) ST3.autobaud();
  #endif

  for(Index = 0;Index < _MAX_AXES;Index++){
    _PID[Index].Initial = 94;//모터대기위치  각도기준:60도-10도~145도, 모터제저기준:94-0~255
    _PID[Index].Target = 94;//_PID[Index].Encoder;//;//현재의 엔코더상태를 그대로 적용하여 현재위치에서 SERVO ON이 되도록
    _PID[Index].P = _PID_INIT_P;
    _PID[Index].I = _PID_INIT_I;
    _PID[Index].D = _PID_INIT_D;
    _PID[Index].Max = 127;
    _PID[Index].Min = -127;
    _PID[Index].LastError = 0;
    _PID[Index].Error     = 0;
    _PID[Index].ErrorSum  = 0;
    _PID[Index].Output    = 0;
    _PID[Index].Encoder   = 0;
    preVal_filter[Index]  = 0;
    preVal_filter2[Index]  = 0;

    // 각 축은 10도~ 145도 (실제는 8도~150도 까지 하드웨어적으로 충돌없이 이동가능하나 PID제어 시 약간의 튀는 현상을 고려하여 여유를 줌)
    _AxesConfig[Index].LimitMin = 40;//34.133;//  10도:300도 = x : 1024 , x = 34.133, 가변저항은 최대 300도 회전하므로
    _AxesConfig[Index].LimitMax = 455;//494.933;//145도:300도 = x : 1024 , x = 494.933

    _AxesConfig[Index].EncoderDirection = 1;//정방향 
    _AxesConfig[Index].MotorDirection = 1;//정방향 
    
    bMotorInitializeDone[Index] = false;
  }
  _AxesConfig[0].EncoderDirection = 0;//역방향
  _AxesConfig[2].MotorDirection = 0;//역방향

  MotionInitialize();
  EncoderProcess();
  PIDControlProcess();
  _TimerReset(Timer1);
  _TimerReset(TimerMotion);

  SetAutoLamp(false);
  SetBuzzer(_BEEP_INTRO);
}

void MotorOutput()
{
  ST.motor(1, NormalizeMotorPower(0));
  ST.motor(2, NormalizeMotorPower(1));
  if(_MAX_AXES > 2){
    ST2.motor(1, NormalizeMotorPower(2));
    if(_MAX_AXES > 3){
      ST2.motor(2, NormalizeMotorPower(3));
      if(_MAX_AXES > 4){
        ST3.motor(1, NormalizeMotorPower(4));
        if(_MAX_AXES > 5){
          ST3.motor(2, NormalizeMotorPower(5));
        }
      }
    }
  }

  /*
  for(Index = 0;Index < _MAX_AXES;Index++){
    if(fabs(_PID[Index].Error) < 1 && bMotorInitializeDone[Index] == false){
      bMotorInitializeDone[Index] = true;
      _PID[Index].P = _PID_RUN_P;
      _PID[Index].I = _PID_RUN_I;
      _PID[Index].D = _PID_RUN_D;
      digitalWrite(LED_BUILTIN, HIGH); 
    }
  }
  */
}

void SwitchProcess()
{
  switch(nStepSW){
    case 1000:
      if(GetModeSwitch() == false){
        nStepSW = 1002;
        return;
      }
      _TimerReset(TimerSW);
      break;
    case 1001:
      if(GetModeSwitch() == false){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) < 1000) return;
      SetBuzzer(_BEEP_SETUP);
      nProcessMode = 10;//setup mode
      nCurrentTeachingIndex = nTeachingCount = 0;
      nCurrentSelectAxis = 1;
      nStepSW = 0;
      return;
      
    case 1002:
      _TimerReset(TimerSW);
      break;
    case 1003:
      //전원 ON시 각축모터가 현위치에서 PID제어하기 위해 초기 Encoder값을 읽어 현재위치로 놓는다.
      EncoderProcess();
      if(_GetTimer(TimerSW) < 1000) return;
      for(Index = 0;Index < _MAX_AXES;Index++){
        _PID[Index].Initial = _PID[Index].Encoder;
        _PID[Index].Target = _PID[Index].Encoder;

        if(_AxesConfig[Index].MotorDirection == 0) _PID[Index].Current = 255 - _PID[Index].Target;//역방향
        else _PID[Index].Current = _PID[Index].Target;
      }
      bEnablePIDControl = true;
      nStepSW = 0;
      return;

    case 0:
      _TimerReset(TimerSW);
      if(GetEnterSwitch() == true) nStepSW = 60;
      else if(GetESCSwitch() == true) nStepSW = 70;
      else if(nProcessMode != 2 && GetModeSwitch() == true) nStepSW = 10;
      else if(nProcessMode == 1 && GetStartSwitch() == true) nStepSW = 20;
      else if(nProcessMode == 2 && GetStopSwitch() == true) nStepSW = 30;
      else if(GetJogUpSwitch() == true) nStepSW = 40;
      else if(GetJogDownSwitch() == true) nStepSW = 50;
      
      return;
    
    //Mode Switch
    case 10:
      if(GetModeSwitch() == false){
        nStepSW = 0;
        return;
      }
      if(_GetTimer(TimerSW) < 50) return;
      if(nProcessMode == 10){
        nStepSW = 15;
        return;
      }
      SetBuzzer(_BEEP_CLICK);
      if(nProcessMode != 10) nProcessMode = nProcessMode == 0 ? 1 : 0;
      break;
    case 11:
      if(GetModeSwitch() == true) return;
      _TimerReset(TimerSW);
      break;
     case 12:
      if(GetModeSwitch() == true){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) > 50) nStepSW = 0;
      return;
    case 15:
      if(GetModeSwitch() == false){
        nStepSW = 0;
        return;
      }
      if(_GetTimer(TimerSW) > 2950){
        nProcessMode = 0;
        nCurrentSelectAxis = 0;
        SetBuzzer(_BEEP_SETUP);
        nStepSW = 1002;
      }
      return;


    //Start Switch
    case 20:
      if(GetStartSwitch() == false){
        nStepSW = 0;
        return;
      }
      if(_GetTimer(TimerSW) < 50) return;
      SetBuzzer(_BEEP_CLICK);
      for(Index = 0;Index < _MAX_AXES;Index++) StartMove(Index,_PID[Index].Initial,5,200);
      _TimerReset(TimerSW);
      break;
    case 21:
      if(_GetTimer(TimerSW) > 10000){//10초안에 대기위치로 이동되지 않으면 에러처리
          bError = true;
          nErrorNumber = 1;//Motor Moving Error;
          break;
      }
      for(Index = 0;Index < _MAX_AXES;Index++) if(isAxisBusy(Index)) return;
      nProcessMode = 2;
      break;
    case 22:
      if(GetStartSwitch() == true) return;
      _TimerReset(TimerSW);
      break;
    case 23:
      if(GetStartSwitch() == true){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) > 50) nStepSW = 0;
      return;

      
    //Stop Switch
    case 30:
      if(GetStopSwitch() == false){
        nStepSW = 0;
        return;
      }
      if(_GetTimer(TimerSW) < 50) return;
      SetBuzzer(_BEEP_CLICK);
      nProcessMode = 1;
      break;
    case 31:
      if(GetStopSwitch() == true) return;
      _TimerReset(TimerSW);
      break;
    case 32:
      if(GetStopSwitch() == true){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) > 50) nStepSW = 0;
      return;

      
    //Jog Up Switch
    case 40:
      if(GetJogUpSwitch() == false){
        nStepSW = 0;
        return;
      }
      if(_GetTimer(TimerSW) < 20) return;
      SetBuzzer(_BEEP_CLICK);
      switch(nProcessMode){
        case 0:
          for(Index = 0;Index < _MAX_AXES;Index++){
            if(nCurrentSelectAxis == 0 || (nCurrentSelectAxis - 1) == Index){
              if(_PID[Index].Current < 255) _PID[Index].Current = _PID[Index].Current + 1;
              SetTargetPosition(Index,_PID[Index].Current);
            }
          }
          break;
        case 10:
          if(nCurrentSelectAxis > 0 && nCurrentSelectAxis <= _MAX_AXES){
            Index = nCurrentSelectAxis - 1;
            if(GetEncoderPosition(Index) < _HARDWARE_AXIS_LIMIT_PLUS) _PID[Index].Output = _AxesConfig[Index].MotorDirection == 0 ? -64 : 64;
            nStepSW = 45;
            return;
          }
          break;          
      }
      _TimerReset(TimerSW);
      break;
    case 41:
      if(_GetTimer(TimerSW) > 20) nStepSW = 0;
      return;
    case 45:
      if(GetEncoderPosition(Index) >= _HARDWARE_AXIS_LIMIT_PLUS) _PID[nCurrentSelectAxis - 1].Output = 0;
      if(GetJogUpSwitch() == true) return;
      _TimerReset(TimerSW);
      break;
    case 46:
      if(GetJogUpSwitch() == true){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) > 20){
        _PID[nCurrentSelectAxis - 1].Output = 0;
        nStepSW = 0;
      }
      return;

    //Jog Down Switch
    case 50:
      if(GetJogDownSwitch() == false){
        nStepSW = 0;
        return;
      }
      if(_GetTimer(TimerSW) < 20) return;
      SetBuzzer(_BEEP_CLICK);
      switch(nProcessMode){
        case 0:
          for(Index = 0;Index < _MAX_AXES;Index++){
            if(nCurrentSelectAxis == 0 || (nCurrentSelectAxis - 1) == Index){
              if(_PID[Index].Current > 0) _PID[Index].Current = _PID[Index].Current - 1;
              SetTargetPosition(Index,_PID[Index].Current);
            }
          }
          break;
        case 10:
          if(nCurrentSelectAxis > 0 && nCurrentSelectAxis <= _MAX_AXES){
            Index = nCurrentSelectAxis - 1;
            if(GetEncoderPosition(Index) > _HARDWARE_AXIS_LIMIT_MINUS)  _PID[Index].Output = _AxesConfig[Index].MotorDirection == 0 ? 20 : -20;
            nStepSW = 55;
            return;
          }
          break;       
      }
      _TimerReset(TimerSW);
      break;
    case 51:
      if(_GetTimer(TimerSW) > 20) nStepSW = 0;
      return;
    case 55:
      if(GetEncoderPosition(Index) <= _HARDWARE_AXIS_LIMIT_MINUS)  _PID[nCurrentSelectAxis - 1].Output = 0;
      if(GetJogDownSwitch() == true) return;
      _TimerReset(TimerSW);
      break;
    case 56:
      if(GetJogDownSwitch() == true){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) > 20){
        _PID[nCurrentSelectAxis - 1].Output = 0;
        nStepSW = 0;
      }
      return;
      
      
    //Enter Switch
    case 60:
      if(GetEnterSwitch() == false){
        nStepSW = 0;
        return;
      }
      if(_GetTimer(TimerSW) < 50) return;
      SetBuzzer(_BEEP_CLICK);
      if(nProcessMode == 0 || nProcessMode == 10){
        nCurrentSelectAxis++;
        if(nCurrentSelectAxis > _MAX_AXES) nCurrentSelectAxis = 0;
        if(nProcessMode == 10 && nCurrentSelectAxis == 0) nCurrentSelectAxis = 1;//Setup모드에서 전체축을 설정하진 않는다.
      }
      break;
    case 61:
      if(GetEnterSwitch() == true) return;
      _TimerReset(TimerSW);
      break;
    case 62:
      if(GetEnterSwitch() == true){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) > 50) nStepSW = 0;
      return;
      
    //ESC Switch
    case 70:
      if(GetESCSwitch() == false){
        nStepSW = 0;
        return;
      }
      if(_GetTimer(TimerSW) < 50) return;
      SetBuzzer(_BEEP_CLICK);
      if(nProcessMode == 10){//setup
        Index = nCurrentSelectAxis - 1;
        if(Index >= 0 && Index < _MAX_AXES){
          double Encoder = GetEncoderPosition(Index);
          switch(nCurrentTeachingIndex){
            case 0://-Limit
              _AxesConfig[Index].LimitMin = Encoder;
              break;
            case 1://+Limit
              _AxesConfig[Index].LimitMax = Encoder;
              break;
            case 2://Idle Position
              _PID[Index].Initial = Encoder;
              break;
          }
          nCurrentTeachingIndex++;
          if(nCurrentTeachingIndex > 2) nCurrentTeachingIndex = 0;
        }
      }
      break;
    case 71:
      if(GetESCSwitch() == true) return;
      _TimerReset(TimerSW);
      break;
    case 72:
      if(GetESCSwitch() == true){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) > 50) nStepSW = 0;
      return;
  }
  nStepSW++;
}

void LampProcess()
{
  if(_GetTimer(TimerFlag100) >= 100){
    bFlag100msec = bFlag100msec ? false : true;
    _TimerReset(TimerFlag100);
  }
  if(_GetTimer(TimerFlag200) >= 200){
    bFlag200msec = bFlag200msec ? false : true;
    _TimerReset(TimerFlag200);
  }
  if(_GetTimer(TimerFlag500) >= 500){
    bFlag500msec = bFlag500msec ? false : true;
    _TimerReset(TimerFlag500);
  }
  if(_GetTimer(TimerFlag1000) >= 1000){
    bFlag1000msec = bFlag1000msec ? false : true;
    _TimerReset(TimerFlag1000);
  }

  SetAutoLamp(nProcessMode != 0 ? (nProcessMode == 10 ? bFlag500msec : true) : false);
  SetRunLamp(nProcessMode == 2 ? true : (nProcessMode != 1 ? bFlagSelectAxisStatus : false));
  SetErrorLamp(bError ? bFlag100msec : bFlagTeachingIndexStatus);

  switch(nStepLP2){
    case 0:
      if(nProcessMode != 10){
        bFlagTeachingIndexStatus = false;
        nStepLP2 = 10;
        goto nextlamp;
      }
      bFlagTeachingIndexStatus = true;
      nTeachingCount = 0;
      _TimerReset(TimerLP2);
      break;
    case 1:
      if(_GetTimer(TimerLP2) < 100) goto nextlamp;
      bFlagTeachingIndexStatus = false;
      if(nCurrentTeachingIndex <= nTeachingCount){
        _TimerReset(TimerLP2);
        nStepLP2 = 100;
        goto nextlamp;
      }
      nTeachingCount++;
      _TimerReset(TimerLP2);
      break;
    case 2:
      if(_GetTimer(TimerLP2) < 100) goto nextlamp;
      bFlagTeachingIndexStatus = true;
      _TimerReset(TimerLP2);
      nStepLP2--;
      goto nextlamp;
    case 10:
      if(nProcessMode == 10) nStepLP2 = 0;
      goto nextlamp;
    case 100:
      if(_GetTimer(TimerLP2) > 1000) nStepLP2 = 0;
      goto nextlamp;
  }
  nStepLP2++;
nextlamp:;
  
  switch(nStepLP){
    case 0:
      bFlagSelectAxisStatus = true;
      if(nCurrentSelectAxis == 0) return;
      nAxisCount = 1;
      _TimerReset(TimerLP);
      break;
    case 1:
      if(_GetTimer(TimerLP) < 100) return;
      bFlagSelectAxisStatus = false;
      if(nCurrentSelectAxis <= nAxisCount){
        _TimerReset(TimerLP);
        nStepLP = 100;
        return;
      }
      nAxisCount++;
      _TimerReset(TimerLP);
      break;
    case 2:
      if(_GetTimer(TimerLP) < 100) return;
      bFlagSelectAxisStatus = true;
      _TimerReset(TimerLP);
      nStepLP--;
      return;
    case 100:
      if(_GetTimer(TimerLP) > 1000) nStepLP = 0;
      return;
  }
  nStepLP++;
}

void loop()
{ 
  SwitchProcess();
  LampProcess();
  SerialProcess();
  BuzzerProcess();
  EncoderProcess();
  
  //1msec sampling
  if(_GetTimer(TimerMotion) > 1){
    _TimerReset(TimerMotion);
    MotionProcess();
  }
  
  if(_GetTimer(Timer1) > SamplingTime){
    _TimerReset(Timer1);
    PIDControlProcess();
    MotorOutput();
  }
}

void MotionInitialize()
{
  for(Index = 0;Index < _MAX_AXES;Index++){
    _AxesMove[Index].TargetPosition = 0;
    _AxesMove[Index].Distance = 0;
    _AxesMove[Index].MovingDirection = 1; 
    _AxesMove[Index].Speed = 0;
    _AxesMove[Index].Accel = 0;
    _AxesMove[Index].MovingFactor = 0;
    _AxesMove[Index].bRun = false;
  }
}
// Position Unit:mm, Speed Unit:mm/sec , Accel Unit:msec
void StartMove(int Axis,double Position,double Speed,double Accel)
{
  if(Axis >= 0 && Axis < _MAX_AXES && _AxesMove[Axis].bRun != true){
    _AxesMove[Axis].TargetPosition = Position;
    _AxesMove[Axis].Distance = Position - _PID[Axis].Current;
    _AxesMove[Axis].MovingDirection = _AxesMove[Axis].Distance >= 0 ? 1 : -1; 
    _AxesMove[Axis].Speed = Speed / 1000.0;
    _AxesMove[Axis].Speed *= _AxesMove[Axis].MovingDirection; 
    _AxesMove[Axis].Accel = _AxesMove[Axis].Speed / (Accel * 10.0);
    _AxesMove[Axis].MovingFactor = 0;
    _AxesMove[Axis].bRun = true;
  }
}

bool isAxisBusy(int Axis)
{
  return (Axis >= 0 && Axis < _MAX_AXES && _AxesMove[Axis].bRun);
}
//
//  Motion Processing kernel
//  Sampling rate : 1msec
//
void MotionProcess()
{
  for(Index = 0;Index < _MAX_AXES;Index++){
    switch(_AxesMove[Index].nStep){
      case 0:
        if(_AxesMove[Index].bRun == true) _AxesMove[Index].nStep = _AxesMove[Index].MovingDirection >= 0 ? 1 : 5;
        continue;
        
      //+Acceleration start
      case 1:
        SetTargetPosition(Index,_PID[Index].Current + _AxesMove[Index].MovingFactor);
        _AxesMove[Index].MovingFactor += _AxesMove[Index].Accel;
        //최대 속도에 도달하였거나 이동거리의 반을 지나고 있다면 
        if(_AxesMove[Index].Speed < _AxesMove[Index].MovingFactor){
          _AxesMove[Index].DecelPosition = _AxesMove[Index].TargetPosition - (_PID[Index].Current - (_AxesMove[Index].TargetPosition - _AxesMove[Index].Distance)); 
          _AxesMove[Index].nStep++;
        }else{
          if((_AxesMove[Index].TargetPosition - _AxesMove[Index].Distance / 2) < _PID[Index].Current){
            //현재의 가속상태에서 감속하여야한다.
            _AxesMove[Index].nStep = 3;
            continue;
          }
        }
        continue;
      // +constant moving
      case 2:
        SetTargetPosition(Index,_PID[Index].Current + _AxesMove[Index].Speed);
        if(_PID[Index].Current > _AxesMove[Index].DecelPosition){
          _AxesMove[Index].MovingFactor = _AxesMove[Index].Speed;
          _AxesMove[Index].nStep++;
        }
        continue;

      // +Deceleration
      case 3:
        SetTargetPosition(Index,_PID[Index].Current + _AxesMove[Index].MovingFactor);
        _AxesMove[Index].MovingFactor -= _AxesMove[Index].Accel;
        //목표위치까지 도착하였거나 속도가 0면
        if(_AxesMove[Index].MovingFactor < 0 
          ||  _AxesMove[Index].TargetPosition < _PID[Index].Current){
          SetTargetPosition(Index,_AxesMove[Index].TargetPosition);
          _AxesMove[Index].nStep++;
        }
        continue;
      case 4:
        if(fabs(_PID[Index].Error) < 10){//목표위치에 접근하면
          _AxesMove[Index].bRun = false;
          _AxesMove[Index].nStep = 0;
        }
        continue;

      //-Acceleration start
      case 5:
        SetTargetPosition(Index,_PID[Index].Current + _AxesMove[Index].MovingFactor);
        _AxesMove[Index].MovingFactor += _AxesMove[Index].Accel;
        //최대 속도에 도달하였거나 이동거리의 반을 지나고 있다면 
        if(_AxesMove[Index].Speed > _AxesMove[Index].MovingFactor){
          _AxesMove[Index].DecelPosition = _AxesMove[Index].TargetPosition + ((_AxesMove[Index].TargetPosition - _AxesMove[Index].Distance) - _PID[Index].Current); 
          _AxesMove[Index].nStep++;
        }else{
          if((_AxesMove[Index].TargetPosition - _AxesMove[Index].Distance / 2) > _PID[Index].Current){
            //현재의 가속상태에서 감속하여야한다.
            _AxesMove[Index].nStep = 7;
            continue;
          }
        }
        continue;
      // -constant moving
      case 6:
        SetTargetPosition(Index,_PID[Index].Current + _AxesMove[Index].Speed);
        if(_PID[Index].Current < _AxesMove[Index].DecelPosition){
          _AxesMove[Index].MovingFactor = _AxesMove[Index].Speed;
          _AxesMove[Index].nStep++;
        }
        continue;

      // -Deceleration
      case 7:
        SetTargetPosition(Index,_PID[Index].Current + _AxesMove[Index].MovingFactor);
        _AxesMove[Index].MovingFactor -= _AxesMove[Index].Accel;
        //목표위치까지 도착하였거나 속도가 0면
        if(_AxesMove[Index].MovingFactor > 0 
          ||  _AxesMove[Index].TargetPosition > _PID[Index].Current){
          SetTargetPosition(Index,_AxesMove[Index].TargetPosition);
          _AxesMove[Index].bRun = false;
          _AxesMove[Index].nStep++;
        }
        continue;
      case 8:
        if(fabs(_PID[Index].Error) < 10){//목표위치에 접근하면
          _AxesMove[Index].bRun = false;
          _AxesMove[Index].nStep = 0;
        }
        continue;
    }
  }
}

