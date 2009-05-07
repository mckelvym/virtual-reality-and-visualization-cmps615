// Mark McKelvy (jmm0468)
// CMPS615

#include "utils.H"
#include <cmath>
#include <ctime>
#include <time.h>
#include <sys/stat.h>
#include <windows.h>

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
  Modified by Mark McKelvy for vector <vector<double> >
  This spline construction routine originally derived, by C. Borst, from:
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

bool utils::read_file (string const &filename, vector<string> &lines)
{
	ifstream infile (filename.c_str ());

	if (!infile.good ())
		return false;

	lines.clear ();
	string read;
	while (getline (infile, read))
	{
		if (read[0] == ';' ||
		    read[0] == '#' ||
		    read[0] == '\0')
			continue;

		lines.push_back (read);
	}
	infile.close ();
	return true;
}

/// Utility function for drawing a cube
void utils::drawbox (GLdouble x0, GLdouble x1, GLdouble y0, GLdouble y1,
	      GLdouble z0, GLdouble z1, GLenum type)
{
	static GLdouble n[6][3] = {
		{-1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {1.0, 0.0, 0.0},
		{0.0, -1.0, 0.0}, {0.0, 0.0, 1.0}, {0.0, 0.0, -1.0}
	};
	static GLint faces[6][4] = {
		{ 0, 1, 2, 3}, { 3, 2, 6, 7}, { 7, 6, 5, 4},
		{ 4, 5, 1, 0}, { 5, 6, 2, 1}, { 7, 4, 0, 3}
	};
	GLdouble v[8][3], tmp;
	GLint i;

	if (x0 > x1)
	{
		tmp = x0; x0 = x1; x1 = tmp;
	}
	if (y0 > y1)
	{
		tmp = y0; y0 = y1; y1 = tmp;
	}
	if (z0 > z1)
	{
		tmp = z0; z0 = z1; z1 = tmp;
	}
	v[0][0] = v[1][0] = v[2][0] = v[3][0] = x0;
	v[4][0] = v[5][0] = v[6][0] = v[7][0] = x1;
	v[0][1] = v[1][1] = v[4][1] = v[5][1] = y0;
	v[2][1] = v[3][1] = v[6][1] = v[7][1] = y1;
	v[0][2] = v[3][2] = v[4][2] = v[7][2] = z0;
	v[1][2] = v[2][2] = v[5][2] = v[6][2] = z1;

	for (i = 0; i < 6; i++)
	{
		glBegin (type);
		glNormal3dv (&n[i][0]);
		glVertex3dv (&v[faces[i][0]][0]);
		glNormal3dv (&n[i][0]);
		glVertex3dv (&v[faces[i][1]][0]);
		glNormal3dv (&n[i][0]);
		glVertex3dv (&v[faces[i][2]][0]);
		glNormal3dv (&n[i][0]);
		glVertex3dv (&v[faces[i][3]][0]);
		glEnd ();
	}
}

double utils::dist (const gmtl::Point3f &p1, const gmtl::Point3f &p2)
{
	return sqrt (
		utils::square(p1[0] - p2[0]) +
		utils::square(p1[1] - p2[1]) +
		utils::square(p1[2] - p2[2]));
}

double utils::square (double val)
{
	return val*val;
}

double utils::get_time ()
{
	/*
	struct timeval t;
	gettimeofday (&t, 0);
	return t.tv_sec + t.tv_usec / 1000000.0;
	*/
	SYSTEMTIME systemTime;
 GetSystemTime( &systemTime );

 FILETIME fileTime;
 SystemTimeToFileTime( &systemTime, &fileTime );

 ULARGE_INTEGER uli;
 uli.LowPart = fileTime.dwLowDateTime; // could use memcpy here!
 uli.HighPart = fileTime.dwHighDateTime;

 ULONGLONG systemTimeIn_ms( uli.QuadPart/10000 );
 double time = systemTimeIn_ms / (1000.0);
 //printf("CURR TIME=%f\n", time);
 return time;
	
}
