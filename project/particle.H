// Mark McKelvy (jmm0468)
// CMPS615

#ifndef PARTICLE_H
#define PARTICLE_H

#include <gmtl/Point.h>
#include <gmtl/Vec.h>
#include "common.H"

using namespace gmtl;
using namespace utils;

struct particle_t
{
public:
	particle_t ();
	~particle_t ();

	void init (const unsigned &ttl,
		   const Point3f &position,
		   const Vec3f &velocity,
		   float r, float g, float b,
		   float a, float brightness,
		   bool has_trail);
	void update ();
	bool alive ();

	void set_ttl (const unsigned &ttl);
	void decrease_ttl ();
	const unsigned &ttl () const;

	void set_position (const Point3f &position);
	void set_position (float x, float y, float z);
	const Point3f &position () const;

	void set_velocity (const Vec3f &velocity);
	void set_velocity (float dx, float dy, float dz);
	const Vec3f &velocity () const;

	void set_color (const float color[4]);
	void set_color (float r, float g, float b, float a);
	void set_color (float r, float g, float b);
	void set_alpha (float a);
	const float &r () const;
	const float &g () const;
	const float &b () const;
	const float &a () const;

	void set_brightness (const float &brightness);
	const float &brightness () const;

	void set_trail (bool has_trail);
	bool trail () const;

private:
	unsigned 	m_ttl;
	Point3f 	m_position;
	Vec3f		m_velocity;
	float		m_color[4];
	float		m_brightness;
	bool		m_trail;
};

#endif
