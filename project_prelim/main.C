#include <libgen.h>
#include <csignal>
#include <GL/glut.h>
#include "candle.H"
#include "config.H"
#include "point.H"
#include "common.H"

using namespace std;
using namespace utils;

// ---------------------------------------------------------------------------
#define TICK_INTERVAL CLOCKS_PER_SEC/100
char const *progname;
candle_t *candle;
light_t *light;
camera_t *camera;
config_t *config;
texture_loader_t *loader;
conf_t conf;
// ---------------------------------------------------------------------------





// ---------------------------------------------------------------------------
void init ();
void draw_light_source ();
void draw_ground ();
void select_main (int x);
void select_part (int x);
void select_translation (int x);
void display_callback ();
void mouse_button_callback (int button, int state, int x, int y);
void mouse_motion_callback (int x, int y);
void keyboard_callback (unsigned char key, int x, int y);
void controlkey_callback (int key, int x, int y);
void reshape_callback (int width, int height);
void update_callback ();
void signal_handler (int signal);
void print_usage ();
// ---------------------------------------------------------------------------





void init ()
{
	glClearColor (0.0, 0.0, 0.0, 0.0);
	glEnable (GL_DEPTH_TEST);
	glEnable (GL_LIGHT0);
	glShadeModel (GL_SMOOTH);

	light = new light_t ();
	camera = new camera_t ();
	candle = new candle_t (conf);
	candle->init ();
	loader = new texture_loader_t ();
	GLuint tex;
	if (loader->load_image ("grass.ppm", tex))
		config->add_texture (tex);
}

void draw_light_source ()
{
	// draw light source
	glPushMatrix ();
	glTranslatef (light->get_position ()[0],
		      light->get_position ()[1],
		      light->get_position ()[2]);
	glColor3fv (light->get_light_config ()->get_light_color (LIGHT_SPECULAR));
	glutSolidSphere (light->get_radius (), 50, 50);
	glPopMatrix ();
}

void draw_ground ()
{
	glEnable (GL_LIGHTING);
	glMaterialf (GL_FRONT, GL_SHININESS, 0.5);
	glMaterialfv (GL_FRONT, GL_AMBIENT,
		      config->get_light_config ()->get_light_color (LIGHT_AMBIENT));
	glMaterialfv (GL_FRONT, GL_DIFFUSE,
		      config->get_light_config ()->get_light_color (LIGHT_DIFFUSE));
	glMaterialfv (GL_FRONT, GL_SPECULAR,
		      config->get_light_config ()->get_light_color (LIGHT_SPECULAR));
	glEnable (GL_TEXTURE_2D);
	glBindTexture (GL_TEXTURE_2D, config->get_texture (0));
	glBegin (GL_QUADS);
	glNormal3f (0.0, 1.0, 0.0);
	glTexCoord2f (0.0, 0.0);
	glVertex3f (-100, -0.1, -100);
	glTexCoord2f (0.0, 1.0);
	glVertex3f (-100, -0.1, 100);
	glTexCoord2f (1.0, 1.0);
	glVertex3f (100, -0.1, 100);
	glTexCoord2f (1.0, 0.0);
	glVertex3f (100, -0.1, -100);
	glEnd ();
	glDisable (GL_TEXTURE_2D);
	glDisable (GL_LIGHTING);
}

void display_callback ()
{
	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glFrustum (config->get_perspective_value (LEFT_PER),
		   config->get_perspective_value (RIGHT_PER),
		   config->get_perspective_value (BOTTOM_PER),
		   config->get_perspective_value (TOP_PER),
		   config->get_perspective_value (NEAR_PER),
		   config->get_perspective_value (FAR_PER));
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity ();
	glLightfv (GL_LIGHT0, GL_POSITION, light->get_position ());
	glTranslatef (0.0, 0.0, -camera->get_z_position ());
	glRotatef (-camera->get_x_rotation (), 1, 0, 0);
	glRotatef (-camera->get_y_rotation (), 0, 1, 0);

	draw_axes (10, 3);
	draw_light_source ();

	candle->draw ();
// 	draw_ground ();

	glutSwapBuffers ();
}

void mouse_button_callback (int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON &&
	    state == GLUT_DOWN)
	{
		config->set_mouse_ref (x, y);
		glutPostRedisplay ();
	}
}

void mouse_motion_callback (int x, int y)
{
	if (config->is_camera_linked_to_mouse ())
	{
		camera->update_y_rotation_by (
			-(x - config->get_mouse_x_ref ()));
		camera->update_x_rotation_by (
			-(y - config->get_mouse_y_ref ()));
	}
	config->set_mouse_ref (x, y);
 	glutPostRedisplay ();
}

void keyboard_callback (unsigned char key, int x, int y)
{
	switch (key)
	{
	case 'q':
		exit (0);
		break;
	case '2':
		candle->translate_z (1.0);
		break;
	case '4':
		candle->translate_x (-1.0);
		break;
	case '6':
		candle->translate_x (1.0);
		break;
	case '8':
		candle->translate_z (-1.0);
		break;
	case '-':
		candle->translate_y (-1.0);
		break;
	case '+':
		candle->translate_y (1.0);
		break;
	case 'w':
		candle->rotate (-2.0, X_AXIS);
		break;
	case 's':
		candle->rotate (2.0, X_AXIS);
		break;
	case 'a':
		candle->rotate (2.0, Y_AXIS);
		break;
	case 'd':
		candle->rotate (-2.0, Y_AXIS);
		break;
	case 'z':
		candle->rotate (2.0, Z_AXIS);
		break;
	case 'x':
		candle->rotate (-2.0, Z_AXIS);
		break;
	case 'f':
		candle->fire ();
		break;
	}

	glutPostRedisplay ();
}

void controlkey_callback (int key, int x, int y)
{
	if (glutGetModifiers () == GLUT_ACTIVE_CTRL)
		config->enable_fast_move (5.0);
	else
		config->disable_fast_move ();

	switch (key)
	{
	case GLUT_KEY_UP:
		camera->update_x_rotation_by (-1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_DOWN:
		camera->update_x_rotation_by (1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_LEFT:
		camera->update_y_rotation_by (-1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_RIGHT:
		camera->update_y_rotation_by (1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_PAGE_UP:
		camera->update_z_position_by (-1.0 * config->fast_move_amount ());
		break;
	case GLUT_KEY_PAGE_DOWN:
		camera->update_z_position_by (1.0 * config->fast_move_amount ());
		break;
	}
	glutPostRedisplay ();
}

void reshape_callback (int w, int h)
{
	glViewport (0, 0, w, h);
	config->set_window_dimensions (w, h);
}

long long ticks = 0;

void idle_callback ()
{
 	if (clock () - ticks > TICK_INTERVAL)
	{
		ticks = clock ();
		candle->update ();
		glutPostRedisplay ();
	}
// 	printf ("%lld \t %zu \t %zu\n", ticks, CLOCKS_PER_SEC, TICK_INTERVAL);
}

void signal_handler (int signal)
{
	printf ("%s: received signal %d, Exiting.\n",
		progname, signal);
	exit (0);
}

void print_usage ()
{
	cout << "\nUsage: " << progname << " <options>\n"
	     << "\t[-d #x#]\t Window dimensions (WxH) [" << config->get_window_height () << "x"
	        << config->get_window_width () << "].\n"
	     << "\n\n";
	exit (0);
}

int main (int argc, char **args)
{
	int opt;
	bool usage_error = false;

	// Set default values
	progname = basename (args[0]);
	signal (SIGINT, signal_handler);
	signal (SIGKILL, signal_handler);
	srand (time (NULL));
	config = new config_t ();
	conf.read ("config.txt");
	
	glutInit (&argc, args);

	while ((opt = getopt (argc, args, "d:?")) != -1 && !usage_error)
	{
		unsigned width, height;
		switch (opt)
		{
		case 'd':
			if (sscanf (optarg, "%ux%u", &width, &height) != 2)
				usage_error = true;
			usage_error = (!config->set_window_dimensions (width, height) || usage_error);
			break;
		case '?':
			usage_error = true;
			break;
		}
	}
	if (usage_error)
		print_usage ();

	// setup window
	glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize (
		config->get_window_width (),
		config->get_window_height ());

	glutCreateWindow ("Roman Candle");
	// register callbacks
	glutDisplayFunc (display_callback);
	glutMouseFunc (mouse_button_callback);
	glutMotionFunc (mouse_motion_callback);
	glutKeyboardFunc (keyboard_callback);
	glutSpecialFunc (controlkey_callback);
	glutReshapeFunc (reshape_callback);
	glutIdleFunc (idle_callback);

	init ();
	glutMainLoop ();

	return 0;
}

