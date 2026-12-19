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

  m_PID_DT    = 0.01;//0.01  control period

  m_bManualMode = false;
  m_bEnablePIDControl = false;
  m_pFuncErrorEventHandler = NULL;
  m_nErrorNumber = 0;
  
  m_bPowerSaveMove = false;
  m_TimerPowerSave = 0;
  m_EncoderCheckTimer = 0;
  
	for(Index = 0;Index < _MAX_AXES;Index++){
    m_PID_UP_P[Index] = _PID_UP_P;
    m_PID_UP_I[Index] = _PID_UP_I;// Positioning time
    m_PID_UP_D[Index] = _PID_UP_D;// Responsiveness
  
    m_PID_DOWN_P[Index] = _PID_DOWN_P;
    m_PID_DOWN_I[Index] = _PID_DOWN_I;// Positioning time
    m_PID_DOWN_D[Index] = _PID_DOWN_D;// Responsiveness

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
    m_PID[Index].Initial = 94;//Motor standby position  angle basis: 60 deg (-10 to 145 deg), motor control basis: 94 (0 to 255)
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
    // When the potentiometer is first installed, set the axis to 90 degrees at a 5V reference, then adjust the potentiometer position to 1.25V for the forward direction and 3.75V for the reverse direction.
    m_AxesConfig[Index].LimitMin = 70;
    m_AxesConfig[Index].LimitMax = 604;//At the same value it rises somewhat higher than the new model, so apply a stricter height limit.
  #else
    // When the potentiometer is first installed, set the axis to 90 degrees at a 5V reference, then adjust the potentiometer position to 1.25V for the forward direction and 3.75V for the reverse direction.
    m_AxesConfig[Index].LimitMin = 70;//28.44;//  deg:360 deg = x : 1024 , x = 28.44, since the potentiometer rotates up to 360 degrees
    m_AxesConfig[Index].LimitMax = 701;//412,444;//145 deg:360 deg = x : 1024 , x = 412.444
  #endif
#else
    //Motion angle range 50 deg to 130 deg  ->(converted to 1024 range) 284 to 739
    m_AxesConfig[Index].LimitMin = 284;
    m_AxesConfig[Index].LimitMax = 1000;
    
#endif

    m_AxesConfig[Index].EncoderDirection = 1;//Forward direction
    m_AxesConfig[Index].MotorDirection = 1;//Forward direction
    
    m_bMotorInitializeDone[Index] = false;

    m_JogSpeed = 5;
  }

#ifdef _VMAXX3

#ifdef _PROTOTYPE_VERSION  
  m_AxesConfig[0].EncoderDirection = 0;//Reverse direction
  m_AxesConfig[2].EncoderDirection = 0;//Reverse direction
  m_AxesConfig[2].MotorDirection = 0;//Reverse direction
#else
  m_AxesConfig[0].EncoderDirection = 0;//Reverse direction
  m_AxesConfig[2].EncoderDirection = 0;//Reverse direction
  m_AxesConfig[0].MotorDirection = 0;//Reverse direction
  m_AxesConfig[1].MotorDirection = 0;//Reverse direction
  m_AxesConfig[2].MotorDirection = 0;//Reverse direction
#endif
  m_pST->setRamping(4);
  m_pST2->setRamping(4);
  
#else //_EMAXX3
  m_AxesConfig[0].MotorDirection = 0;//Reverse direction
  m_AxesConfig[1].MotorDirection = 0;//Reverse direction
  m_AxesConfig[2].MotorDirection = 0;//Reverse direction

  m_PID[0].DeadZone  = 12;//10% of 128;
  m_PID[1].DeadZone  = 12;//10% of 128
  m_PID[2].DeadZone  = 12;

  m_PID[0].DeadZoneScale = 90;//90%
  m_PID[1].DeadZoneScale = 90;
  m_PID[2].DeadZoneScale = 90;

  m_pST->setRamping(4);
  m_pST2->setRamping(4);
#endif
  
  ADCBooster();
  
  EncoderProcess();
  PIDControlProcess();

  _TimerReset_us(m_SamplingTimer);
}

void MotionControl::ADCBooster()
{
  //Routine to speed up analogRead, which is slow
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
  m_PID[3].bRun = false;//The FAN is not PID controlled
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
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].MovingFactor);
        m_AxesMove[Index].MovingFactor += m_AxesMove[Index].Accel;
        //If the maximum speed has been reached or half of the travel distance has been passed
        if(m_AxesMove[Index].Speed < m_AxesMove[Index].MovingFactor){
          m_AxesMove[Index].DecelPosition = m_AxesMove[Index].TargetPosition - (m_PID[Index].Current - (m_AxesMove[Index].TargetPosition - m_AxesMove[Index].Distance)); 
          m_AxesMove[Index].nStep++;
        }else{
          if((m_AxesMove[Index].TargetPosition - m_AxesMove[Index].Distance / 2) < m_PID[Index].Current){
            //it must decelerate from the current acceleration state
            m_AxesMove[Index].nStep = 3;
            continue;
          }
        }
        continue;
      // +constant moving
      case 2:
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
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].MovingFactor);
        m_AxesMove[Index].MovingFactor -= m_AxesMove[Index].Accel;
        //If the target position has been reached or the speed is 0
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
          if(abs(Error) < _INPOSITION_RANGE){//When approaching the target position
            m_AxesMove[Index].bRun = false;
            m_AxesMove[Index].nStep = 0;
          }else{
            /*Error = m_PID[Index].Error;
            if(abs(Error) > 200){//if the difference between the current position and the control position is 100 or more and PID control is not working
              m_AxesMove[Index].bError = true;
              m_AxesMove[Index].bRun = false;
              m_AxesMove[Index].nStep = 0;
            }*/
          }
        }
        continue;

      //-Acceleration start
      case 5:
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].MovingFactor);
        m_AxesMove[Index].MovingFactor += m_AxesMove[Index].Accel;
        //If the maximum speed has been reached or half of the travel distance has been passed 
        if(m_AxesMove[Index].Speed > m_AxesMove[Index].MovingFactor){
          m_AxesMove[Index].DecelPosition = m_AxesMove[Index].TargetPosition + ((m_AxesMove[Index].TargetPosition - m_AxesMove[Index].Distance) - m_PID[Index].Current); 
          m_AxesMove[Index].nStep++;
        }else{
          if((m_AxesMove[Index].TargetPosition - m_AxesMove[Index].Distance / 2) > m_PID[Index].Current){
            //it must decelerate from the current acceleration state
            m_AxesMove[Index].nStep = 7;
            continue;
          }
        }
        continue;
      // -constant moving
      case 6:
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
        if(m_AxesMove[Index].bRun == false){
          m_AxesMove[Index].nStep = 0;
          continue;
        }
        SetTargetPosition(Index,m_PID[Index].Current + m_AxesMove[Index].MovingFactor);
        m_AxesMove[Index].MovingFactor -= m_AxesMove[Index].Accel;
        //If the target position has been reached or the speed is 0
        if(m_AxesMove[Index].MovingFactor > 0 
          ||  m_AxesMove[Index].TargetPosition > m_PID[Index].Current){
          SetTargetPosition(Index,m_AxesMove[Index].TargetPosition);
          m_AxesMove[Index].bRun = false;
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
          if(abs(Error) < _INPOSITION_RANGE){//When approaching the target position
            m_AxesMove[Index].bRun = false;
            m_AxesMove[Index].nStep = 0;
          }else{
            /*Error = m_PID[Index].Error;
            if(abs(Error) > 200){//if the difference between the current position and the control position is 100 or more and PID control is not working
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
    for(Index = 0;Index < 3;Index++){//If _MAX_AXES is 4, there is no encoder for the FAN, so errors may occur due to noise.
      if(m_AnalogValue[Index] < 40 || m_AnalogValue[Index] > 4055){ // If the encoder connection is lost.
        m_PID[Index].Output = 0;
        if(++m_EncoderErrorCount[Index] > 100){//If lost for 5 msec or more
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
    for(Index = 0;Index < 3;Index++){ //If _MAX_AXES is 4, there is no encoder for the FAN, so errors may occur due to noise.
      if(m_AnalogValue[Index] < 10 || m_AnalogValue[Index] > 1010){ // If the encoder connection is lost.
        m_PID[Index].Output = 0;
        if(++m_EncoderErrorCount[Index] > 100){//If lost for 5 msec or more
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
  //#else
}

void MotionControl::PIDControlProcess()
{
  if(m_bEnablePIDControl == true){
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

        // If the encoder does not change for 2 seconds while a robot target position error exists, stop all axes and handle the error
#ifndef _DO_OPERATION
        if(++m_EncoderCheckTimer >= 20){//0.5msec(tick) * 100 = 50msec period
          m_EncoderCheckTimer = 0;
          if(fabs(m_PID[Index].Encoder - m_PID[Index].prevEncoder) < 3){
            /*
            if((m_PID[Index].bOverloadCheck && fabs(m_PID[Index].Error) > 10) || fabs(m_PID[Index].Error) > 15){
              m_PID[Index].bOverloadCheck = true;
              if(++m_PID[Index].TrackingTime > 100){//changed from 50 to 100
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
              if(++m_PID[Index].TrackingTime > 30){//Changed from 50 to 100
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
        m_PID[Index].ErrorSum += (m_PID[Index].Error * m_PID_DT_Correction);
        if(m_PID[Index].ErrorSum < -50) m_PID[Index].ErrorSum = -50;
        else if(m_PID[Index].ErrorSum > 50) m_PID[Index].ErrorSum = 50;
        m_PID[Index].Output = (m_PID[Index].P * m_PID[Index].Error) + (m_PID[Index].I * m_PID[Index].ErrorSum) + (m_PID[Index].D * (m_PID[Index].Error - m_PID[Index].LastError) / m_PID_DT_Correction);
        if(m_PID[Index].Output > m_PID[Index].Max) m_PID[Index].Output = m_PID[Index].Max;
        else if(m_PID[Index].Output < m_PID[Index].Min) m_PID[Index].Output = m_PID[Index].Min;
        m_PID[Index].LastError = m_PID[Index].Error;
      }else{
        m_PID[Index].Output = m_PID[Index].Target;
      }
    }
  }
  // Compensate when the sampling time varies for DT.
  // To fix the jumping problem, limit the output when the acceleration derived from the change between the previous and current position exceeds a specified value.
  //  - Acceleration is calculated from 3 points, so the first 2 points may be delayed.
  // Compensation is needed because circular rotation produces different travel distances depending on position in linear motion.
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

  //Going down, the force must be weakened because of the weight load,
  // Motor DeadZone cutting
  // Without DEADZONE handling, the motor jerks at low-speed movement
#ifdef _EMAXX3
#endif
  
  if(m_AxesConfig[AxisNo].MotorDirection == 0)  Output = -Output;

  if(Output > _OUTPUT_MIN_VALUE) Output = _OUTPUT_MIN_VALUE;
  else if(Output < -_OUTPUT_MIN_VALUE) Output = -_OUTPUT_MIN_VALUE;

  // Limit the output according to the mechanism load. If the output is too high, the driver shuts down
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
  m_PID[AxisNo].Target = Position;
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
  //If serial transmit data piles up, real-time motor PID control fails, so when the motor output value equals the previous data it must not be sent, to avoid filling the transmit buffer.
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
  if(m_bPowerSaveMove == false && ++m_TimerPowerSave > 600){ // 3000 cycles per 1 sec, so 3000/10 = 300 (1 sec) * 4 sec = 300
      m_bPowerSaveMove = true;
      EnablePIDControl(false);
      return true;
    }
}

void MotionControl::ResetPowerSave()
{
  m_TimerPowerSave = 0;
}
