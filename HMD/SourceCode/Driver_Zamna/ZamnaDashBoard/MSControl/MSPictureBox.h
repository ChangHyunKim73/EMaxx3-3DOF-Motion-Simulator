#if !defined(AFX_MSPICTUREBOX_H__FE4116D3_668D_4CD3_9017_DEB4D99A9C73__INCLUDED_)
#define AFX_MSPICTUREBOX_H__FE4116D3_668D_4CD3_9017_DEB4D99A9C73__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSPictureBox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSPictureBox window
#include "msimage.h"
class AFX_EXT_CLASS CMSPictureBox : public CWnd
{
// Construction
public:
	CMSPictureBox();
	bool LoadImage(LPCTSTR lpszPathName);
	bool LoadImage(LPCTSTR lpszName,LPCTSTR lpszType);
// Attributes
public:
	CMSImage m_Image;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSPictureBox)
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	void UpdateImageSize();
	virtual ~CMSPictureBox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSPictureBox)
	afx_msg void OnPaint();
	afx_msg void OnNcPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSPICTUREBOX_H__FE4116D3_668D_4CD3_9017_DEB4D99A9C73__INCLUDED_)
