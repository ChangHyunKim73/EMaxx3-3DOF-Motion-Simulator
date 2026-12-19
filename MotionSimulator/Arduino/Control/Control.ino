// MAEUL SOFT Inc.
// TwoWigglePlayer Motion Simulator
// Arduino Version 1.00
// 2017.4.13

#include "global.h"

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

int nStep,nStepKP,nStepSW,nStepLP,nStepLP2,nStepBZ,nStepMT;  //Sequence control Step number
unsigned long Timer1,Timer2,TimerMotion,TimerKP,TimerSW,TimerLP,TimerLP2,TimerBZ,TimerMT,TimerFlag100,TimerFlag200,TimerFlag500,TimerFlag1000;
int Index,AxisNo;
bool bFlag100msec,bFlag200msec,bFlag500msec,bFlag1000msec,bFlagSelectAxisStatus,bFlagTeachingIndexStatus;
int nErrorNumber,nProcessMode;//0:Manual Mode , 1:Auto-Stop, 2:Auto-Run , 10:Setup-Mode
bool bError;
int nCurrentSelectAxis,nAxisCount;
int nCurrentTeachingIndex,nTeachingCount;//0:-LIMIT, 1:+LIMIT , 2:IDLE POSITION

bool bBuzzerOn;
unsigned long BuzzerDuration;
unsigned long _ProcessScanTime;

//serial communication
int _commbuffercount = -1;
byte _commbuffer[20];
char _commsendbuffer[80];

void setup()
{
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
  pinMode(_IO_AUTO_LAMP,OUTPUT);
  pinMode(_IO_RUN_LAMP,OUTPUT);
  pinMode(_IO_ERROR_LAMP,OUTPUT);
  
#ifdef PROTOTYPE_VERSION
  pinMode(_IO_MODE_SW,INPUT);
  pinMode(_IO_START_SW,INPUT);
  pinMode(_IO_STOP_SW,INPUT);
  pinMode(_IO_JOG_UP_SW,INPUT);
  pinMode(_IO_JOG_DOWN_SW,INPUT);
  pinMode(_IO_ENTER_SW,INPUT);
  pinMode(_IO_ESC_SW,INPUT);
#else
  pinMode(_IO_MODE_SW,INPUT_PULLUP);
  pinMode(_IO_START_SW,INPUT_PULLUP);
  pinMode(_IO_STOP_SW,INPUT_PULLUP);
  pinMode(_IO_JOG_UP_SW,INPUT_PULLUP);
  pinMode(_IO_JOG_DOWN_SW,INPUT_PULLUP);
  pinMode(_IO_ENTER_SW,INPUT_PULLUP);
  pinMode(_IO_ESC_SW,INPUT_PULLUP);
#endif

  //SetPinADCMode(A0);
  //SetPinADCMode(A1);
  //SetPinADCMode(A2);
 
  digitalWrite(LED_BUILTIN, LOW); 

  SetAutoLamp(true);
  
  SerialUSB.begin(250000);

  gIO.Initialize();
  gMotion.Initialize();
  gMotion.SetErrorEventHandler(SetError);
  
  _TimerReset(Timer1);
  _TimerReset(Timer2);
  _TimerReset(TimerMotion);

  SetAutoLamp(false);
  SetBuzzer(_BEEP_INTRO);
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
   for(Index = 0;Index < _MAX_AXES;Index++) gMotion.ClearError(Index);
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
        ResetError();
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


void ParseCommand()
{
  switch(_commbuffer[0]){
    case '!':
      switch(_commbuffer[1]){
        case 'T':
        //set target position
        //X!T{Target1}{Target2}{Target3}{Target4}E    Target Range 000~255
          if(nProcessMode == 2 && gMotion.m_AxesMove[0].bRun != true && gMotion.m_AxesMove[1].bRun != true && gMotion.m_AxesMove[2].bRun != true){//only Running mode and Not moving robot
            gMotion.SetTargetPosition(0,_gStringToIntegerWithLength(&_commbuffer[2],3));              // target must be between 0-255 (only 1 byte)
            gMotion.SetTargetPosition(1,_gStringToIntegerWithLength(&_commbuffer[5],3));
            gMotion.SetTargetPosition(2,_gStringToIntegerWithLength(&_commbuffer[8],3));
            if(_MAX_AXES > 3) gMotion.SetTargetPosition(3,_gStringToIntegerWithLength(&_commbuffer[11],3));
            SerialUSB.print("X!TE");
          }else{
            SerialUSB.print("X@T05E");//Error!!!. current mode is not running.
          }
          break;
          
        case 'I':
        //set Initial position
        //X!I{Initial Position1}{Initial Position2}{Initial Position3}{Initial Position4}E    Target Range 000~255
          gMotion.SetTargetPosition(0,_gStringToIntegerWithLength(&_commbuffer[2],3));              // target must be between 0-255 (only 1 byte)
          gMotion.SetTargetPosition(1,_gStringToIntegerWithLength(&_commbuffer[5],3));
          gMotion.SetTargetPosition(2,_gStringToIntegerWithLength(&_commbuffer[8],3));
          gMotion.m_PID[0].Initial = gMotion.m_PID[0].Target;
          gMotion.m_PID[1].Initial = gMotion.m_PID[1].Target;
          gMotion.m_PID[2].Initial = gMotion.m_PID[2].Target;
          if(_MAX_AXES > 3){
            gMotion.SetTargetPosition(3,_gStringToIntegerWithLength(&_commbuffer[11],3));
            gMotion.m_PID[3].Initial = gMotion.m_PID[3].Target;
          }
          SerialUSB.print("X!IE");
          break;
          
        case 'P':
         //set PID values & sampling time
         //X!P{Up/Down}{P Value}{I Value}{D Value}E   UP:0, DOWN:1, PID Range : 000 ~ 255
          Index = _gStringToIntegerWithLength(&_commbuffer[2],3);
          if(Index == 0){
            gMotion.m_PID_UP_P[0] = _gStringToIntegerWithLength(&_commbuffer[5],3) / 100.0;
            gMotion.m_PID_UP_I[0] = _gStringToIntegerWithLength(&_commbuffer[8],3) / 100.0;
            gMotion.m_PID_UP_D[0] = _gStringToIntegerWithLength(&_commbuffer[11],3) / 100.0;
          }else{
            gMotion.m_PID_DOWN_P[0] = _gStringToIntegerWithLength(&_commbuffer[5],3) / 100.0;
            gMotion.m_PID_DOWN_I[0] = _gStringToIntegerWithLength(&_commbuffer[8],3) / 100.0;
            gMotion.m_PID_DOWN_D[0] = _gStringToIntegerWithLength(&_commbuffer[11],3) / 100.0;
          }
          for(Index = 1;Index < _MAX_AXES;Index++){
            gMotion.m_PID_UP_P[Index] = gMotion.m_PID_UP_P[0];
            gMotion.m_PID_UP_I[Index] = gMotion.m_PID_UP_I[0];
            gMotion.m_PID_UP_D[Index] = gMotion.m_PID_UP_D[0];

            gMotion.m_PID_DOWN_P[Index] = gMotion.m_PID_DOWN_P[0];
            gMotion.m_PID_DOWN_I[Index] = gMotion.m_PID_DOWN_I[0];
            gMotion.m_PID_DOWN_D[Index] = gMotion.m_PID_DOWN_D[0];
          }
          SerialUSB.print("X!PE");
          break;

        case 'Q':
          //set PID values for each axis
          //X!Q{Axis-Up/Down:0~5}{P Value}{I Value}{D Value}E   UP:0, DOWN:1, PID Range : 000 ~ 255
          Index = _gStringToIntegerWithLength(&_commbuffer[2],3);
          if(Index >= 0 && Index < (_MAX_AXES * 2)){
            if((Index % 2) ==0){
              Index /= 2;
              gMotion.m_PID_UP_P[Index] = _gStringToIntegerWithLength(&_commbuffer[5],3) / 100.0;
              gMotion.m_PID_UP_I[Index] = _gStringToIntegerWithLength(&_commbuffer[8],3) / 100.0;
              gMotion.m_PID_UP_D[Index] = _gStringToIntegerWithLength(&_commbuffer[11],3) / 100.0;
            }else{
              Index /= 2;
              gMotion.m_PID_DOWN_P[Index] = _gStringToIntegerWithLength(&_commbuffer[5],3) / 100.0;
              gMotion.m_PID_DOWN_I[Index] = _gStringToIntegerWithLength(&_commbuffer[8],3) / 100.0;
              gMotion.m_PID_DOWN_D[Index] = _gStringToIntegerWithLength(&_commbuffer[11],3) / 100.0;
            }
            SerialUSB.print("X!QE");
          }else{
            SerialUSB.println("X@C01E");
          }
          break;
          

        
        case 'J':
          //set Jog Speed
          //X!J{Speed}000000000E   Speed Range : 1 ~ 50
          Index = _gStringToIntegerWithLength(&_commbuffer[2],3);
          if(Index < 1) Index = 1;
          else if(Index > 50) Index = 50;
          gMotion.m_JogSpeed = (float)Index;
          SerialUSB.print("X!JE");
          break;

        case 'L':
          //Max power Limit
          //X!L{AxisNo}{Limit}000000E   Speed Range : 10 ~ 128
          AxisNo = _gStringToIntegerWithLength(&_commbuffer[2],3);
          Index = _gStringToIntegerWithLength(&_commbuffer[5],3);
          if(AxisNo >= 0 && AxisNo < _MAX_AXES){
            if(Index < 10) Index = 10;
            else if(Index > 128) Index = 128;
            gMotion.m_MaxPowerLimit[AxisNo] = (float)Index;
            SerialUSB.print("X!LE");
          }else{
            SerialUSB.println("X@C01E");
          }
          break;

        case 'H':
        // Initialize Motion Base 
          for(Index = 0;Index < _MAX_AXES;Index++){
            gMotion.SetTargetPosition(Index,128);
            gMotion.m_PID[Index].Initial = gMotion.m_PID[Index].Target;
            gMotion.m_PID[Index].P = _PID_UP_P;
            gMotion.m_PID[Index].I = _PID_UP_I;
            gMotion.m_PID[Index].D = _PID_UP_D;
            gMotion.m_bMotorInitializeDone[Index] = false;
          }
          SerialUSB.print("X!HE");
          break;

        case 'M':
        // Move axes : Axis1_pos,Axis2_Pos,Axis3_Pos,Speed
          {
            int Axis1 = _gStringToIntegerWithLength(&_commbuffer[2],3);
            int Axis2 = _gStringToIntegerWithLength(&_commbuffer[5],3);
            int Axis3 = _gStringToIntegerWithLength(&_commbuffer[8],3);
            int Speed = _gStringToIntegerWithLength(&_commbuffer[11],3);
            gMotion.StartMove(0,Axis1,Speed,100);
            gMotion.StartMove(1,Axis2,Speed,100);
            gMotion.StartMove(2,Axis3,Speed,100);
            SerialUSB.print("X!ME");
          }
          break;
        case 'R':
          // Change Remote/Local Mode
          if(nProcessMode != 10)
          {
            int Mode = _gStringToIntegerWithLength(&_commbuffer[2],3);
            if(Mode  < 0 || Mode > 2){
              SerialUSB.print("X@R01E");
            }else{
              nProcessMode = Mode;
              if(Mode != 1){// automode-run or Manual mode
                SetBuzzer(_BEEP_CLICK);
                for(Index = 0;Index < _MAX_AXES;Index++) gMotion.StartMove(Index,0,20,100);
              }
              SerialUSB.print("X!RE");
            }
          }else{
            SerialUSB.print("X!RE");
          }
          break;
      }
      break;
    case '?':
      switch(_commbuffer[1]){
        // get target position
        //X?T000000000000E
        case 'T':
          sprintf(_commsendbuffer,"X?T%03d%03d%03d",(int)gMotion.m_PID[0].Target,(int)gMotion.m_PID[1].Target,(int)gMotion.m_PID[2].Target);
          SerialUSB.print(_commsendbuffer);
          if(_MAX_AXES > 3){
            sprintf(_commsendbuffer,"%03d",(int)gMotion.m_PID[3].Target);
            SerialUSB.print(_commsendbuffer);
            if(_MAX_AXES > 4){
              sprintf(_commsendbuffer,"%03d",(int)gMotion.m_PID[4].Target);
              SerialUSB.print(_commsendbuffer);
              if(_MAX_AXES > 5){
                sprintf(_commsendbuffer,"%03d",(int)gMotion.m_PID[5].Target);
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
            sprintf(_commsendbuffer,"X?P%03d%03d%03d%03dE",Index,(int)gMotion.m_PID[Index].P,(int)gMotion.m_PID[Index].I,(int)gMotion.m_PID[Index].D);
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
            sprintf(_commsendbuffer,"X?C%03d%03d000000E",Index,(int)gMotion.m_PID[Index].Encoder);
            SerialUSB.print(_commsendbuffer);
          }else{
            SerialUSB.println("X@C01E");
          }
          break;

        // Get Status Initialize Motion Base
        // H:1,1,1,1
        case 'H':
          sprintf(_commsendbuffer,"X?H%d%d%d",gMotion.m_bMotorInitializeDone[0] ? 1 : 0,gMotion.m_bMotorInitializeDone[1] ? 1 : 0,gMotion.m_bMotorInitializeDone[2] ? 1 : 0);
          SerialUSB.print(_commsendbuffer);
          if(_MAX_AXES > 3){
            sprintf(_commsendbuffer,"%d",gMotion.m_bMotorInitializeDone[3] ? 1 : 0);
            SerialUSB.print(_commsendbuffer);
            if(_MAX_AXES > 4){
              sprintf(_commsendbuffer,"%d",gMotion.m_bMotorInitializeDone[4] ? 1 : 0);
              SerialUSB.print(_commsendbuffer);
              if(_MAX_AXES > 5){
                sprintf(_commsendbuffer,"%d",gMotion.m_bMotorInitializeDone[5] ? 1 : 0);
                SerialUSB.print(_commsendbuffer);
              }              
            }
          }
          SerialUSB.print("E");
          break;
          //Get Process Scan time
        case 'S':
          sprintf(_commsendbuffer,"X?S%012luE",_ProcessScanTime);
          SerialUSB.print(_commsendbuffer);
          //SerialUSB.print("X?S");SerialUSB.print(_ProcessScanTime);SerialUSB.print("E");
          break;

          //Get Firmware Version
        case 'V':
          sprintf(_commsendbuffer,"X?V%04d00000000E",_FIRMWARE_VERSION);
          SerialUSB.print(_commsendbuffer);
          break;


          //information
        case 'I':
          switch(_commbuffer[2]){
            case 'S'://Process step
              sprintf(_commsendbuffer,"X?IS%04d,%04d,%04d,%04d,%04d,%04d,%04dE",nStep,nStepKP,nStepSW,nStepLP,nStepLP2,nStepBZ,nStepMT);
              SerialUSB.print(_commsendbuffer);
              break;
          }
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
  if(SerialUSB.available()){
    if(_commbuffercount == -1){
      if(SerialUSB.read() != 'X'){
        //digitalWrite(LED_BUILTIN, LOW); 
        _commbuffercount = -1;
      }else{
        //digitalWrite(LED_BUILTIN, HIGH); 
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
        //digitalWrite(LED_BUILTIN, LOW); 
      }
    }
  }
}

void SwitchProcess()
{
  switch(nStepSW){
    case 0:
      if(GetEnterSwitch() == true) nStepSW = 60;
      else if(GetESCSwitch() == true) nStepSW = 70;
      else if(nProcessMode != 2 && GetModeSwitch() == true) nStepSW = 10;
      else if(nProcessMode == 1 && GetStartSwitch() == true) nStepSW = 20;
      else if(nProcessMode == 2 && GetStopSwitch() == true) nStepSW = 30;
      else if(GetJogUpSwitch() == true) nStepSW = 40;
      else if(GetJogDownSwitch() == true) nStepSW = 50;
      if(nStepSW != 0) _TimerReset(TimerSW);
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
      for(Index = 0;Index < _MAX_AXES;Index++) gMotion.StartMove(Index,0,20,100);
      _TimerReset(TimerSW);
      break;
    case 21:
      for(Index = 0;Index < _MAX_AXES;Index++){
        if(gMotion.isMotionError(Index)){
            SetError(1);//Motor Moving Error;
            nStepSW = 0;
            return;
        }
      }
      for(Index = 0;Index < _MAX_AXES;Index++) if(gMotion.isAxisBusy(Index)) return;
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
              gMotion.m_PID[Index].Current = gMotion.m_PID[Index].Current + gMotion.m_JogSpeed ;
              gMotion.SetTargetPosition(Index,gMotion.m_PID[Index].Current);
            }
          }
          break;
        case 10:
          if(nCurrentSelectAxis > 0 && nCurrentSelectAxis <= _MAX_AXES){
            Index = nCurrentSelectAxis - 1;
            // 비상용으로 사용할 수 있으므로 엔코더에 관계없이 동작되어야 한다.
            //if(gMotion.GetEncoderPosition(Index) < _HARDWARE_AXIS_LIMIT_PLUS) gMotion.m_PID[Index].Output = 20;
            gMotion.m_PID[Index].Output = 60;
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
      // 비상용으로 사용할 수 있으므로 엔코더에 관계없이 동작되어야 한다.
      //if(gMotion.GetEncoderPosition(Index) >= _HARDWARE_AXIS_LIMIT_PLUS) gMotion.m_PID[nCurrentSelectAxis - 1].Output = 0;
      if(GetJogUpSwitch() == true) return;
      _TimerReset(TimerSW);
      break;
    case 46:
      if(GetJogUpSwitch() == true){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) > 20){
        gMotion.m_PID[nCurrentSelectAxis - 1].Output = 0;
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
              gMotion.m_PID[Index].Current = gMotion.m_PID[Index].Current - gMotion.m_JogSpeed;
              gMotion.SetTargetPosition(Index,gMotion.m_PID[Index].Current);
            }
          }
          break;
        case 10:
          if(nCurrentSelectAxis > 0 && nCurrentSelectAxis <= _MAX_AXES){
            Index = nCurrentSelectAxis - 1;
            // 비상용으로 사용할 수 있으므로 엔코더에 관계없이 동작되어야 한다.
            //if(gMotion.GetEncoderPosition(Index) > _HARDWARE_AXIS_LIMIT_MINUS)  gMotion.m_PID[Index].Output = -20;
            gMotion.m_PID[Index].Output = -60;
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
      // 비상용으로 사용할 수 있으므로 엔코더에 관계없이 동작되어야 한다.
      //if(gMotion.GetEncoderPosition(Index) <= _HARDWARE_AXIS_LIMIT_MINUS)  gMotion.m_PID[nCurrentSelectAxis - 1].Output = 0;
      if(GetJogDownSwitch() == true) return;
      _TimerReset(TimerSW);
      break;
    case 56:
      if(GetJogDownSwitch() == true){
        nStepSW--;
        return;
      }
      if(_GetTimer(TimerSW) > 20){
        gMotion.m_PID[nCurrentSelectAxis - 1].Output = 0;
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
          float Encoder = gMotion.GetEncoderPosition(Index);
          switch(nCurrentTeachingIndex){
            case 0://-Limit
              gMotion.m_AxesConfig[Index].LimitMin = Encoder;
              break;
            case 1://+Limit
              gMotion.m_AxesConfig[Index].LimitMax = Encoder;
              break;
            case 2://Idle Position
              gMotion.m_PID[Index].Initial = Encoder;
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

    case 1000:
      if(GetModeSwitch() == false){
        //nStepSW = 0;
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
      gMotion.m_bManualMode = true;
      nCurrentTeachingIndex = nTeachingCount = 0;
      nCurrentSelectAxis = 1;
      nStepSW = 0;
      return;
      
    case 1002:
      _TimerReset(TimerSW);
      break;
    case 1003:
      //전원 ON시 각축모터가 현위치에서 PID제어하기 위해 초기 Encoder값을 읽어 현재위치로 놓는다.
      gMotion.EncoderProcess();
      if(_GetTimer(TimerSW) < 1000) return;
      for(Index = 0;Index < _MAX_AXES;Index++){
        //gMotion.m_PID[Index].Initial = gMotion.m_PID[Index].Encoder;
        gMotion.m_PID[Index].Target = gMotion.m_PID[Index].Encoder;
        //gMotion.m_PID[Index].Target = 90;
        gMotion.m_PID[Index].Current = gMotion.m_PID[Index].Target;
      }
      //gMotion.m_bEnablePIDControl = true;
      gMotion.EnablePIDControl(true);
      nStepSW = 0;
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
  SetErrorLamp(bError ? (nErrorNumber < 200 ? bFlag100msec : bFlag500msec) : bFlagTeachingIndexStatus);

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

void MotionTestProcess()
{
  switch(nStepMT){
    case 0:
      if(nProcessMode != 2) return;
      //for(Index = 0;Index < _MAX_AXES;Index++) gMotion.StartMove(Index,200,2000,100);
      gMotion.StartMove(0,140,1000,50);
      gMotion.StartMove(1,80,1000,50);
      break;
    case 1:
    case 4:
      for(Index = 0;Index < _MAX_AXES;Index++){
        if(gMotion.isMotionError(Index)){
            SetError(1);//Motor Moving Error;
            nStepMT = 0;
            return;
        }
      }
      for(Index = 0;Index < _MAX_AXES;Index++) if(gMotion.isAxisBusy(Index)) return;
      _TimerReset(TimerMT);
      break;
    case 2:
    case 5:
      if(_GetTimer(TimerMT) < 1) return;
      break;
    case 3:
      if(nProcessMode != 2) return;
      //for(Index = 0;Index < _MAX_AXES;Index++) gMotion.StartMove(Index,40,2000,10);
      gMotion.StartMove(1,140,1000,50);
      gMotion.StartMove(0,80,1000,50);
      break;
    case 6:
      nStepMT = 0;
      return;
  }
  nStepMT++;
}

void loop()
{ 
  //SerialUSB.print(analogRead(A0));SerialUSB.print(" , ");SerialUSB.print(analogRead(A1));SerialUSB.print(" , ");SerialUSB.println(analogRead(A2));
  //return;
  static unsigned long loopcounter = 0;
  loopcounter++;
  if((loopcounter % 10) == 0){
    gMotion.PowerSaveProcess();
    SwitchProcess();
    LampProcess();
    BuzzerProcess();
  }
  SerialProcess();
  
#ifndef _CPU_SAM 
  //Serial1.WriteHandler();
#endif

  gIO.Process();
  gMotion.MotionProcess();
  //MotionTestProcess();
  if(_GetTimer(Timer2) >= 1000){
    //SerialUSB.println(gMotion.m_AnalogValue[1]);
    //SerialUSB.println(loopcounter);
    _ProcessScanTime = loopcounter;
    _TimerReset(Timer2);
    loopcounter = 0;
  }  
}
