#if !defined(AFX_MSCHART_H__1FD81FDA_051F_48C1_9DAC_6F9B3D286ACF__INCLUDED_)
#define AFX_MSCHART_H__1FD81FDA_051F_48C1_9DAC_6F9B3D286ACF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MSChart.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMSChart window

class AFX_EXT_CLASS CMSChart : public CWnd
{
// Construction
public:
	CMSChart();
	void SetData(int Col,int Row,long *pData);
	void SetData(int Col,int Row,double *pData);
	void SetColHeader(int ColIndex,CString HeaderName);
	void SetRowHeader(int RowIndex,CString HeaderName);
	void DrawChart(CDC *pDC = NULL);
	void SetRedraw(bool bRedraw = true);
	COLORREF GetBarColorList(int Index);
	void SetBarColor(int ColIndex,COLORREF color);

// Attributes
public:
	int		m_Cols;
	int		m_Rows;
	int		m_nChartDataType;//0:long , 1:double
	long	*m_pChartData_long;
	double	*m_pChartData_double;
	long	*m_pChartData_long_min;
	long	*m_pChartData_long_max;
	long	m_ChartData_long_min;
	long	m_ChartData_long_max;
	double	*m_pChartData_double_min;
	double	*m_pChartData_double_max;
	double	m_ChartData_double_min;
	double	m_ChartData_double_max;
	COLORREF *m_pBarColor;
	CString	*m_pstrColHeader;
	CString	*m_pstrRowHeader;

	bool	m_bRedraw;
private:
	int		m_MousePosX;
	bool	m_bMouseFocus;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSChart)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMSChart();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMSChart)
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MSCHART_H__1FD81FDA_051F_48C1_9DAC_6F9B3D286ACF__INCLUDED_)
