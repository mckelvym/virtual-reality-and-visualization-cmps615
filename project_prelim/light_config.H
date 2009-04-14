// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef LIGHT_CONFIG_H
#define LIGHT_CONFIG_H

#include <vector>

enum light_type_t {LIGHT_AMBIENT, LIGHT_DIFFUSE, LIGHT_SPECULAR};

class light_config_t
{
public:
	light_config_t ();
	light_config_t (light_config_t const &copy);
	void set_light_color (light_type_t type_, float r_, float g_, float b_, float a_);
	const float *get_light_color (light_type_t type_);
private:
	float clamp (float val);
	std::vector<float> m_specular_light;
	std::vector<float> m_diffuse_light;
	std::vector<float> m_ambient_light;
};

#endif
