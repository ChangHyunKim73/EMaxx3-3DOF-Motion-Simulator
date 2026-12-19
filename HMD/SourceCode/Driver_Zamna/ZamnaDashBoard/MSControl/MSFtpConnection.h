// MSFtpConnection.h: interface for the CMSFtpConnection class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MSFTPCONNECTION_H__0EBF81CD_3486_476D_825F_2FD5BC501A57__INCLUDED_)
#define AFX_MSFTPCONNECTION_H__0EBF81CD_3486_476D_825F_2FD5BC501A57__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxinet.h>

class AFX_EXT_CLASS CMSFtpConnection  
{
public:
	CMSFtpConnection();
	virtual ~CMSFtpConnection();

	BOOL	Connect(CString strServer,CString strUserID,CString strPassword);
	BOOL	Close();
	bool	GetLocalIPAddress();
	BOOL	isConnection();
	BOOL	CreateDirectory(CString strPathName);
	BOOL	RemoveDirectory(CString strPathName);
	BOOL	SetCurrentDirectory(CString strPathName);
	BOOL	GetCurrentDirectory(CString &strPathName);
	BOOL	Rename(CString strOldName,CString strNewName);
	BOOL	PutFile(CString strLocalPath,CString strRemotePath);
	BOOL	GetFile(CString strRemotePath,CString strLocalPath);
	BOOL	FindFirstFile(CString strExtension,DWORD uFlag, DWORD uContext,CString &strFileName);
	BOOL	FindNextFile(CString &strFileName);

	HINTERNET		m_hOpenSession;
	HINTERNET		m_hConnection;
	CString			m_strServerName;
	CString			m_strLocalIPAddress;
	CString			m_strUserID;
	CString			m_strPassword;

	HINTERNET		m_hFindFile;
	WIN32_FIND_DATA m_FindData;
};

#endif // !defined(AFX_MSFTPCONNECTION_H__0EBF81CD_3486_476D_825F_2FD5BC501A57__INCLUDED_)
