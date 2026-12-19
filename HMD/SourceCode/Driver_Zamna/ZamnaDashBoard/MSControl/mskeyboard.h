#if !defined(AFX_MSKEYBOARD_H__9C263EED_EB83_4B88_AF20_46C749C515B4__INCLUDED_)
#define AFX_MSKEYBOARD_H__9C263EED_EB83_4B88_AF20_46C749C515B4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSKeyboard.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSKeyboard dialog
#include "resource.h"
#include "msbutton.h"
#include "msdialog.h"
#include "mskeyboard.h"
#include "mslabel.h"
#include "afxwin.h"

class AFX_EXT_CLASS CMSKeyboard : public CMSDialog
{
// Construction
public:
	CMSKeyboard(CWnd* pParent = NULL);   // standard constructor
	void AddChar(CString Charactor);
	bool GetValue(CString &pValue);
	void SetDisplay(CString &strDisplay);
	CString m_strValue;
	bool m_bPasswordMode;

// Dialog Data
	//{{AFX_DATA(CMSKeyboard)
	//enum { IDD = IDD_MSKEYBOARD_DIALOG };

	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSKeyboard)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMSKeyboard)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CMSButton m_btnKey1;
	CMSButton m_btnKey2;
	CMSButton m_btnKey3;
	CMSButton m_btnKey4;
	CMSButton m_btnKey5;
	CMSButton m_btnKey6;
	CMSButton m_btnKey7;
	CMSButton m_btnKey8;
	CMSButton m_btnKey9;
	CMSButton m_btnKey0;
	CMSButton m_btnKeyPlus;
	CMSButton m_btnKeyBack;
	CMSButton m_btnKeyQ;
	CMSButton m_btnKeyW;
	CMSButton m_btnKeyE;
	CMSButton m_btnKeyR;
	CMSButton m_btnKeyT;
	CMSButton m_btnKeyY;
	CMSButton m_btnKeyU;
	CMSButton m_btnKeyI;
	CMSButton m_btnKeyO;
	CMSButton m_btnKeyP;
	CMSButton m_btnKeyLeftRect;
	CMSButton m_btnKeyRightRect;
	CMSButton m_btnKeyA;
	CMSButton m_btnKeyS;
	CMSButton m_btnKeyD;
	CMSButton m_btnKeyF;
	CMSButton m_btnKeyG;
	CMSButton m_btnKeyH;
	CMSButton m_btnKeyJ;
	CMSButton m_btnKeyK;
	CMSButton m_btnKeyL;
	CMSButton m_btnKeyComma;
	CMSButton m_btnKeyPoint;
	CMSButton m_btnKeyZ;
	CMSButton m_btnKeyX;
	CMSButton m_btnKeyC;
	CMSButton m_btnKeyV;
	CMSButton m_btnKeyB;
	CMSButton m_btnKeyN;
	CMSButton m_btnKeyM;
	CMSButton m_btnKeyDAP;
	CMSButton m_btnKeyAP;
	CMSButton m_btnKeySlash;
	CMSButton m_btnKeyESC;
	CMSButton m_btnKeyMinus;
	CMSButton m_btnKeySpace;
	CMSButton m_btnKeyLeftSign;
	CMSButton m_btnKeyRightSign;
	CMSButton m_btnKeySemi;
	CMSButton m_btnKeyCol;
	CMSButton m_btnKeyAnd;
	CMSButton m_btnKeyEnter;
	CMSLabel m_lblDisplay;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSKEYBOARD_H__9C263EED_EB83_4B88_AF20_46C749C515B4__INCLUDED_)
