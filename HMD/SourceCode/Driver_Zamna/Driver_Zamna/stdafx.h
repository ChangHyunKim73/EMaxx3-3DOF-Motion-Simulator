// stdafx.h : include file for standard system include files,
// or project specific include files that are used frequently, but
// are changed infrequently

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // Exclude rarely-used stuff from Windows headers
#endif

#include "targetver.h"

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // some CString constructors will be explicit

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>         // MFC OLE classes
#include <afxodlgs.h>       // MFC OLE dialog classes
#include <afxdisp.h>        // MFC Automation classes
#endif // _AFX_NO_OLE_SUPPORT

#ifndef _AFX_NO_DB_SUPPORT
#include <afxdb.h>                      // MFC ODBC database classes
#endif // _AFX_NO_DB_SUPPORT

#ifndef _AFX_NO_DAO_SUPPORT
#include <afxdao.h>                     // MFC DAO database classes
#endif // _AFX_NO_DAO_SUPPORT

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // MFC support for Internet Explorer 4 Common Controls
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>                     // MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxsock.h>            // MFC socket extensions
#include <afxcontrolbars.h>

#define _TimerReset(ReferenceTime)	ReferenceTime = GetTickCount()
#define _GetTimer(ReferenceTime)	(unsigned long)(GetTickCount() - (unsigned long)ReferenceTime)
/*
// Usage
case 0:
_TimerReset(ReferenceTime);
break;
case 1:
if(_GetTimer(ReferenceTime) < 1000) return;
break;
*/

#include "HMDInterface.h"
#include "DlgDebug.h"
#include "DebugThread.h"

bool _trace(WCHAR *format, ...);

extern CHMDInterface gHMDInterface;
extern CDebugThread *gpDebugThread;
extern CDlgDebug *gpDlgDebug;

#pragma comment( lib, "winmm.lib" )

