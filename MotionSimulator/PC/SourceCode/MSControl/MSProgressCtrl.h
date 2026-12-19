#if !defined(AFX_MSPROGRESSCTRL_H__9E1D31B6_7399_4E61_BDB0_18EF2C3614AF__INCLUDED_)
#define AFX_MSPROGRESSCTRL_H__9E1D31B6_7399_4E61_BDB0_18EF2C3614AF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSProgressCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSProgressCtrl window

class AFX_EXT_CLASS CMSProgressCtrl : public CProgressCtrl
{
// Construction
public:
	CMSProgressCtrl();

// Attributes
public:
	CFont	m_font;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSProgressCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMSProgressCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSProgressCtrl)
	afx_msg void OnPaint();
	afx_msg void OnNcPaint();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSPROGRESSCTRL_H__9E1D31B6_7399_4E61_BDB0_18EF2C3614AF__INCLUDED_)
