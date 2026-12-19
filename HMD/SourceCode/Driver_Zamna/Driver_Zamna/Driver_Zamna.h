// Driver_Zamna.h : main header file for the Driver_Zamna DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CDriver_ZamnaApp
// See Driver_Zamna.cpp for the implementation of this class
//

class CDriver_ZamnaApp : public CWinApp
{
public:
	CDriver_ZamnaApp();

// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	DECLARE_MESSAGE_MAP()
	
};
