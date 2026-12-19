#ifndef _GLOBAL_H
#define _GLOBAL_H

//#define _VMAXX3
#define _EMAXX3

#ifdef _VMAXX3
//#define _PROTOTYPE_VERSION

#define _FIRMWARE_VERSION_MAIN  100
#define _FIRMWARE_VERSION_SUB   05
#define _FIRMWARE_VERSION       (_FIRMWARE_VERSION_MAIN  + _FIRMWARE_VERSION_SUB)

#else //_EMAXX3

#define _FIRMWARE_VERSION_MAIN  1000
#define _FIRMWARE_VERSION_SUB   05
#define _FIRMWARE_VERSION       (_FIRMWARE_VERSION_MAIN  + _FIRMWARE_VERSION_SUB)

#endif


//#define _CPU_SAM
#define _CPU_SAMD

//#define _SABERTOOTH_2_32    //if not define, Sabertooth2X25 packet mode
//#define _SERIAL_DEBUG
#ifdef _EMAXX3
  #define _MAX_AXES  4  // 4 axes with FAN added
#else
  #define _MAX_AXES  3
#endif

//#ifndef _VARIANT_ARDUINO_ZERO_
//  #define SerialUSB Serial
//#endif

//#define _USE_FIXED_POINT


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

#define _BEEP_INTRO   1000
#define _BEEP_SETUP   500
#define _BEEP_CLICK   100
#define _BEEP_ERROR   100

#define _HARDWARE_AXIS_LIMIT_MINUS  10
#define _HARDWARE_AXIS_LIMIT_PLUS   500

//#define _USE_IOBUFFER
#ifdef _USE_IOBUFFER
  #define SetBuzzer(Duration)  bBuzzerOn = true;BuzzerDuration = Duration;
  #define SetAutoLamp(Value)    SetDigitalOutput(_IO_AUTO_LAMP,Value)
  #define SetRunLamp(Value)     SetDigitalOutput(_IO_RUN_LAMP,Value)
  #define SetErrorLamp(Value)   SetDigitalOutput(_IO_ERROR_LAMP,Value)
  
  #define GetModeSwitch()     GetDigitalInput(_IO_MODE_SW)
  #define GetStartSwitch()    GetDigitalInput(_IO_START_SW)
  #define GetStopSwitch()     GetDigitalInput(_IO_STOP_SW)
  #define GetJogUpSwitch()    GetDigitalInput(_IO_JOG_UP_SW)
  #define GetJogDownSwitch()  GetDigitalInput(_IO_JOG_DOWN_SW)
  #define GetEnterSwitch()    GetDigitalInput(_IO_ENTER_SW)
  #define GetESCSwitch()      GetDigitalInput(_IO_ESC_SW)
#else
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
#endif

#define _TimerReset(ReferenceTime)  ReferenceTime = millis()
#define _GetTimer(ReferenceTime)  (unsigned long)(millis() - (unsigned long)ReferenceTime)
#define _TimerReset_us(ReferenceTime)  ReferenceTime = micros()
#define _GetTimer_us(ReferenceTime)  (unsigned long)(micros() - (unsigned long)ReferenceTime)
/*
// How to use
case 0:
  _TimerReset(ReferenceTime);
  break;
case 1:
  if(_GetTimer(ReferenceTime) < 1000) return;
  break;
*/

#include "Motion.h"
#include "IO.h"

extern MotionControl  gMotion;
extern IO             gIO;

float ScaleMap(float Value,float SourceMin,float SourceMax,float TargetMin,float TargetMax);
int _gStringToInteger(byte *pString);
int _gStringToIntegerWithLength(byte *String,int Length);
int _gCharToDigit(byte  ch);
int _gHexToInteger(byte *String);
int _gHexToIntegerWithLength(byte *String,int Length);

#endif

// Update History
// 2020/03/06  Rev100, 05 ; Changed encoder error handling to cover axes 0-3 only (EMAXX3 has 4 axes, so checking the 4th-axis encoder caused errors due to noise
