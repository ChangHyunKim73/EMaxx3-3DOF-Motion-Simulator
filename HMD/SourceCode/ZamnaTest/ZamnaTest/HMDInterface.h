#pragma once
#include "SerialComm.h"
#include "IMU.h"

//
// HMD Device[USB]<---->[USB]PC[HMDInterface]<---->[IMU]
//

/*
1. Message Format
(중괄호 [ , ]는 각 항목을 구분하기한 용도이니 실제 전송 시에는 메세지에 포함되지 않습니다.)

[STX][COMMAND][DATA][CRC][ETX]
[STX] : Start Flag , Ascii code 0x02
[COMMAND]
1. [10] : Request Sensor Data
2. [11] : Reset Sensor (HMD Centering)
3. [12] : Request Calibration
4. [13] : Request Firmware Version
5. [20] : Starting Bulk Send Sensor Data
6. [21] : Stop Bulk Send Sensor Data
7. [50] : System Reset
8. [51] : Firmware Download Mode
9. [70] : Error
[DATA] 01 : CRC Error
02 : Data Error

[Data] : Data for each command
[CRC] : CRC16 , 2byte [LOW][HIGH]
[ETX] : End Flag , Ascii code 0x03


2. Message Example

1) Request Sensor Data
-> Send Message [STX][10][XXXX][ETX]
<- Receive Message [STX][10][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][XXXX][ETX]
GX    GY    GZ    AX    AY    AZ    MX  MY    MZ
<- Error Receive Message [STX][70][01][XXXX][ETX]

2) Reset Sensor
-> Send Message [STX][11][XXXX][ETX]
<- Receive Message [STX][11][XXXX][ETX]

3) Bulk Send
-> Send Message [STX][20][XXXX][ETX]
<- Receive Message [STX][10][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][XXXX][ETX]    // time stamp : 0 msec
<- Receive Message [STX][10][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][XXXX][ETX]    // time stamp : 1 msec
<- Receive Message [STX][10][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][XXXX][ETX]    // time stamp : 2 msec
<- Receive Message [STX][10][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][XXXX][ETX]    // time stamp : 3 msec
<- Receive Message [STX][10][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][XXXX][ETX]    // time stamp : 4 msec
<- Receive Message [STX][10][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][XXXX][ETX]    // time stamp : 5 msec
<- Receive Message [STX][10][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][FFFF][XXXX][ETX]    // time stamp : 6 msec
-> Send Message [STX][21][XXXX][ETX]
-> Receive Message [STX][21][XXXX][ETX]

4) 나머지 명령들은 추후에 사용할 용도로 예약되었습니다.

Bulk Send명령으로 실시간 센서 데이터를 PC로 보내주실 때 반드시 HMD내에서 1msec의 Sampling 주기를 지켜 측정된 값을 보내주시기 바랍니다.
PC로 보낼때도 마찬가지로 1msec의 주기로 보내지만 약간의 오차는 상관없습니다.

*/

class CHMDInterface :
	public CSerialComm
{
public:
	enum _COMMAND {
		_CMD_NONE,
		_CMD_SENSOR_DATA = 0x10,
		_CMD_RESET_HMD,
		_CMD_CALIBRATION,
		_CMD_FIRMWARE_VERSION,

		_CMD_START_BULK_MODE = 0x20,
		_CMD_STOP_BULK_MODE,

		_CMD_SYSTEM_RESET = 0x50,
		_CMD_FIRMWARE_DOWNLOAD,

		_CMD_ERROR = 0x70,
	};

	enum _ERROR_CODE {
		_ERR_OK,
		_ERR_FORMAT = 0x10,
		_ERR_CRC,
		_ERR_ETX,
	};

	CHMDInterface();
	~CHMDInterface();

	unsigned ThreadFunction();
	void Process();
	void Parser();

	void Send(_COMMAND Command, BYTE *FrameData);
	void SendError(int ErrorNo);

	bool CheckProcessing();
	bool CHMDInterface::QuerySensorData();
	bool QueryFirmwareVersion();
	bool RunCalibration();
	bool ResetHMD();
	bool StartBulkMode();
	bool StopBulkMode();

	CIMU m_IMUDevice;
	INT16 m_SensorDataRaw[9];
	double m_SensorData[9];

	int m_Step;
	int m_parserStep;
	int m_parserCount;
	int m_ErrorCount;
	int m_ErrorNo;
	unsigned long m_Timer;
	bool m_bIsProcessing;
	_COMMAND m_SendCommand;
	_COMMAND m_ResponseCommand;
	bool m_bResponseOK;
	bool m_bBulkMode;
	bool m_bUpdataData;
	BYTE m_FrameBuffer[256];
	BYTE m_tempBuffer[256];
	BYTE m_ReceiveBuffer[256];
	int m_FrameBufferLength;
	int m_ReceiveBufferLength;
	UINT16 m_ReceiveCRC;

	bool m_bCalibrated;
	double m_CalGyro[3], m_CalAccel[3], m_CalMag[3];
	int m_CalSamplingCount;

	void CalibrationStart();
	void DoCalibrationSampling();
};

