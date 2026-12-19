#if !defined(AFX_MSBUTTON8_H__1143C55B_B3B3_4610_851C_2CAAA94E171D__INCLUDED_)
#define AFX_MSBUTTON8_H__1143C55B_B3B3_4610_851C_2CAAA94E171D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSButton8.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSButton8 window

class  AFX_EXT_CLASS CMSButton8 : public CButton
{
	DECLARE_DYNCREATE(CMSButton8)
		
// Construction
public:
	enum MSButton8_iconposition{ICONPOS_LEFT,ICONPOS_TOP,ICONPOS_RIGHT,ICONPOS_BOTTOM};

	CMSButton8();
	CFont m_font;
	CRgn m_rgn;
	CPen *pOldPen;
	CBrush pFillActive;
	CBrush pFillInactive;
	CBrush *pOldBrush;
	BOOL m_bOverControl;
	BOOL m_bTracking;
	BOOL m_bSelected;
	CString strCaption;
	int m_nIconPosition;//0 : left , 1 : top , 2 : right , 3: down
	CSize m_csIconSize;
	CPoint	m_IconOffset;

	//Added 2005/04/22
	bool		m_bVisibleLamp;
	bool		m_bLampON;
	CPoint		m_LampPosition;
	CSize		m_LampSize;
	COLORREF	m_LampColor_Active;
	COLORREF	m_LampColor_InActive;

	bool		m_bAutoAlign;//Automatically lay out the icon and text positions.
	CPoint		m_IconPosition;
	CPoint		m_TextPosition;
	
private:
	HICON m_hIcon;
	COLORREF m_clrButtonFace;
	COLORREF m_clrText;
	bool	m_bFirstPaint;
// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSButton8)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL Focus;
	//LRESULT afx_msg OnMouseLeave(WPARAM wparam, LPARAM lparam);
	//LRESULT afx_msg OnMouseHover(WPARAM wparam, LPARAM lparam);
	//void afx_msg OnMouseMove(UINT nFlags, CPoint point);
	COLORREF ShiftColor(COLORREF Color ,int Value);
	void DrawLine(CDC *pDC, int X1, int Y1, int X2, int Y2, COLORREF Color);
	void DrawInsideBorder(CDC *pDC,CRect rect);
	void DoGradientFill(CDC *pDC,CRect rect,UINT state);
	void SetIcon(HICON hIcon);
	void SetIcon(UINT IDIcon);
	void SetIconPosition(MSButton8_iconposition nPos);
	void SetIconOffset(int x,int y);
	void SetIconOffset(CPoint offset);
	void SetButtonColor(COLORREF Color);
	void SetTextColor(COLORREF Color);
	void SetFontSize(int Size);

	//Added 2005/04/22
	void SetLampEnable(bool bVisible);
	void SetLampDimension(CPoint Position = CPoint(5,5),CSize LampSize = CSize(5,5),COLORREF ActiveColor = RGB(0,255,0),COLORREF InActiveColor = RGB(0,100,0));
	void SetLampDimension(int X = 5,int Y = 5,int CX = 5,int CY = 5,COLORREF ActiveColor = RGB(0,255,0),COLORREF InActiveColor = RGB(0,100,0));
	void SetLampPisition(CPoint Position);
	void SetLampPosition(int X,int Y);
	void SetLampSize(CSize LampSize);
	void SetLampSize(int CX,int CY);
	void SetLampColor(COLORREF ActiveColor,COLORREF InActiveColor);
	void SetLampColor_Active(COLORREF Color);
	void SetLampColor_InActive(COLORREF Color);
	void SetLampStatus(bool bLampON);

	//2005/05/13
	void SetTooltipText(int nText, BOOL bActivate = TRUE);
	void SetTooltipText(LPCTSTR lpszText, BOOL bActivate = TRUE);
	void ActivateTooltip(BOOL bEnable = TRUE);
	DWORD EnableBalloonTooltip();

	virtual ~CMSButton8();

private:
	//2005/05/13
	void InitToolTip();
	CToolTipCtrl	m_ToolTip;
	DWORD			m_dwToolTipStyle;


	// Generated message map functions
protected:
	//{{AFX_MSG(CMSButton8)
	afx_msg LRESULT OnMouseLeave(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnMouseHover(WPARAM wparam, LPARAM lparam);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSBUTTON8_H__1143C55B_B3B3_4610_851C_2CAAA94E171D__INCLUDED_)
