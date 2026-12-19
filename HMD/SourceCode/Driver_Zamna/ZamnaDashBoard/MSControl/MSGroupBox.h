#if !defined(AFX_MSGROUPBOX_H__FB74ABE2_0338_4A53_B1EC_A93BCBD57582__INCLUDED_)
#define AFX_MSGROUPBOX_H__FB74ABE2_0338_4A53_B1EC_A93BCBD57582__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSGroupBox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSGroupBox window

class AFX_EXT_CLASS CMSGroupBox : public CButton
{
	DECLARE_DYNAMIC(CMSGroupBox);

// Construction
public:
	enum enumGroupBoxStyle{NORMAL,XPSTYLE,BLACK};

	CMSGroupBox();
	void SetBackColor(COLORREF Color);
	void SetForeColor(COLORREF Color);
	void SetBorderColor(COLORREF Color);
	void SetBackgroundMode(int nMode);
	void SetTitleHeight(int Height);
	void SetFontSize(int Size);

	bool IsInGroup(CWnd* pCtrl, bool& bOverlapped) const;
	void SetUseTabOrder(bool bUseTabOrder = true) { m_bUseTabOrder = bUseTabOrder; }
	void SetAllowOverlap(bool bAllowOverlap = true) { m_bAllowOverlap = bAllowOverlap; }
	bool GetUseTabOrder() const { return m_bUseTabOrder;}
	bool GetAllowOverlap() const { return m_bAllowOverlap; }
	void SetEnableGroupBox(bool bEnable);
	bool GetEnableGroupBox();
	void SetVisibleGroupBox(bool bEnable);
	bool GetVisibleGroupBox();
	void SetMoveGroupBox(int x,int y);
	void SetMoveGroupBox(CPoint point);
	void SetStyle(enumGroupBoxStyle StyleNo); // Added 2005/05/03
	
// Attributes
public:
	COLORREF	m_clrBackColor;
	COLORREF	m_clrForeColor;
	COLORREF	m_clrBorderColor;
	COLORREF	m_clrTitleColor; // Added 2005/05/03
	int			m_nBackgroundMode;//OPAQUE , TRANSPARENT
	enumGroupBoxStyle	m_GroupBoxStyle;
	int			m_TitleHeight;
protected:
	bool		m_bAllowOverlap;
	bool		m_bUseTabOrder;
	bool		m_bEnableGroupBox;
	bool		m_bVisibleGroupBox;
	CFont		m_Font;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSGroupBox)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMSGroupBox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSGroupBox)
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSGROUPBOX_H__FB74ABE2_0338_4A53_B1EC_A93BCBD57582__INCLUDED_)
