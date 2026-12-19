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
7. [30] : Set Gyroscope Angle Range 0:250' , 1:500' , 2:1000' , 3:2000'
8. [31] : Get Gyroscope Angle Range 0:250' , 1:500' , 2:1000' , 3:2000'
9. [32] : Set Acceleration Range 0:2G , 1:4G , 2:8G , 3:16G
10.[33] : Get Acceleration Range 0:2G , 1:4G , 2:8G , 3:16G
11.[50] : System Reset
12.[51] : Firmware Download Mode
13.[70] : Error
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

5) Request Roll/Pitch/Yaw
->Send Message [STX][15][XXXX][ETX]
<-Receive Message [STX][15][FFFFFFFF][FFFFFFFF][FFFFFFFF][XXXX][ETX]

6) Start Roll/Pitch/Yaw Bulk Data
->Send Message [STX][22][XXXX][ETX]
<-Receive Message [STX][15][FFFFFFFF][FFFFFFFF][FFFFFFFF][XXXX][ETX] // Time Stamp : 5msec
<-Receive Message [STX][15][FFFFFFFF][FFFFFFFF][FFFFFFFF][XXXX][ETX]
<-Receive Message [STX][15][FFFFFFFF][FFFFFFFF][FFFFFFFF][XXXX][ETX]
<-Receive Message [STX][15][FFFFFFFF][FFFFFFFF][FFFFFFFF][XXXX][ETX]

7) Stop Roll/Pitch/Yaw Bulk Data
->Send Message [STX][23][XXXX][ETX]
<- Receive Message [STX][23][XXXX][ETX]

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
		_CMD_REQUEST_REALDATA = 0x15,

		_CMD_START_BULK_MODE = 0x20,//Raw Data
		_CMD_STOP_BULK_MODE,
		_CMD_START_BULK_MODE_REALDATA,
		_CMD_STOP_BULK_MODE_REALDATA,

		_CMD_SET_GYRO_SCALE_RANGE = 0x30,
		_CMD_GET_GYRO_SCALE_RANGE,
		_CMD_SET_ACCEL_SCALE_RANGE,
		_CMD_GET_ACCEL_SCALE_RANGE,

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

	enum _GYRO_SCALE_RANGE {
		_GYRO_SCALE_250,
		_GYRO_SCALE_500,
		_GYRO_SCALE_1000,
		_GYRO_SCALE_2000,
	};

	enum _ACCELERATION_SCALE_RANGE {
		_ACCEL_SCALE_2G,
		_ACCEL_SCALE_4G,
		_ACCEL_SCALE_8G,
		_ACCEL_SCALE_16G,
	};
	CHMDInterface();
	~CHMDInterface();

	void DoEvents(unsigned long dWellTime, long iSleep);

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
	bool StartBulkModeRealData();
	bool StopBulkModeRealData();
	bool SetGyroScaleRange(int RangeNo);
	bool QueryGyroScaleRange();
	bool SetAccelerationScaleRange(int RangeNo);
	bool QueryAccelerationScaleRange();

	void SetGyroResolution(int RangeNo);
	void SetAccelerationResolution(int RangeNo);
	void SetMagnecticResolution(int RangeNo);

	static CIMU m_IMUDevice;

	//define share variable
	static INT16 m_SensorDataRaw[12];
	static float m_SensorData[12];
	static UINT8 m_SensorDataByte[12][4];

	static int m_GyroScaleRange;
	static int m_AccelerationScaleRange;

	static bool m_bIsProcessing;
	static bool m_bBulkMode;
	static BYTE m_FrameBuffer[256];
	static int m_FrameBufferLength;
	static _COMMAND m_SendCommand;
	static _COMMAND m_ResponseCommand;
	static bool m_bResponseOK;

	float m_GyroResolution;
	float m_AccelerationResolution;
	float m_MagneticResolution;

	int m_Step;
	int m_parserStep;
	int m_parserCount;
	int m_ErrorCount;
	int m_ErrorNo;
	unsigned long m_Timer;
	bool m_bUpdataData;
	BYTE m_tempBuffer[256];
	BYTE m_ReceiveBuffer[256];	
	int m_ReceiveBufferLength;
	UINT16 m_ReceiveCRC;
};

