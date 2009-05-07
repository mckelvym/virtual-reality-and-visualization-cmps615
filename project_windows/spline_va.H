// Mark McKelvy (jmm0468)
// CMPS615

#ifndef SPLINE_VA_H
#define SPLINE_VA_H

#include <cstdlib>
#include <vector>
#include <string>
#include <cmath>
#include <GL/glut.h>
#include <gmtl/Point.h>
#include "common.H"

using namespace std;
using namespace utils;
using namespace gmtl;

typedef vector< vector< vector<double> > > spline_t;
typedef vector<double> spline_vertices_t;

class spline_va_t
{
public:
	spline_va_t ();
	~spline_va_t ();

	void init (Point3f control_points[4], unsigned detail);
	void update ();
	void draw ();
	// get a point on the spline given
	// 0 <= s <= 1
	Point3f spline_point (double s);

private:
	bool m_init;
	enum elem_t {X, Y, Z, NUM_ELEMS};

	void init_curve (spline_t &myc, const vector<Point3f> &pt_array);
	Point3f spline_point (const spline_t &spline, double s);

	int m_myn;
	float m_detail;
	spline_t m_spline;
	spline_vertices_t m_spline_vertices;
};

#endif
