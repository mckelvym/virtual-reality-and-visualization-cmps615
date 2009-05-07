// Mark McKelvy (jmm0468)
// CMPS615

#ifndef UTILS_H
#define UTILS_H

#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>
#include <fstream>
#include <GL/glut.h>
#include <gmtl/Point.h>

using namespace std;

namespace utils
{
	struct particle_position_rate_limit_t
	{
		float spline_s_val;
		float limit_val;
	};

/*
  Pseudo-Gaussian pseudo-random generator
  by Christoph Borst - Tuesday, 14 November 2006, 07:48 PM
  Originally by Donald H. House.
  Here's a random-number function that takes a mean and standard deviation.
*/
	float fastgauss (float mean, float std);
	float clamp (const float &val);
	void draw_axes (double length, unsigned thickness);
/*
  Modified by Mark McKelvy for vector <vector<double> >
  This spline construction routine is derived, by C. Borst, from:
  1) C. de Boor's cubspl Fortran routine
  2) A C++ port in the TSpline class by Rene Brun and Fons Rademakers

  It is intended only for use by the CMPS 415/515 class and is not
  suitable for distribution.

  [Usage notes removed for publication.]
*/
	void CubicSplineCoefficientEQ0 (vector< vector<double> > &myc, int myn, int mybeg, int myend);
/*
  This spline construction routine is derived, by C. Borst, from:
  1) C. de Boor's cubspl Fortran routine
  2) A C++ port in the TSpline class by Rene Brun and Fons Rademakers

  It is intended only for use by the CMPS 415/515 class and is not
  suitable for distribution.

  [Usage notes removed for publication.]
*/
	void CubicSplineCoefficientEQ0 (double myc[][4], int myn, int mybeg, int myend);
	bool read_file (string const &filename, vector<string> &lines);
	void drawbox (GLdouble x0, GLdouble x1, GLdouble y0, GLdouble y1,
		      GLdouble z0, GLdouble z1, GLenum type);
	double dist (const gmtl::Point3f &p1, const gmtl::Point3f &p2);
	double square (double val);
	double get_time ();
};

#endif
