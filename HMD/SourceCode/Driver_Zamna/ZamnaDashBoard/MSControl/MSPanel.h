#if !defined(AFX_MSPanel_H__INCLUDED_)
#define AFX_MSPanel_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// MSPanel.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSPanel window
#include "msbutton.h"

class AFX_EXT_CLASS CMSPanel : public CDialog
{
// Construction
public:
	CMSPanel();
	CMSPanel(LPCTSTR lpszTemplateName, CWnd* pParentWnd = NULL);
	CMSPanel(UINT nIDTemplate, CWnd* pParentWnd = NULL);
// Operations
public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSPanel)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual bool ClosePanel(){ return true;};
	virtual void UpdatePanel(){};
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMSPanel();

// Generated message map functions
protected:
	//{{AFX_MSG(CMSPanel)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSPanel_H__INCLUDED_)
