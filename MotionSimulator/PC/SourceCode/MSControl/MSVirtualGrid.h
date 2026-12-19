// MSVirtualGrid.h: interface for the MSVirtualGrid class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MSVIRTUALGRID_H__A1460889_B9D8_4E3E_B578_49D7F654B553__INCLUDED_)
#define AFX_MSVIRTUALGRID_H__A1460889_B9D8_4E3E_B578_49D7F654B553__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <vector>
using namespace std;

class AFX_EXT_CLASS CMSVirtualGrid : public CWnd
{
public:
	enum _GRID_MSG{
		GM_CELLDATA,//MSG, col, row, CString &,COLORREF
		GM_LBUTTONDOWN,
		GM_LBUTTONUP,
		GM_LBUTTONDBLCLK,
		GM_RBUTTONDOWN,
		GM_RBUTTONUP,
		GM_RBUTTONDBLCLK,
		GM_MOUSEMOVE,
		GM_KEYDOWN,
		GM_KEYUP,
		GM_ENTERCELL,
	};

	enum CELL_ALIGNMENT{
		ALIGN_LEFTTOP,
		ALIGN_LEFTCENTER,
		ALIGN_LEFTBOTTOM,
		ALIGN_CENTERTOP,
		ALIGN_CENTERCENTER,
		ALIGN_CENTER_BOTTOM,
		ALIGN_RIGHTTOP,
		ALIGN_RIGHTCENTER,
		ALIGN_RIGHTBOTTOM,
	};

	struct FixedCellInfo {
		CString strTitle;
		CRect RectCell;
		CRect RectText;
		CELL_ALIGNMENT Alignment;
	} ;
	struct CellInfo{
		CString Text;
		COLORREF TextColor;
		COLORREF CellColor;
	};

	CMSVirtualGrid();
	virtual ~CMSVirtualGrid();

	void ClearData();

	void SetVirtualMode(bool bVirtualMode);
	void SetRowAutoLabeling(bool bAuto);
	void SetCols(long MaxCol);
	void SetRows(long MaxRow);
	void SetColsRows(long MaxCol,long MaxRow);

	void SetBackgroundColor(COLORREF Color);
	void SetDefaultCellColor(COLORREF Color);
	void SetFixedCellColor(COLORREF Color);
	void SetSelectedCellColor(COLORREF Color);
	void SetDefaultCellTextColor(COLORREF Color);
	void SetFixedCellTextColor(COLORREF Color);
	void SetCellColor(COLORREF Color);
	void SetCellColor(long Col,long Row,COLORREF Color);
	void SetCellTextColor(COLORREF Color);
	void SetCellTextColor(long Col,long Row,COLORREF Color);
	void SetText(CString CellText);
	void SetText(int CellData);
	void SetText(long CellData);
	void SetText(double CellData);
	void SetTextMatrix(CString CellText);
	void SetTextMatrix(int CellData);
	void SetTextMatrix(long CellData);
	void SetTextMatrix(double CellData);
	void SetTextMatrix(long Col,long Row,CString CellText);
	void SetTextMatrix(long Col,long Row,int CellData);
	void SetTextMatrix(long Col,long Row,long CellData);
	void SetTextMatrix(long Col,long Row,double CellData);

	void SetFormatString(CString strFormat);

	void SetFixedAlignment(int Col,CELL_ALIGNMENT Alignment);
	void SetColAlignment(int Col,CELL_ALIGNMENT Alignment);

	void SetCol(long Index);
	void SetRow(long Index);
	void SetColRow(long Col,long Row);
	void SetColSel(long Index);
	void SetRowSel(long Index);

	void SetLeftCol(long Col);
	void SetTopRow(long Row);

	void SetColWidth(int Col,int Width);

	void SetEnabled(bool bEnable);
	void SetRedraw(bool bRedraw);

	void SetHookFunction(int (*func)(CMSVirtualGrid*,_GRID_MSG,int,int,LPARAM,LPARAM));
	
	long GetCol();
	long GetRow();
	long GetColSel();
	long GetRowSel();

	long GetCols();
	long GetRows();

	long GetTopRow();

	int	GetMouseCol();
	int GetMouseRow();

	int GetColWidth(int Col);
	int GetRowHeight();
	int GetVisibleColCount();
	int GetVisibleRowCount();

	CString GetText();
	int		GetText_int();
	long	GetText_long();
	double	GetText_double();
	CString GetTextMatrix();
	int		GetTextMatrix_int();
	long	GetTextMatrix_long();
	double	GetTextMatrix_double();
	CString GetTextMatrix(long Col,long Row);
	int		GetTextMatrix_int(long Col,long Row);
	long	GetTextMatrix_long(long Col,long Row);
	double	GetTextMatrix_double(long Col,long Row);

	bool	RemoveItem(long Row);

	void CalcGrid();
	void DrawGrid(CDC *pDC = NULL,long TopIndex = -1);
	void UpdateScrollbar();
	COLORREF ShiftColor(COLORREF Color ,int Value);

private:
	bool MakeCellData(long Cols,long Rows);

private:
	vector<FixedCellInfo*>  m_FixedCellInfo;
	vector<CellInfo*>		m_CellInfo;
	bool m_bVirtualMode;
	bool m_bRowAutoLabeling;//Automatically numbers the first cell of the col.
	long m_Col,m_Row,m_ColSel,m_RowSel,m_Cols,m_Rows;
	long m_prevCol,m_prevRow;
	long m_LeftCol,m_TopRow;
	long m_EndCol,m_EndRow;
	int	m_GridVisibleRowCount;//Number of Row Cells in the Grid shown on screen
	int m_GridVisibleColCount;//Number of Col Cells in the Grid shown on screen
	bool m_bColSelectAll;
	bool m_bRowSelectAll;

	COLORREF m_clrBackground,m_clrCell,m_clrFixedCell,m_clrSelectedCell,m_clrCellText,m_clrFixedCellText;

	bool m_bRedraw;
	bool m_bEnabled;
	bool m_bVisibleHorizontalScroll;
	bool m_bVisibleVerticalScroll;
	bool m_bScrollEnabled;
	CScrollBar m_scrollHoriz;
	CScrollBar m_scrollVert;

	bool	m_bMouseDrag;
	bool	m_bShiftKey;

	int (*m_pfnHookFunction)(CMSVirtualGrid *pControl,_GRID_MSG Message,int,int,LPARAM,LPARAM);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMSVirtualGrid)
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL


	// Generated message map functions
protected:
	//{{AFX_MSG(CMSVirtualGrid)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_MSVIRTUALGRID_H__A1460889_B9D8_4E3E_B578_49D7F654B553__INCLUDED_)
