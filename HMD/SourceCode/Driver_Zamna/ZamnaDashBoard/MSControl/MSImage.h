// MSImage.h: interface for the CMSImage class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MSIMAGE_H__A4C9BB09_6879_422F_8E7D_9AD9595A47FF__INCLUDED_)
#define AFX_MSIMAGE_H__A4C9BB09_6879_422F_8E7D_9AD9595A47FF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class AFX_EXT_CLASS CMSImage  
{
public:
	CMSImage();
	virtual ~CMSImage();
	bool LoadImage(LPCTSTR lpszPathName);
	bool LoadImage(LPCTSTR lpszName,LPCTSTR lpszType);
	bool LoadFromBuffer(BYTE* pBuff, int nSize);
	bool GetResource(LPCTSTR lpName, LPCTSTR lpType, void* pResource, int& nBufSize);
	CSize GetImageSize(CDC* pDC);
	void DrawImage(CDC *pDC,CRect RectImage);

// Implementation
public:
	SIZE m_sizeInPix;
	SIZE m_sizeInHiMetric;
	LPPICTURE m_pPicture;
};

#endif // !defined(AFX_MSIMAGE_H__A4C9BB09_6879_422F_8E7D_9AD9595A47FF__INCLUDED_)
