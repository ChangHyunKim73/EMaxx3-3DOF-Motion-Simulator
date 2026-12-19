#ifndef __GLOBAL_H
#define __GLOBAL_H


#define BUILD_NUMBER_COUNTER	234
#define BUILD_NUMBER_SUB		0
#define BUILD_NUMBER	(BUILD_NUMBER_SUB + BUILD_NUMBER_COUNTER)

//#pragma comment( lib , "Script/Lua/lib/lua5.1.lib")

#ifdef _WIN64
#pragma comment( lib , "../x64/Debug/Driver_Zamna.lib")
#else
#pragma comment( lib , "../Debug/Driver_Zamna.lib")
#endif

#include "define.h"
//#include "Script/Script.h"
#include "mscontrol/mscontrols.h"

#include "ZamnaDashBoard.h"
//#include "language.h"
#include "ini.h"
#include "Driver_Zamna.h"

extern CZamnaDashBoardApp			theApp;
extern CMSMsgBoxDialog				gMsgBox;
//extern CLanguage					gLang;
extern CINI							gINI;
//extern CDeviceData					gDevice;
//extern CMSHistory					gHistory;
//extern CCScript						gScript[];
extern CDriver_Zamna				gDriver_Zamna;

extern HWND							ghWnd_DoEvents;
extern TCHAR						gWorkingDirectory[];

#define _TimerReset(ReferenceTime)	ReferenceTime = GetTickCount()
#define _GetTimer(ReferenceTime)	(unsigned long)(GetTickCount() - (unsigned long)ReferenceTime)
/*
// 사용방법
case 0:
	_TimerReset(ReferenceTime);
	break;
case 1:
	if(_GetTimer(ReferenceTime) < 1000) return;
	break;
*/

void DoEvents(long dWellTime = 0,long iSleep = 1);
unsigned long Clock();
bool CreateDirectorys(CString path);
void DeleteDirectorys(CString dir);
int GetNumberOfProcessors(void);
void SetArrangeAppDirectory(void);
bool IsCursorInWindow(CWnd *pWnd);

#endif