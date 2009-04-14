// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#include <cassert>
#include "config.H"

config_t::config_t ()
{
	m_light_color = new light_config_t ();
	m_window_width = m_window_height = 500;
	m_window_dimension_ratio =
		(float) m_window_width / (float) m_window_height;
	m_perspective_left = m_perspective_bottom = -0.05;
	m_perspective_right = m_perspective_top = 0.05;
	m_perspective_near = 0.1;
	m_perspective_far = 500.0;
	m_x_mouse_ref = m_y_mouse_ref = 0;
	m_fast_move = 1.0;
	m_camera_linked_to_mouse = true;
	m_light_color->set_light_color (
		LIGHT_AMBIENT, 0.1, 0.1, 0.1, 1.0);
	m_light_color->set_light_color (
		LIGHT_DIFFUSE, 0.4, 0.4, 0.4, 1.0);
	m_light_color->set_light_color (
		LIGHT_SPECULAR, 0.7, 0.6, 0.6, 1.0);
}

light_config_t *config_t::get_light_config ()
{
	assert (m_light_color != NULL);
	return m_light_color;
}

bool config_t::set_window_dimensions (unsigned width_, unsigned height_)
{
	if (width_ == 0 || height_ == 0)
		return false;
	m_window_width = width_;
	m_window_height = height_;
	m_window_dimension_ratio =
		(float) m_window_width / (float) m_window_height;
	return true;
}

const unsigned &config_t::get_window_width ()
{
	return m_window_width;
}

const unsigned &config_t::get_window_height ()
{
	return m_window_height;
}

const float &config_t::get_window_dimension_ratio ()
{
	return m_window_dimension_ratio;
}

void config_t::set_perspective_value (perspective_elem_t elem_, float val_)
{
	switch (elem_)
	{
	case LEFT_PER:
		m_perspective_left = val_;
		break;
	case RIGHT_PER:
		m_perspective_right = val_;
		break;
	case BOTTOM_PER:
		m_perspective_bottom = val_;
		break;
	case TOP_PER:
		m_perspective_top = val_;
		break;
	case NEAR_PER:
		m_perspective_near = val_;
		break;
	case FAR_PER:
		m_perspective_far = val_;
		break;
	default:
		m_perspective_far = -1;
		break;
	}
}

const float &config_t::get_perspective_value (perspective_elem_t elem_)
{
	switch (elem_)
	{
	case LEFT_PER:
		return m_perspective_left;
	case RIGHT_PER:
		return m_perspective_right;
	case BOTTOM_PER:
		return m_perspective_bottom;
	case TOP_PER:
		return m_perspective_top;
	case NEAR_PER:
		return m_perspective_near;
	case FAR_PER:
		return m_perspective_far;
	default:
		return m_perspective_far;
	}
}

void config_t::set_mouse_ref (int x_loc_, int y_loc_)
{
	m_x_mouse_ref = x_loc_;
	m_y_mouse_ref = y_loc_;
}

const int &config_t::get_mouse_x_ref ()
{
	return m_x_mouse_ref;
}

const int &config_t::get_mouse_y_ref ()
{
	return m_y_mouse_ref;
}

void config_t::enable_fast_move (float amount_)
{
	if (amount_ <= 1.0)
		m_fast_move = 5.0;
	else
		m_fast_move = amount_;
}

void config_t::disable_fast_move ()
{
	m_fast_move = 1.0;
}

const float &config_t::fast_move_amount ()
{
	return m_fast_move;
}

bool config_t::is_camera_linked_to_mouse ()
{
	return m_camera_linked_to_mouse;
}

void config_t::set_camera_linked_to_mouse (bool is_linked)
{
	m_camera_linked_to_mouse = is_linked;
}

void config_t::add_texture (GLuint tex_)
{
	m_textures.push_back (tex_);
}

GLuint config_t::get_texture (unsigned index_)
{
	assert (m_textures.size () != 0);
	return m_textures[index_ % m_textures.size ()];
}

