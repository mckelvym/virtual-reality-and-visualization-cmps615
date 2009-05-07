// Mark McKelvy (jmm0468)
// CMPS615

#include <cstdio>
#include <cassert>
#include "particle.H"

using namespace std;

particle_t::particle_t ()
{
	m_ttl = 0;
	m_position.set (0, 0, 0);
	m_velocity.set (0, 0, 0);
	for (unsigned i = 0; i <= 3; i++)
		m_color[i] = 0.0;
	m_brightness = 0.0;
	m_trail = false;
}

particle_t::~particle_t ()
{
}

void particle_t::init (const unsigned &ttl,
		       const Point3f &position,
		       const Vec3f &velocity,
		       float r, float g, float b,
		       float a, float brightness,
		       bool has_trail)
{
	set_ttl (ttl);
	set_position (position);
	set_velocity (velocity);
	set_color (r, g, b, a);
	set_brightness (brightness);
	set_trail (has_trail);
}

void particle_t::update ()
{
	if (alive ())
	{
		m_position[0] += m_velocity[0];
		m_position[1] += m_velocity[1];
		m_position[2] += m_velocity[2];

		decrease_ttl ();
	}
}

bool particle_t::alive ()
{
	return m_ttl != 0;
}

void particle_t::set_ttl (const unsigned &ttl)
{
	m_ttl = ttl;
}

void particle_t::decrease_ttl ()
{
	if (m_ttl != 0)
		m_ttl--;
}

const unsigned &particle_t::ttl () const
{
	return m_ttl;
}

void particle_t::set_position (const Point3f &position)
{
	m_position[0] = position[0];
	m_position[1] = position[1];
	m_position[2] = position[2];
}

void particle_t::set_position (float x, float y, float z)
{
	m_position[0] = x;
	m_position[1] = y;
	m_position[2] = z;
}

const Point3f &particle_t::position () const
{
	return m_position;
}

void particle_t::set_velocity (const Vec3f &velocity)
{
	m_velocity[0] = velocity[0];
	m_velocity[1] = velocity[1];
	m_velocity[2] = velocity[2];
}

void particle_t::set_velocity (float dx, float dy, float dz)
{
	m_velocity[0] = dx;
	m_velocity[1] = dy;
	m_velocity[2] = dz;
}

const Vec3f &particle_t::velocity () const
{
	return m_velocity;
}

void particle_t::set_color (const float color[4])
{
	for (unsigned i = 0; i <= 3; i++)
	{
		m_color[i] = clamp (color[i]);
	}
}

void particle_t::set_color (float r, float g, float b, float a)
{
	m_color[0] = clamp (r);
	m_color[1] = clamp (g);
	m_color[2] = clamp (b);
	m_color[3] = clamp (a);
}

void particle_t::set_color (float r, float g, float b)
{
	m_color[0] = clamp (r);
	m_color[1] = clamp (g);
	m_color[2] = clamp (b);
}

void particle_t::set_alpha (float a)
{
	m_color[3] = clamp (a);
}

const float &particle_t::r () const
{
	return m_color[0];
}

const float &particle_t::g () const
{
	return m_color[1];
}

const float &particle_t::b () const
{
	return m_color[2];
}

const float &particle_t::a () const
{
	return m_color[3];
}

void particle_t::set_brightness (const float &brightness)
{
	m_brightness = clamp (brightness);
}

const float &particle_t::brightness () const
{
	return m_brightness;
}

void particle_t::set_trail (bool has_trail)
{
	m_trail = has_trail;
}

bool particle_t::trail () const
{
	return m_trail;
}

