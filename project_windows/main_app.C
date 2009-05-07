// Mark McKelvy (jmm0468)
// CMPS615

#include "main_app.H"
#include "model.H"
#include <GL/glu.h>
#include <vrj/Kernel/Kernel.h>
#include <vrj/Kernel/User.h>
#include <gadget/Type/Analog.h>
#include <gadget/Type/SampleBuffer.h>
#include <gadget/Type/InputMixer.h>
#include <vpr/System.h>
#include <vpr/Util/Interval.h>
#include <cstdio>

using namespace std;
using namespace vrj;
using namespace gadget;

extern char const *progname;

// static void thread_test (void* params);

//Constructor for our demo application. It inherits from GlApp.
main_app_t::main_app_t (conf_t &conf) : GlApp ()
{
  last_time = 0;
	m_conf = conf;
	if (!(conf.require ("ground_reference_height", m_ground_ref)) ||
	    !(conf.require ("draw_world_axes", m_draw_axes)) ||
	    !(conf.require ("print_device_positions", m_print_positions)) ||
	    !(conf.require ("sleep_after_preframe", m_sleep_after_preframe))
	    )
		exit ();

	m_init = true;

	EulerAngleXYZf euler_ang (Math::deg2Rad (0.0f),
				  Math::deg2Rad (0.0f),
				  Math::deg2Rad (0.0f));
	//Could have used makeRot<gmtl::Quatf>
// 	box_offset = makeRot<Matrix44f> (euler_ang);
	//This function will allow you to set the translation portion of a matrix directly
	//as opposed to multiplying in a new translation value.
	//setTrans (box_offset, Vec3f (0.0f, 0.0f, -10.0f));
	//There is also a setRot, setScale, etc...
}

main_app_t::~main_app_t ()
{
	if (m_candle)
		delete m_candle;
	if (m_ground_model)
		delete m_ground_model;
}

void main_app_t::init ()
{
	//init is called once for each application when it's
	//first started. Unlike in the constructor, you can depend
	//On the system being in a good state when init is run.
	//Gadgeteer, the Kernel, the graphics API, etc. should all be fully initialized.

	//This code just makes sure that the proxies exist.
	Kernel* kernel = Kernel::instance ();
	gadget::InputManager* input_manager = kernel->getInputManager ();

	gadget::Proxy* proxy;

	// init wand
	proxy = input_manager->getProxy ("VJWand");
	if (proxy && !proxy->isStupefied ())
	{
		m_wand.init ("VJWand");
		printf ("%s: Just initialized wand.\n",
			progname);
	}
	else
	{
		printf ("%s: Error: can't initialize wand.\n",
			progname);
	}

	// init head
	proxy = input_manager->getProxy ("VJHead");
	if (proxy && !proxy->isStupefied ())
	{
		m_head.init ("VJHead");
		printf ("%s: Just initialized head.\n",
			progname);
	}
	else
	{
		printf ("%s: Error: can't initialize head.\n",
			progname);
	}

	mKeyboard.init ("KeyMouse");
	m_candle = new candle_t (m_conf);
	m_ground_model = new MilkshapeModel;
	m_ground_model->loadModelData ("C:\\Users\\jmm0468\\project\\terrain_large2.ms3d");
}

void main_app_t::apiInit ()
{
	//This is called during API initialization, whatever that means...
	//Not really used for OpenGL apps.
}

void main_app_t::contextInit ()
{
	m_candle->init ();
	m_ground_model->Init ();

	//This is called during the initialization of an OpenGL context
	//To set any context specific data.
	GLfloat light0_ambient[] = { 0.1f,  0.1f,  0.1f,  1.0f};
	GLfloat light0_diffuse[] = { 0.8f,  0.8f,  0.8f,  1.0f};
	GLfloat light0_specular[] = { 1.0f,  1.0f,  1.0f,  1.0f};
	GLfloat light0_position[] = {0.0f, 5.00f, -8.0f, 1.0f};

	GLfloat mat_ambient[] = { 0.7f, 0.7f,  0.7f, 1.0f };
	GLfloat mat_diffuse[] = { 1.0f,  0.5f,  0.8f, 1.0f };
	GLfloat mat_specular[] = { 1.0,  1.0,  1.0,  1.0};
	GLfloat mat_shininess[] = { 50.0};
//   GLfloat mat_emission[] = { 1.0,  1.0,  1.0,  1.0};
	GLfloat no_mat[] = { 0.0,  0.0,  0.0,  1.0};

	glLightfv (GL_LIGHT0, GL_AMBIENT,  light0_ambient);
	glLightfv (GL_LIGHT0, GL_DIFFUSE,  light0_diffuse);
	glLightfv (GL_LIGHT0, GL_SPECULAR,  light0_specular);
	glLightfv (GL_LIGHT0, GL_POSITION,  light0_position);

	glMaterialfv (GL_FRONT, GL_AMBIENT, mat_ambient);
	glMaterialfv (GL_FRONT,  GL_DIFFUSE, mat_diffuse);
	glMaterialfv (GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv (GL_FRONT,  GL_SHININESS, mat_shininess);
	glMaterialfv (GL_FRONT,  GL_EMISSION, no_mat);


	glEnable (GL_DEPTH_TEST);
	//glEnable(GL_NORMALIZE);
	glEnable (GL_LIGHTING);
	glEnable (GL_LIGHT0);
	glEnable (GL_COLOR_MATERIAL);
	glShadeModel (GL_SMOOTH);
   	//glColor4f(1.0,0.0,0.0,1.0);

	//glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
}

void main_app_t::preFrame ()
{
	Matrix44f wand_matrix = m_wand->getData (this->getDrawScaleFactor ());
	Matrix44f head_matrix = m_head->getData (this->getDrawScaleFactor ());
	if (m_print_positions && 
	    get_time() - last_time > 0.1){
	  Point3f wandpt(0,0,0);
	  Point3f headpt(0,0,0);
	  wandpt = wand_matrix * wandpt;
	  headpt = head_matrix * headpt;
	  printf("WAND: (%f, %f, %f)\t\tHEAD: (%f, %f, %f\n",
		 wandpt[0], wandpt[1], wandpt[2],
		 headpt[0], headpt[1], headpt[2]);
	  last_time = get_time();
	}
	if ((makeTrans< Point3f > (wand_matrix))[1] > 0)
	{
		m_wand_matrix = wand_matrix;
		m_candle->set_pose_matrix (m_wand_matrix);
	}

	gadget::KeyboardMouse::EventQueue evt_queue =
		mKeyboard->getEventQueue ();
	gadget::KeyboardMouse::EventQueue::iterator i;

	for (i = evt_queue.begin (); i < evt_queue.end (); ++i)
	{
		const gadget::EventType type = (*i)->type ();
		if (type == gadget::KeyPressEvent)
		{
			//We've received a keypress
			//This uses BOOST smart pointers...
			gadget::KeyEventPtr key_evt = dynamic_pointer_cast<gadget::KeyEvent> (*i);
			// Handle the key press event ...
// 			char c = (*key_evt).getKeyChar ();
			//c contains an ASCII representation of the key,
			//k contains a VR Juggler mapping.
			gadget::Keys k = (*key_evt).getKey ();
			//User hit ESC, send a shutdown message to the VR Juggler Kernel
			if (k == gadget::KEY_ESC)
			{
				Kernel::instance ()->stop ();
			}
		}
		else if (type == gadget::MouseButtonPressEvent ||
			 type == gadget::MouseButtonReleaseEvent ||
			 type == gadget::MouseMoveEvent)
		{
			// Handle the mouse event ...
			//Can get the X, Y, button state, etc.
			gadget::MouseEventPtr mouse_evt = dynamic_pointer_cast<gadget::MouseEvent> (*i);

			//Right now I'm not using the mouse, but it could be handled here easily.
		}
	}

	if (m_sleep_after_preframe)
		vpr::System::msleep (m_sleep_after_preframe);
	m_init = false;
}

void main_app_t::bufferPreDraw ()
{
	//This is the last opportunity to do anything before
	//We start drawing.
	//The draw thread will not start drawing to screen until this function exits.

	//You can do some OpenGL ops here such as clearing your Buffers.
	glClearColor (0.0f, 0.0f, 0.0f, 0.0f);
	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void main_app_t::draw ()
{
	//This is the draw function that draws to the screen.
	//It can be called multiple times each frame, to fill multiple
	//Displays, and Juggler will set up your view matrix, etc.

	//You can make practically whatever OpenGL calls you want in here.

	glMatrixMode (GL_MODELVIEW);

	GLfloat light0_position[] = {0.0f, 5.00f, -8.0f, 1.0f};
	glLightfv (GL_LIGHT0, GL_POSITION,  light0_position);

	if (m_draw_axes)
		draw_axes (10, 1);
	glPushMatrix ();
	glEnable (GL_LIGHTING);
	glTranslatef (0, -14.1 + m_ground_ref, 0);
	m_ground_model->draw ();
	glDisable (GL_LIGHTING);
	glPopMatrix ();
	glColor3f(0.6, 0.6, 0.6);
	glBegin(GL_QUADS);
	glVertex3f(-100, 0, 100);
	glVertex3f(100, 0, 100);
	glVertex3f(100, 0, -100);
	glVertex3f(-100, 0, -100);
	glEnd();

	glPushMatrix ();
	m_candle->draw ();
	glPopMatrix ();
}

void main_app_t::intraFrame ()
{
	//This function runs concurrently with the draw thread,
	//So it can be used to do things that won't affect the current render.
	//Since we'll be using our own seperate interaction thread, this
	//probably isn't very useful.

	//NOTE: Once the draw thread has finished, it will block until intraFrame has returned.
}

void main_app_t::postFrame ()
{
	//PostFrame is called after both intraFrame AND draw have returned.

	m_candle->update ();
}

float main_app_t::getDrawScaleFactor ()
{
	return gadget::PositionUnitConversion::ConvertToMeters;
}

void main_app_t::initGLState ()
{
}
