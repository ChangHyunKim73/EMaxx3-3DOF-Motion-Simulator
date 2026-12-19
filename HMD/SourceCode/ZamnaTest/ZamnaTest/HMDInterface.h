#pragma once
#include "SerialComm.h"
#include "IMU.h"

//
// HMD Device[USB]<---->[USB]PC[HMDInterface]<---->[IMU]
//

/*
1. Message Format
(The braces [ , ] are only used to separate the items and are not included in the message actually sent.)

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

4) The remaining commands are reserved for future use

When sending real-time sensor data to the PC with the Bulk Send command, be sure to keep a 1 msec sampling period inside the HMD for the measured values
Data is likewise sent to the PC at a 1 msec period, but a slight error is acceptable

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

