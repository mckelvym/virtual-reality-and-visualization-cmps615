// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#include "camera.H"

camera_t::camera_t ()
{
	m_rotation_x = -10.0;
	m_rotation_y = 10.0;
	m_position_z = 30.0;
}

void camera_t::update_x_rotation_by (float val_)
{
	m_rotation_x = clamp (m_rotation_x + val_);
}

void camera_t::update_y_rotation_by (float val_)
{
	m_rotation_y = clamp (m_rotation_y + val_);
}

void camera_t::update_z_position_by (float val_)
{
	m_position_z += val_;
}

float camera_t::get_x_rotation ()
{
	return m_rotation_x;
}

float camera_t::get_y_rotation ()
{
	return m_rotation_y;
}

float camera_t::get_z_position ()
{
	return m_position_z;
}

// Assumes -540 <= val <= 540
float camera_t::clamp (float val)
{
	if (val > 180.0)
		return -(360.0 - val);
	if (val < -180.0)
		return (360.0 + val);
	return val;
}
