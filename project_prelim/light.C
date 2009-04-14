// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "light.H"

light_t::light_t ()
{
	m_light_color = new light_config_t ();
	m_light_color->set_light_color (LIGHT_AMBIENT, 1.0, 1.0, 1.0, 1.0);
	m_light_color->set_light_color (LIGHT_DIFFUSE, 1.0, 1.0, 1.0, 1.0);
	m_light_color->set_light_color (LIGHT_SPECULAR, 1.0, 1.0, 1.0, 1.0);
	m_position = new float[4];
	m_position[0] = 30.0;
	m_position[1] = 5.0;
	m_position[2] = 0.0;
	m_position[3] = 1.0;
	m_radius = 0.4;
}

light_config_t *light_t::get_light_config ()
{
	assert (m_light_color != NULL);
	return m_light_color;
}

void light_t::set_position (float x_, float y_, float z_)
{
	m_position[0] = x_;
	m_position[1] = y_;
	m_position[2] = z_;
}

void light_t::update_x_position (float val_)
{
	m_position[0] += val_;
}

void light_t::update_y_position (float val_)
{
	m_position[1] += val_;
}

void light_t::update_z_position (float val_)
{
	m_position[2] += val_;
}

const float *light_t::get_position ()
{
	return m_position;
}

void light_t::set_radius (float val_)
{
	if (val_ < 0.1)
		m_radius = val_;
}

const float &light_t::get_radius ()
{
	return m_radius;
}
