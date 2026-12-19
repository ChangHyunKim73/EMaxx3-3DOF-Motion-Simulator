#if !defined(AFX_MSTENKEY_H__6F695BCB_73A4_42F1_A175_A31A3B3B65BA__INCLUDED_)
#define AFX_MSTENKEY_H__6F695BCB_73A4_42F1_A175_A31A3B3B65BA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSTenKey.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSTenKey dialog
#include "resource.h"
#include "msdialog.h"
#include "mslabel.h"
#include "afxwin.h"

class AFX_EXT_CLASS CMSTenKey : public CMSDialog
{
// Construction
public:
	CMSTenKey(CWnd* pParent = NULL);   // standard constructor
	void AddNumber(CString Number);
	void AddNumber(WPARAM Number);
	void SetDisplay(CString& strDisplay);
	bool GetValue(CString &pValue);

	CString m_strValue;
private:
	bool m_bFirstKeyIn;//Whether this is the first key press
	

// Dialog Data
	//{{AFX_DATA(CMSTenKey)
	//enum { IDD = IDD_MSTENKEY_DIALOG };
	
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSTenKey)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMSTenKey)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CMSLabel m_lblDisplay;
	CMSButton m_btnKey7;
	CMSButton m_btnKey8;
	CMSButton m_btnKey9;
	CMSButton m_btnKeyClear;
	CMSButton m_btnKey4;
	CMSButton m_btnKey5;
	CMSButton m_btnKey6;
	CMSButton m_btnKeyESC;
	CMSButton m_btnKey1;
	CMSButton m_btnKey2;
	CMSButton m_btnKey3;
	CMSButton m_btnKeyEnter;
	CMSButton m_btnKey0;
	CMSButton m_btnKeySign;
	CMSButton m_btnKeyPoint;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSTENKEY_H__6F695BCB_73A4_42F1_A175_A31A3B3B65BA__INCLUDED_)
