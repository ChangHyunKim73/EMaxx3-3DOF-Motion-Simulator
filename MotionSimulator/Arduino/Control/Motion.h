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
  // 상승과 하강의 제어힘이 다르므로 다른 튜닝값을 가져야 한다.
  #define _PID_UP_P 3 //2
  #define _PID_UP_I 0.18  //0.05
  #define _PID_UP_D 0 

  #define _PID_DOWN_P 3 //2
  #define _PID_DOWN_I 0.18  //0.05
  #define _PID_DOWN_D 0

  #define _INPOSITION_RANGE 20  //목표위치와 20이하로 접급하면 이동완료한것으로 간주

  #define _MAX_POWER_LIMIT  60 //기구물의 하중에 따라 출력제한을 건다. 출력이 너무 높을 경우 드라이버가 다운

#if defined(ARDUINO_ARCH_SAMD) 
  #define _ENCODER_RESOULTION 4095  //1023  //
#else
  #define _ENCODER_RESOULTION 1023
#endif

  struct _PID_STRUCT{
    float P,I,D;
    float Error,LastError;
    float ErrorSum;
    float Initial;   // 대기위치 (Idle Position)
    float Current;   // 논리적 목표위치 (Logical Target position)
    float Target;    // 물리적 목표위치 (Physical Target Position)
    float Encoder;   // 물리적 현재위치 (Physical Current Position)
    float prevEncoder;//이전 엔코더위치
    bool  bOverloadCheck;//overload인식되어 검사시작
    float Output;    // 모터 실출력값
    int   DeadZone; // Dead Zone
    int   DeadZoneScale;
    float Max,Min;   // 모터출력값의 최대/최소
    bool  bRun;      // PID 실행 (만약 에러 발생시 bRun이 False된다.)
    unsigned int TrackingTime; // 목표위치의 오차가 발생할 때 2초간 엔코더의 변화가 발생되지 않을 때 에러발생
  };

  struct _AXIS_CONFIG{
    float LimitMin;        // 소프트웨어 -리미트
    float LimitMax;        // 소프트웨어 +리미트
    int EncoderDirection;   // 1:정방향 , 0:역방향
    int MotorDirection;     // 1:정방향 , 0:역방향
  };

  struct _AXIS_TRAPEZOID_MOVE{
    int nStep;              // 모션 시퀜스 스텝번호
    float TargetPosition;  // 목표위치
    float Speed;           // 등속 시 순간 이동값
    float Accel;           // 가감속 시 순간이동값
    float Distance;        // 이동거리(부호포함)
    float DecelPosition;   // 감속시작위치
    float MovingFactor;    // 가감속 현재순간값
    int MovingDirection;    // 이동방향 1:Plus , -1:Minus
    bool bRun;              // 이동시작
    bool bError;            // 에러
    unsigned long TimeStamp;// 처리시간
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
  unsigned long m_EncoderCheckTimer;//엔코더 체크주기타이머
  float m_PID_DT_Correction;
  float m_OutputRatio;
  
  _PID_STRUCT           m_PID[_MAX_AXES];
  _AXIS_CONFIG          m_AxesConfig[_MAX_AXES];
  _AXIS_TRAPEZOID_MOVE  m_AxesMove[_MAX_AXES];
  
  float preVal_filter[_MAX_AXES];
  float preVal_filter2[_MAX_AXES];
  //unsigned long preVal_filter2[_MAX_AXES];

  float m_JogSpeed;

  int Index;
  float m_PID_UP_P[_MAX_AXES];
  float m_PID_UP_I[_MAX_AXES];//위치결정시간
  float m_PID_UP_D[_MAX_AXES];//응답성
  
  float m_PID_DOWN_P[_MAX_AXES];
  float m_PID_DOWN_I[_MAX_AXES];//위치결정시간
  float m_PID_DOWN_D[_MAX_AXES];//응답성

  float m_MaxPowerLimit[_MAX_AXES];

  // 30초이상 동작하지 않을 경우 모터제어를 정지한다. 목표위치와 엔코더위치가 차이가 발생될 때 모터제어를 시작한다.
  unsigned long m_TimerPowerSave;
  bool m_bPowerSaveMove;

private:
  float m_PID_DT;//제어주기
  void (*m_pFuncErrorEventHandler)(int);

};

#endif
