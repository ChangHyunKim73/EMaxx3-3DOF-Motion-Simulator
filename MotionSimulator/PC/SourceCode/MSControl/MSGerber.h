// MSGerber.h: interface for the CMSGerber class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MSGERBER_H__D6C63AF9_CCBC_4476_926F_981019DE2929__INCLUDED_)
#define AFX_MSGERBER_H__D6C63AF9_CCBC_4476_926F_981019DE2929__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <vector>
using namespace std;

class AFX_EXT_CLASS CMSGerber
{
public:
	struct _gerber_buffer{
		BYTE	nType;	//0:line , 1:arc , 2:aperture
		bool	bSwitch;
		double	x,y;//For ARC, indicates the center point of the arc
		double	angle;// Indicates the rotation angle of the ARC
	};

	struct _XY {
		double X, Y;
	};

	struct _XY2 {
		double X1, Y1;
		double X2, Y2;
	};

	CMSGerber();
	virtual ~CMSGerber();

	int		GetData_int();
	double	GetData_double(int AxisNo);

	int		NumberOfCoordinate(int AxisNo);
	void	MoveTo(double x,double y);
	void	LineTo(double x,double y);
	void	Arc(double x,double y,double angle);
	void	ClearBuffer();
	bool	Load(CString filename);
	long	GetCommandLine(long dOffset,int &length);
	void	Gerber_execute(int length);
	void	OrientCorrection();
	void	AdjustRect(double width = -1,double height = -1);
	
	double	m_UnitScale;
	int		m_NumberOfIntger_Coordinate[2];//[0]:X, [1]:Y
	int		m_NumberOfDecimal_Coordinate[2];
	
	bool	m_bZeroOmission_Leading;// otherwise ZeroOmission_trailing
	bool	m_bAbsoluteCoordinate;

	//0:linear interplation, 1: clockwise curcular interpolation , 2: countclockwise curcular interpolation 
	int		m_InterpolationMode;

	bool	m_bSingleQuadrantMode;

	FILE*	m_pfHandle;
	_XY2	m_rect;
	char*	m_fileBuffer;
	char	m_CurrentLineString[255];
	int		m_CurrentLineIndex;
	long	m_fileLength;
	long	m_GerberLength;
	_XY		m_CurrentPos;
	_XY		m_OldPos;
	_XY		m_DoubleCheckPos;
	_XY		m_ReferencePosition;
	int		m_nCurrentPenSwitch;
	int		m_nOldPenSwitch;
	vector<_gerber_buffer *> m_gerberbuffer;
};

#endif // !defined(AFX_MSGERBER_H__D6C63AF9_CCBC_4476_926F_981019DE2929__INCLUDED_)
