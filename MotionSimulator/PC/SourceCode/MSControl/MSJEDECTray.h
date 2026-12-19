#if !defined(AFX_MSJEDECTRAY_H__DAD98716_AB5A_4673_BFAB_EE9E30E0D8FD__INCLUDED_)
#define AFX_MSJEDECTRAY_H__DAD98716_AB5A_4673_BFAB_EE9E30E0D8FD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSJEDECTray.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSJEDECTray window

class AFX_EXT_CLASS CMSJEDECTray : public CWnd
{
// Construction
public:
	enum UnitType { NoUnit,Normal,Good,IDReject,MARKReject,Reject};

	CMSJEDECTray();

// Attributes
public:
	int		m_optTrayCorner;//Device의 꼭지점 R
	double	m_optTrayUnitSpace;// Unit와 Unit간이 여유공간
	double	m_optTrayMargin;//Tray와 Unit간의 여백
	int		m_optTrayOrietationSize;//Corner의 Orientation표시의 크기

	bool	m_bRedraw;

	//2005/09/07 추가
	int		m_SelectUnitX;
	int		m_SelectUnitY;

	bool	m_bShowTray;
	COLORREF m_clrTray;
	COLORREF m_clrUnit;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSJEDECTray)
	//}}AFX_VIRTUAL

// Implementation
public:
	void	SetRedraw(bool bRedraw);
	void	SetTrayDimension(int UnitX,int UnitY);
	bool	UpdateTray();
	int		GetTrayMapData(int X,int Y);
	void	SetTrayMapData(int X,int Y,int nData);
	void	ClearTrayMapData();
	void	SetTrayColor(COLORREF Color);
	void	ShowTray(bool bShow);
	void	SetUnitXnumber(int Value);
	void	SetUnitYnumber(int Value);
	virtual ~CMSJEDECTray();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSJEDECTray)
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int		m_nUnitXnumber;
	int		m_nUnitYnumber;
	char	m_TrayMapData[150 * 150];
	double	m_fScaleX;
	double	m_fScaleY;
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSJEDECTRAY_H__DAD98716_AB5A_4673_BFAB_EE9E30E0D8FD__INCLUDED_)
