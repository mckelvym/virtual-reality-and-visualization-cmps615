// Mark McKelvy (jmm0468)
// CMPS615

#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <cmath>
#include <math.h>
#include <vector>
#include <GL/glut.h>
#include <gmtl/Matrix.h>
#include <gmtl/MatrixOps.h>
#include <gmtl/Point.h>
#include "common.H"
#include "spline_va.H"
#include "particle.H"

using namespace std;
using namespace gmtl;
using namespace utils;

class projectile_t
{
public:
	projectile_t (conf_t &conf);
	~projectile_t ();

	void init (const Matrix44f &pose, const double &height_offset);
	void update ();
	void draw ();
	bool alive () const
		{ return m_alive; }
	const float *get_pose () const;
	const Matrix44f &get_pose_matrix () const;


private:
	void init_curve (const double &height_offset);
	void init_all_particles ();
	void init_particles (unsigned start_index, unsigned end_index);

	conf_t m_conf;
	unsigned m_spline_detail;
	bool m_draw_projectile;
	bool m_draw_projectile_path;
	double m_path_range_mu;
	double m_path_range_sigma;
	double m_path_cross_mu;
	double m_path_cross_sigma;
	unsigned m_ttl_mu;
	unsigned m_ttl_sigma;
	unsigned m_ttl_one_std;
	double m_particle_xz_velocity_mu;
	double m_particle_xz_velocity_sigma;
	double m_particle_y_velocity_mu;
	double m_particle_y_velocity_sigma;
	double m_particle_blast_velocity_mu;
	double m_particle_blast_velocity_sigma;
	vector<particle_position_rate_limit_t> m_particle_position_rate_limits;

	unsigned m_timer;
	unsigned m_num_particles;
	vector<particle_t *> m_particles;
	unsigned m_start_index;
	unsigned m_end_index;
	unsigned m_chunk_size;

	unsigned m_num_blast_particles;
	vector<particle_t *> m_blast_particles;

	bool m_init;
	bool m_alive;
	Matrix44f m_pose;
	spline_va_t m_path;
	double m_projectile_position; // 0 to 1 on spline
	double m_projectile_position_prev; // 0 to 1 on spline
	double m_projectile_position_rate;
	Point3f m_projectile_point;
	double m_projectile_size;
};

#endif
