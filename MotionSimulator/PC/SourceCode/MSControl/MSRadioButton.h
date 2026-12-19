#if !defined(AFX_MSRADIOBUTTON_H__8A7DE5E5_5147_4C03_AF0E_21879022F577__INCLUDED_)
#define AFX_MSRADIOBUTTON_H__8A7DE5E5_5147_4C03_AF0E_21879022F577__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSRadioButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSRadioButton window

class AFX_EXT_CLASS CMSRadioButton : public CButton
{
// Construction
public:
	CMSRadioButton();
	void SetCheck(int nCheck);
	void SetButtonColor(COLORREF Color);
	void SetTextColor(COLORREF Color);

// Attributes
public:
	int				m_nCheck;
	bool			m_bMouseDown;
private:
	CFont			m_Font;
	int				m_nButtonType;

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
	//{{AFX_VIRTUAL(CMSRadioButton)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	int GetCheck();
	virtual ~CMSRadioButton();
	void UncheckOtherRadios();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSRadioButton)
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor); //2005/05/08
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSRADIOBUTTON_H__8A7DE5E5_5147_4C03_AF0E_21879022F577__INCLUDED_)
