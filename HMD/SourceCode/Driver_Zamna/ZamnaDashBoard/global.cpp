#include "stdafx.h"
#include "ZamnaDashBoard.h"
#include <stdlib.h>

CZamnaDashBoardApp			theApp;
CMSMsgBoxDialog				gMsgBox;
CINI						gINI;
//CDeviceData					gDevice;
CDriver_Zamna				gDriver_Zamna;

//CMSHistory					gHistory;
HWND						ghWnd_DoEvents;

TCHAR						gWorkingDirectory[MAX_PATH];

//long gClockCounter = 0;

void DoEvents(long dWellTime,long iSleep)
{
	static bool bEntry = false;
	if(bEntry == false){
		bEntry = true;
		MSG Msg;
		long dTime = dWellTime + clock();
		do{
			if(PeekMessage(&Msg, 0, 0, 0, PM_REMOVE)){
				if(!ghWnd_DoEvents || (Msg.hwnd == ghWnd_DoEvents) || ghWnd_DoEvents == GetParent(Msg.hwnd)){
					TranslateMessage(&Msg);
					DispatchMessage(&Msg);
				}
			}
			if(iSleep >= 0) Sleep(iSleep);
		}while(dTime > clock());
		bEntry = false;
	}
}


unsigned long Clock()
{
	return (unsigned long)clock();
}

#include <shlwapi.h>
#pragma comment(lib, "shlwapi")  

bool CreateDirectorys(CString path)
{
	WCHAR szPathBuffer[MAX_PATH];	
	UINT len = _tcslen(path);
	for(UINT i = 0; i < len; i++){
		//szPathBuffer[i] = *(path + i);
		szPathBuffer[i] = path[i];
		if(szPathBuffer[i] == TEXT('\\') || szPathBuffer[i] == TEXT('/')){
			szPathBuffer[i + 1] = NULL;
			if(!PathFileExists(szPathBuffer)){
				if(!CreateDirectory(szPathBuffer, NULL)){
					if(GetLastError() != ERROR_ALREADY_EXISTS) return false;
				}
			}
		}
	}
	return true;
}

void DeleteDirectorys(CString dir)
{
	CWaitCursor cur;
	if(dir == _T("")) return;
	BOOL bRval = FALSE;
	CString szNextDirPath = _T("");
	CString szRoot = _T("");
	CFileFind find;
	bRval = find.FindFile(dir);
	
	if(bRval == FALSE) return;
	while(bRval){
		bRval = find.FindNextFile();
		if(find.IsDots() == TRUE) continue;
		if(find.IsDirectory()){
			szNextDirPath.Format(_T("%s\\*.*"), find.GetFilePath());
			DeleteDirectorys(szNextDirPath);
		}else{
			::DeleteFile(find.GetFilePath());
		}
	}
	szRoot = find.GetRoot();
	find.Close();
	Sleep(1);
	RemoveDirectory(szRoot);
}

int GetNumberOfProcessors(void)
{
	SYSTEM_INFO sysinfo;
	GetSystemInfo( &sysinfo );
	if(sysinfo.dwNumberOfProcessors < 1) sysinfo.dwNumberOfProcessors = 1;
	return sysinfo.dwNumberOfProcessors;
}

void SetArrangeAppDirectory(void)
{
	WCHAR AppPath[MAX_PATH], sPath[MAX_PATH], sDrv[8], sFile[MAX_PATH], sExt[128];
	//CString curPath;
	GetModuleFileName(NULL, AppPath, sizeof(AppPath));
	_wsplitpath_s(AppPath, sDrv, 8, sPath, MAX_PATH, sFile, MAX_PATH, sExt, 128);
	//curPath.Format(_T("%s%s"), sDrv, sPath);
	swprintf_s(gWorkingDirectory, MAX_PATH, _T("%s%s"), sDrv, sPath);
	SetCurrentDirectory(gWorkingDirectory);
	GetCurrentDirectory(MAX_PATH, gWorkingDirectory);
}

bool IsCursorInWindow(CWnd *pWnd)
{
	CRect rect;
	CPoint pnt;
	GetCursorPos(&pnt);
	pWnd->GetWindowRect(rect);
	return rect.PtInRect(pnt) ? true : false;
}