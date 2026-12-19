/*
Arduino Library for Motion control 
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

#ifndef MotionControl_h
#define MotionControl_h   

#ifndef _GLOBAL_H
  #include "global.h"
#endif

#ifdef _SABERTOOTH_2_32
  #include <USBSabertooth.h>
#else
  #include <Sabertooth.h>
#endif

class MotionControl
{
public:
  // Rising and falling control forces differ, so separate tuning values are needed
  #define _PID_UP_P 3 //2
  #define _PID_UP_I 0.18  //0.05
  #define _PID_UP_D 0 

  #define _PID_DOWN_P 3 //2
  #define _PID_DOWN_I 0.18  //0.05
  #define _PID_DOWN_D 0

  #define _INPOSITION_RANGE 20  //Consider the move complete when within 20 of the target position

  #define _MAX_POWER_LIMIT  60 //Limit the output according to the load of the mechanism. Too high an output can bring the driver down

#if defined(ARDUINO_ARCH_SAMD) 
  #define _ENCODER_RESOULTION 4095  //1023  //
#else
  #define _ENCODER_RESOULTION 1023
#endif

  struct _PID_STRUCT{
    float P,I,D;
    float Error,LastError;
    float ErrorSum;
    float Initial;   // Idle Position
    float Current;   // Logical Target position
    float Target;    // Physical Target Position
    float Encoder;   // Physical Current Position
    float prevEncoder;//Previous encoder position
    bool  bOverloadCheck;//Overload detected, start checking
    float Output;    // Actual motor output value
    int   DeadZone; // Dead Zone
    int   DeadZoneScale;
    float Max,Min;   // Maximum/minimum motor output value
    bool  bRun;      // Run PID (bRun becomes False if an error occurs)
    unsigned int TrackingTime; // Error if the encoder does not change for 2 seconds while there is a target position error
  };

  struct _AXIS_CONFIG{
    float LimitMin;        // Software -limit
    float LimitMax;        // Software +limit
    int EncoderDirection;   // 1: forward, 0: reverse
    int MotorDirection;     // 1: forward, 0: reverse
  };

  struct _AXIS_TRAPEZOID_MOVE{
    int nStep;              // Motion sequence step number
    float TargetPosition;  // Target position
    float Speed;           // Instantaneous move value at constant velocity
    float Accel;           // Instantaneous move value during acceleration/deceleration
    float Distance;        // Move distance (signed)
    float DecelPosition;   // Deceleration start position
    float MovingFactor;    // Current instantaneous acceleration/deceleration value
    int MovingDirection;    // Move direction 1:Plus , -1:Minus
    bool bRun;              // Start move
    bool bError;            // Error
    unsigned long TimeStamp;// Processing time
  };

	MotionControl();
	void Initialize();
  void ADCBooster();
  void SetErrorEventHandler(void(*func)(int));
  void SetError(int nErrorNumber);
  void EnablePIDControl(bool bEnable);
	void MotionClear(int Axis);
	void MotionStop(int Axis);
	bool StartMove(int Axis,float Position,float Speed,float Accel);
	bool isAxisBusy(int Axis);
	bool isMotionError(int Axis);
  void ClearError(int Axis);
	void MotionProcess();
  void EncoderProcess();
  void PIDControlProcess();
  void MotorOutput();
  float GetEncoderPosition(int Axis);
  float GetPosition(int Axis);
  int NormalizeMotorPower(int AxisNo);
  void SetTargetPosition(int AxisNo,float Position);
  float lowpassfilter(int MotorNo,float Value);
  float lowpassfilter2(int MotorNo,float Value);
  bool PowerSaveProcess();
  void ResetPowerSave();

#ifdef _SABERTOOTH_2_32
  USBSabertoothSerial C; // Use the Arduino TX pin. It connects to S1.
  USBSabertooth m_ST(C, 128); // The USB Sabertooth is on address 128 (unless you've changed it with DEScribe).
  USBSabertooth m_ST2(C, 129); // The USB Sabertooth is on address 128 (unless you've changed it with DEScribe).
  USBSabertooth m_ST3(C, 130); // The USB Sabertooth is on address 128 (unless you've changed it with DEScribe).
#else
  Sabertooth *m_pST;
  Sabertooth *m_pST2;
  Sabertooth *m_pST3;
#endif

  bool m_bManualMode;
  bool m_bEnablePIDControl;
  int  m_nErrorNumber;
  float m_AnalogValue[_MAX_AXES];
  int m_EncoderErrorCount[_MAX_AXES];
  bool m_bMotorInitializeDone[_MAX_AXES];
  unsigned long m_SamplingTimer,m_SamplingErrorTime;
  unsigned long m_EncoderCheckTimer;//Encoder check period timer
  float m_PID_DT_Correction;
  float m_OutputRatio;
  
  _PID_STRUCT           m_PID[_MAX_AXES];
  _AXIS_CONFIG          m_AxesConfig[_MAX_AXES];
  _AXIS_TRAPEZOID_MOVE  m_AxesMove[_MAX_AXES];
  
  float preVal_filter[_MAX_AXES];
  float preVal_filter2[_MAX_AXES];

  float m_JogSpeed;

  int Index;
  float m_PID_UP_P[_MAX_AXES];
  float m_PID_UP_I[_MAX_AXES];//Positioning time
  float m_PID_UP_D[_MAX_AXES];//Responsiveness
  
  float m_PID_DOWN_P[_MAX_AXES];
  float m_PID_DOWN_I[_MAX_AXES];//Positioning time
  float m_PID_DOWN_D[_MAX_AXES];//Responsiveness

  float m_MaxPowerLimit[_MAX_AXES];

  // Stop motor control if there is no operation for 30 seconds or more. Start motor control when a difference arises between the target position and the encoder position.
  unsigned long m_TimerPowerSave;
  bool m_bPowerSaveMove;

private:
  float m_PID_DT;//Control period
  void (*m_pFuncErrorEventHandler)(int);

};

#endif
