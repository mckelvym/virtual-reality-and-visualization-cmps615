// Mark McKelvy (jmm0468)
// CMPS615

#ifndef SPLINE_VIEWER_POINT_H
#define SPLINE_VIEWER_POINT_H

class point_t
{
public:
	point_t ();
	point_t (const point_t &p);
	point_t (point_t* const &p);
	point_t (double x, double y, double z);

	const double &x () const;
	const double &y () const;
	const double &z () const;
	void set (double x, double y, double z);
	void set (const double *p);
	void set (const float *p);
	void x (double x);
	void y (double y);
	void z (double z);

private:
	double m_x;
	double m_y;
	double m_z;
};

#endif
