// Mark McKelvy

#ifndef UTILS_H
#define UTILS_H

#include <ctime>
#include <vector>
#include <GL/glut.h>
#include "point.H"

using namespace std;

namespace utils
{
	struct particle_position_rate_limit_t
	{
		float spline_s_val;
		float limit_val;
	};

	float fastgauss (float mean, float std);
	float clamp (const float &val);
	void draw_axes (double length, unsigned thickness);
/*
  This spline construction routine is derived, by C. Borst, from:
  1) C. de Boor's cubspl Fortran routine
  2) A C++ port in the TSpline class by Rene Brun and Fons Rademakers

  It is intended only for use by the CMPS 415/515 class and is not
  suitable for distribution.

  [Usage notes removed for publication.]
*/
	void CubicSplineCoefficientEQ0 (vector< vector<double> > &myc, int myn, int mybeg, int myend);
	void CubicSplineCoefficientEQ0 (double myc[][4], int myn, int mybeg, int myend);

};

#endif
