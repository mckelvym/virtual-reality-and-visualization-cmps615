// Mark McKelvy (jmm0468)
// CMPS615

#include <cassert>
#include <iostream>
#include "candle.H"
// Needed for sleeping..
#include <vpr/System.h>
#include <vpr/Util/Interval.h>


#define d2r M_PI/180.0

candle_t::candle_t (conf_t &conf)
{
	loop = 0;
	m_conf = conf;
	m_update_time = 0.0;
	m_fire_time = 0.0;
	t1 = 0.0;
	t2 = 0.00001;
	t3 = 0.00002;
	loader = new texture_loader_t ();
	m_light_color = new light_config_t ();
	m_orientation_angle_axis = new double[4];
	vector<float> initial_trans_percentage;
	float ratio;

	if (!conf.require ("candle_size", m_height) ||
	    !conf.require ("candle_radius_to_height_ratio", ratio) ||
	    !conf.require ("candle_initial_translation_percentage", initial_trans_percentage) ||
	    !conf.require ("candle_texture_filename", m_tex_filename) ||
	    !conf.require ("ideal_projectile_count", m_ideal_projectile_count) ||
	    !conf.require ("update_interval", m_update_interval) ||
	    !conf.require ("fire_interval", m_fire_interval) ||
	    !conf.require ("fire_difficulty", m_fire_difficulty)
	    )
		exit (-1);
	m_radius = m_height * ratio;

	assert (initial_trans_percentage.size () == 3);
  	rotate (-90, X_AXIS);
	m_pose_adjust = get_pose_matrix ();
	m_initial_trans.push_back (0.0);
	m_initial_trans.push_back ((m_height) * (initial_trans_percentage[1] / 100));
	m_initial_trans.push_back ((m_radius) * (initial_trans_percentage[2] / 100));
	theta_increment = 0.5;

	init_done = false;
	init_pose = true;
}

candle_t::~candle_t ()
{
	for (vector<projectile_t *>::iterator it = m_projectiles.begin ();
	     it != m_projectiles.end (); it++)
	{
		delete *it;
	}
}

void candle_t::init ()
{
	init_done = true;

	printf ("Loading textures now..");
	//fflush (stdout);
	//assert (loader->load_image (m_tex_filename.c_str (), m_tex));
	loader->load_image (m_tex_filename.c_str (), m_tex);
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
	double curr_time = get_time ();
	if (m_update_time == 0.0)
	{
		m_update_time = curr_time;
		vpr::System::msleep (100); //usleep (100);
		return;
	}


// 	printf ("candle: num_projectiles: %zu\n", m_projectiles.size ());

	if (curr_time - m_update_time >= m_update_interval)
	{
		m_update_time = curr_time;
		for (unsigned i = 0; i < m_projectiles.size (); i++)
		{
			if (m_projectiles[i]->alive ())
				m_projectiles[i]->update ();
		}
	}
	if (m_projectiles.size () > m_ideal_projectile_count)
	{
		for (vector<projectile_t *>::iterator it = m_projectiles.begin ();
		     it != m_projectiles.end (); it++)
		{
			if ((*it) != NULL && !(*it)->alive ())
			{
				projectile_t *p = *it;
				m_projectiles.erase (it);
				delete p;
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
	glDisable (GL_LIGHTING);
	glPushMatrix ();
	glMultMatrixf (get_pose ());
	glTranslatef (m_initial_trans[0],
		      m_initial_trans[1],
		      m_initial_trans[2]);
// 	draw_axes(2.0,1);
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

void candle_t::set_pose_matrix (const Matrix44f &m)
{
	Point3f tip (0, m_height, 0);
	m_pose = m * m_pose_adjust;
	
	x1 = x2;
	x2 = x3;
	x3 = m_pose * tip;

	//printf("TIMES = %f %f %f\n\n", t1, t2, t3);
	if (t3 != get_time()){
	t1 = t2;
	t2 = t3;
	t3 = get_time();
	}
	else{
		vpr::System::usleep(1);
		return;
	}
	
	double v1, dt1, v2, dt2, dt3;
	double tol = 0.0001;
	dt1 = (t3 - t2);
	dt2 = (t2 - t1);
	dt3 = (t3 - t1);
	if (dt1 <= tol || dt2 <= tol || dt3 <= tol){
		//printf("LESS THAN TOL: %f %f %f\n",
		//	dt1, dt2, dt3);
		return;
	}
	v1 = utils::dist(x3, x2);
	v2 = utils::dist(x2, x1);
	double val = abs((v2-v1)/(dt3));

	if (val > m_fire_difficulty &&
		(t3 - m_fire_time) >= m_fire_interval)
	{
		//printf("VAL=%f\tt3-m_fire_time=%f\n",
		//	val, t3-m_fire_time);
		m_fire_time = get_time();
		this->fire();
	}
	/*
	Point3f tip (0, m_height, 0);
	Point3f oldpt, newpt;

	oldpt = m_pose * tip;
	m_pose = m * m_pose_adjust;
	if (init_pose)
	{
		init_pose = false;
		return;
	}
	newpt = m_pose * tip;

	double dist = utils::dist (oldpt, newpt);
	double scale = 0;
	if (m_projectiles.size () > m_ideal_projectile_count)
		scale = (float) m_projectiles.size () / (float) m_ideal_projectile_count - 1.0;
	double curr_time = get_time ();
	if (dist > (scale + m_base_difficulty) &&
	    (curr_time - m_fire_time) >= m_fire_interval)
	{
		m_fire_time = curr_time;
		this->fire ();
	}
	*/
}
