#include "utils.H"
#include <cstdlib>

using namespace std;

/*
  Pseudo-Gaussian pseudo-random generator
  by Christoph Borst - Tuesday, 14 November 2006, 07:48 PM
  Originally by Donald H. House.
  Here's a random-number function that takes a mean and standard deviation.
*/
float utils::fastgauss (float mean, float std)
{
#define RESOLUTION 2500
	static float lookup[RESOLUTION+1];

#define itblmax    20
	/* length - 1 of table describing F inverse */
#define didu    40.0
	/* delta table position / delta ind. variable           itblmax / 0.5 */

	static float tbl[] =
		{0.00000E+00, 6.27500E-02, 1.25641E-01, 1.89000E-01,
		 2.53333E-01, 3.18684E-01, 3.85405E-01, 4.53889E-01,
		 5.24412E-01, 5.97647E-01, 6.74375E-01, 7.55333E-01,
		 8.41482E-01, 9.34615E-01, 1.03652E+00, 1.15048E+00,
		 1.28167E+00, 1.43933E+00, 1.64500E+00, 1.96000E+00,
		 3.87000E+00};

	static int hereb4;

	float u, di, delta;
	int i, index, minus = 1;

	if (!hereb4)
	{
		for (i = 0; i <= RESOLUTION; i++)
		{
			if ((u = i/(float)RESOLUTION) > 0.5)
			{
				minus = 0;
				u -= 0.5;
			}

			/* interpolate gaussian random number using table */
			index = (int)(di = (didu * u));
			di -= (float)index;
			delta =  tbl[index] + (tbl[index + 1] - tbl[index]) * di;
			lookup[i] = (minus ? -delta : delta);
		}

		srand(time(NULL));
		hereb4 = 1;
	}

	i = rand()/(RAND_MAX/RESOLUTION)+1;
	if (i > RESOLUTION)
		i = RESOLUTION;
	return (mean + std * lookup[i]);
}

/*
  This spline construction routine is derived, by C. Borst, from:
  1) C. de Boor's cubspl Fortran routine
  2) A C++ port in the TSpline class by Rene Brun and Fons Rademakers

  It is intended only for use by the CMPS 415/515 class and is not
  suitable for distribution.

  [Code removed for publication. This file defined
   utils::CubicSplineCoefficientEQ0 (vector< vector<double> > &myc, int myn, int mybeg, int myend),
   so the program does not link.]
*/

float utils::clamp (const float &val)
{
	if (val < 0.0)
		return 0.0;
	else if (val > 1.0)
		return 1.0;
	return val;
}

void utils::draw_axes (double length, unsigned thickness)
{
	if (length <= 0.01)
		length = 1.0;
	if (thickness == 0)
		thickness = 1;

	// draw x,y,z in r,g,b
	glPushMatrix ();
	glLineWidth (thickness);
	glBegin (GL_LINES);
	glColor3f (1,0,0);
	glVertex3f (0,0,0);
	glVertex3f (length,0,0);
	glColor3f (0,1,0);
	glVertex3f (0,0,0);
	glVertex3f (0,length,0);
	glColor3f (0,0,1);
	glVertex3f (0,0,0);
	glVertex3f (0,0,length);
	glEnd ();

	// draw character for corresponding axis
	glColor3f (1,0,0);
	glRasterPos3f (length + 0.5, 0, 0);
	glutBitmapCharacter (GLUT_BITMAP_9_BY_15, 'X');

	glColor3f (0,1,0);
	glRasterPos3f (0, length + 0.5, 0);
	glutBitmapCharacter (GLUT_BITMAP_9_BY_15, 'Y');

	glColor3f (0,0,1);
	glRasterPos3f (0, 0, length + 0.5);
	glutBitmapCharacter (GLUT_BITMAP_9_BY_15, 'Z');
	glPopMatrix ();
}

/*
  This spline construction routine is derived, by C. Borst, from:
  1) C. de Boor's cubspl Fortran routine
  2) A C++ port in the TSpline class by Rene Brun and Fons Rademakers

  It is intended only for use by the CMPS 415/515 class and is not
  suitable for distribution.

  [Code removed for publication. This file defined
   utils::CubicSplineCoefficientEQ0 (double myc[][4], int myn, int mybeg, int myend),
   so the program does not link.]
*/
