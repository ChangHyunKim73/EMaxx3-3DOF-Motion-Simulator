#if !defined(AFX_MSMSGBOXDIALOG_H__0D858A63_CB00_408A_91FA_2BEAAF3256FC__INCLUDED_)
#define AFX_MSMSGBOXDIALOG_H__0D858A63_CB00_408A_91FA_2BEAAF3256FC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSMsgBoxDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSMsgBoxDialog dialog
#include "msdialog.h"
#include "resource.h"

class AFX_EXT_CLASS CMSMsgBoxDialog : public CMSDialog
{
// Construction
public:
	int MsgBox(CString lpszTitle,CString lpszPrompt,int ButtonStyle = MB_OK);
	CString m_strMessage;
	CMSMsgBoxDialog(CWnd* pParent = NULL);   // standard constructor
	int m_nButtonStyle;
private:
	HICON m_hIconInfo;
// Dialog Data
	//{{AFX_DATA(CMSMsgBoxDialog)
	//enum { IDD = IDD_MSMSGBOX_DIALOG };
	CMSButton	m_btnCancel;
	CMSButton	m_btnNo;
	CMSButton	m_btnYes;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSMsgBoxDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMSMsgBoxDialog)
	virtual BOOL OnInitDialog();
	afx_msg void OnButton1();
	afx_msg void OnButton2();
	afx_msg void OnButton3();
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSMSGBOXDIALOG_H__0D858A63_CB00_408A_91FA_2BEAAF3256FC__INCLUDED_)
