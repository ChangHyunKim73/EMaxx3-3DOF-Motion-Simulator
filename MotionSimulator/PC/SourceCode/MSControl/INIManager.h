// INIManager.h: interface for the CINIManager class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INIMANAGER_H__693BE18A_A9D2_4C26_B229_F81DB73432E6__INCLUDED_)
#define AFX_INIMANAGER_H__693BE18A_A9D2_4C26_B229_F81DB73432E6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class AFX_EXT_CLASS CINIManager  
{
public:
	long GetData_long();
	CINIManager();
	virtual ~CINIManager();
	bool	Open(CString sFileName,bool bWriteMode = false);
	void	Close();
	bool	EOF_Data();
	CString	GetSection();
	CString	GetToken(CString sSepChar = _T(""));

	CString	GetData_String();
	int		GetData_int();
	double	GetData_double();
	bool	GetData_bool();
	void	WriteData(CString sWriteData,...);


	CString m_strFileName;
private:
	FILE *m_nFilePointer;
	CString m_strCurLine;
	int m_nCurIndex;
	bool m_bWriteMode;
};

#endif // !defined(AFX_INIMANAGER_H__693BE18A_A9D2_4C26_B229_F81DB73432E6__INCLUDED_)
