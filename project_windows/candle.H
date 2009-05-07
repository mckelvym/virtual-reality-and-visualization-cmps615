// Mark McKelvy (jmm0468)
// CMPS615

#ifndef CANDLE_H
#define CANDLE_H

#include <cmath>
#include <vector>
#include <GL/glut.h>
#include <gmtl/Quat.h>
#include <gmtl/QuatOps.h>
#include <gmtl/Matrix.h>
#include <gmtl/MatrixOps.h>
#include <gmtl/Generate.h>
#include <gmtl/Point.h>
#include "common.H"
#include "projectile.H"

using namespace std;
using namespace gmtl;

enum axis_t {X_AXIS, Y_AXIS, Z_AXIS};

class candle_t
{
public:
	candle_t (conf_t &conf);
	~candle_t ();
	void init ();
	void update ();
	void draw ();
	void fire ();
	const double &get_radius () const;
	const double &get_height () const;
	unsigned get_body_vertex_count () const;
	unsigned get_top_vertex_count () const;
	unsigned get_bottom_vertex_count () const;
	const double *get_first_body_vertex () const;
	const double *get_first_top_vertex () const;
	const double *get_first_bottom_vertex () const;
	const double *get_first_body_normal () const;
	const double *get_first_top_normal () const;
	const double *get_first_bottom_normal () const;
	const double *get_first_body_texture_vertex () const;
	void set_rotation_limit (double angle_deg_, axis_t axis_);
	light_config_t *get_light_config ();
	void translate_x (double val_);
	void translate_y (double val_);
	void translate_z (double val_);
	void translate (double dx_, double dy_, double dz_);
	void rotate (double angle_deg_, axis_t axis_);
	const Point3d &get_position ();
	const double *get_angle_axis_rotation ();
	const float *get_pose () const;
	const Matrix44f &get_pose_matrix () const;
	void set_pose_matrix (const Matrix44f &m);

private:
	vector<projectile_t *> m_projectiles;

	unsigned loop;
	conf_t m_conf;
	bool init_done;
	bool init_pose;
	double m_radius;
	double m_height;
	vector<float> m_initial_trans;
	double theta_increment;
	Point3f x1, x2, x3;
	double t1, t2, t3;
	double m_fire_time;
	double m_fire_interval;
	double m_update_time;
	double m_update_interval;
	double m_fire_difficulty;
	string m_tex_filename;
	unsigned m_ideal_projectile_count;
	vector<double> m_body_vertices;
	vector<double> m_body_normals;
	vector<double> m_top_vertices;
	vector<double> m_top_normals;
	vector<double> m_bottom_vertices;
	vector<double> m_bottom_normals;
	vector<double> m_body_texture_vertices;

	texture_loader_t *loader;
	light_config_t *m_light_color;
	GLuint m_tex;
	Point3d m_position;
	Quatf m_orientation;
	double *m_orientation_angle_axis;
	Matrix44f m_pose;
	Matrix44f m_pose_adjust;
};

#endif
