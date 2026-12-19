#include "stdafx.h"
#include "twowiggledlg.h"

//CDisCraftApp				theApp;
CMSMsgBoxDialog				gMsgBox;
//CLanguage					gLang;
CINI						gINI;
//CDeviceData				gDevice;
//CMSHistory				gHistory;
CSyncSimulator				gSyncSimulator;
CCScript					gScript[10];
CPluginGame					*gGame;
CPluginProjectCars			gGame_ProjectCars;
//CPluginProjectCars_SharedMemory			gGame_ProjectCars;
CPluginDirtRally			gGame_DirtRally;
CPluginAssettoCorsa			gGame_AssettoCorsa;
CPluginNoLimits2			gGame_NoLimits2;
CPluginGridAutoSport		gGame_GridAutoSport;
CPluginIRacing				gGame_IRacing;
CPluginFSX					gGame_FSX;
CPluginDirt2				gGame_Dirt2;
CPluginProjectCars2_SharedMemory			gGame_ProjectCars2;
CPluginrFactor2				gGame_rFactor2;
CPluginGTA5					gGame_GTA5;
CPluginF12015				gGame_F12015;
CPluginDirtRally2			gGame_DirtRally2;
CPluginForzaHorizon4		gGame_ForzaHorizon4;
CPluginKartKraft			gGame_KartKraft;
CPluginSimTools				gGame_SimTools;
CMotionBase					*gMotion;
CArduinoMotionBase			gMotion_Arduino;

HWND						ghWnd_DoEvents = NULL;
CWnd						*gpWndTelemetryLog = NULL;
TCHAR						gWorkingDirectory[MAX_PATH];

double _SIMULATOR_SPEC_ROLL;
double _SIMULATOR_SPEC_PITCH;
double _SIMULATOR_SPEC_HEAVE;

void DoEvents(unsigned long dWellTime,long iSleep)
{
	static bool bEntry = false;
	if(bEntry == false){
		bEntry = true;
		MSG Msg;
		unsigned long dTime;
		_TimerReset(dTime);
		do{
			if(PeekMessage(&Msg, 0, 0, 0, PM_REMOVE)){
				if(!ghWnd_DoEvents || (Msg.hwnd == ghWnd_DoEvents) || ghWnd_DoEvents == GetParent(Msg.hwnd)){
					TranslateMessage(&Msg);
					DispatchMessage(&Msg);
				}
			}
			if(iSleep >= 0) Sleep(iSleep);
		}while(_GetTimer(dTime) < dWellTime);
		bEntry = false;
	}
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

int _gCharToDigit(byte  ch)
{
	int v;
	if (ch >= '0' && ch <= '9') v = ch - '0';
	else if (ch >= 'A' && ch <= 'F') v = ch - 'A' + 10;
	else return -1;
	return v;
}

int _gStringToIntegerWithLength(BYTE *String, int Length)
{
	int IntValue = 0;
	while (Length-- > 0) {
		IntValue *= 10;
		IntValue += _gCharToDigit(*String++);
	}
	return IntValue;
}

int DetectComPorts(int *Ports, int PortSize)
{
	bool bSuccess;
	int pSize = 0;
	HANDLE handle;
	for (UINT i = 1;pSize < PortSize && i < 256; i++)
	{
		CString  sPort;
		sPort.Format(_T("\\\\.\\COM%u"), i);
		bSuccess = false;
		//Try to open the port
		if ((handle = CreateFile(sPort, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr)) == INVALID_HANDLE_VALUE)
		{
			const DWORD dwError = GetLastError();

			//Check to see if the error was because some other app had the port open or a general failure
			if ((dwError == ERROR_ACCESS_DENIED) || (dwError == ERROR_GEN_FAILURE) || (dwError == ERROR_SHARING_VIOLATION) || (dwError == ERROR_SEM_TIMEOUT))
				bSuccess = true;
		}
		else
		{
			//The port was opened successfully
			bSuccess = true;
		}
		if (bSuccess) Ports[pSize++] = i;
		CloseHandle(handle);
	}

	//Return the success indicator
	return pSize;
}