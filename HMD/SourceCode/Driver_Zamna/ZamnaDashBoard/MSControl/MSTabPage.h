#if !defined(AFX_MSTABPAGE_H__3A86217A_AF2E_4545_B3C0_D232DFB4B141__INCLUDED_)
#define AFX_MSTABPAGE_H__3A86217A_AF2E_4545_B3C0_D232DFB4B141__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSTabPage.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSTabPage dialog

class AFX_EXT_CLASS CMSTabPage : public CDialog
{
// Construction
public:
	CMSTabPage();
	CMSTabPage(LPCTSTR lpszTemplateName, CWnd* pParentWnd = NULL);
	CMSTabPage(UINT nIDTemplate, CWnd* pParentWnd = NULL);

	COLORREF m_clrBack;
	COLORREF m_clrBorder;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSTabPage)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMSTabPage();

	// Generated message map functions
	//{{AFX_MSG(CMSTabPage)
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSTABPAGE_H__3A86217A_AF2E_4545_B3C0_D232DFB4B141__INCLUDED_)
