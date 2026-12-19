// MSDxf.h: interface for the CMSDxf class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MSDXF_H__22BF8160_B31A_442F_B8DE_136B27CD9922__INCLUDED_)
#define AFX_MSDXF_H__22BF8160_B31A_442F_B8DE_136B27CD9922__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <vector>
using namespace std;


#define _MAX_BLOCK_COUNT	200

class AFX_EXT_CLASS CMSDxf
{
public:
	enum COMMAND {MOVETO,LINETO,CIRCLE,ARC};
	struct _dxf_buffer{
		COMMAND command;
		double x,y;
		double radius;
		double start_angle;
		double end_angle;
	};
	struct _block{
		vector <_dxf_buffer *> dxfbuffer;
		CString Name;
		double OrgX;
		double OrgY;
	};

	struct _XYZ {
		double X, Y, Z;
	};

	struct _XY2 {
		double X1, Y1;
		double X2, Y2;
	};
	
	CMSDxf();
	virtual ~CMSDxf();
	void	MoveTo(double x,double y);
	void	LineTo(double x,double y);
	void	Circle(double x,double y,double radius);
	void	Arc(double x,double y,double radius,double start_angle,double end_angle);

	FILE*	m_pfHandle;
	_XY2	m_rect;
	wchar_t	m_buf[255];
	//CArray<_dxf_buffer *,_dxf_buffer *> m_dxfbuffer;
	vector <_dxf_buffer *> *m_pbuffer;
	vector <_dxf_buffer *> m_dxfbuffer;
	_block	m_dxfBlocks[_MAX_BLOCK_COUNT];
	int		m_nBlockCount;
	bool	m_bProcessingInBlock;//Is a block being processed?
	double	m_offsetX,m_offsetY;

	void	ClearDXFBuffer();
	bool	Load(CString filename);
	bool	GetCommandLine(wchar_t *Buffer);
	void	read_head_section();
	void	read_layer_section();
	void	draw_entity();
	int		layer_check();
	int		search_entity();
	void	draw_line();
	void	draw_pline();
	void	draw_lwpline();
	void	draw_circle();
	void	draw_arc();
	void	BeginBlock();
	void	EndBlock();
	void	InsertBlock();
	bool	search_string(const wchar_t* entry);
	int		search_string(const wchar_t* entry1,const wchar_t* entry2);
	void	line_skip(int count);
	void	NormalizePosition();
	void	AdjustRect(double width= -1,double height = -1);

	void	GetLimit(double x,double y);
	void	GetArcLimit(double x,double y,double radius,double start_angle,double end_angle);
	static double	GetAngle(double sx, double sy, double ex, double ey);
	static bool	GetCircle3P(double startx,double starty,double passx,double passy,double endx,double endy,double &centerx,double &centery,double &radius);
	static int isCCW(double StartX,double StartY,double PassX,double PassY,double EndX,double EndY);
};

#endif // !defined(AFX_MSDXF_H__22BF8160_B31A_442F_B8DE_136B27CD9922__INCLUDED_)
