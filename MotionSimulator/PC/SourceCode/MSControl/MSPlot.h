// MSPlot.h: interface for the CMSPlot class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MSPLOT_H__FFF0C3B6_9706_41F5_8E89_F8221DE2F94C__INCLUDED_)
#define AFX_MSPLOT_H__FFF0C3B6_9706_41F5_8E89_F8221DE2F94C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <vector>
using namespace std;

class AFX_EXT_CLASS CMSPlot
{
public:
	struct _plt_buffer{
		bool	bSwitch;
		double	x,y;
	};

	struct _XY {
		double X, Y;
	};

	struct _XY2 {
		double X1, Y1;
		double X2, Y2;
	};

	CMSPlot();
	virtual ~CMSPlot();

	void	MoveTo(double x,double y);
	void	LineTo(double x,double y);
	void	ClearBuffer();
	bool	Load(CString filename);
	long	GetCommandLine(char *lpBuffer,char sep_code,long dOffset);
	void	hpgl_execute(char *pCmdLine, int nCmd);
	int		check_cmd(char *pCmd);
	void	OrientCorrection();
	void	AdjustRect(double width = -1,double height = -1);


	FILE*	m_pfHandle;
	_XY2	m_rect;
	char*	m_fileBuffer;
	long	m_fileLength;
	long	m_hpglLength;
	_XY		m_CurrentPos;
	_XY		m_OldPos;
	_XY		m_DoubleCheckPos;
	bool	m_bCurrentPenSwitch;
	bool	m_bOldPenSwitch;
	//CArray<_plt_buffer *,_plt_buffer *> m_pltbuffer;
	vector<_plt_buffer *> m_pltbuffer;
};

#endif // !defined(AFX_MSPLOT_H__FFF0C3B6_9706_41F5_8E89_F8221DE2F94C__INCLUDED_)
