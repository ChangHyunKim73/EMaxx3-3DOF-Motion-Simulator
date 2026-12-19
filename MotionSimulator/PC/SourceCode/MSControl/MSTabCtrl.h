#if !defined(AFX_MSTABCTRL_H__89117BD7_57F6_4A45_9ABE_57B3E3602CCD__INCLUDED_)
#define AFX_MSTABCTRL_H__89117BD7_57F6_4A45_9ABE_57B3E3602CCD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSTabCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSTabCtrl window
#include "mstabpage.h"

class AFX_EXT_CLASS CMSTabCtrl : public CWnd
{
// Construction
public:
	CMSTabCtrl();
	void RemoveAllTabPage();
	void AddTabPage(CString strTabName,CMSTabPage *wndTabPage);
	void RefreshTabPage();

// Attributes
public:
	int m_nCurTab;
	CRect m_arrayRectTabs[20];
	CFont m_Font;
	COLORREF m_clrSelectTab;
	COLORREF m_clrTab;
	COLORREF m_clrBorder;
	COLORREF m_clrSelectText;
	COLORREF m_clrText;

	int m_OrientationSize;

private:
	int m_nMaxTabPage;
	CMSTabPage *m_arrayWndTabPage[20];
	
	//2005/05/18
	CDC				m_backDC;
	CBitmap			m_backbmp;
	CBitmap*		m_backOldBmp;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSTabCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	int GetPageCount();
	int GetCurrentPage();
	bool SetCurrentPage(int PageNo);
	virtual ~CMSTabCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSTabCtrl)
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSTABCTRL_H__89117BD7_57F6_4A45_9ABE_57B3E3602CCD__INCLUDED_)
