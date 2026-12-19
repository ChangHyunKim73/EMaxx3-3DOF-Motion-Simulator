#if !defined(AFX_MSSSegment_H__0DE59CBC_5D3C_46DD_A6B2_F1853CC58FC6__INCLUDED_)
#define AFX_MSSSegment_H__0DE59CBC_5D3C_46DD_A6B2_F1853CC58FC6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSSSegment.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSSSegment window

class AFX_EXT_CLASS CMSSSegment : public CStatic
{
// Construction
public:
	CMSSSegment();
	virtual ~CMSSSegment();

// Attributes
public:

private:
	long m_Value;
	int m_nDigitNumber;
	double m_fScaleX,m_fScaleY;
// Operations
public:	
	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSSSegment)
	//}}AFX_VIRTUAL

// Implementation
public:
	long GetValue();
	void SetDigitNumber(int Number);
	void SetValue(long Value);
private:
	void DrawNumber(CDC *pDC,int x,int y,int Value);
	

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSSSegment)
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSSSegment_H__0DE59CBC_5D3C_46DD_A6B2_F1853CC58FC6__INCLUDED_)
