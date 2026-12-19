#ifndef __GLOBAL_H
#define __GLOBAL_H

//#define HARDWARE_NO_EXIST	//하드웨어가 없으면 이부분을 유지한다.

#define BUILD_NUMBER_SUB	1040
#define BUILD_NUMBER_COUNTER	14
#define BUILD_NUMBER	(BUILD_NUMBER_SUB + BUILD_NUMBER_COUNTER)

//#define _HARDWARE_3AXIS_FRONT2AXIS		//3축 앞쪽 2축사용시뮬레이터
#define _HARDWARE_3AXIS_REAR2AXIS			//3축 뒤쪽 2축사용시뮬레이터

#pragma comment( lib , "Script/Lua/lib/lua5.1.lib")
#pragma comment( lib , "winmm.lib")

#include "define.h"
#include "Script/Script.h"
#include "PluginGame.h"
#include "PluginProjectCars.h"
//#include "PluginProjectCars_SharedMemory.h"
#include "PluginDirtRally.h"
#include "PluginAssettoCorsa.h"
#include "PluginNoLimits2.h"
#include "PluginGridAutoSport.h"
#include "PluginIRacing.h"
#include "PluginFSX.h"
#include "PluginDirt2.h"
//#include "PluginProjectCars2.h"
#include "PluginProjectCars2_SharedMemory.h"
#include "PluginrFactor2.h"
#include "PluginGTA5.h"
#include "PluginF12015.h"
#include "PluginDirtRally2.h"
#include "PluginForzaHorizon4.h"
#include "PluginKartKraft.h"
#include "PluginSimTools.h"
#include "MotionBase.h"
#include "ArduinoMotionBase.h"
#include "SyncSimulator.h"

#include "mscontrol/mscontrols.h"

#include "TwoWiggle.h"
//#include "language.h"
#include "ini.h"

extern CTwoWiggleApp				theApp;
extern CMSMsgBoxDialog				gMsgBox;
//extern CLanguage					gLang;
extern CINI							gINI;
//extern CDeviceData				gDevice;
//extern CMSHistory					gHistory;
extern CSyncSimulator				gSyncSimulator;
extern CCScript						gScript[];
extern CPluginGame					*gGame;
extern CPluginProjectCars			gGame_ProjectCars;
//extern CPluginProjectCars_SharedMemory			gGame_ProjectCars;
extern CPluginDirtRally				gGame_DirtRally;
extern CPluginAssettoCorsa			gGame_AssettoCorsa;
extern CPluginNoLimits2				gGame_NoLimits2;
extern CPluginGridAutoSport			gGame_GridAutoSport;
extern CPluginIRacing				gGame_IRacing;
extern CPluginFSX					gGame_FSX;
extern CPluginDirt2					gGame_Dirt2;
//extern CPluginProjectCars2			gGame_ProjectCars2;
extern CPluginProjectCars2_SharedMemory			gGame_ProjectCars2;
extern CPluginrFactor2				gGame_rFactor2;
extern CPluginGTA5					gGame_GTA5;
extern CPluginF12015				gGame_F12015;
extern CPluginDirtRally2			gGame_DirtRally2;
extern CPluginForzaHorizon4			gGame_ForzaHorizon4;
extern CPluginKartKraft				gGame_KartKraft;
extern CPluginSimTools				gGame_SimTools;
extern CMotionBase					*gMotion;
extern CArduinoMotionBase			gMotion_Arduino;

extern HWND							ghWnd_DoEvents;
extern CWnd							*gpWndTelemetryLog;
extern TCHAR						gWorkingDirectory[];

// GetTickCount의 해상도는 10~16msec 이므로 1msec를 사용할 때 clock() 을 사용해야한다.
// 단 49일밖에 사용할 수 없다.
//#define _TimerReset(ReferenceTime)	ReferenceTime = GetTickCount()
//#define _GetTimer(ReferenceTime)	(unsigned long)(GetTickCount() - (unsigned long)ReferenceTime)
#define _TimerReset(ReferenceTime)	ReferenceTime = clock()
#define _GetTimer(ReferenceTime)	(unsigned long)(clock() - (unsigned long)ReferenceTime)

extern double _SIMULATOR_SPEC_ROLL;	//30.0	//30도
extern double _SIMULATOR_SPEC_PITCH;//	18.0	//18도
extern double _SIMULATOR_SPEC_HEAVE;//120mm

/*
// 사용방법
case 0:
	_TimerReset(ReferenceTime);
	break;
case 1:
	if(_GetTimer(ReferenceTime) < 1000) return;
	break;
*/

void DoEvents(unsigned long dWellTime = 0,long iSleep = 1);
bool CreateDirectorys(CString path);
void DeleteDirectorys(CString dir);
int GetNumberOfProcessors(void);
void SetArrangeAppDirectory(void);

int _gCharToDigit(byte  ch);
int _gStringToIntegerWithLength(BYTE *String, int Length);

int DetectComPorts(int *Ports, int PortSize);

#endif

// Update History
// Data			Ver			Ver_sub
// 2020/03/06	1040		14	; 게임시작 및 종료에 대한 이벤트를 발생하여 게임카운팅을 추가
//