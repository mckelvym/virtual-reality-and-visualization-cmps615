// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#include "light_config.H"

light_config_t::light_config_t ()
{
	for (unsigned i = 0; i < 3; i++)
	{
		m_ambient_light.push_back (0.0);
		m_diffuse_light.push_back (1.0);
		m_specular_light.push_back (1.0);
	}
	m_ambient_light.push_back (1.0);
	m_diffuse_light.push_back (1.0);
	m_specular_light.push_back (1.0);
}

light_config_t::light_config_t (light_config_t const &copy)
{
	m_specular_light = copy.m_specular_light;
	m_diffuse_light = copy.m_diffuse_light;
	m_ambient_light = copy.m_ambient_light;
}

void light_config_t::set_light_color (light_type_t type_, float r_, float g_, float b_, float a_)
{
	switch (type_)
	{
	case LIGHT_AMBIENT:
		m_ambient_light.clear ();
		m_ambient_light.push_back (clamp (r_));
		m_ambient_light.push_back (clamp (g_));
		m_ambient_light.push_back (clamp (b_));
		m_ambient_light.push_back (clamp (a_));
		break;
	case LIGHT_DIFFUSE:
		m_diffuse_light.clear ();
		m_diffuse_light.push_back (clamp (r_));
		m_diffuse_light.push_back (clamp (g_));
		m_diffuse_light.push_back (clamp (b_));
		m_diffuse_light.push_back (clamp (a_));
		break;
	case LIGHT_SPECULAR:
		m_specular_light.clear ();
		m_specular_light.push_back (clamp (r_));
		m_specular_light.push_back (clamp (g_));
		m_specular_light.push_back (clamp (b_));
		m_specular_light.push_back (clamp (a_));
		break;
	default:
		break;
	}
}

const float *light_config_t::get_light_color (light_type_t type_)
{
	switch (type_)
	{
	case LIGHT_AMBIENT:
		return &m_ambient_light[0];
		break;
	case LIGHT_DIFFUSE:
		return &m_diffuse_light[0];
		break;
	case LIGHT_SPECULAR:
		return &m_specular_light[0];
		break;
	default:
		return NULL;
		break;
	}
}

float light_config_t::clamp (float val)
{
	if (val < 0.0)
		return 0.0;
	if (val > 1.0)
		return 1.0;
	return val;
}
