// MSFile.h: interface for the CMSFile class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MSFILE_H__A460693B_8955_4D03_9684_8CACD1A3F55B__INCLUDED_)
#define AFX_MSFILE_H__A460693B_8955_4D03_9684_8CACD1A3F55B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class AFX_EXT_CLASS CMSFile : public CFile
{
public:
	CMSFile();
	virtual ~CMSFile();

	CString&	ReadData(CString &lpString);
	int			ReadData(int& iData);
	unsigned int ReadData(unsigned int& uiData);
	int			ReadData(unsigned short& usData);
	double		ReadData(double& dData);
	long		ReadData(long& lData);
	unsigned long ReadData(unsigned long& ulData);
	bool		ReadData(bool& bData);
	BYTE		ReadData(BYTE& byteData);
	bool		DetachFile(CString strFileName);

	bool	WriteData(CString lpString);
	bool	WriteData(int iData);
	bool	WriteData(unsigned int uiData);
	bool	WriteData(unsigned short usData);
	bool	WriteData(double dData);
	bool	WriteData(long lData);
	bool	WriteData(unsigned long lData);
	bool	WriteData(bool bData);
	bool	WriteData(BYTE byteData);
	bool	AttachFile(CString strFileName);
};

#endif // !defined(AFX_MSFILE_H__A460693B_8955_4D03_9684_8CACD1A3F55B__INCLUDED_)
