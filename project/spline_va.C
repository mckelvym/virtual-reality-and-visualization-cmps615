// Mark McKelvy (jmm0468)
// CMPS615

#include <iostream>
#include <cstdlib>
#include <cassert>
#include "spline_va.H"

#include <GL/glut.h>
#include <gmtl/Vec.h>
#include <gmtl/VecOps.h>

spline_va_t::spline_va_t ()
{
	m_myn = 4;
}

spline_va_t::~spline_va_t ()
{
}

void spline_va_t::init (Point3f control_points[4], unsigned detail)
{
	assert (detail);
	m_detail = 1.0 / (float) detail;

	m_spline_vertices.clear ();

	vector<Point3f> pts;
	for (unsigned i = 0; i < 4; i++)
		pts.push_back (control_points[i]);

	// myc[x|y|z][curve][param]
	init_curve (m_spline, pts);

	// setup the cubic spline coefficients
	for (unsigned i = 0; i < 3; i++)
		CubicSplineCoefficientEQ0 (
			m_spline[i], m_myn, 1, 1);

	for (double s = 0.0; s <= 1.0; s += m_detail)
	{
		// points along s
		Point3f pt = spline_point (m_spline, s);
		m_spline_vertices.push_back (pt[0]);
		m_spline_vertices.push_back (pt[1]);
		m_spline_vertices.push_back (pt[2]);
	}
}

void spline_va_t::update ()
{
}

void spline_va_t::draw ()
{
	// 0 - nothing
	// 1 - grid
	// 2 - grid + spheres

	// this is the line grid

	glLineWidth (1);
	glPushMatrix ();
	glColor4f (0, 1, 0, 0.0);
	glEnableClientState (GL_VERTEX_ARRAY);
	glVertexPointer (3, GL_DOUBLE, 0, &m_spline_vertices[0]);
	glDrawArrays (GL_LINE_STRIP, 0, (unsigned) (m_spline_vertices.size () / 3.0));
	glDisableClientState (GL_VERTEX_ARRAY);
	glPopMatrix ();
}

Point3f spline_va_t::spline_point (double s)
{
	return spline_point (m_spline, s);
}

// initialize a curve segment (spline) from 4 points
void spline_va_t::init_curve (spline_t &myc, const vector<Point3f> &pt_array)
{
	myc.clear ();
	for (int i = 0; i < NUM_ELEMS; i++)
	{
		vector< vector<double> > curve;
		for (int j = 0; j < m_myn; j++)
		{
			vector<double> point_elem;
			for (int k = 0; k < 4; k++)
			{
				point_elem.push_back (0.0);
			}
			curve.push_back (point_elem);
		}
		myc.push_back (curve);
	}

	for (unsigned i = 0; i <= 2; i++)
	{
		for (unsigned j = 0; j <= 3; j++)
		{
			myc[i][j][0] = pt_array[j][i];
		}
	}
}

// get a point on the line given
// 0 <= s <= 1
Point3f spline_va_t::spline_point (const spline_t &spline, double s)
{
	assert (s >= 0.0 && s <= 1.0);

	Point3f pt;
	float seg_size = 1.0 / (3); // num points in the spline - 1
	unsigned j = (unsigned) (s / seg_size); // segment index
	double myc[3][4][4];

	s = s * (3) - ((float) j);

	myc[X][0][0] = spline[X][j][0] +
		s*(spline[X][j][1] +
		   s*(spline[X][j][2] +
		      s*spline[X][j][3]));
	myc[Y][0][0] = spline[Y][j][0] +
		s*(spline[Y][j][1] +
		   s*(spline[Y][j][2] +
		      s*spline[Y][j][3]));
	myc[Z][0][0] = spline[Z][j][0] +
		s*(spline[Z][j][1] +
		   s*(spline[Z][j][2] +
		      s*spline[Z][j][3]));
	myc[X][0][1] = 0.0;
	myc[Y][0][1] = 0.0;
	myc[Z][0][1] = 0.0;

	for (unsigned i = 0; i < 3; i++)
		CubicSplineCoefficientEQ0 (myc[i], m_myn, 1, 1);

	pt.set (myc[X][0][0],myc[Y][0][0],myc[Z][0][0]);
	return pt;
}
