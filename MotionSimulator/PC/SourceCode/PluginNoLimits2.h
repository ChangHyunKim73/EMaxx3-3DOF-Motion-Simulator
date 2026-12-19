#pragma once
#include "PluginGame.h"

//
// PATCH
// 1) When using Steam, insert '--telemetry' into NoLimits2 Properties -> Launch Options
class CPluginNoLimits2 :
	public CPluginGame , public CAsyncSocket
{
public:
	struct sTelemetryData {
		static const   u32 sPacketSize = 64;
		s32 StateFlags;	//Bit0:Play Mode, bit1:Braking, Bit2~31:reserved
		s32 CurrentRenderFrame;//can be used to detect if telemetry data is new
		s32 ViewMode;
		s32 CurrentCoaster;
		s32 CoasterStyleId;
		s32 CurrentTrain;
		s32 CurrentCar;
		s32 CurrentSeat;
		f32 Speed;
		f32 PositionX;
		f32 PositionY;
		f32 PositionZ;
		f32 RotationX;//rotation quaternion
		f32 RotationY;//rotation quaternion
		f32 RotationZ;//rotation quaternion
		f32 RotationW;//rotation quaternion
		f32 GForceX;
		f32 GForceY;
		f32 GForceZ;
	};
	// Protocol
	// {Start Code = 'N'}{0x00 0x00 : Message Type ID}{0x00 0x00 0x00 0x00 : Request ID}{0x00 0x00 : Data Size}{Data}{End Code = 'L'}
	// Message Type ID
	//	00 00 : Idle Message
	//  05 00 : Get Telemetry -> 06 00
	CPluginNoLimits2();
	~CPluginNoLimits2();

	void Close() {
		CAsyncSocket::Close(); 
		m_bConnected = false;
		m_bConnecting = false;
		m_bClosed = true;
	};
	//{{AFX_VIRTUAL(CPluginNoLimits2)
	virtual void OnConnect(int nErrorCode);
	virtual void OnClose(int nErrorCode);
	virtual void OnReceive(int nErrorCode);
	virtual bool ConnectToGame();
	//}}AFX_VIRTUAL

	unsigned int ThreadFunction();

	void ConvertTelemetry(u8 *pData);
	s16 Convert8toS16(u8 *pData);
	s32 Convert8toS32(u8 *pData);
	f32 Convert8toF32(u8 *pData);

	bool SetAttractionMode(bool bMode);
	bool LoadPark(CString ParkName);

	sTelemetryData	m_TelemetryData;
	u8 m_SendBuffer[20];
	u8 m_SendCommand[256];
	u8 m_rcvBuffer[_RECEIVE_BUFFER_MAX];
	int m_recvMsgSize;
	bool m_bReceiveOK;

	bool m_bCreateSocket;
	bool m_bConnecting;
	bool m_bConnected;
	bool m_bClosed;;
	bool m_bError;

	bool m_bSendCommand;
	int	m_SendLength;

	unsigned long m_EffectTimer;
	f32 m_EffectDelta;
	bool m_bEffectOn;

	bool m_bEventSignChange;
	double m_PreviousPitchAngle;
	double m_ConvertSign;
	double m_AngleSign;

};

