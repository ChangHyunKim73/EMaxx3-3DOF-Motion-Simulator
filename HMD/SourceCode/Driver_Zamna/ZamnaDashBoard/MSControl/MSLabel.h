#if !defined(AFX_LABEL_H__A4EABEC5_2E8C_11D1_B79F_00805F9ECE10__INCLUDED_)
#define AFX_LABEL_H__A4EABEC5_2E8C_11D1_B79F_00805F9ECE10__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Label.h : header file
//

#define	NM_LINKCLICK	WM_APP + 0x200

/////////////////////////////////////////////////////////////////////////////
// CMSLabel window

class AFX_EXT_CLASS CMSLabel : public CStatic
{
// Construction
public:


	enum LinkStyle { LinkNone, HyperLink, MailLink };
	enum FlashType {None, Text, Background };
	enum Type3D { Raised, Sunken};
	enum BackFillMode { Normal, Gradient };

	CMSLabel();
	virtual CMSLabel& SetBkColor(COLORREF crBkgnd, COLORREF crBkgndHigh = 0, BackFillMode mode = Normal);
	virtual CMSLabel& SetTextColor(COLORREF crText);
	//virtual CMSLabel& SetText(const CString& strText);
	virtual CMSLabel& SetText(CString strText,...);
	virtual CMSLabel& SetFontBold(BOOL bBold);
	virtual CMSLabel& SetFontName(const CString& strFont, BYTE byCharSet = ANSI_CHARSET);
	virtual CMSLabel& SetFontUnderline(BOOL bSet);
	virtual CMSLabel& SetFontItalic(BOOL bSet);
	virtual CMSLabel& SetFontSize(int nSize);
	virtual CMSLabel& SetSunken(BOOL bSet);
	virtual CMSLabel& SetBorder(BOOL bSet);
	virtual CMSLabel& SetTransparent(BOOL bSet);
	virtual CMSLabel& FlashText(BOOL bActivate);
	virtual CMSLabel& FlashBackground(BOOL bActivate);
	virtual CMSLabel& SetLink(BOOL bLink,BOOL bNotifyParent);
	virtual CMSLabel& SetLinkCursor(HCURSOR hCursor);
	virtual CMSLabel& SetFont3D(BOOL bSet,Type3D type=Raised);
	virtual CMSLabel& SetRotationAngle(UINT nAngle,BOOL bRotation);
	virtual CMSLabel& SetText3DHiliteColor(COLORREF cr3DHiliteColor);
	virtual CMSLabel& SetFont(LOGFONT lf);
	virtual CMSLabel& SetMailLink(BOOL bEnable, BOOL bNotifyParent);
	virtual CMSLabel& SetHyperLink(const CString& sLink);

	//2005/06/23
	virtual LPCSTR GetText();

	void DrawLabel(CDC *pDC,bool bPaintDC = false);
// Attributes
public:
protected:
	void UpdateSurface();
	void ReconstructFont();
	void DrawGradientFill(CDC* pDC, CRect* pRect, COLORREF crStart, COLORREF crEnd, int nSegments);
	COLORREF		m_crText;
	COLORREF		m_cr3DHiliteColor;
	HBRUSH			m_hwndBrush;
	HBRUSH			m_hBackBrush;
	LOGFONT			m_lf;
	CFont			m_font;
	BOOL			m_bState;
	BOOL			m_bTimer;
	LinkStyle		m_Link;
	BOOL			m_bTransparent;
	BOOL			m_bFont3d;
	BOOL			m_bToolTips;
	BOOL			m_bNotifyParent;
	BOOL			m_bRotation;
	FlashType		m_Type;
	HCURSOR			m_hCursor;
	Type3D			m_3dType;
	BackFillMode	m_fillmode;
	COLORREF		m_crHiColor;
	COLORREF		m_crLoColor;
	CString			m_sLink;
	CString			m_sLabelText;

	CDC				m_backDC;
	CBitmap			m_backbmp;
	CBitmap*		m_backOldBmp;
	// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSLabel)
	protected:
	virtual void PreSubclassWindow();
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMSLabel();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSLabel)
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnSysColorChange();
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnNcPaint();
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LABEL_H__A4EABEC5_2E8C_11D1_B79F_00805F9ECE10__INCLUDED_)
