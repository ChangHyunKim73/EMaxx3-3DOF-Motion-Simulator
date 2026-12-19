#if !defined(AFX_MSCOMBOBOX_H__1143C55B_B3B3_4610_851C_2CAAA94E171D__INCLUDED_)
#define AFX_MSCOMBOBOX_H__1143C55B_B3B3_4610_851C_2CAAA94E171D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CMSButton8 window

class AFX_EXT_CLASS CMSComboBox : public CComboBox
{
	DECLARE_DYNCREATE(CMSComboBox)
		
public:
	CMSComboBox();      // protected constructor used by dynamic creation
	virtual ~CMSComboBox();
	
public:
	CBrush m_hBrush;
	
protected:
	//{{AFX_MSG(CMSCombeBox)
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSCOMBOBOX_H__1143C55B_B3B3_4610_851C_2CAAA94E171D__INCLUDED_)
