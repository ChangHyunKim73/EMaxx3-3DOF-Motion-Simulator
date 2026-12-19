// MSHistory.h: interface for the CMSHistory class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MSHISTORY_H__D410BAE9_89BB_4EAF_9972_D99C3D825C98__INCLUDED_)
#define AFX_MSHISTORY_H__D410BAE9_89BB_4EAF_9972_D99C3D825C98__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ado2.h"
#include "CbyThread.h"

class AFX_EXT_CLASS CMSHistory  : public CbyThread
{
public:
	enum EVENT{EVENT_NONE,EVENT_POWERON,EVENT_POWEROFF,EVENT_START,EVENT_STOP,EVENT_ERROR,EVENT_OPERATION,EVENT_WARNING,EVENT_MESSAGE,EVENT_VISION};
	struct _QUEUE_MSG{
		CTime	OccurTime;
		CTime	ClearTime;
		int		nCode;
		CString Message;
		CString Operator;
		CString LotNo;
		CString MaskName;
	} ;

	struct _QUEUE_EVENT{
		CTime	CurrentTime;
		CString Operator;
		CString LotNo;
		int		Operation;
		int		OperationMode;
		int		OpModeData;
		CString	DeviceName;
		CString ProgramName;
		CString Remark;
	} ;

	CMSHistory();
	virtual ~CMSHistory();
	bool OpenHistory();
	void CloseHistory();
	bool AddHistory(int nCode,CString strMessage,CString strMaskName);
	bool AddSystemEventLog(int Operation,CString Remark,int OperationMode = 0,int OpModeData = 0,CString DeviceName = _T(""),CString ProgramName = _T(""));
	void SetJamOccurTime();
	unsigned ThreadFunction();

	CADODatabase	m_adoDB;
	CTime			m_OccurTime;
	CString			m_strOperator;
	CString			m_strLotNo;

	int				m_nQueueMessageStart,m_nQueueMessageEnd;
	_QUEUE_MSG		m_QueueMessage[50];
	int				m_nQueueEventStart,m_nQueueEventEnd;
	_QUEUE_EVENT	m_QueueEvent[50];
	
};

#endif // !defined(AFX_MSHISTORY_H__D410BAE9_89BB_4EAF_9972_D99C3D825C98__INCLUDED_)
