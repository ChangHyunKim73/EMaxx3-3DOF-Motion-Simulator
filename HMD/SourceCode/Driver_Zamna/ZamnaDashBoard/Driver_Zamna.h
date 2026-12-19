#pragma once

class CDriver_Zamna
{
public:
	CDriver_Zamna();
	~CDriver_Zamna();

	bool LoadDriver();
	void CloseDriver();

	void SetGyroScaleRange(int RangeNo);
	void SetAccelerationScaleRange(int RangeNo);
	void SetDebugWindow(HWND hWnd);
	void GetIMU_9DOFRawData(INT16* pData);
	void GetIMU_9DOFData(double* pData);
	void GetIMU_RollPitchYaw(double *pData);
	int DoInterface(int Command, INT16 *para1_16 = 0, INT16 *para2_16 = 0, double *para1_double = 0, double *para2_double = 0);

	HINSTANCE m_hInstance;
	//void *HmdDriverFactory(const char *pInterfaceName, int *pReturnCode);
	void(*_SetGyroScaleRange)(int RangeNo);
	void(*_SetAccelerationScaleRange)(int RangeNo);
	void(*_SetDebugWindow)(HWND hWnd);
	void(*_GetIMU_9DOFRawData)(INT16* pData);
	void(*_GetIMU_9DOFData)(double* pData);
	void(*_GetIMU_RollPitchYaw)(double *pData);
	int(*_DoInterface)(int Command, INT16 *para1_16, INT16 *para2_16, double *para1_double, double *para2_double);
};

