#if !defined(AFX_MSDIALOG_H__INCLUDED_)
#define AFX_MSDIALOG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// MSDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSDialog window
#include "msbutton.h"

class AFX_EXT_CLASS CMSDialog : public CDialog
{
// Construction
public:
	CMSDialog();
	CMSDialog(LPCTSTR lpszTemplateName, CWnd* pParentWnd = NULL);
	CMSDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL);

	void SetDimmingWindow(bool bEnable);
// Operations
public:
	bool		m_bEnableMove;	//If true, the dialog can be moved by dragging the caption bar
	bool		m_bVisibleCaptionBar;
	bool		m_bDimmingBackground;
	CString		m_strTitle;
	CMSButton	m_btnClose;

	COLORREF	m_clrBGDialog;//Dialog Backgound color
	COLORREF	m_clrBGPanel;//Panel Backgound color
	COLORREF	m_clrTitle;	// title color
private:
	bool m_bModalDialog;//false:Modal
	bool m_bNormalKey;
	void Construct();
	CFont m_Font;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSDialog)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual int DoModal(bool bNormalKey = true);
	//}}AFX_VIRTUAL

// Implementation
public:
	void DrawBackground(CDC *pDC);
	virtual ~CMSDialog();

// Generated message map functions
protected:
	//{{AFX_MSG(CMSDialog)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	virtual void OnClose();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg LRESULT OnNcHitTest(CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSDIALOG_H__INCLUDED_)
