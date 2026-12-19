// Message.h: interface for the CMessage class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MESSAGE_H__9EEC7FE7_DC70_4A7C_BFFB_657DB953C750__INCLUDED_)
#define AFX_MESSAGE_H__9EEC7FE7_DC70_4A7C_BFFB_657DB953C750__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class AFX_EXT_CLASS CMessage  
{
	class tagStructMsg{
	public:
		int MsgNo;
		bool isAlarm;
		int LampNo;
		CString Section;
		CString Message;
		int ActionNo;
		CString ActMessage[4];
	};

public:
	CMessage();
	virtual ~CMessage();

	CString GetToken(CString sSepChar = _T(""));
	bool LoadMessage(CString strLanguage = _T(""));
	int GetMessageCount();
	void SetMessageNo(int MsgNo);
	CString GetSection(int MsgNo = -1);
	CString GetMessageData(int MsgNo = -1);
	bool GetIsAlarm(int MsgNo = -1);
	int GetLampNo(int MsgNo = -1);
	int GetActionNo(int MsgNo = -1);
	CString GetActionMessage(int ActIndex,int MsgNo = -1);

private:
	tagStructMsg m_bufMessage[1000];
	int m_nMessageCount;
	int m_nCurIndex;
	CString m_strCurLine;
	int m_nCurrentMsgNo;
};

#endif // !defined(AFX_MESSAGE_H__9EEC7FE7_DC70_4A7C_BFFB_657DB953C750__INCLUDED_)
