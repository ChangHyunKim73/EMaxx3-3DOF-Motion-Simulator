#if !defined(AFX_MSEDITBOX_H__9CECF3E6_5C4C_11D2_90CC_00104B2C8FCC__INCLUDED_)
#define AFX_MSEDITBOX_H__9CECF3E6_5C4C_11D2_90CC_00104B2C8FCC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CMSEditBox window

class AFX_EXT_CLASS CMSEditBox : public CEdit
{
// Construction
public:
	enum enumEditBoxStyle{NORMAL,BLACK};

	CMSEditBox();
	void	EnableFileDropping( bool bEnable = true );		// Enable Files To Be Dropped

	//
	//	The Exclude Mask Should Be A String Of Characters
	//	To PREVENT The Entry Of.
	//
	void	SetExcludeMask( LPCTSTR cpMask = NULL );		// Set/Clear The Exclude Mask

	//
	//	The Include Mask Should Be A String Of Characters
	//	To ALLOW The Entry Of.
	//
	void	SetIncludeMask( LPCTSTR cpMask = NULL );		// Set/Clear The Include Mask

	//
	//	Use This Function To Remove Invalid Characters From 
	//	A String *BEFORE* Using SetWindowText(...).
	//
	void	StripFilteredChars( LPTSTR cpBuffer );			// Remove Bad Characters From Specified String
	void	SetDoubleRange(int Value);
	void	SetData(int Value);
	void	SetData(unsigned int Value);
	void	SetData(long Value);
	void	SetData(unsigned long Value);
	void	SetData(double Value);
	void	SetData(CString Value);
	void	SetData(bool Value);
	void	GetData(int &Value);
	void	GetData(unsigned int &Value);
	void	GetData(long &Value);
	void	GetData(unsigned long &Value);
	void	GetData(double &Value);
	void	GetData(CString &Value);
	void	GetData(bool &Value);
	void	SetEditBoxText(CString strText);
	void	SetRange(int nMinValue,int nMaxValue);
	void	SetRange(long nMinValue,long nMaxValue);
	void	SetRange(double nMinValue,double nMaxValue);
	bool	CheckRange();
	bool	isChangeData();
	void	OnEditor();		//Added 2005/04/21
// Attributes
public:
	enumEditBoxStyle m_Style;
	bool	m_bOnEdit;//Is it being edited?
	bool	m_bReadonly;	//Added 2005/04/21

// Operations
public:
	void	SetStyle(enumEditBoxStyle Style);
	CString GetShort(UINT id);
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSEditBox)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMSEditBox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSEditBox)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDropFiles(HDROP dropInfo);
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg BOOL OnKillFocusReflect();
	afx_msg BOOL OnSetFocusReflect();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnNcPaint();
	//}}AFX_MSG

	afx_msg	LRESULT	OnPaste( WPARAM, LPARAM );				// Overidden Paste Handler
	afx_msg	LRESULT	OnCut( WPARAM, LPARAM );				// Overidden Cut Handler
	afx_msg	LRESULT	OnCopy( WPARAM, LPARAM );				// Overidden Copy Handler
	afx_msg	LRESULT	OnClear( WPARAM, LPARAM );				// Overidden Delete Handler
	afx_msg	LRESULT	OnUndo( WPARAM, LPARAM );				// Overidden Undo Handler
//	afx_msg	LRESULT	OnSelectAll( WPARAM, LPARAM );			// Overidden Select All Handler

	DECLARE_MESSAGE_MAP()

	int		m_DoubleRange;

	COLORREF m_clrTextColor;
	COLORREF m_clrFocusedTextColor;	// Active (Focused) Text Color
	COLORREF m_clrChangedTextColor;	// Change Data (Focused) Text Color
	COLORREF m_clrFocusedBackColor;	// Active (Focused) Background Color
	COLORREF m_clrBackColor;		// Background Color
	COLORREF m_clrBorderColor;
	COLORREF m_clrBorderCornerColor;

	CString	m_sExcludeCharMask;								// Exclusion Character Mask
	CString	m_sIncludeCharMask;								// Inclusion Character Mask
	CBrush	m_brBGFocusBrush;									// Background Brush
	CBrush	m_brBGBrush;									// Background Brush
	bool	m_bExcludeMask;									// Exclude Mask Flag
	bool	m_bIncludeMask;									// Include Mask Flag
	bool	m_bPasswordMode;
	long	m_MinValue;
	long	m_MaxValue;
	CString m_prevString;
	bool	m_bModify;

	private:
		CMSEditBox(const CMSEditBox& rSrc);
		CMSEditBox&		operator = (const CMSEditBox& rSrc);
		CMSEditBox&		operator = (const bool Value);
		CMSEditBox&		operator = (const int Value);
		CMSEditBox&		operator = (const long Value);
		CMSEditBox&		operator = (const double Value);
		CMSEditBox&		operator = (const CString &Value);
		CMSEditBox&		operator = (const LPCTSTR Value);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FOCUSEDITCTRL_H__9CECF3E6_5C4C_11D2_90CC_00104B2C8FCC__INCLUDED_)
