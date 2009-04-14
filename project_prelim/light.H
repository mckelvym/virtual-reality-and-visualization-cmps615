// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef LIGHT_H
#define LIGHT_H

#include <vector>
#include "light_config.H"

class light_t
{
public:
	light_t ();
	light_config_t *get_light_config ();
	void set_position (float x_, float y_, float z_);
	void update_x_position (float val_);
	void update_y_position (float val_);
	void update_z_position (float val_);
	const float *get_position ();
	void set_radius (float val_);
	const float &get_radius ();
private:
	light_config_t *m_light_color;
	float *m_position;
	float m_radius;
};

#endif
