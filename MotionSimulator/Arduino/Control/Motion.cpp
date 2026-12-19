/*
Arduino Library for Motion Control
Copyright (c) 2017 MAEUL SOFT Inc.
http://www.maeulsoft.com

Permission to use, copy, modify, and/or distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER
RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE
USE OR PERFORMANCE OF THIS SOFTWARE.
*/

#include "global.h"

Sabertooth gST(128);
Sabertooth gST2(129);
Sabertooth gST3(130)
;
MotionControl::MotionControl()
{
	//MotionInitialize();
}

void MotionControl::Initialize()
{
  m_pST = &gST;
  m_pST2 = &gST2;
  m_pST3 = &gST3;
  m_OutputRatio = 1;

#ifdef _VMAXX3
  Serial1.begin(115200); // This is the baud rate you chose with the DIP switches.
#else //_EMAXX3
  Serial1.begin(115200); // This is the baud rate you chose with the DIP switches.
#endif

  m_PID_DT    = 0.01;//0.01  제어주기

  m_bManualMode = false;
  m_bEnablePIDControl = false;
  m_pFuncErrorEventHandler = NULL;
  m_nErrorNumber = 0;
  
  m_bPowerSaveMove = false;
  m_TimerPowerSave = 0;
  m_EncoderCheckTimer = 0;
  
	for(Index = 0;Index < _MAX_AXES;Index++){
    m_PID_UP_P[Index] = _PID_UP_P;
    m_PID_UP_I[Index] = _PID_UP_I;// 위치결정시간
    m_PID_UP_D[Index] = _PID_UP_D;// 응답성
  
    m_PID_DOWN_P[Index] = _PID_DOWN_P;
    m_PID_DOWN_I[Index] = _PID_DOWN_I;// 위치결정시간
    m_PID_DOWN_D[Index] = _PID_DOWN_D;// 응답성

    m_MaxPowerLimit[Index] = _MAX_POWER_LIMIT;
    
		m_AxesMove[Index].TargetPosition = 0;
		m_AxesMove[Index].Distance = 0;
		m_AxesMove[Index].MovingDirection = 1; 
		m_AxesMove[Index].Speed = 0;
		m_AxesMove[Index].Accel = 0;
		m_AxesMove[Index].MovingFactor = 0;
		m_AxesMove[Index].bRun = false;
		m_AxesMove[Index].bError = false;

   m_EncoderErrorCount[Index] = 0;
	}

 for(Index = 0;Index < _MAX_AXES;Index++){
    m_PID[Index].Initial = 94;//모터대기위치  각도기준:60도-10도~145도, 모터제저기준:94-0~255
    //m_PID[Index].Target = 94;//m_PID[Index].Encoder;//;//현재의 엔코더상태를 그대로 적용하여 현재위치에서 SERVO ON이 되도록
    SetTargetPosition(Index,94);
    m_PID[Index].P = _PID_UP_P;
    m_PID[Index].I = _PID_UP_I;
    m_PID[Index].D = _PID_UP_D;
    m_PID[Index].Max = 127;
    m_PID[Index].Min = -127;
    m_PID[Index].LastError = 0;
    m_PID[Index].Error     = 0;
    m_PID[Index].ErrorSum  = 0;
    m_PID[Index].Output    = 0;
    m_PID[Index].DeadZone  = 0;
    m_PID[Index].DeadZoneScale  = 1.0;
    m_PID[Index].Encoder   = 0;
    m_PID[Index].prevEncoder = 0;
    m_PID[Index].bOverloadCheck = false;
    m_PID[Index].bRun = false;
    m_PID[Index].TrackingTime = 0;
    preVal_filter[Index]  = 0;
    preVal_filter2[Index]  = 0;

#ifdef _VMAXX3
  #ifdef _PROTOTYPE_VERSION
    // 가변저항 초기 장착 시 5V기준으로 축은 90도로 맞춘 후 가변저항의 위치는 정방향은 1.25V , 역방향은 3.75V로 맞춘다.
    m_AxesConfig[Index].LimitMin = 70;
    m_AxesConfig[Index].LimitMax = 604;//같은 값일 때 신형보다 좀더 많이 올라가서 높이제한을 더 건다.
  #else
    // 가변저항 초기 장착 시 5V기준으로 축은 90도로 맞춘 후 가변저항의 위치는 정방향은 1.25V , 역방향은 3.75V로 맞춘다.
    m_AxesConfig[Index].LimitMin = 70;//28.44;//  도:360도 = x : 1024 , x = 28.44, 가변저항은 최대 360도 회전하므로
    m_AxesConfig[Index].LimitMax = 701;//412,444;//145도:360도 = x : 1024 , x = 412.444
  #endif
#else
    //움직임 각도영역 50도 ~ 130도  ->(1024영역으로 변환) 284 ~ 739
    m_AxesConfig[Index].LimitMin = 284;
    m_AxesConfig[Index].LimitMax = 1000;
    
#endif

    m_AxesConfig[Index].EncoderDirection = 1;//정방향
    m_AxesConfig[Index].MotorDirection = 1;//정방향
    
    m_bMotorInitializeDone[Index] = false;

    m_JogSpeed = 5;
  }

#ifdef _VMAXX3

#ifdef _PROTOTYPE_VERSION  
  m_AxesConfig[0].EncoderDirection = 0;//역방향
  m_AxesConfig[2].EncoderDirection = 0;//역방향
  m_AxesConfig[2].MotorDirection = 0;//역방향
#else
  m_AxesConfig[0].EncoderDirection = 0;//역방향
  m_AxesConfig[2].EncoderDirection = 0;//역방향
  m_AxesConfig[0].MotorDirection = 0;//역방향
  m_AxesConfig[1].MotorDirection = 0;//역방향
  m_AxesConfig[2].MotorDirection = 0;//역방향
#endif
  m_pST->setRamping(4);
  m_pST2->setRamping(4);
  
#else //_EMAXX3
  m_AxesConfig[0].MotorDirection = 0;//역방향
  m_AxesConfig[1].MotorDirection = 0;//역방향
  m_AxesConfig[2].MotorDirection = 0;//역방향

  m_PID[0].DeadZone  = 12;//128의 10%;
  m_PID[1].DeadZone  = 12;//128의 10%
  m_PID[2].DeadZone  = 12;

  m_PID[0].DeadZoneScale = 90;//90%
  m_PID[1].DeadZoneScale = 90;
  m_PID[2].DeadZoneScale = 90;

  m_pST->setRamping(4);
  m_pST2->setRamping(4);
  //m_pST->setDeadband(0);//15
  //m_pST2->setDeadband(0);
#endif
  
  ADCBooster();
  
  EncoderProcess();
  PIDControlProcess();

  _TimerReset_us(m_SamplingTimer);
}

void MotionControl::ADCBooster()
{
  //analogRead함수의 속도가 느려 향상시키는 루틴
  /*
  // Initialize Analog Controller
  // Setting clock
  while(GCLK->STATUS.reg & GCLK_STATUS_SYNCBUSY);

  GCLK->CLKCTRL.reg = GCLK_CLKCTRL_ID( GCM_ADC ) | // Generic Clock ADC
                      GCLK_CLKCTRL_GEN_GCLK0     | // Generic Clock Generator 0 is source
                      GCLK_CLKCTRL_CLKEN ;

  while( ADC->STATUS.bit.SYNCBUSY == 1 );          // Wait for synchronization of registers between the clock domains

  ADC->CTRLB.reg = ADC_CTRLB_PRESCALER_DIV512 |    // Divide Clock by 512.
                   ADC_CTRLB_RESSEL_10BIT;         // 10 bits resolution as default

  ADC->SAMPCTRL.reg = 0x3f;                        // Set max Sampling Time Length

  while( ADC->STATUS.bit.SYNCBUSY == 1 );          // Wait for synchronization of registers between the clock domains

  ADC->INPUTCTRL.reg = ADC_INPUTCTRL_MUXNEG_GND;   // No Negative input (Internal Ground)

  // Averaging (see datasheet table in AVGCTRL register description)
  ADC->AVGCTRL.reg = ADC_AVGCTRL_SAMPLENUM_1 |    // 1 sample only (no oversampling nor averaging)
                     ADC_AVGCTRL_ADJRES(0x0ul);   // Adjusting result by 0

  analogReference( AR_DEFAULT ) ; // Analog Reference is AREF pin (3.3v) 
   */
   
#if defined(ARDUINO_ARCH_SAMD) 
  ADC->CTRLA.bit.ENABLE = 0;                     // Disable ADC
  while( ADC->STATUS.bit.SYNCBUSY == 1 );        // Wait for synchronization
  ADC->CTRLB.reg = ADC_CTRLB_PRESCALER_DIV64 |   // Divide Clock by 64.
                   ADC_CTRLB_RESSEL_10BIT;       // Result on 12 bits
  ADC->AVGCTRL.reg = ADC_AVGCTRL_SAMPLENUM_1 |   // 1 sample
                     ADC_AVGCTRL_ADJRES(0x00ul); // Adjusting result by 0
  ADC->SAMPCTRL.reg = 0x00;                      // Sampling Time Length = 0
  ADC->CTRLA.bit.ENABLE = 1;                     // Enable ADC
  while( ADC->STATUS.bit.SYNCBUSY == 1 );        // Wait for synchronization

  if(_ENCODER_RESOULTION > 2048) {
    for(Index = 0;Index < _MAX_AXES;Index++){
      m_AxesConfig[Index].LimitMin *= 4;
      m_AxesConfig[Index].LimitMax *= 4;
    }
    analogReadResolution(12);
  }
#else

#ifndef cbi
  #define cbi(sfr, bit) (_SFR_BYTE(sfr) &= ~_BV(bit))
#endif
#ifndef sbi
  #define sbi(sfr, bit) (_SFR_BYTE(sfr) |= _BV(bit))
#endif
  sbi(ADCSRA,ADPS2) ;
  cbi(ADCSRA,ADPS1) ;
  cbi(ADCSRA,ADPS0) ;
  
#endif
} // AdcBooster

void MotionControl::SetErrorEventHandler(void(*func)(int))
{
  m_pFuncErrorEventHandler = func;
}

void MotionControl::SetError(int nErrorNumber)
{
  m_bEnablePIDControl = false;
  for(Index = 0;Index < _MAX_AXES;Index++){
    m_PID[Index].bRun = false;
    m_PID[Index].Output = 0;
  }
  if(m_pFuncErrorEventHandler) m_pFuncErrorEventHandler(nErrorNumber);
  m_nErrorNumber = nErrorNumber;
}

void MotionControl::EnablePIDControl(bool bEnable)
{
  m_bEnablePIDControl = bEnable;
  for(Index = 0;Index < _MAX_AXES;Index++){
    m_PID[Index].bRun = bEnable;
    m_PID[Index].TrackingTime = 0;
    m_PID[Index].Output = 0;
  }
  m_PID[3].bRun = false;//FAN은 PID제어하지 않는다.
  m_TimerPowerSave = 0;
}

void MotionControl::MotionClear(int Axis)
{
	m_AxesMove[Axis].bRun = false;
	m_AxesMove[Axis].nStep = 0;
}

void MotionControl::MotionStop(int Axis)
{
	m_AxesMove[Axis].bRun = false;
	m_AxesMove[Axis].nStep = 0;
}

bool MotionControl::StartMove(int Axis,float Position,float Speed,float Accel)
{
	if(Axis >= 0 && Axis < _MAX_AXES){// && m_AxesMove[Axis].bRun != true){
    m_AxesMove[Axis].nStep = 0;
    m_AxesMove[Axis].TargetPosition = Position;
    m_AxesMove[Axis].Distance = Position - m_PID[Axis].Current;
    m_AxesMove[Axis].MovingDirection = m_AxesMove[Axis].Distance >= 0 ? 1 : -1; 
    m_AxesMove[Axis].Speed = Speed / 1000.0;
    m_AxesMove[Axis].Speed *= (float)m_AxesMove[Axis].MovingDirection; 
    m_AxesMove[Axis].Accel = m_AxesMove[Axis].Speed / (Accel * 10.0);
    m_AxesMove[Axis].MovingFactor = 0;
    m_AxesMove[Axis].bRun = true;
    m_AxesMove[Axis].bError = false;
    _TimerReset(m_AxesMove[Axis].TimeStamp);
    return true;
    /*
    if(Axis == 0){
      SerialUSB.print("Target:");SerialUSB.println(m_AxesMove[Axis].TargetPosition);
      SerialUSB.print("Distance:");SerialUSB.println(m_AxesMove[Axis].Distance);
      SerialUSB.print("Moving Direction:");SerialUSB.println(m_AxesMove[Axis].MovingDirection);
      SerialUSB.print("Speed:");SerialUSB.println(m_AxesMove[Axis].Speed,4);
      SerialUSB.print("Accel:");SerialUSB.println(m_AxesMove[Axis].Accel,4);
    }
    */
  }
  return false;
}

bool MotionControl::isAxisBusy(int Axis)
{
	return (Axis >= 0 && Axis < _MAX_AXES && m_AxesMove[Axis].bRun);
}
bool MotionControl::isMotionError(int Axis)
{
	return m_AxesMove[Axis].bError;
}
void MotionControl::ClearError(int Axis)
{
  m_AxesMove[Axis].bError = false;
}
void MotionControl::MotionProcess()
{
  EncoderProcess();
  MotorOutput();

  m_SamplingErrorTime = _GetTimer_us(m_SamplingTimer);
#ifdef _VMAXX3
  if(m_SamplingErrorTime < 1000) return;
  m_PID_DT_Correction = m_PID_DT * (float)m_SamplingErrorTime / 1000.0;
#else
  if(m_SamplingErrorTime < 1000) return;//10000
  m_PID_DT_Correction = m_PID_DT * (float)m_SamplingErrorTime / 1000.0;//10000
#endif
  _TimerReset(m_SamplingTimer);
    
  PIDControlProcess();
  
  for(Index = 0;Index < _MAX_AXES;Index++){
    switch(m_AxesMove[Index].nStep){
      case 0:
        if(m_AxesMove[Index].bRun == true) m_AxesMove[Index].nStep = m_AxesMove[Index].MovingDirection >= 0 ? 1 : 5;
        continue;
        
      //+Acceleration start
      case 1:
        //if(Index == 0){SerialUSB.print("+AC Factor:");SerialUSB.println(m_AxesMove[Index].MovingFactor);}
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].MovingFactor);
        m_AxesMove[Index].MovingFactor += m_AxesMove[Index].Accel;
        //최대 속도에 도달하였거나 이동거리의 반을 지나고 있다면
        if(m_AxesMove[Index].Speed < m_AxesMove[Index].MovingFactor){
          m_AxesMove[Index].DecelPosition = m_AxesMove[Index].TargetPosition - (m_PID[Index].Current - (m_AxesMove[Index].TargetPosition - m_AxesMove[Index].Distance)); 
          m_AxesMove[Index].nStep++;
        }else{
          if((m_AxesMove[Index].TargetPosition - m_AxesMove[Index].Distance / 2) < m_PID[Index].Current){
            //현재의 가속상태에서 감속하여야한다.
            m_AxesMove[Index].nStep = 3;
            continue;
          }
        }
        continue;
      // +constant moving
      case 2:
        //if(Index == 0){SerialUSB.print("+CT Factor:");SerialUSB.println(m_AxesMove[Index].MovingFactor);}
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].Speed);
        if(m_PID[Index].Current > m_AxesMove[Index].DecelPosition){
          m_AxesMove[Index].MovingFactor = m_AxesMove[Index].Speed;
          m_AxesMove[Index].nStep++;
        }
        continue;

      // +Deceleration
      case 3:
        //if(Index == 0){SerialUSB.print("+DC Factor:");SerialUSB.println(m_AxesMove[Index].MovingFactor);}
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].MovingFactor);
        m_AxesMove[Index].MovingFactor -= m_AxesMove[Index].Accel;
        //목표위치까지 도착하였거나 속도가 0면
        if(m_AxesMove[Index].MovingFactor < 0 
          ||  m_AxesMove[Index].TargetPosition < m_PID[Index].Current){
          SetTargetPosition(Index,m_AxesMove[Index].TargetPosition);
          m_AxesMove[Index].nStep++;
        }
        continue;
      case 4:
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        
        if(_GetTimer(m_AxesMove[Index].TimeStamp) > 10000){
          m_AxesMove[Index].bError = true;
          m_AxesMove[Index].bRun = false;
          m_AxesMove[Index].nStep = 0;
        }
        
        {
          int Error = m_AxesMove[Index].TargetPosition - m_PID[Index].Encoder;
          if(abs(Error) < _INPOSITION_RANGE){//목표위치에 접근하면
            m_AxesMove[Index].bRun = false;
            m_AxesMove[Index].nStep = 0;
          }else{
            /*Error = m_PID[Index].Error;
            if(abs(Error) > 200){//현재위치와 제어위치의 차이가 100이상 벌어져 PID제어가 되고 있지 않다면
              m_AxesMove[Index].bError = true;
              m_AxesMove[Index].bRun = false;
              m_AxesMove[Index].nStep = 0;
            }*/
          }
        }
        continue;

      //-Acceleration start
      case 5:
        //if(Index == 0){SerialUSB.print("-AC Factor:");SerialUSB.print(m_AxesMove[Index].MovingFactor);SerialUSB.print(" , Current:");SerialUSB.print(m_PID[Index].Current);SerialUSB.print(", Current+factor:");SerialUSB.println(m_PID[Index].Current + m_AxesMove[Index].MovingFactor);}
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].MovingFactor);
        m_AxesMove[Index].MovingFactor += m_AxesMove[Index].Accel;
        //최대 속도에 도달하였거나 이동거리의 반을 지나고 있다면 
        if(m_AxesMove[Index].Speed > m_AxesMove[Index].MovingFactor){
          m_AxesMove[Index].DecelPosition = m_AxesMove[Index].TargetPosition + ((m_AxesMove[Index].TargetPosition - m_AxesMove[Index].Distance) - m_PID[Index].Current); 
          m_AxesMove[Index].nStep++;
        }else{
          if((m_AxesMove[Index].TargetPosition - m_AxesMove[Index].Distance / 2) > m_PID[Index].Current){
            //현재의 가속상태에서 감속하여야한다.
            m_AxesMove[Index].nStep = 7;
            continue;
          }
        }
        continue;
      // -constant moving
      case 6:
        //if(Index == 0){SerialUSB.print("-CT Factor:");SerialUSB.println(m_AxesMove[Index].MovingFactor);}
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].Speed);
        if(m_PID[Index].Current < m_AxesMove[Index].DecelPosition){
          m_AxesMove[Index].MovingFactor = m_AxesMove[Index].Speed;
          m_AxesMove[Index].nStep++;
        }
        continue;

      // -Deceleration
      case 7:
        //if(Index == 0){SerialUSB.print("-DC Factor:");SerialUSB.println(m_AxesMove[Index].MovingFactor);}
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].MovingFactor);
        m_AxesMove[Index].MovingFactor -= m_AxesMove[Index].Accel;
        //목표위치까지 도착하였거나 속도가 0면
        if(m_AxesMove[Index].MovingFactor > 0 
          ||  m_AxesMove[Index].TargetPosition > m_PID[Index].Current){
          SetTargetPosition(Index,m_AxesMove[Index].TargetPosition);
          m_AxesMove[Index].bRun = false;
          //SerialUSB.print("Axis:");SerialUSB.print(Index);SerialUSB.print("-Time:");SerialUSB.println(_GetTimer(m_AxesMove[Index].TimeStamp));
          m_AxesMove[Index].nStep++;
        }
        continue;
      case 8:
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        if(_GetTimer(m_AxesMove[Index].TimeStamp) > 10000){
          m_AxesMove[Index].bError = true;
          m_AxesMove[Index].bRun = false;
          m_AxesMove[Index].nStep = 0;
        }
        {
          int Error = m_AxesMove[Index].TargetPosition - m_PID[Index].Encoder;
          if(abs(Error) < _INPOSITION_RANGE){//목표위치에 접근하면
            m_AxesMove[Index].bRun = false;
            m_AxesMove[Index].nStep = 0;
          }else{
            /*Error = m_PID[Index].Error;
            if(abs(Error) > 200){//현재위치와 제어위치의 차이가 100이상 벌어져 PID제어가 되고 있지 않다면
              m_AxesMove[Index].bError = true;
              m_AxesMove[Index].bRun = false;
              m_AxesMove[Index].nStep = 0;
            }*/
          }
        }
        continue;
    }
  }

  
}


void MotionControl::EncoderProcess()
{
  //static int nStep[6] = {0,0,0,0,0,0};
  //bool bReadOK;
  //float Data;
  // reading data range 0 ~ 1023


  /*
  m_AnalogValue[0] = lowpassfilter(0,analogRead(A0));
  m_AnalogValue[1] = lowpassfilter(1,analogRead(A1));
  m_AnalogValue[2] = lowpassfilter(2,analogRead(A2));
  if(_MAX_AXES > 3){
      m_AnalogValue[3] = lowpassfilter(3,analogRead(A3));
      if(_MAX_AXES > 4){
        m_AnalogValue[4] = lowpassfilter(4,analogRead(A4));
        if(_MAX_AXES > 5){
          m_AnalogValue[5] = lowpassfilter(5,analogRead(A5));
        }
      }
  }
  */
  if(m_bManualMode) return;
  
  m_AnalogValue[0] = analogRead(A0);
  m_AnalogValue[1] = analogRead(A1);
  m_AnalogValue[2] = analogRead(A2);
  /*
  if(_MAX_AXES > 3){
      m_AnalogValue[3] = analogRead(A3);
      if(_MAX_AXES > 4){
        m_AnalogValue[4] = analogRead(A4);
        if(_MAX_AXES > 5){
          m_AnalogValue[5] = analogRead(A5);
        }
      }
  }
  */

  if(_ENCODER_RESOULTION > 2048) {
    for(Index = 0;Index < 3;Index++){//_MAX_AXES가 4인 경우 FAN에 대한 Encoder는 없으므로 노이즈로 인하여 에러가 발생할 가능성이 있다.
      if(m_AnalogValue[Index] < 40 || m_AnalogValue[Index] > 4055){ // Encoder의 연결이 끊어졌으면.
        m_PID[Index].Output = 0;
        if(++m_EncoderErrorCount[Index] > 100){//5msec이상 끊어졌으면
          if(m_bEnablePIDControl) SetError(200 + Index);
          else m_EncoderErrorCount[Index] = 0;
          return;
        }
      }else{
        m_EncoderErrorCount[Index] = 0;
      }
      if(m_AxesConfig[Index].EncoderDirection == 0)
        m_PID[Index].Encoder = ScaleMap(_ENCODER_RESOULTION - m_AnalogValue[Index],m_AxesConfig[Index].LimitMin,m_AxesConfig[Index].LimitMax,0,255);
       else
        m_PID[Index].Encoder = ScaleMap(m_AnalogValue[Index],m_AxesConfig[Index].LimitMin,m_AxesConfig[Index].LimitMax,0,255);
    }
  }else{
    for(Index = 0;Index < 3;Index++){ //_MAX_AXES가 4인 경우 FAN에 대한 Encoder는 없으므로 노이즈로 인하여 에러가 발생할 가능성이 있다.
      if(m_AnalogValue[Index] < 10 || m_AnalogValue[Index] > 1010){ // Encoder의 연결이 끊어졌으면.
        m_PID[Index].Output = 0;
        if(++m_EncoderErrorCount[Index] > 100){//5msec이상 끊어졌으면
          if(m_bEnablePIDControl) SetError(200 + Index);
          else m_EncoderErrorCount[Index] = 0;
          return;
        }
      }else{
        m_EncoderErrorCount[Index] = 0;
      }
      if(m_AxesConfig[Index].EncoderDirection == 0)
        m_PID[Index].Encoder = ScaleMap(_ENCODER_RESOULTION - m_AnalogValue[Index],m_AxesConfig[Index].LimitMin,m_AxesConfig[Index].LimitMax,0,255);
       else
        m_PID[Index].Encoder = ScaleMap(m_AnalogValue[Index],m_AxesConfig[Index].LimitMin,m_AxesConfig[Index].LimitMax,0,255);
    }
  }
  /*
  for(Index = 0;Index < _MAX_AXES;Index++){
    Data = analogRead2(A0 + Index,&nStep[Index],&bReadOK);
    if(bReadOK == false) break;
    m_AnalogValue[Index] = lowpassfilter(Index,Data);
    if(m_AxesConfig[Index].EncoderDirection == 0)
      m_PID[Index].Encoder = ScaleMap(_ENCODER_RESOULTION - m_AnalogValue[Index],m_AxesConfig[Index].LimitMin,m_AxesConfig[Index].LimitMax,0,255);
     else
      m_PID[Index].Encoder = ScaleMap(m_AnalogValue[Index],m_AxesConfig[Index].LimitMin,m_AxesConfig[Index].LimitMax,0,255);
  }
  */
  //#ifdef _SABERTOOTH_2_32
    //m_AnalogValue[Index] = (m_AnalogValue[Index] - 7) / 323.4029;
    //Currentm_AnalogValue[Index] = (2047 * cos(m_AnalogValue[Index])) + 2047;        // conversion lin챕aire et transformation de 0 - 4095
  //#else
}

void MotionControl::PIDControlProcess()
{
  if(m_bEnablePIDControl == true){
    //SerialUSB.print( m_PID[0].Target); SerialUSB.print(",");SerialUSB.println(m_PID[0].Encoder);
    for(Index = 0;Index < _MAX_AXES;Index++){
      if(m_PID[Index].bRun == true){
        m_PID[Index].Error = m_PID[Index].Target - m_PID[Index].Encoder;

        if(m_PID[Index].Error < 0){
          m_PID[Index].P = m_PID_DOWN_P[Index];
          m_PID[Index].I = m_PID_DOWN_I[Index];
          m_PID[Index].D = m_PID_DOWN_D[Index];
        }else{
          m_PID[Index].P = m_PID_UP_P[Index];
          m_PID[Index].I = m_PID_UP_I[Index];
          m_PID[Index].D = m_PID_UP_D[Index];
        }

        // 로봇의 목표위치오차가 발생한 상황에서 엔코더의 변화가 2초동안 없을 경우 모든 축 정지 후 에러처리
#ifndef _DO_OPERATION
        if(++m_EncoderCheckTimer >= 20){//0.5msec(tick) * 100 = 50msec 주기
          m_EncoderCheckTimer = 0;
          if(fabs(m_PID[Index].Encoder - m_PID[Index].prevEncoder) < 3){
            /*
            if((m_PID[Index].bOverloadCheck && fabs(m_PID[Index].Error) > 10) || fabs(m_PID[Index].Error) > 15){
              m_PID[Index].bOverloadCheck = true;
              if(++m_PID[Index].TrackingTime > 100){//50에서 100으로 수정
                SetError(100 + Index);
                return;
              }
            }else{
              if(m_PID[Index].TrackingTime > 2) m_PID[Index].TrackingTime -= 2;
              else{
                m_PID[Index].TrackingTime = 0;
                m_PID[Index].bOverloadCheck = false;
              }
            } 
          }else{
            if(m_PID[Index].TrackingTime > 2) m_PID[Index].TrackingTime -= 2;
            else{
              m_PID[Index].TrackingTime = 0;
              m_PID[Index].bOverloadCheck = false;
            }
          }*/

            if(fabs(m_PID[Index].Error) > 40){
              if(++m_PID[Index].TrackingTime > 30){//50에서 100으로 수정
                //SetError(100 + Index);
                return;
              }
            }else{
              m_PID[Index].TrackingTime = 0;
              m_PID[Index].bOverloadCheck = false;
            }
          }else{
            m_PID[Index].TrackingTime = 0;
            m_PID[Index].bOverloadCheck = false;
          }
          
          m_PID[Index].prevEncoder = m_PID[Index].Encoder;
        }
#endif
        //if(abs(m_PID[Index].ErrorSum) < 50) m_PID[Index].ErrorSum += (m_PID[Index].Error * m_PID_DT_Correction);
        m_PID[Index].ErrorSum += (m_PID[Index].Error * m_PID_DT_Correction);
        if(m_PID[Index].ErrorSum < -50) m_PID[Index].ErrorSum = -50;
        else if(m_PID[Index].ErrorSum > 50) m_PID[Index].ErrorSum = 50;
        m_PID[Index].Output = (m_PID[Index].P * m_PID[Index].Error) + (m_PID[Index].I * m_PID[Index].ErrorSum) + (m_PID[Index].D * (m_PID[Index].Error - m_PID[Index].LastError) / m_PID_DT_Correction);
        if(m_PID[Index].Output > m_PID[Index].Max) m_PID[Index].Output = m_PID[Index].Max;
        else if(m_PID[Index].Output < m_PID[Index].Min) m_PID[Index].Output = m_PID[Index].Min;
        //if(fabs(m_PID[Index].Output) < 5) m_PID[Index].Output = m_PID[Index].Output >= 0 ? 5 : -5;
        m_PID[Index].LastError = m_PID[Index].Error;
        //m_PID[Index].Output = lowpassfilter2(Index,m_PID[Index].Output);
      }else{
        m_PID[Index].Output = m_PID[Index].Target;
      }
    }
  }
  // DT에 대해 샘플링타임이 변할 때 보정하여 처리한다.
  // 튀는 문제를 잡기위해 이전위치와 현재위치의 변화량에 따른 가속도가 지정값 이상 일 때 제한을 걸어 튀는 문제를 해결한다.
  //  - 가속도를 계산하기 위해 3포인트를 사용하여 계산하므로 첫 2포인트는 지연될 수 있다.
  // 원의 회전은 직선운동 시 위치에 따라 이동거리가 다르므로 보정이 필요한다.
}

// 0~1023
float MotionControl::GetEncoderPosition(int Axis)
{
  if(Axis >= 0 && Axis < _MAX_AXES)  return (m_AxesConfig[Axis].EncoderDirection == 0) ? (_ENCODER_RESOULTION - m_AnalogValue[Axis]) : m_AnalogValue[Axis];
  return 0;
}

// 0~255
float MotionControl::GetPosition(int Axis)
{
  if(Axis >= 0 && Axis < _MAX_AXES)  return m_PID[Axis].Encoder;
  return 0;
}

#define _OUTPUT_MIN_VALUE 127
int MotionControl::NormalizeMotorPower(int AxisNo)
{
  if(AxisNo < 0 || AxisNo >= _MAX_AXES) return 0;
  int Output =  (int)(m_PID[AxisNo].Output * m_OutputRatio);

  //아래로 내려갈 때 무게하중에 의해 힘을 약하게 해야함,
  // Motor DeadZone cutting
  // DEADZONE처리를 하지 않을 경우 모터가 저속이동 시 꿀럭꿀럭거리는 문제발생
#ifdef _EMAXX3
    //if(Output != 0) Output = Output * m_PID[AxisNo].DeadZoneScale / 100 + m_PID[AxisNo].DeadZone;  
#endif
  
  if(m_AxesConfig[AxisNo].MotorDirection == 0)  Output = -Output;

  if(Output > _OUTPUT_MIN_VALUE) Output = _OUTPUT_MIN_VALUE;
  else if(Output < -_OUTPUT_MIN_VALUE) Output = -_OUTPUT_MIN_VALUE;

  // 기구물의 하중에 따라 출력제한을 건다. 출력이 너무 높을 경우 드라이버가 다운
  if(Output >= 0){
    if(Output > m_MaxPowerLimit[AxisNo]) Output = m_MaxPowerLimit[AxisNo];
  }else{
    if(Output < -m_MaxPowerLimit[AxisNo]) Output = -m_MaxPowerLimit[AxisNo];
  }
  
  return Output;
}

void MotionControl::SetTargetPosition(int AxisNo,float Position)
{
  if(AxisNo < 0 || AxisNo >= _MAX_AXES) return;
  if(m_bPowerSaveMove == true) {
    m_bPowerSaveMove = false;
    EnablePIDControl(true);
  }
  m_TimerPowerSave = 0;
          
  if(Position < 0) Position = 0;//software limit
  else if(Position > 255) Position = 255;//software limit
  m_PID[AxisNo].Current = Position;
  //if(m_AxesConfig[AxisNo].MotorDirection == 0) Position = 255 - Position;//역방향 --- 이 코드는 사용하면 절대 안됨
  m_PID[AxisNo].Target = Position;
  //if(AxisNo == 0) SerialUSB.println(m_PID[AxisNo].Current);
}

#ifdef _CPU_SAM 
#define GetTxBufferLength() availableForWrite()
#endif

void MotionControl::MotorOutput()
{
  static int counter = 0;
  static int CurOutput,prevOutput[6] = {10000,10000,10000,10000,10000,10000};
  /*
  m_pST->motor(1, NormalizeMotorPower(0));
  m_pST->motor(2, NormalizeMotorPower(1));
  if(_MAX_AXES > 2){
    m_pST2->motor(1, NormalizeMotorPower(2));
    if(_MAX_AXES > 3){
      m_pST2->motor(2, NormalizeMotorPower(3));
      if(_MAX_AXES > 4){
        m_pST3->motor(1, NormalizeMotorPower(4));
        if(_MAX_AXES > 5){
          m_pST3->motor(2, NormalizeMotorPower(5));
        }
      }
    }
  }
  */
  //통신송신데이터가 쌓이면 실시간 모터의 PID제어가 안되므로 같은 모터출력의값이 이전데이터와 같은 경우 통신 송신버퍼에 쌓이지 않도록 보내지 말아야한다.
   if(counter == 0 && Serial1.availableForWrite() > 5){//Serial1.GetTxBufferLength() > 5){ //Serial1.availableForWrite() > 5){// 
    CurOutput = m_AxesMove[0].bError ? 0 : NormalizeMotorPower(0);
    if(prevOutput[0] != CurOutput){
      m_pST->motor(1,CurOutput);
      prevOutput[0] = CurOutput;
    }
    counter++;
  }
  if(counter == 1 && Serial1.availableForWrite() > 5){//Serial1.GetTxBufferLength() > 5){
    CurOutput = m_AxesMove[1].bError ? 0 : NormalizeMotorPower(1);
    if(prevOutput[1] != CurOutput){
      m_pST->motor(2,CurOutput);
      prevOutput[1] = CurOutput;
    }
    counter++;
  }
  if(_MAX_AXES > 2){
    if(counter == 2 && Serial1.availableForWrite() > 5){//Serial1.GetTxBufferLength() > 5){
      CurOutput = m_AxesMove[2].bError ? 0 : NormalizeMotorPower(2);
      if(prevOutput[2] != CurOutput){
        m_pST2->motor(1,CurOutput);
        prevOutput[2] = CurOutput;
      }
      counter++;
    }
    
    if(_MAX_AXES > 3){//FAN
      if(counter == 3 && Serial1.availableForWrite() > 5){//Serial1.GetTxBufferLength() > 5){
        CurOutput = m_AxesMove[3].bError ? 0 : (int)m_PID[3].Output;
        if(prevOutput[3] != CurOutput){
          m_pST2->motor(2,CurOutput);
          prevOutput[3] = CurOutput;
        }
        counter++;
      }
      
      if(_MAX_AXES > 4){
        if(counter == 4 && Serial1.availableForWrite() > 5){//Serial1.GetTxBufferLength() > 5){
          CurOutput = m_AxesMove[4].bError ? 0 : NormalizeMotorPower(4);
          if(prevOutput[4] != CurOutput){
            m_pST3->motor(1,CurOutput);
            prevOutput[4] = CurOutput;
          }
          counter++;
        }

        if(_MAX_AXES > 5){
          if(counter == 5 && Serial1.availableForWrite() > 5){//Serial1.GetTxBufferLength() > 5){
            CurOutput = m_AxesMove[5].bError ? 0 : NormalizeMotorPower(5);
            if(prevOutput[5] != CurOutput){
              m_pST3->motor(2,CurOutput);
              prevOutput[5] = CurOutput;
            }
            counter++;
          }
        }
      }
    }
  }
  if(counter >= _MAX_AXES) counter = 0;
}

#define _LF_K1  150.0
#define _LF_K2  1000.0

float MotionControl::lowpassfilter(int MotorNo,float Value)
{
  return Value;
  float curVal = Value;
  float LPF;

  LPF = preVal_filter[MotorNo] * (_LF_K2 - _LF_K1) / _LF_K2  + curVal * _LF_K1;
  preVal_filter[MotorNo] = LPF;
  return (float)(LPF / _LF_K2);
}

#define _LF2_K1  400
#define _LF2_K2  1000
float MotionControl::lowpassfilter2(int MotorNo,float Value)
{
  return Value;
  float curVal = Value;
  float LPF;

  LPF = preVal_filter2[MotorNo] * (_LF2_K2 - _LF2_K1) / _LF2_K2  + curVal * _LF2_K1;
  preVal_filter2[MotorNo] = LPF;
  return (float)(LPF / _LF2_K2);

  /*
  unsigned long curVal = (unsigned long)(Value * 1000.0);
  unsigned long LPF;

  LPF = preVal_filter2[MotorNo] * (_LF2_K2 - _LF2_K1) / _LF2_K2  + curVal * _LF2_K1;
  preVal_filter2[MotorNo] = LPF;
  return (float)(LPF / _LF2_K2) / 1000.0;
  */
}

bool MotionControl::PowerSaveProcess()
{
  if(m_bPowerSaveMove == false && ++m_TimerPowerSave > 600){ // 1sec동안 3000cycle이므로 3000/10 = 300(1초) * 4초 = 300
      m_bPowerSaveMove = true;
      EnablePIDControl(false);
      return true;
    }
}

void MotionControl::ResetPowerSave()
{
  m_TimerPowerSave = 0;
}
