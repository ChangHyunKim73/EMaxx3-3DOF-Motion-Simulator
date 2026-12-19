#if !defined(AFX_ALARMVIEW_H__FE4116D3_668D_4CD3_9017_DEB4D99A9C73__INCLUDED_)
#define AFX_ALARMVIEW_H__FE4116D3_668D_4CD3_9017_DEB4D99A9C73__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AlarmView.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAlarmView window
#include "msimage.h"
class MS_EXT_CLASS CAlarmView : public CWnd
{
// Construction
public:
	CAlarmView();

// Attributes
public:
	CMSImage m_Image;
	HICON m_hIconIndicator;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAlarmView)
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CAlarmView();

	// Generated message map functions
protected:
	//{{AFX_MSG(CAlarmView)
	afx_msg void OnPaint();
	afx_msg void OnNcPaint();
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ALARMVIEW_H__FE4116D3_668D_4CD3_9017_DEB4D99A9C73__INCLUDED_)
