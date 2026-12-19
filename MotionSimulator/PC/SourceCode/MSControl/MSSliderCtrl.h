#if !defined(AFX_MSSLIDERCTRL_H__B80F7D07_0F4F_407E_AB9D_0D682B15923A__INCLUDED_)
#define AFX_MSSLIDERCTRL_H__B80F7D07_0F4F_407E_AB9D_0D682B15923A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class AFX_EXT_CLASS CMSSliderCtrl : public CSliderCtrl
{
// Construction
public:
	CMSSliderCtrl();

// Attributes
public:
	CDC			m_dcBk;
	CBitmap		m_bmpBk;
	CBitmap     *m_bmpBkOld;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSSliderCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	void DrawChannel (CDC *pDC, CRect pRect);
	void DrawInactiveDC();
	void DrawActiveDC();
	void DrawHorizontalThumb(CDC *pDC, CRect rect, BOOL hasFocus);
	void DrawVerticalThumb (CDC *pDC, CRect pRect, BOOL hasFocus);
	virtual ~CMSSliderCtrl();

	// Generated message map functions
protected:
	CRect nLastRect;
	CPen  nDarkPen, nSelThumbPen, nUnselThumbPen;
	CBrush nSelectedPen;
	CDC nInactiveDC, nActiveDC, nTempDC;
	CBrush pBackBrush, pSelBackBrush, nGreyBrush;
	POINT points[5];
	BOOL bFocus;

	//{{AFX_MSG(CMSSliderCtrl)
	afx_msg void OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSSLIDERCTRL_H__B80F7D07_0F4F_407E_AB9D_0D682B15923A__INCLUDED_)
