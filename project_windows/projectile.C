// Mark McKelvy (jmm0468)
// CMPS615

#include <cassert>
#include <iostream>
#include "projectile.H"

#define d2r M_PI/180.0

projectile_t::projectile_t (conf_t &conf)
{
	m_conf = conf;

	float ratio;
	if (!conf.require ("path_range_mu", m_path_range_mu) ||
	    !conf.require ("path_range_sigma", m_path_range_sigma) ||
	    !conf.require ("path_cross_mu", m_path_cross_mu) ||
	    !conf.require ("path_cross_sigma", m_path_cross_sigma) ||
	    !conf.require ("ttl_mu", m_ttl_mu) ||
	    !conf.require ("ttl_sigma", m_ttl_sigma) ||
	    !conf.require ("num_particles_per_projectile", m_num_particles) ||
	    !conf.require ("num_blast_particles_per_projectile", m_num_blast_particles) ||
	    !conf.require ("draw_projectile_path", m_draw_projectile_path) ||
	    !conf.require ("particle_xz_velocity_mu", m_particle_xz_velocity_mu) ||
	    !conf.require ("particle_xz_velocity_sigma", m_particle_xz_velocity_sigma) ||
	    !conf.require ("particle_y_velocity_mu", m_particle_y_velocity_mu) ||
	    !conf.require ("particle_y_velocity_sigma", m_particle_y_velocity_sigma) ||
	    !conf.require ("particle_blast_velocity_mu", m_particle_blast_velocity_mu) ||
	    !conf.require ("particle_blast_velocity_sigma", m_particle_blast_velocity_sigma) ||
	    !conf.require ("particle_position_rate_limits", m_particle_position_rate_limits) ||
	    !conf.require ("candle_size", m_projectile_size) ||
	    !conf.require ("candle_radius_to_height_ratio", ratio) ||
	    !m_conf.require ("spline_detail", m_spline_detail)
	    )
		exit (-1);
	m_projectile_size *= ratio;
	m_ttl_one_std = m_ttl_mu + m_ttl_sigma;
	m_projectile_position_rate = 0.01;

	particle_t *p = new particle_t[m_num_particles];
	particle_t *bp = new particle_t[m_num_blast_particles];
	for (unsigned i = 0; i < m_num_particles; i++)
		m_particles.push_back (&p[i]);
	for (unsigned i = 0; i < m_num_blast_particles; i++)
		m_blast_particles.push_back (&bp[i]);

	m_init = false;
}

projectile_t::~projectile_t ()
{
}

void projectile_t::init (const Matrix44f &pose, const double &height_offset)
{
	m_init = true;
	m_alive = true;
	m_draw_projectile = true;
	m_pose = pose;

	m_projectile_position_rate =
		(((double) rand ()) / ((double) RAND_MAX)) * 0.02 + 0.02;
	m_projectile_position = 0.0;
	m_projectile_position_prev = 0.0;
	m_timer = m_ttl_mu + 2*m_ttl_sigma;

	m_start_index = 0;
	m_end_index = 10;

	this->init_curve (height_offset);
	this->init_all_particles ();
}

void projectile_t::init_curve (const double &height_offset)
{
	double x;
	double y;
	double theta;
	double length;
	double height;
	double inc;
	unsigned i;
	Point3f pts[4];

	// ----------------------------------------
	height = fastgauss (m_path_range_mu, m_path_range_sigma);
	inc = height / 3.0;
	pts[0].set (0, height_offset / 1.3, 0);
	for (i = 1; i <= 3; i++)
	{
		double j = 10.0 - (double) i*i;
		theta = (((double) rand ()) / ((double) RAND_MAX)) * 2 * M_PI;
		length = fastgauss (m_path_cross_mu/j, m_path_cross_sigma/j);
		x = length * cos (theta);
		y = length * sin (theta);
		pts[i].set (x, i*inc + height_offset, y);
	}
	m_path.init (pts, m_spline_detail);

	m_projectile_point =
		m_path.spline_point (0.0);
}

void projectile_t::init_all_particles ()
{
	// trail particles
	for (vector<particle_t *>::iterator it = m_particles.begin ();
	     it != m_particles.end (); it++)
	{
		double angle = (((double) rand ()) / ((double) RAND_MAX)) * 2 * M_PI;
		double velocity = fastgauss (m_particle_xz_velocity_mu, m_particle_xz_velocity_sigma);
		double x = velocity * cos (angle);
		double z = velocity * sin (angle);
		(*it)->set_velocity (x, fastgauss (m_particle_y_velocity_mu, m_particle_y_velocity_sigma), z);
	}
	// blast particles
	for (vector<particle_t *>::iterator it = m_blast_particles.begin ();
	     it != m_blast_particles.end (); it++)
	{
		// http://mathworld.wolfram.com/SpherePointPicking.html
		// http://mathworld.wolfram.com/SphericalCoordinates.html
		double velocity = fastgauss (m_particle_blast_velocity_mu, m_particle_blast_velocity_sigma);
		float u = ((float) rand () / RAND_MAX);
		float v = ((float) rand () / RAND_MAX);
		float theta = 2 * M_PI * u;
		float phi = acos (2 * v - 1);
		float x = cos (theta)*sin (phi);
		float y = sin (theta)*sin (phi);
		float z = cos (phi);
		(*it)->set_ttl ((unsigned)fastgauss (m_ttl_mu*1.5, m_ttl_sigma));
		(*it)->set_position (m_path.spline_point (1.0));
		(*it)->set_velocity ((velocity*x),
				     (velocity*y),
				     (velocity*z));
	}
}

void projectile_t::init_particles (unsigned start_index, unsigned end_index)
{
	assert (start_index < m_particles.size () &&
		end_index < m_particles.size ());

	double j = m_projectile_position_prev;
	double inc = (m_projectile_position - m_projectile_position_prev) / ((float)(end_index - start_index));

	for (unsigned i = start_index;
	     i <= end_index; i++, j += inc)
	{
		if (m_particles[i]->alive ())
			continue;
		m_particles[i]->set_ttl ((unsigned)fastgauss (m_ttl_mu, m_ttl_sigma));
		m_particles[i]->set_position (m_path.spline_point (j));
	}
}

void projectile_t::update ()
{
	if (!m_init)
		return;

	if (m_projectile_position + m_projectile_position_rate <= 1.0)
	{
		m_projectile_position_prev = m_projectile_position;
		m_projectile_position += m_projectile_position_rate;
		for (unsigned i = 0; i < m_particle_position_rate_limits.size (); i++)
		{
			if (m_projectile_position > m_particle_position_rate_limits[i].spline_s_val &&
			    m_projectile_position_rate > m_particle_position_rate_limits[i].limit_val)
			{
				m_projectile_position_rate = m_particle_position_rate_limits[i].limit_val;
				break;
			}
		}

		if (m_projectile_position * m_num_particles >= m_start_index)
		{
			init_particles (m_start_index, m_end_index);
			m_start_index = m_end_index;
			m_end_index = (unsigned) (m_projectile_position * m_num_particles);
			if (m_end_index >= m_num_particles)
				m_end_index = m_num_particles - 1;
		}

		m_projectile_point =
			m_path.spline_point (m_projectile_position);
	}
	else
	{
		if (m_alive)
			for (vector<particle_t *>::iterator it = m_blast_particles.begin ();
			     it != m_blast_particles.end (); it++)
				(*it)->update ();

		m_draw_projectile = false;
		if (m_timer > 0)
			m_timer--;
		else
			m_alive = false;
	}

	for (vector<particle_t *>::iterator it = m_particles.begin ();
	     it != m_particles.end (); it++)
		(*it)->update ();
}

void projectile_t::draw ()
{
	if (!m_init)
		return;

	GLfloat no_mat[] = {0.0,  0.0,  0.0,  1.0};
	GLfloat mat[4];

	glEnable (GL_LIGHTING);
	glEnable (GL_COLOR_MATERIAL);

	glPushMatrix ();
	glMultMatrixf (get_pose ());
	if (m_draw_projectile_path)
		m_path.draw ();

	if (m_draw_projectile)
	{
		glPushMatrix ();
		glTranslatef (m_projectile_point[0], m_projectile_point[1], m_projectile_point[2]);
		mat[0] = 1.0;
		mat[1] = 0.0;
		mat[2] = 0.0;
		mat[3] = 0.0;
		glMaterialfv (GL_FRONT, GL_EMISSION, mat);
		glutSolidSphere (m_projectile_size, 20, 20);
		glPopMatrix ();
	}
	else
	{
		glBegin (GL_POINTS);
		for (vector<particle_t *>::iterator it = m_blast_particles.begin ();
		     it != m_blast_particles.end (); it++)
		{
			if (!(*it)->alive ())
				continue;
			float color = clamp ((float)((*it)->ttl ()) / m_ttl_one_std);
			mat[0] = color;
			mat[1] = color;
			mat[2] = 1.0 - color;
			mat[3] = 0.0;
			glMaterialfv (GL_FRONT, GL_EMISSION, mat);
			glVertex3f ((*it)->position ()[0], (*it)->position ()[1], (*it)->position ()[2]);
		}
		glEnd ();
	}

	glBegin (GL_POINTS);
	for (vector<particle_t *>::iterator it = m_particles.begin ();
	     it != m_particles.end (); it++)
	{
		if (!(*it)->alive ())
			continue;
		mat[0] = 1.0;
		mat[1] = clamp ((float)((*it)->ttl ()) / m_ttl_one_std);
		mat[2] = 0.0;
		mat[3] = 1.0;
		glMaterialfv (GL_FRONT, GL_EMISSION, mat);
		glVertex3f ((*it)->position ()[0], (*it)->position ()[1], (*it)->position ()[2]);
	}
	glEnd ();
	glPopMatrix ();
	glMaterialfv (GL_FRONT, GL_EMISSION, no_mat);
}

const float *projectile_t::get_pose () const
{
	return m_pose.getData ();
}

const Matrix44f &projectile_t::get_pose_matrix () const
{
	return m_pose;
}
