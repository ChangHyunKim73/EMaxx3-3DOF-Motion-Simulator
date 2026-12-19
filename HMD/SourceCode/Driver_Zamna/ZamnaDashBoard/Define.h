#ifndef __DISCRAFT_DEFINE
#define __DISCRAFT_DEFINE

#include <vector>
using namespace std;

struct _Offset {
	double X;
	double Y;

	void Set(const double a, const double b) { X = a; Y = b; }

	// Allowed to reference as [0], [1], or [2], instead of .x, .y, or .z, respectively
	double &operator[](long i) { return((&X)[i]); }
	const double &operator[](long i) const { return((&X)[i]); }
	_Offset& operator = (const _Offset &Value) {
		X = Value.X;
		Y = Value.Y;
		return *this;
	}
};

struct _XY {
	double X;
	double Y;

	void Set(const double a, const double b) { X = a; Y = b; }

	// Allowed to reference as [0], [1], or [2], instead of .x, .y, or .z, respectively
	double &operator[](long i) { return((&X)[i]); }
	const double &operator[](long i) const { return((&X)[i]); }
	_XY& operator = (const _XY &Value) {
		X = Value.X;
		Y = Value.Y;
		return *this;
	}
	_XY& operator = (const CPoint &Value) {
		X = Value.x;
		Y = Value.y;
		return *this;
	}
	_XY& operator -= (const _XY &Value) {
		X -= Value.X;
		Y -= Value.Y;
		return *this;
	}
	_XY& operator -= (const CPoint &Value) {
		X -= Value.x;
		Y -= Value.y;
		return *this;
	}

	double operator - (const _XY&Value) {
		double XL = X - Value.X;
		double YL = Y - Value.Y;
		return sqrt(XL * XL + YL * YL);
	}
};

struct _XY2 {
	double X1;
	double Y1;
	double X2;
	double Y2;

	void Set(const double a, const double b, const double c, const double d) { X1 = a; Y1 = b; X2 = c; Y2 = d; }

	// Allowed to reference as [0], [1], or [2], instead of .x, .y, or .z, respectively
	double &operator[](long i) { return((&X1)[i]); }
	const double &operator[](long i) const { return((&X1)[i]); }
	_XY2& operator = (const _XY2 &Value) {
		X1 = Value.X1;
		Y1 = Value.Y1;
		X2 = Value.X2;
		Y2 = Value.Y2;
		return *this;
	}
};

struct _XYZ {
	double X;
	double Y;
	double Z;

	void Set(const double a, const double b, const double c) { X = a; Y = b; Z = c; }

	// Allowed to reference as [0], [1], or [2], instead of .x, .y, or .z, respectively
	double &operator[](long i) { return((&X)[i]); }
	const double &operator[](long i) const { return((&X)[i]); }
	_XYZ& operator = (const _XYZ &Value) {
		X = Value.X;
		Y = Value.Y;
		Z = Value.Z;
		return *this;
	}
};

struct _XYZT {
	double X;
	double Y;
	double Z;
	double T;

	void Set(const double a, const double b, const double c, const double d) { X = a; Y = b; Z = c; T = d; }

	// Allowed to reference as [0], [1], or [2], instead of .x, .y, or .z, respectively
	double &operator[](long i) { return((&X)[i]); }
	const double &operator[](long i) const { return((&X)[i]); }
	_XYZT& operator = (const _XYZT &Value) {
		X = Value.X;
		Y = Value.Y;
		Z = Value.Z;
		T = Value.T;
		return *this;
	}
};

struct _IXY {
	int X;
	int Y;

	void Set(const int a, const int b) { X = a; Y = b; }

	// Allowed to reference as [0], [1], or [2], instead of .x, .y, or .z, respectively
	int &operator[](long i) { return((&X)[i]); }
	const int &operator[](long i) const { return((&X)[i]); }
	_IXY& operator = (const _IXY &Value) {
		X = Value.X;
		Y = Value.Y;
		return *this;
	}
};

struct _IXYZ {
	int X;
	int Y;
	int	Z;

	void Set(const int a, const int b, const int c) { X = a; Y = b; Z = c; }

	// Allowed to reference as [0], [1], or [2], instead of .x, .y, or .z, respectively
	int &operator[](long i) { return((&X)[i]); }
	const int &operator[](long i) const { return((&X)[i]); }
	_IXYZ& operator = (const _IXYZ &Value) {
		X = Value.X;
		Y = Value.Y;
		Z = Value.Z;
		return *this;
	}
};

struct _IXYZT {
	int X;
	int Y;
	int	Z;
	int	T;

	void Set(const int a, const int b, const int c, const int d) { X = a; Y = b; Z = c; T = d; }

	// Allowed to reference as [0], [1], or [2], instead of .x, .y, or .z, respectively
	int &operator[](long i) { return((&X)[i]); }
	const int &operator[](long i) const { return((&X)[i]); }
	_IXYZT& operator = (const _IXYZT &Value) {
		X = Value.X;
		Y = Value.Y;
		Z = Value.Z;
		T = Value.T;
		return *this;
	}
};
#define WM_UPDATE_LOG_DATA		WM_USER + 1000

#define _PI	3.14159265358979

#endif