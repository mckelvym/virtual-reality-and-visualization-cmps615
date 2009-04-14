#include <cassert>
#include <iostream>
#include "candle.H"

#define d2r M_PI/180.0

candle_t::candle_t (conf_t &conf)
{
	m_conf = conf;
	loader = new texture_loader_t ();
	m_light_color = new light_config_t ();
	m_orientation_angle_axis = new double[4];
	vector<float> initial_trans;

	if (!conf.require ("candle_radius", m_radius) ||
	    !conf.require ("candle_height", m_height) ||
	    !conf.require ("candle_initial_translation", initial_trans) ||
	    !conf.require ("candle_texture_filename", m_tex_filename) ||
	    !conf.require ("ideal_projectile_count", m_ideal_projectile_count)
	    )
		exit (-1);
	assert (initial_trans.size () == 3);
	translate (initial_trans[0],
		   initial_trans[1],
		   initial_trans[2]);
	rotate (-90, X_AXIS);

	theta_increment = 0.5;

	init_done = false;
}

void candle_t::init ()
{
	init_done = true;

	printf ("Loading textures..");
	fflush (stdout);
	assert (loader->load_image (m_tex_filename.c_str (), m_tex));
	printf ("done\n");

	if (!m_orientation_angle_axis)
		m_orientation_angle_axis = new double[4];
	if (!m_light_color)
		m_light_color = new light_config_t ();
	m_light_color->set_light_color (LIGHT_AMBIENT, 0.1, 0.1, 0.1, 1.0);
	m_light_color->set_light_color (LIGHT_DIFFUSE, 0.6, 0.6, 0.6, 1.0);
	m_light_color->set_light_color (LIGHT_SPECULAR, 1.0, 1.0, 1.0, 1.0);


	double x = m_radius, x_norm;
	double y = 0.0, y_norm;
	double theta = 0.0, theta_ratio;
	double length;
	unsigned i;

	// ----------------------------------------
	x = m_radius;
	y = 0.0;
	theta = 0.0;

	for (i = 0; i <= 2; i++)
	{
		m_top_vertices.push_back (0.0);
		m_bottom_vertices.push_back (0.0);
		m_top_normals.push_back (0.0);
		m_bottom_normals.push_back (0.0);
	}
	m_top_vertices[1] = m_height;
	m_top_normals[1] = 1.0;
	m_bottom_normals[1] = -1.0;

	while (theta <= 360.0)
	{
		theta_ratio = theta / 360.0;
		x = m_radius*cos (theta*d2r);
		y = m_radius*sin (theta*d2r);
		x_norm = x;
		y_norm = y;

		length = sqrt (x_norm*x_norm + y_norm*y_norm);
		x_norm = x_norm / length;
		y_norm = y_norm / length;

		m_body_vertices.push_back (x);
		m_body_vertices.push_back (0.0);
		m_body_vertices.push_back (y);
		m_body_vertices.push_back (x);
		m_body_vertices.push_back (m_height);
		m_body_vertices.push_back (y);
		m_body_normals.push_back (x_norm);
		m_body_normals.push_back (0.0);
		m_body_normals.push_back (y_norm);
		m_body_normals.push_back (x_norm);
		m_body_normals.push_back (0.0);
		m_body_normals.push_back (y_norm);
		m_body_texture_vertices.push_back (theta_ratio);
		m_body_texture_vertices.push_back (0.0);
		m_body_texture_vertices.push_back (theta_ratio);
		m_body_texture_vertices.push_back (1.0);

		m_top_vertices.push_back (x);
		m_top_vertices.push_back (m_height);
		m_top_vertices.push_back (y);
		m_top_normals.push_back (0.0);
		m_top_normals.push_back (1.0);
		m_top_normals.push_back (0.0);

		m_bottom_vertices.push_back (x);
		m_bottom_vertices.push_back (0.0);
		m_bottom_vertices.push_back (y);
		m_bottom_normals.push_back (0.0);
		m_bottom_normals.push_back (-1.0);
		m_bottom_normals.push_back (0.0);

		theta += theta_increment;
	}
}

void candle_t::update ()
{
	for (unsigned i = 0; i < m_projectiles.size (); i++)
	{
		if (m_projectiles[i]->alive ())
			m_projectiles[i]->update ();
	}
	if (m_projectiles.size () > m_ideal_projectile_count)
	{
		for (vector<projectile_t *>::iterator it = m_projectiles.begin ();
		     it != m_projectiles.end (); it++)
		{
			if (!(*it)->alive ())
			{
				delete *it;
				m_projectiles.erase (it);
			}
		}
	}
}

void candle_t::draw ()
{
	for (unsigned i = 0; i < m_projectiles.size (); i++)
	{
		if (m_projectiles[i]->alive ())
			m_projectiles[i]->draw ();
	}


	// setup ambient, diffuse, specular
// 	glMaterialf (GL_FRONT, GL_SHININESS, 10.0);

	glPushMatrix ();
	glMultMatrixf (get_pose ());

// 	glEnable (GL_LIGHTING);
// 	glMaterialfv (GL_FRONT, GL_AMBIENT,
// 		      this->get_light_config ()->get_light_color (LIGHT_AMBIENT));
// 	glMaterialfv (GL_FRONT, GL_DIFFUSE,
// 		      this->get_light_config ()->get_light_color (LIGHT_DIFFUSE));
// 	glMaterialfv (GL_FRONT, GL_SPECULAR,
// 		      this->get_light_config ()->get_light_color (LIGHT_SPECULAR));

	// enable arrays
	glEnableClientState (GL_VERTEX_ARRAY);
	glEnableClientState (GL_NORMAL_ARRAY);
	glEnableClientState (GL_TEXTURE_COORD_ARRAY);

	// draw body of cylinder
	glColor3f (1,1,1);
	if (m_tex != 0)
	{
		glEnable (GL_TEXTURE_2D);
		glBindTexture (GL_TEXTURE_2D, m_tex);
	}
	glVertexPointer (3, GL_DOUBLE, 0, this->get_first_body_vertex ());
	glNormalPointer (GL_DOUBLE, 0, this->get_first_body_normal ());
	glTexCoordPointer (2, GL_DOUBLE, 0, this->get_first_body_texture_vertex ());
	glDrawArrays (GL_QUAD_STRIP, 0, this->get_body_vertex_count ());
	if (m_tex != 0)
		glDisable (GL_TEXTURE_2D);

	// draw top of cylinder
// 	glVertexPointer (3, GL_DOUBLE, 0, this->get_first_top_vertex ());
// 	glNormalPointer (GL_DOUBLE, 0, this->get_first_top_normal ());
// 	glDrawArrays (GL_TRIANGLE_FAN, 0, this->get_top_vertex_count ());

	// draw bottom of cylinder
	glColor3f (0.2, 0.2, 0.2);
	glVertexPointer (3, GL_DOUBLE, 0, this->get_first_bottom_vertex ());
	glNormalPointer (GL_DOUBLE, 0, this->get_first_bottom_normal ());
	glDrawArrays (GL_TRIANGLE_FAN, 0, this->get_bottom_vertex_count ());

	// disable arrays and lighting
	glDisableClientState (GL_VERTEX_ARRAY);
	glDisableClientState (GL_NORMAL_ARRAY);
	glDisableClientState (GL_TEXTURE_COORD_ARRAY);
// 	glDisable (GL_LIGHTING);

	glPopMatrix ();
}

void candle_t::fire ()
{
	projectile_t *p = NULL;
	for (unsigned i = 0; i < m_projectiles.size (); i++)
	{
		if (!m_projectiles[i]->alive ())
			p = m_projectiles[i];
	}
	if (p == NULL)
	{
		p = new projectile_t (m_conf);
		m_projectiles.push_back (p);
	}
	p->init (m_pose, m_height);
}

const double &candle_t::get_radius () const
{
	return m_radius;
}

const double &candle_t::get_height () const
{
	return m_height;
}

unsigned candle_t::get_body_vertex_count () const
{
	return (unsigned) (m_body_vertices.size () / 3.0);
}

unsigned candle_t::get_top_vertex_count () const
{
	return (unsigned) (m_top_vertices.size () / 3.0);
}

unsigned candle_t::get_bottom_vertex_count () const
{
	return (unsigned) (m_bottom_vertices.size () / 3.0);
}

const double *candle_t::get_first_body_vertex () const
{
	return &m_body_vertices[0];
}

const double *candle_t::get_first_top_vertex () const
{
	return &m_top_vertices[0];
}

const double *candle_t::get_first_bottom_vertex () const
{
	return &m_bottom_vertices[0];
}

const double *candle_t::get_first_body_normal () const
{
	return &m_body_normals[0];
}

const double *candle_t::get_first_top_normal () const
{
	return &m_top_normals[0];
}

const double *candle_t::get_first_bottom_normal () const
{
	return &m_bottom_normals[0];
}

const double *candle_t::get_first_body_texture_vertex () const
{
	return &m_body_texture_vertices[0];
}

light_config_t *candle_t::get_light_config ()
{
	assert (m_light_color != NULL);
	return m_light_color;
}

void candle_t::translate_x (double val_)
{
	translate (val_, 0, 0);
}

void candle_t::translate_y (double val_)
{
	translate (0, val_, 0);
}

void candle_t::translate_z (double val_)
{
	translate (0, 0, val_);
}

void candle_t::translate (double dx_, double dy_, double dz_)
{
	double delta[] = {dx_, dy_, dz_};
	gmtl::Matrix44f translate;

	for (unsigned i = 0; i <= 2; i++)
	{
		translate[i][3] = delta[i];
	}
	m_pose = m_pose * translate; // trans wrt to local
}

void candle_t::rotate (double angle_deg_, axis_t axis_)
{
	Quatf quat;
	double theta = angle_deg_*M_PI / 180.0;
	double cosine = cos (theta / 2);
	double sine = sin (theta / 2);

	quat[axis_] = sine;
	quat[3] = cosine;
	m_orientation *= quat;


	Vec3f u (0.0, 0.0, 0.0);
	float x, y, z;
	float c = cos (theta);
	float s = sin (theta);
	float v = 1 - c;
	Matrix44f r;

	u[axis_] = 1.0;
// 	normalize (u);
	x = u[0];
	y = u[1];
	z = u[2];

	r[0][0] = x*x*v+c;   r[0][1] = x*y*v-z*s; r[0][2] = x*z*v+y*s; r[0][3] = 0;
	r[1][0] = x*y*v+z*s; r[1][1] = y*y*v+c;	  r[1][2] = y*z*v-x*s; r[1][3] = 0;
	r[2][0] = x*z*v-y*s; r[2][1] = y*z*v+x*s; r[2][2] = z*z*v+c;   r[2][3] = 0;
	r[3][0] = 0;	     r[3][1] = 0;	  r[3][2] = 0;	       r[3][3] = 1;
	m_pose = m_pose * r;
}

const Point3d &candle_t::get_position ()
{
	assert (init_done);
	m_position = makeTrans<Point3d>(m_pose);

	return m_position;
}

const double *candle_t::get_angle_axis_rotation ()
{
	assert (init_done);
	double t;
	if (std::fabs (m_orientation[3]) <= 1.0)
	{
		t = std::sqrt (1 - m_orientation[3] * m_orientation[3]);
		m_orientation_angle_axis[0] = (2 * std::acos (m_orientation[3]))*(180.0 / M_PI);
		m_orientation_angle_axis[1] = m_orientation[0] / t;
		m_orientation_angle_axis[2] = m_orientation[1] / t;
		m_orientation_angle_axis[3] = m_orientation[2] / t;
	}
	else
		for (unsigned i = 0; i <= 3; i++)
			m_orientation_angle_axis[i] = 0.0;
	return m_orientation_angle_axis;
}

const float *candle_t::get_pose () const
{
	return m_pose.getData ();
}

const Matrix44f &candle_t::get_pose_matrix () const
{
	return m_pose;
}
