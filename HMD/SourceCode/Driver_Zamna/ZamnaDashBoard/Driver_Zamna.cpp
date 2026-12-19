#include "stdafx.h"
#include "Driver_Zamna.h"

CDriver_Zamna::CDriver_Zamna()
{
	m_hInstance = NULL;
	LoadDriver();
}

CDriver_Zamna::~CDriver_Zamna()
{
	CloseDriver();
}

bool CDriver_Zamna::LoadDriver()
{
#ifdef _WIN64
	m_hInstance = LoadLibrary(_T("C:/Program Files (x86)/Steam/steamapps/common/SteamVR/drivers/zamna/bin/win64/driver_zamna.dll"));
#else
	m_hInstance = LoadLibrary(_T("C:/Program Files (x86)/Steam/steamapps/common/SteamVR/drivers/zamna/bin/win32/driver_zamna.dll"));
#endif
	if (m_hInstance == NULL) return false;
	_SetGyroScaleRange = (void(*)(int))GetProcAddress(m_hInstance, "SetGyroScaleRange");
	if (_SetGyroScaleRange == NULL) return false;

	_SetAccelerationScaleRange  = (void(*)(int))GetProcAddress(m_hInstance, "SetAccelerationScaleRange");
	if (_SetAccelerationScaleRange == NULL) return false;

	_SetDebugWindow = (void(*)(HWND))GetProcAddress(m_hInstance, "SetDebugWindow");
	if (_SetDebugWindow == NULL) return false;

	_GetIMU_9DOFRawData = (void(*)(INT16 *))GetProcAddress(m_hInstance, "GetIMU_9DOFRawData");
	if (_GetIMU_9DOFRawData == NULL) return false;

	_GetIMU_9DOFData = (void(*)(double *))GetProcAddress(m_hInstance, "GetIMU_9DOFData");
	if (_GetIMU_9DOFData == NULL) return false;
	
	_GetIMU_RollPitchYaw = (void(*)(double *))GetProcAddress(m_hInstance, "GetIMU_RollPitchYaw");
	if (_GetIMU_RollPitchYaw  == NULL) return false;

	_DoInterface = (int(*)(int, INT16*, INT16*, double *, double *))GetProcAddress(m_hInstance, "DoInterface");
	if (_GetIMU_RollPitchYaw == NULL) return false;
	return true;
}

void CDriver_Zamna::CloseDriver()
{
	if (m_hInstance) {
		FreeLibrary(m_hInstance);
		m_hInstance = NULL;
	}
}

void CDriver_Zamna::SetGyroScaleRange(int RangeNo)
{
	if (_SetGyroScaleRange) _SetGyroScaleRange(RangeNo);
}

void CDriver_Zamna::SetAccelerationScaleRange(int RangeNo)
{
	if (_SetAccelerationScaleRange) _SetAccelerationScaleRange(RangeNo);
}

void CDriver_Zamna::SetDebugWindow(HWND hWnd)
{
	if (_SetDebugWindow) _SetDebugWindow(hWnd);
}

void CDriver_Zamna::GetIMU_9DOFRawData(INT16* pData)
{
	if (_GetIMU_9DOFRawData) _GetIMU_9DOFRawData(pData);
}

void CDriver_Zamna::GetIMU_9DOFData(double* pData)
{
	if (_GetIMU_9DOFRawData) _GetIMU_9DOFData(pData);
}

void CDriver_Zamna::GetIMU_RollPitchYaw(double *pData)
{
	if (_GetIMU_RollPitchYaw) _GetIMU_RollPitchYaw(pData);
}

int CDriver_Zamna::DoInterface(int Command, INT16 *para1_16, INT16 *para2_16, double *para1_double, double *para2_double)
{
	if (_DoInterface) return _DoInterface(Command, para1_16, para2_16, para1_double, para2_double);
	return -1;
}