#if !defined(AFX_MSCHECKBOX_H__808D5F60_244C_4E8D_9DA0_090E93E7F62A__INCLUDED_)
#define AFX_MSCHECKBOX_H__808D5F60_244C_4E8D_9DA0_090E93E7F62A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSCheckBox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSCheckBox window

class AFX_EXT_CLASS CMSCheckBox : public CButton
{
// Construction
public:
	CMSCheckBox();
	void SetButtonColor(COLORREF Color);
	void SetTextColor(COLORREF Color);

// Attributes
public:
	CFont			m_Font;
	bool			m_bChecked;
	bool			m_bMouseDown;

private:
	// 2005/05/08
	CDC				m_backDC;
	CBitmap			m_backbmp;
	CBitmap*		m_backOldBmp;
	
	COLORREF		m_clrButtonFace;
	COLORREF		m_clrText;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSCheckBox)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMSCheckBox();
	void DrawButton(LPDRAWITEMSTRUCT lpDIS);
	void DrawCheckBox(CDC *pDC, CRect rect, UINT nStyle, UINT nState);
	void SetCheck(bool bCheck);
	bool GetCheck();
	// Generated message map functions
protected:
	//{{AFX_MSG(CMSCheckBox)
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor); //2005/05/08
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSCHECKBOX_H__808D5F60_244C_4E8D_9DA0_090E93E7F62A__INCLUDED_)
