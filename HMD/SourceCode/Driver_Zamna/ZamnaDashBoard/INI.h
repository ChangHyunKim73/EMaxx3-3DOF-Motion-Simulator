// INI.h: interface for the CINI class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INI_H__898C0BD0_EFF3_4416_921A_E704F2D5B361__INCLUDED_)
#define AFX_INI_H__898C0BD0_EFF3_4416_921A_E704F2D5B361__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CINI : public CINIManager
{
public:
#define _INI_VERSION	1.0

	CINI();
	virtual			~CINI();
	bool			IsINIDataBroken();
	bool			Load();
	void			Save();
	bool			LoadHardwareInfo();
	void			SaveHardwareInfo();
	int				GetUserLevel();
	void			SetUserLevel(int Level);

	bool			m_bRecoverINIMode;//Recovery mode when the INI file is corrupted
	double			m_Version;
	CString			m_strPath;
	CString			m_strLanguage;

	CString			m_strHardwareManagerPassword;
	CString			m_strMasterPassword;
	CString			m_strEngineerPassword;

	int				m_nCurrentPasswordLevel;//Current user's access level	0:Operator , 1:Engineer , 2:Master , 3:super

	CString			m_Operator;				// Operator name
	CString			m_DeviceName;			// Device name
};

#endif // !defined(AFX_INI_H__898C0BD0_EFF3_4416_921A_E704F2D5B361__INCLUDED_)
