/* ===================================================================

C2DPushGraph Control (2DPushGraph.h and 2DPushGraph.cpp)

Author:  Stuart Konen
Contact: skonen@gmail.com (Job information welcome)

Description: A push graph control similiar to the graph control located
in Microsoft's Task Manager.

====================================================================*/


#include "stdafx.h"
#include "2DPushGraph.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define PUSHGRAPH_MAX(num, max, type) \
((num > max) ? (type)(max) : (type)(num))

#define PUSHGRAPH_MIN(num, min, type) \
((num < min) ? (type)(min) : (type)(num))


/* Self-Register */
BOOL C2DPushGraph::m_bRegistered = C2DPushGraph::RegisterClass(); 
int Visible;

/////////////////////////////////////////////////////////////////////////////
// C2DPushGraph

C2DPushGraph::C2DPushGraph()
{
	m_bDataLog = false;
	m_nMaxCoords       = -1;
	m_nMoveOffset      = 0;
	m_nPeekOffset      = 0;
	m_bStylesModified  = false;
	m_usLineInterval   = 2;

	m_nMaxLineCount = 0;
	m_ScrollOffset = 0;

	SetPeekRange(0, 100);
	
	SetLabelForMax(_T("100%"));
	SetLabelForMin(_T("0%"));

	SetGridSize(15);	
	

	SetBGColor  ( RGB(0, 0, 0)     );
	SetGridColor( RGB(0, 150, 0)   );
	SetTextColor( RGB(255, 255, 0) );	

	m_Font.CreatePointFont(100, _T("Arial"));

	m_bShowGuideLine = false;
	m_GuideLinePosition = 0;
	m_GuideLineColor = RGB(255,10,10);
}


// ===================================================================

C2DPushGraph::~C2DPushGraph()
{
	while (m_aLines.GetSize())
	{
		delete m_aLines[0];
		m_aLines.RemoveAt(0);
	}
}


// ===================================================================

BOOL C2DPushGraph::RegisterClass()
{
	/* Static function to automatically register this class */

	WNDCLASS wc;
	
	ZeroMemory(&wc, sizeof(WNDCLASS));
                                 
    wc.lpfnWndProc   = ::DefWindowProc;
    wc.hInstance     = (HINSTANCE)::GetModuleHandle(NULL);        
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);                
    wc.lpszClassName = _T("C2DPushGraph");	

    return AfxRegisterClass(&wc);
}


BEGIN_MESSAGE_MAP(C2DPushGraph, CWnd)
	//{{AFX_MSG_MAP(C2DPushGraph)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_SIZING()
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
	ON_WM_HSCROLL()
END_MESSAGE_MAP()


// ===================================================================

bool C2DPushGraph::CreateFromStatic( UINT nStaticID, CWnd* pParent )
{
	CStatic  wndStatic;

	if (pParent == NULL || !wndStatic.SubclassDlgItem(nStaticID, pParent))
	{
		return false;
	}
	

	/* Get the static windows rectangle and transform it into
	parent client coordinates, instead of screen coordinates */

	CRect    rectStatic;

	wndStatic.GetWindowRect(&rectStatic);
	pParent->ScreenToClient(&rectStatic);

		
	if ( !CreateEx( wndStatic.GetExStyle(), 
		            NULL, NULL, WS_CHILD | WS_VISIBLE | wndStatic.GetStyle(),
		            rectStatic, pParent, nStaticID, NULL))
	{		
		wndStatic.DestroyWindow();
		return false;
	}
	
	wndStatic.DestroyWindow();
	return true;
}


// ==========================================================================
// Functions for Setting and Retrieving attributes
// ==========================================================================


COLORREF C2DPushGraph::GetGridColor() const
{
	return m_crGridColor;
}


// ===================================================================

void C2DPushGraph::SetGridColor( COLORREF crColor )
{
	m_crGridColor = crColor;
}


// ===================================================================

COLORREF C2DPushGraph::GetTextColor() const
{
	return m_crTextColor;
}


// ===================================================================

void  C2DPushGraph::SetTextColor( COLORREF crColor )
{
	m_crTextColor = crColor;
}


// ===================================================================

COLORREF C2DPushGraph::GetBGColor() const
{
	return m_crBGColor;
}


// ===================================================================

void C2DPushGraph::SetBGColor( COLORREF crColor )
{
	m_crBGColor = crColor;
}


// ===================================================================

int C2DPushGraph::GetGridSize() const
{
	return m_nGridSize;
}


// ===================================================================

void C2DPushGraph::SetGridSize( unsigned short usWidthAndHeight )
{
	m_nGridSize = PUSHGRAPH_MIN(usWidthAndHeight, 3, int);
}


// ===================================================================

int C2DPushGraph::GetMaxPeek() const
{
	return m_nMaxPeek;
}


// ===================================================================

void C2DPushGraph::SetMaxPeek( int nMax )
{
	m_nMaxPeek = nMax;
}


// ===================================================================

LPCTSTR C2DPushGraph::GetLabelForMax() const
{
	 return (LPCTSTR)m_strMaxLabel;
}


// ===================================================================

void C2DPushGraph::SetLabelForMax( LPCTSTR lpszLabel )
{
	 m_strMaxLabel = lpszLabel;
}


// ===================================================================

int C2DPushGraph::GetMinPeek() const
{
	return m_nMinPeek;
}


// ===================================================================

void C2DPushGraph::SetMinPeek( int nMin )
{	
	if (nMin < 0)
	{
		m_nPeekOffset = 0 - nMin;		
	}
	else
	{
		m_nPeekOffset = 0;
	}

	m_nMinPeek = nMin;
}


// ===================================================================

LPCTSTR C2DPushGraph::GetLabelForMin() const
{
	 return (LPCTSTR)m_strMinLabel;
}


// ===================================================================

void C2DPushGraph::SetLabelForMin( LPCTSTR lpszLabel )
{
	 m_strMinLabel = lpszLabel;
}


// ===================================================================

void C2DPushGraph::SetPeekRange( int nMin, int nMax )
{
	ASSERT(nMin < nMax);

	SetMinPeek(nMin);
	SetMaxPeek(nMax);
}

void C2DPushGraph::SetDataLog(bool bEnable)
{
	m_bDataLog = bEnable;
}

// ===================================================================

unsigned short C2DPushGraph::GetInterval() const
{
	return m_usLineInterval;
}

int C2DPushGraph::GetMaxGridX() const
{
	return m_nMaxCoords;
}

int C2DPushGraph::GetMaxGridY() const
{
	return 0;
}
// ===================================================================

void C2DPushGraph::SetInterval( unsigned short usInterval )
{
	m_usLineInterval = usInterval;
	m_nMaxCoords = -1; // Forces reset
}


// ===================================================================

bool C2DPushGraph::AddLine( UINT uiLineID, COLORREF crColor )
{
	PushGraphLine *pNewLine = new PushGraphLine(uiLineID);

	if (!pNewLine)
	{
		ASSERT(pNewLine && "Out of memory");
		return false;
	}

	pNewLine->crLine = crColor;
	m_aLines.Add(pNewLine);

	return true;
}


// ===================================================================

void C2DPushGraph::RemoveLine( UINT uiLineID )
{
	for (int n = m_aLines.GetSize()-1; n >= 0; --n)
	{
		if (m_aLines[n]->uiID == uiLineID)
		{
			delete m_aLines[n];
			m_aLines.RemoveAt(n);

			--n; // Because we removed a line
		}
	}	
}


// ===================================================================

bool C2DPushGraph::SetLineColor( COLORREF crColor, UINT uiLineID )
{
	PushGraphLine *pLine = internal_LineFromID(uiLineID);
	
	if (pLine == NULL)
	{
		return false; 
	}
	
	pLine->crLine = crColor;
	return true;
}


// ===================================================================

COLORREF C2DPushGraph::GetLineColor( UINT uiLineID )
{
	PushGraphLine *pLine = internal_LineFromID(uiLineID);
	return (pLine) ? pLine->crLine : RGB(0, 0, 0);
}


// ===================================================================

bool C2DPushGraph::Push( int nMagnitude, UINT uiLineID )
{
	PushGraphLine *pLine = internal_LineFromID(uiLineID);
	
	if (pLine == NULL)
	{
		return false; 
	}

	
	/* Now add the magnitude (push point) to the array of push points, but
	first restrict it to the peek bounds */

	if (nMagnitude > m_nMaxPeek) {
		nMagnitude = m_nMaxPeek;
	}
	else if (nMagnitude < m_nMinPeek) {
		nMagnitude = m_nMinPeek;
	}
	
	//nMagnitude -= m_nMinPeek;
	//nMagnitude += m_nPeekOffset;
	
	pLine->aMagnitudes.Add(nMagnitude);

	int MaxPos;
	MaxPos = pLine->aMagnitudes.GetSize();
	if (MaxPos <= m_nMaxCoords) MaxPos = 1;
	else MaxPos -= m_nMaxCoords;
	m_ScrollBar.SetScrollRange(1, MaxPos);
	m_ScrollBar.SetScrollPos(MaxPos);
	m_ScrollOffset = MaxPos;
	if (m_ScrollOffset < 0) m_ScrollOffset = 0;
	
	return true;
}

int C2DPushGraph::GetAt(UINT uiLineID,int Index)
{
	PushGraphLine *pLine = internal_LineFromID(uiLineID);

	if (pLine == NULL)  return 0;

	int nSize = pLine->aMagnitudes.GetSize();
	if (Index >= nSize) return 0;

	return pLine->aMagnitudes[Index];
}

C2DPushGraph::PushGraphLine* C2DPushGraph::GetGraphDataPointer(UINT uiLineID)
{
	return internal_LineFromID(uiLineID);
}
// ===================================================================

void C2DPushGraph::ShowAsBar( UINT uiLineID, bool bAsBar )
{
	PushGraphLine *pLine = internal_LineFromID(uiLineID);
	
	if (pLine)
	{
		pLine->bShowAsBar = bAsBar;
	}
}


// ===================================================================

void C2DPushGraph::Update()
{
	int nGreatest = 0;  // Largest push point count
		
	for (int n=0; n < m_aLines.GetSize(); ++n)
	{
		if (nGreatest < m_aLines[n]->aMagnitudes.GetSize())
		{
			nGreatest = m_aLines[n]->aMagnitudes.GetSize();
		}
	}

	if (nGreatest >= m_nMaxCoords)
	{
		m_nMoveOffset = (m_nMoveOffset - (((nGreatest-m_nMaxCoords)+1)*m_usLineInterval)) % m_nGridSize;
	}

	m_nMaxLineCount = nGreatest;

	RedrawGraph();
}

void C2DPushGraph::DeleteGraphData(UINT uiLineID)
{
	PushGraphLine *pLine = internal_LineFromID(uiLineID);
	
	if(pLine) pLine->aMagnitudes.RemoveAll();

	m_nMaxLineCount = 0;
	m_nMaxCoords = -1;
}
/*
bool C2DPushGraph::DeleteGraphData( int nMagnitude, UINT uiLineID )
{
	
	PushGraphLine *pLine = internal_LineFromID(uiLineID);
	
	if (pLine == NULL)
	{
		return false; 
	}

	
	// Now add the magnitude (push point) to the array of push points, but
	// first restrict it to the peek bounds

	if (nMagnitude > m_nMaxPeek) {bVisible = TRUE;
		nMagnitude = m_nMaxPeek;
	}
	else if (nMagnitude < m_nMinPeek) {bVisible = TRUE;
		nMagnitude = m_nMinPeek;
	}
	
	nMagnitude -= m_nMinPeek;
	nMagnitude += m_nPeekOffset;
	
	pLine->aMagnitudes.Add(nMagnitude);
	return true;
}
*/
// ===================================================================

void C2DPushGraph::OnPaint() 
{	
	CPaintDC paintDC(this);	


	if (IsWindow(m_ScrollBar.GetSafeHwnd()) == FALSE) {
		CRect rect,rect3;
		GetClientRect(rect3);
		rect.SetRect(rect3.left, rect3.bottom - _GRID_SCROLLBAR_WIDTH, rect3.right , rect3.bottom);
		m_ScrollBar.Create(WS_CHILD | WS_VISIBLE | SBS_HORZ, rect, this, 5000);
		m_ScrollBar.SetScrollRange(1, 1);
		m_ScrollBar.SetScrollPos(1);
		m_ScrollBar.ShowWindow(SW_SHOW);
	}

	/* First we create the back buffer */
	CDC &dc = internal_InitBackBuffer(paintDC);
	
	/* Ensure we don't draw out of our client rectangle */
	CRect &rectClient = getClientRect();

	rectClient.bottom -= _GRID_SCROLLBAR_WIDTH;
	m_GraphRect = rectClient;

	dc.IntersectClipRect(&rectClient);	
	
	/* Fill the background */
	dc.FillSolidRect(&rectClient, m_crBGColor);

	dc.SetBkMode(TRANSPARENT);
	
	if (m_bShowMinMax)
	{
		/* Show maximum and minimum labels */
		internal_DrawMinMax(dc, rectClient);
	}

	if (m_bShowGrid)
	{
		/* Show the grid overlay */
		internal_DrawGrid(dc, rectClient);
	}

	internal_DrawLines(dc, rectClient ,m_ScrollOffset);

	if (m_bShowGuideLine) {
		internal_DrawGuideLine(dc, rectClient, m_GuideLinePosition);
	}

	internal_FreeBackBuffer(paintDC);	

	if (m_bStylesModified)
	{
		/* Reset styles if resized */
		GetParent()->ModifyStyle(WS_CLIPCHILDREN, 0);
		ModifyStyle(WS_CLIPSIBLINGS, 0);

		m_bStylesModified = false;
	}
}


// ===================================================================

CDC& C2DPushGraph::internal_InitBackBuffer(CPaintDC &dc)
{
	/* Create the offscreen DC and associated bitmap */

	m_dcBack.CreateCompatibleDC(&dc);
	m_bmBack.CreateCompatibleBitmap(&dc, getClientRect().Width(),
	         getClientRect().Height());

	m_pOldBitmap = m_dcBack.SelectObject(&m_bmBack);
	return m_dcBack;
}


// ===================================================================

void C2DPushGraph::internal_FreeBackBuffer(CPaintDC &dc)
{
	/* Copy the offscreen buffer to the onscreen CPaintDC.
	Then free the back buffer objects. */

	dc.BitBlt(getClientRect().left, getClientRect().top, 
              getClientRect().Width(),  getClientRect().Height(),
              &m_dcBack, getClientRect().left, getClientRect().top,
			  SRCCOPY);

	dc.SelectObject(m_pOldBitmap);

	m_bmBack.DeleteObject();
	m_dcBack.DeleteDC();
}


// ===================================================================

C2DPushGraph::PushGraphLine* C2DPushGraph::internal_LineFromID( UINT uiLineID )
{
	/* Find the corresponding line to the passed ID */

	for (int n = m_aLines.GetSize()-1; n >= 0; --n)
	{
		if (m_aLines[n]->uiID == uiLineID)
		{
			return m_aLines[n];			
		}
	}

	return NULL;
}


// ===================================================================

void C2DPushGraph::internal_DrawMinMax( CDC &dc, CRect& rect)
{
	CFont *pOldFont;
	
	CSize MaxSize = dc.GetTextExtent(m_strMaxLabel);
	CSize MinSize = dc.GetTextExtent(m_strMinLabel);

	int nTextWidth = 
		((MaxSize.cx > MinSize.cx) ? MaxSize.cx : MinSize.cx) + 6;		


	/* Draw the labels (max: Top) (min: Bottom) */
	pOldFont = dc.SelectObject(&m_Font);

	dc.SetTextColor(m_crTextColor);

	dc.TextOut(nTextWidth/2-(MaxSize.cx/2), 2, m_strMaxLabel);
	dc.TextOut(nTextWidth/2-(MinSize.cx/2), 
		rect.Height()-MinSize.cy-2, m_strMinLabel);


	/* Draw the bordering line */

	CPen penBorder(PS_SOLID, 1, m_crGridColor);
	CPen *pOldPen = dc.SelectObject(&penBorder);

	dc.MoveTo(nTextWidth + 6, 0);
	dc.LineTo(nTextWidth + 6, rect.Height());


	dc.SelectObject(pOldPen);
	penBorder.DeleteObject();

	dc.SelectObject(pOldFont);

	/* Offset the graph rectangle so it doesn't overlap the labels */

	rect.left = nTextWidth + 6;
}


// ===================================================================

void C2DPushGraph::internal_DrawLines(CDC &dc, CRect& rect,long Offset)
{
	CPen penLine;
	CPen *pOldPen = NULL;
	int nGreatest = 0,n;
	double Scale = (double)rect.Height() / double(m_nMaxPeek - m_nMinPeek);
	double BasePos = rect.Height() + (m_nMinPeek * Scale);

	if (m_nMaxCoords == -1)
	{
		/* Maximum push points not yet calculated */

		m_nMaxCoords = (rect.Width() / m_usLineInterval) - 4
		               + (rect.Width() % m_usLineInterval ? 1 : 0);

		if (m_nMaxCoords <= 0)
		{
			m_nMaxCoords = 1;
		}
	}


	for (n=0; n < m_aLines.GetSize(); ++n)
	{		
		if (nGreatest < m_aLines[n]->aMagnitudes.GetSize())
		{
			nGreatest = m_aLines[n]->aMagnitudes.GetSize();
		}
	}

	m_nMaxLineCount = nGreatest;

	if (nGreatest == 0)
	{		
		return; // No lines to draw
	}


	for (n = 0; n < m_aLines.GetSize(); ++n)
	{
		/* If the line has less push points than the line with the greatest
		number of push points, new push points are appended with
		the same magnitude as the previous push point. If no push points
		exist for the line, one is added with the least magnitude possible. */
		
		PushGraphLine *pLine = m_aLines[n];
		if(!pLine->visible) continue;
	
		if (!pLine->aMagnitudes.GetSize())
		{
			pLine->aMagnitudes.Add(m_nMinPeek);
		}

		while (pLine->aMagnitudes.GetSize() < nGreatest)
		{			
			pLine->aMagnitudes.Add(
				pLine->aMagnitudes[pLine->aMagnitudes.GetSize()-1]);
		}


		while (m_bDataLog == false && m_aLines[n]->aMagnitudes.GetSize() >= m_nMaxCoords)
		{
			m_aLines[n]->aMagnitudes.RemoveAt(0);
		}

		if (!m_aLines[n]->aMagnitudes.GetSize())
		{
			/* No push points to draw */
			return;			
		}


		/* Now prepare to draw the line or bar */
		penLine.CreatePen(PS_SOLID, 1, m_aLines[n]->crLine);	// Pen thickness


		pOldPen = dc.SelectObject(&penLine);


		if (pLine->bShowAsBar)
		{
			dc.MoveTo(rect.left, rect.Height());
		}
		else
		{
			dc.MoveTo(rect.left, nGreatest == 1 ? rect.Height() : (int)(BasePos - (pLine->aMagnitudes[0] * Scale)));
		}
		
		int n2 = 0,nSize = pLine->aMagnitudes.GetSize();
		if (m_bDataLog) {
			n2 = pLine->aMagnitudes.GetSize() - m_nMaxCoords;
			if (n2 < 0) n2 = 0;
			if(Offset != -1){
				if (Offset > n2) Offset = n2;
				else n2 = Offset;
			}
			if (n2 + m_nMaxCoords < nSize) nSize = n2 + m_nMaxCoords;
		}

		for (int gx = 0; n2 < nSize; ++n2,gx++)
		{
			if (pLine->bShowAsBar)
			{

				/* The line is set to be shown as a bar graph, so
				first we get the bars rectangle, then draw the bar */

				CRect rectBar;

				rectBar.left   = rect.left + (gx * (m_usLineInterval)) + 1;
				rectBar.right  = rectBar.left + GetInterval() - 1;
				rectBar.bottom = rect.Height();
				rectBar.top    = (LONG)(BasePos - (pLine->aMagnitudes[n2] * Scale));

				internal_DrawBar(dc, rectBar, *pLine);
			}

			else
			{
				/* Draw a line */
				dc.LineTo(rect.left + (gx * m_usLineInterval), (int)(BasePos - (pLine->aMagnitudes[n2] * Scale)));

			}

		}
		
		dc.SelectObject(pOldPen);	

		penLine.DeleteObject(); // Free Pen 
	}

}

void  C2DPushGraph::internal_DrawGuideLine(CDC &dc, CRect &rect, int nPos)
{
	CPen penLine;
	CPen *pOldPen = NULL;

	penLine.CreatePen(PS_SOLID, 1, m_GuideLineColor);
	pOldPen = dc.SelectObject(&penLine);

	nPos = rect.left + m_usLineInterval * nPos;

	dc.MoveTo(nPos, rect.top);
	dc.LineTo(nPos, rect.bottom);

	dc.SelectObject(pOldPen);
	penLine.DeleteObject();
}


// ===================================================================

void C2DPushGraph::internal_DrawBar( CDC &dc, CRect& rect, 
                                     PushGraphLine& rLine )
{
	COLORREF &crFill = rLine.crLine;
	GraphColor gcTopLeft, gcBottomRight;
		
	
	/* gcTopLeft is the left and top frame color, gcBottomRight
	is the right and bottom frame color */	


	if (GetRValue(crFill))
	{
		gcTopLeft.bRed     = PUSHGRAPH_MAX(GetRValue(crFill)+40, 255, BYTE);
		gcBottomRight.bRed = PUSHGRAPH_MIN(GetRValue(crFill) - 40, 0, BYTE);
	}

	if (GetBValue(crFill))
	{
		gcTopLeft.bBlue      = PUSHGRAPH_MAX(GetBValue(crFill)+40, 255, BYTE);
		gcBottomRight.bBlue  = PUSHGRAPH_MIN(GetBValue(crFill) - 40, 0, BYTE);
	}

	if (GetGValue(crFill))
	{
		gcTopLeft.bGreen     = PUSHGRAPH_MAX(GetGValue(crFill)+40, 255, BYTE);
		gcBottomRight.bGreen = PUSHGRAPH_MIN(GetGValue(crFill) - 40, 0, BYTE);
	}
			 

	dc.FillSolidRect(&rect, rLine.crLine);
	dc.Draw3dRect(&rect, gcTopLeft, gcBottomRight);
}


// ===================================================================

void C2DPushGraph::internal_DrawGrid( CDC &dc, CRect& rect)
{
	/* Draw the grid overlay. 
	
	We use rect.left as our x offset instead of zero because
	if m_bShowMinMax is true, then rect.left is set to the 
	first pixel after the labels. */

	CPen GridPen( PS_SOLID, 1, m_crGridColor );
	CPen *pOldPen = dc.SelectObject(&GridPen);
	int n;


	for (n = rect.Height()-1; n >= 0; n -= m_nGridSize)
	{
		dc.MoveTo(rect.left, n);
		dc.LineTo(rect.right, n);
	}
		
	for (n = rect.left + m_nMoveOffset; n < rect.right; n += m_nGridSize)
	{
		if (n < rect.left)
		{
			continue;
		}

		dc.MoveTo(n, 0);
		dc.LineTo(n, rect.Height());
	}

	dc.SelectObject(pOldPen);
	GridPen.DeleteObject();
}


// ===================================================================

CRect& C2DPushGraph::getClientRect()
{
	static CRect rectClient;
	return (GetClientRect(&rectClient), rectClient);
}


// ===================================================================

BOOL C2DPushGraph::OnEraseBkgnd(CDC*) 
{
	return FALSE;
}


// ===================================================================

void C2DPushGraph::OnSizing(UINT fwSide, LPRECT pRect) 
{

	if (GetParent()->GetStyle() & ~WS_CLIPCHILDREN)
	{
		/* Eliminate flickering */

		m_bStylesModified = true;
		GetParent()->ModifyStyle(0, WS_CLIPCHILDREN);		
	}

	ModifyStyle(0, WS_CLIPSIBLINGS);


	CWnd::OnSizing(fwSide, pRect);		
	(m_nMaxCoords = -1, Invalidate());	
}


// ===================================================================

void C2DPushGraph::OnSize(UINT nType, int cx, int cy) 
{
	CWnd::OnSize(nType, cx, cy);	
	(m_nMaxCoords = -1, Invalidate());
}

// ===================================================================

void C2DPushGraph::ShowLine(UINT uiLineID, bool show)
{
	PushGraphLine *pLine = internal_LineFromID(uiLineID);

	if (pLine)
	{
		pLine->visible = show;
	}
}

bool C2DPushGraph::RedrawGraph()
{
	return RedrawWindow(m_GraphRect) ? true : false;
}

void C2DPushGraph::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	if (nSBCode >= SB_LINELEFT && SB_LINELEFT <= SB_PAGERIGHT) {
		m_ScrollOffset = m_ScrollBar.GetScrollPos();
	}
	switch (nSBCode) {
		case SB_LINELEFT:
			m_ScrollOffset -= 1;
			break;
		case SB_LINERIGHT:
			m_ScrollOffset += 1;
			break;
		case SB_PAGELEFT:
			m_ScrollOffset -= 10;
			break;
		case SB_PAGERIGHT:
			m_ScrollOffset += 10;
			break;
		case SB_THUMBTRACK:
			m_ScrollOffset = nPos;
			break;
	}
	int Min, Max;
	pScrollBar->GetScrollRange(&Min, &Max);
	if (m_ScrollOffset < Min) m_ScrollOffset = Min;
	else if (m_ScrollOffset > Max)  m_ScrollOffset = Max;

	pScrollBar->SetScrollPos(m_ScrollOffset);
	TRACE(_T("Scrollbar %d\n"), m_ScrollOffset);

	m_ScrollOffset = (int)((double)m_ScrollOffset / m_ScrollScale);

	TRACE(_T("Scroll Offset %d\n"), m_ScrollOffset);
	
	RedrawGraph();

	CWnd::OnHScroll(nSBCode, nPos, pScrollBar);
}

void C2DPushGraph::UpdateScrollBar()
{
	int MaxPos;
	PushGraphLine *pLine = m_aLines[0];
	m_ScrollScale = 1.0;
	MaxPos = pLine->aMagnitudes.GetSize() - m_nMaxCoords;
	if (MaxPos > 32767) {
		m_ScrollScale = 32767.0 / (double)MaxPos;
		MaxPos = 32767;
	}
	if (MaxPos < 1) MaxPos = 1;
	m_ScrollBar.SetScrollRange(1, MaxPos);

	//Use the code below to set to the last position
	//m_ScrollBar.SetScrollPos(MaxPos);
	//m_ScrollOffset = MaxPos / m_ScrollScale;
	//if (m_ScrollOffset < 0) m_ScrollOffset = 0;

	//To set to the first position
	m_ScrollBar.SetScrollPos(1);
	m_ScrollOffset = 0;
}

void C2DPushGraph::SetScrollPos(int nPos)
{
	m_ScrollOffset = nPos;
	if (m_ScrollOffset < 1) m_ScrollOffset = 1;
	else if (m_ScrollOffset > m_nMaxLineCount)  m_ScrollOffset = m_nMaxLineCount;

	m_ScrollBar.SetScrollPos((int)((double)m_ScrollOffset * m_ScrollScale));

	RedrawGraph();
}

int C2DPushGraph::GetScrollPos()
{
	return (int)((double)m_ScrollBar.GetScrollPos() / m_ScrollScale);
}

void C2DPushGraph::ShowGuideLine(bool bVisible)
{
	m_bShowGuideLine = bVisible;
}

bool C2DPushGraph::SetGuideLinePosition(int nPos)
{
	CRect rect;
	bool ret = false;
	if (nPos < 0) nPos = 0;
	else if(nPos >= m_nMaxCoords) nPos = m_nMaxCoords - 1;
	else ret = true;

	m_GuideLinePosition = nPos;
	return ret;
}

void C2DPushGraph::SetGuideLineColor(COLORREF Color)
{
	m_GuideLineColor = Color;
}

void C2DPushGraph::SetScrollBarEnable(bool bEnable)
{
	m_ScrollBar.EnableWindow(bEnable);
}

int C2DPushGraph::GetGuideLinePosition()
{
	return m_GuideLinePosition;
}
