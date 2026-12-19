#if !defined(AFX_DLGDIMMINGBACKGROUND_H__4BB8B71B_276C_4D50_90A6_C8A4DC727D33__INCLUDED_)
#define AFX_DLGDIMMINGBACKGROUND_H__4BB8B71B_276C_4D50_90A6_C8A4DC727D33__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgDimmingBackground.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgDimmingBackground dialog
#include "resource.h"

class CDlgDimmingBackground : public CDialog
{
// Construction
public:
	CDlgDimmingBackground(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgDimmingBackground)
	enum { IDD = IDD_DIMMING_BACKGROUND_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgDimmingBackground)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgDimmingBackground)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGDIMMINGBACKGROUND_H__4BB8B71B_276C_4D50_90A6_C8A4DC727D33__INCLUDED_)
