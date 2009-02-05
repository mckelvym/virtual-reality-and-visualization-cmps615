#include "DemoApp.H"
#include <GL/glu.h>
#include <vrj/Kernel/Kernel.h>
#include <vrj/Kernel/User.h>
#include <gadget/Type/Analog.h>
#include <gadget/Type/SampleBuffer.h>
#include <gadget/Type/InputMixer.h>
#include <vpr/System.h>
#include <vpr/Util/Interval.h>
#include <cstdio>

#undef USE_PHANTOM

#ifdef USE_PHANTOM
#include "phantom_code.h"
#endif




using namespace std;
using namespace vrj;
using namespace gadget;


//This is the function that will be passed into the thread constructor.
//Any parameter can be passed using a void pointer cast when the thread is started.
static void thread_test(void* params) {
	//This will be used for calculating the update speed.
	vpr::Interval mLastPreFrameTime = vpr::Interval::now();

	//To get access to Juggler's Devices we have to go through the Kernel and then through the
	//Input manager.

	//First request an instance of the Kernel Singleton. The kernel contains all the information about the
	//Currently running application.
	Kernel* kernel = Kernel::instance();

	//Then ask the kernel for a pointer to its input manager.
	gadget::InputManager* IM = kernel->getInputManager();

	//Now we can request devices.
	//Start by requesting a pointer to the Analog Proxy "CameraSlewX".
	//CameraSlewX is in the crt-joy-mouse.jconf file (or crtm-joy-mouse or crt-joy-spacemouse)
	//And it is a proxy pointer that maps the name "CameraSlewX" to an axis on either
	//A DirectX joystick or the SpaceMouse.
	//This function will return NULL if there was no "CameraSlewX" in the loaded Configuration.
	gadget::AnalogProxy* Joy0X = (AnalogProxy*)IM->getProxy("CameraSlewX");
	//The rest of these follow the same pattern, except for HeadPosition...
	gadget::PositionProxy* Pointer0 = (PositionProxy*)IM->getProxy("Pointer0");
	gadget::DigitalProxy* GoButton = (DigitalProxy*)IM->getProxy("GoButton");
	//We have to be a little more careful with HeadPosition. More on that in a moment.
	gadget::PositionProxy* HeadPosition = NULL;

	//Define USE_PHANTOM to enable all the PHANToM specific code.
#ifdef USE_PHANTOM
	//This strangely doesn't seem to work...
	HHD hHD = hdInitDevice(HD_DEFAULT_DEVICE);
	DeviceDisplayState phantom_state;
#endif
	//Each VR Juggler user has an associated head tracker, which can either be a real
	//device, simulated device, or a 'stupefied' interface to a non-existant device
	//(if you didn't set one in the configuration file). A stupefied position device
	//Just returns identity.

	//I named the Users in my files "User0", but if we're running with another
	//configuration file they may be named something else. First we'll ask the
	//Kernel for the User named User0.
	vrj::User* User0 = kernel->getUser("User0");

	//If that didn't work, fall back to using whatever the first user in the
	//list is.
	if (!User0) {
		User0 = kernel->getUsers()[0];
	}

	//If we found a valid user, now we can check for a valid head tracker
	if (User0) {
		//This will always return a pointer, but the Proxy may not be associated
		//with an actual device.
		HeadPosition = User0->getHeadPosProxy();
		//All that is necessary here should be the ->isStupefied() call, but no
		//Harm in playing it safe.
		if (HeadPosition->isStupefied() || !HeadPosition->getProxiedInputDevice()) {
			//If no head tracker device exists, then let's not worry about it.
			HeadPosition = NULL;
		}
	}
	//Next let's check to see if the proxies are actually connected to anything.
	//isStupefied() will return true if the Proxy's device is either not connected
	//Or not functioning.
	if (!Joy0X) {
		cout << "Thread: Unable to find joystick proxy!" << endl;
	}
	else if (Joy0X->isStupefied()) {
		Joy0X = NULL;
	}
	if (!Pointer0) {
		cout << "Thread: Unable to find Pointer Proxy!" << endl;

	}
	else if (Pointer0->isStupefied()) {
		Pointer0 = NULL;
	}

	if (!GoButton) {
		cout << "Thread: GoButton proxy not defined!" << endl;
	}
	else if (GoButton->isStupefied()) {
		GoButton = NULL;
	}
	//More PHANToM code...
#ifdef USE_PHANTOM
	if (!hHD) {
		cout << "Thread: PHANToM not connected!" << endl;
	}
	else {
		hdEnable(HD_FORCE_OUTPUT);
		hdStartScheduler();
	}
#endif


	cout << "THREAD: STARTED!" << endl;

	while (true) {
		//Let's calculate how much time has passed since the last time we went through this loop.
		//An interval stores a period of time and can return it in multiple resolutions (seconds, milliseconds, etc.)

		//vpr::Interval::now() returns the current time. According the the docs, Interval is reliable for about
		//12 hours, then it wraps. The docs also say that the code was written to detect this overflow and deal
		//with it. I haven't ran an application for 12 hours to find out.
		vpr::Interval currTime = vpr::Interval::now();
		vpr::Interval passed = currTime - mLastPreFrameTime;
		mLastPreFrameTime = currTime;

		//This will clear the screen on Windows and UNIX machines.
		//Just makes reading the output from the Thread easier.
#ifdef WIN32
		system("CLS");
#else
		printf("\033[2J");
#endif

		//Print out the elapsed time since last update in milliseconds.
		cout << "Update speed: " << passed.msecf() << "ms." << endl;

		if (Joy0X) {
			//getProxiedInputDevice returns a pointer to the actual device
			//The proxy is connected to. Since we don't know whether that will be
			//A real device, simulated device, etc, this is the safest way to
			//Force that device to update.
			Joy0X->getProxiedInputDevice()->updateData();
			//Once the device is updated we need to tell the Proxy to retrieve the new
			//Data from the device.
			Joy0X->updateData();
			//Now we can just print out the latest data.
			cout << "Thread Joy0: " << Joy0X->getData() << endl;
		}
		//The same is true for all the following devices. Analog Proxies will return
		//float values from 0 to 1, digital devices will return 0,1,2, or 3
		//Which correspond to the gadget::Digital::State enum:
		//OFF  Device is in the "off" state.
		//ON  Device is in the "on" state.
		//TOGGLE_ON  Device was in the "off" state and has changed to "on" since the last frame.
		//TOGGLE_OFF  Device was in the "on" state and has changed to "off" since the last frame.
		//
		//In this case a 'frame' is just since the last call to updateData()
		//
		//Position Proxies will return a gmtl::Matrix44f reporting the pose of the tracked object
		//WRT the world origin.

		if (Pointer0) {
			Pointer0->getProxiedInputDevice()->updateData();
			Pointer0->updateData();

			cout << "Thread Pointer0: " << endl << Pointer0->getData() << endl;

		}

		if (HeadPosition) {
			HeadPosition->getProxiedInputDevice()->updateData();
			HeadPosition->updateData();

			cout << endl << "Thread HeadPosition: " << endl << HeadPosition->getData() << endl;

		}

		if (GoButton) {
			GoButton->getProxiedInputDevice()->updateData();
			GoButton->updateData();

			cout << "Thread GoButton: " << GoButton->getData() << endl;

		}

#ifdef USE_PHANTOM
		//This code doesn't seem to work yet.
		if (!hHD) {
			cout << "Thread: PHANToM not connected!" << endl;
		}
		else {
			hdMakeCurrentDevice(hHD);
			hdBeginFrame(hHD);
			hdScheduleSynchronous(DeviceStateCallBack, &phantom_state, HD_MIN_SCHEDULER_PRIORITY);
			hdEndFrame(hHD);

			cout << "Thread Phantom Position: " << phantom_state.position[0] << "," << phantom_state.position[1] << "," << phantom_state.position[2] << endl;
		}
#endif
		//vpr is the VR Juggler Portable Runtime which includes all the system independent threading, networking, etc.
		//This function asks the current thread to sleep for at least 10 milliseconds.
		//vpr::System::msleep(10);

	}


}

float DemoApp::getDrawScaleFactor() {
	return gadget::PositionUnitConversion::ConvertToMeters;
}

//Constructor for our demo application. It inherits from GlApp.
DemoApp::DemoApp() : GlApp() {

	//cout << "DemoApp::DemoApp" << endl;
	//This code really isn't necessary, I just used it before to change the
	//intitial rotation of the box. It is a good example, though, of how to
	//work with GMTL

	//EulerAngleXYZf is a class in the gmtl namespace [note the using namespace gmtl]
	//That represents a 3 axis Euler Angle rotation in XYZ order.

	//gmtl::Math:: contains helper functions such as deg2Rad
	EulerAngleXYZf euler_ang(Math::deg2Rad(0.0f), Math::deg2Rad(0.0f),
				 Math::deg2Rad(0.0f));
	//box_offset is a Matrix44f member variable (4x4 float matrix). We can convert
	//from one representation to another using makeRot (or makeTrans or whatever)
	//This converts the Euler Angle rotation to a 4x4 float matrix, but I just as easily
	//Could have used makeRot<gmtl::Quatf>
	box_offset = makeRot<Matrix44f>(euler_ang);
	//This function will allow you to set the translation portion of a matrix directly
	//as opposed to multiplying in a new translation value.

	//setTrans(box_offset, Vec3f(0.0f, 0.0f, -10.0f));
	//There is also a setRot, setScale, etc...

	//More information about gmtl is at: http://ggt.sourceforge.net/

	//Initialize our joystick axes counters to zero
	Joy0X = 0;
	Joy0Y = 0;
	CubeZ = 0;

	//This is the pointer that will store our thread.
	myThread = NULL;

}
DemoApp::~DemoApp() {
	//If we started a thread, make sure it's stopped.
	if (myThread)
		myThread->kill();

}

void DemoApp::init() {

	//init is called once for each application when it's
	//first started. Unlike in the constructor, you can depend
	//On the system being in a good state when init is run.
	//Gadgeteer, the Kernel, the graphics API, etc. should all be fully initialized.

	//cout << "DemoApp::Init" << endl;
	//This is the same sort of code you saw in the thread function,
	//It just makes sure that the proxies exist.
	Kernel* kernel = Kernel::instance();
	gadget::InputManager* IM = kernel->getInputManager();

	gadget::Proxy* Joy0 = IM->getProxy("J0_X");
	gadget::Proxy* Point0 = IM->getProxy("Pointer0");



	mKeyboard.init("KeyMouse");
	if (Joy0 && !Joy0->isStupefied()) {
		//These are device interfaces, which is Juggler's preferred way
		//To interact with proxies. Among other things, they're smart pointers
		//That are initialized using the name of the proxy you want.
		mJoyAxis0.init("CameraSlewX");
		mJoyAxis1.init("CameraSlewY");

		mButton4.init("CubeZPos");
		mButton5.init("CubeZNeg");
	}
	else {
		cout << "Joystick not found!" << endl;

	}
	if (Point0 && !Point0->isStupefied()) {
		mPointer0.init("Pointer0");
	}
	else {
		cout<< "Pointer0 not found!"<<endl;
	}
	//Let's create a new thread now.
	//The thread class will take a void func(void*) pointer and
	//Optionally a void* parameter for that function.
	//Thread is just a typedef to whatever Thread class is used for your
	//Current OS.
	//More information at:
	//http://www.vrjuggler.org/vapor/1.0/programmer.reference/classvpr_1_1ThreadPosix.html

	//This method will start our new thread IMMEDIATELY.
	//myThread = new vpr::Thread(thread_test);
	//myThread->setPrio(vpr::Thread::VPR_PRIORITY_HIGH);

	//We also could have passed in a Thread Functor, priority settings, etc.

	//We can change the thread's priority with ->setPrio()
	//By passing in parameters like vpr::Thread::VPR_PRIORITY_HIGH
	//And we can also call suspend, resume, join, kill, etc.



}
void DemoApp::apiInit() {

	//This is called during API initialization, whatever that means...

}
void DemoApp::preFrame() {


	//PreFrame is run first before anything else
	//Each frame. The draw thread blocks until PreFrame
	//returns, so doing any heavy duty calculations in here
	//Will significantly impact your frame rate.



	//This should be moved to bufferpreFrame
	EulerAngleXYZf euler_ang(0.0, 0.0,0.0);
	Matrix44f new_transform;
	//This is the Event Queue for keyboard and mouse events
	//It will be updated with the keypresses and mouse
	//movements since the last frame.
	//This could easily be handled in the thread above, but
	//I wasn't too worried about it at the time...
	gadget::KeyboardMouse::EventQueue evt_queue =
		mKeyboard->getKeyboardMousePtr()->getEventQueue();
	//The event queue is an STL vector, so we need an iterator
	//To parse it properly.
	gadget::KeyboardMouse::EventQueue::iterator i;

	// Loop over all the keyboard and mouse events that
	// occurred since the last frame.
	for ( i = evt_queue.begin(); i < evt_queue.end(); ++i )
	{
		const gadget::EventType type = (*i)->type();
		//Type will specify either a key event or mouse event.
		if ( type == gadget::KeyPressEvent)
		{
			//We've received a keypress
			//This uses BOOST smart pointers...
			gadget::KeyEventPtr key_evt = dynamic_pointer_cast<gadget::KeyEvent>(*i);
			// Handle the key press event ...
			char c = (*key_evt).getKeyChar();
			//c contains an ASCII representation of the key,
			//k contains a VR Juggler mapping.
			gadget::Keys k = (*key_evt).getKey();
			//User hit ESC, send a shutdown message to the VR Juggler Kernel
			if (k == gadget::KEY_ESC) {
				Kernel::instance()->stop();
			}
			//Otherwise see if the cube needs rotating
			else switch (c) {
					//These mults should probably be moved somewhere else.
				case 'a':
				case 'A':

					euler_ang.set(0.0f,Math::deg2Rad(-2.0f),0.0f);
					new_transform = makeRot<Matrix44f>(euler_ang);
					mult(box_offset,box_offset,new_transform);
					break;
				case 'd':
				case 'D':

					euler_ang.set(0.0f,Math::deg2Rad(2.0f),0.0f);
					new_transform = makeRot<Matrix44f>(euler_ang);
					mult(box_offset,box_offset,new_transform);
					break;
				case 'w':
				case 'W':

					euler_ang.set(Math::deg2Rad(-2.0f),0.0,0.0f);
					new_transform = makeRot<Matrix44f>(euler_ang);
					mult(box_offset,box_offset,new_transform);
					break;
				case 's':
				case 'S':

					euler_ang.set(Math::deg2Rad(2.0f),0.0,0.0f);
					new_transform = makeRot<Matrix44f>(euler_ang);
					mult(box_offset,box_offset,new_transform);
					break;
				case 'q':
				case 'Q':

					euler_ang.set(0.0,0.0,Math::deg2Rad(-2.0f));
					new_transform = makeRot<Matrix44f>(euler_ang);
					mult(box_offset,box_offset,new_transform);
					break;
				case 'e':
				case 'E':

					euler_ang.set(0.0,0.0,Math::deg2Rad(2.0f));
					new_transform = makeRot<Matrix44f>(euler_ang);
					mult(box_offset,box_offset,new_transform);
					break;


				}

		}
		else if ( type == gadget::MouseButtonPressEvent ||
			  type == gadget::MouseButtonReleaseEvent ||
			  type == gadget::MouseMoveEvent )
		{
			// Handle the mouse event ...
			//Can get the X, Y, button state, etc.
			gadget::MouseEventPtr mouse_evt = dynamic_pointer_cast<gadget::MouseEvent>(*i);

			//Right now I'm not using the mouse, but it could be handled here easily.


		}

	}


	//Now we can retrieve the data about the joystick axes.
	//I use a .1 dead zone in the negative and positive directions, that
	//seems to work well.

	//NOTE: My main demo, VRJ-OSG, includes vpr/Util/Interval.h
	//And uses vpr::Interval::now() to keep track of the time
	//that passes between frames to scale these values. I'd suggest doing the same.
	//Documentation on vpr::Interval is located at:
	//http://www.vrjuggler.org/vapor/1.0/programmer.reference/classvpr_1_1Interval.html
	if (!mJoyAxis0->isStupefied()) {
		if (mJoyAxis0->getData() >= 0.6) {
			Joy0X += mJoyAxis0->getData() - 0.6;
		}
		else if (mJoyAxis0->getData() <= 0.4) {
			Joy0X -= 0.4 - mJoyAxis0->getData();
		}


		if (mJoyAxis1->getData() >= 0.6) {
			Joy0Y += mJoyAxis1->getData() - 0.6;
		}
		else if (mJoyAxis1->getData() <= 0.4) {
			Joy0Y -= 0.4 - mJoyAxis1->getData();
		}
		//TOGGLE_ON means that the button was pushed since the last frame.
		if (mButton4->getData() == gadget::Digital::TOGGLE_ON) {
			CubeZ = 0.25;
		}
		if (mButton5->getData() == gadget::Digital::TOGGLE_ON) {
			CubeZ = -0.25;
		}

		if (mButton5->getData() == gadget::Digital::OFF &&
		    mButton4->getData() == gadget::Digital::OFF)
			CubeZ = 0.0;

	}

	if (!mPointer0->isStupefied()) {
		pointer_transform = mPointer0->getData();
	}


	//Have this thread sleep for 1000 milliseconds for testing purposes.
	//This gives us about one frame per second rendering time, which is
	//good for testing the interaction thread. Obviously you wouldn't
	//want to do this in a production program.
	//vpr::System::msleep(1000);

	//Once PreFrame returns, the draw thread wakes up and calls the draw() function.

}
void DemoApp::intraFrame() {

	//This function runs concurrently with the draw thread,
	//So it can be used to do things that won't affect the current render.
	//Since we'll be using our own seperate interaction thread, this
	//probably isn't very useful.

	//NOTE: Once the draw thread has finished, it will block until intraFrame has returned.



}
void DemoApp::postFrame() {

	//PostFrame is called after both intraFrame AND draw have returned.

	//Here I'm resetting my Joystick state variables.
	Joy0X = 0;
	Joy0Y = 0;
	//CubeZ = 0;



}
void DemoApp::bufferPreDraw() {

	//This is the last opportunity to do anything before
	//We start drawing.
	//The draw thread will not start drawing to screen until this function exits.

	EulerAngleXYZf euler_ang(0.0, 0.0,0.0);
	Matrix44f new_transform;

	euler_ang.set(Math::deg2Rad(Joy0Y*2.0f),Math::deg2Rad(Joy0X*2.0f),Math::deg2Rad(CubeZ*2.0f));
	new_transform = makeRot<Matrix44f>(euler_ang);
	mult(box_offset,box_offset,new_transform);

	//You can do some OpenGL ops here such as clearing your Buffers.

	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

}
void DemoApp::draw() {

	//This is the draw function that draws to the screen.
	//It can be called multiple times each frame, to fill multiple
	//Displays, and Juggler will set up your view matrix, etc.

	//You can make practically whatever OpenGL calls you want in here.



	glMatrixMode(GL_MODELVIEW);

	GLfloat light0_position[] = {0.0f, 5.00f, -8.0f, 1.0f};
	glLightfv(GL_LIGHT0, GL_POSITION,  light0_position);


	glPushMatrix();
	glMultMatrixf(box_offset.mData);
	glColor4f(1.0,0.0,0.0,1.0);
	drawCube();
	glDisable(GL_LIGHTING);
	glBegin(GL_LINES);
	glVertex3f(0.0,0.0,0.0);
	glVertex3f(2.0,0.0,0.0);
	glColor4f(0.0,1.0,0.0,1.0);
	glVertex3f(0.0,0.0,0.0);
	glVertex3f(0.0,2.0,0.0);
	glColor4f(0.0,0.0,1.0,1.0);
	glVertex3f(0.0,0.0,0.0);
	glVertex3f(0.0,0.0,2.0);
	glEnd();
	glEnable(GL_LIGHTING);
	glPopMatrix();

	glPushMatrix();
	glMultMatrixf(pointer_transform.mData);
	glDisable(GL_LIGHTING);
	glBegin(GL_LINES);
	glColor4f(1.0,0.0,0.0,1.0);
	glVertex3f(0.0,0.0,0.0);
	glVertex3f(2.0,0.0,0.0);
	glColor4f(0.0,1.0,0.0,1.0);
	glVertex3f(0.0,0.0,0.0);
	glVertex3f(0.0,2.0,0.0);
	glColor4f(0.0,0.0,1.0,0.0);
	glVertex3f(0.0,0.0,0.0);
	glVertex3f(0.0,0.0,2.0);
	glEnd();
	glEnable(GL_LIGHTING);
	glPopMatrix();




}
void DemoApp::contextInit() {
	cout << "ContextInitCalled!" << endl;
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

	glLightfv(GL_LIGHT0, GL_AMBIENT,  light0_ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE,  light0_diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR,  light0_specular);
	glLightfv(GL_LIGHT0, GL_POSITION,  light0_position);

	glMaterialfv( GL_FRONT, GL_AMBIENT, mat_ambient );
	glMaterialfv( GL_FRONT,  GL_DIFFUSE, mat_diffuse );
	glMaterialfv( GL_FRONT, GL_SPECULAR, mat_specular );
	glMaterialfv( GL_FRONT,  GL_SHININESS, mat_shininess );
	glMaterialfv( GL_FRONT,  GL_EMISSION, no_mat);

	glEnable(GL_DEPTH_TEST);
	//glEnable(GL_NORMALIZE);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_COLOR_MATERIAL);
	glShadeModel(GL_SMOOTH);
   	//glColor4f(1.0,0.0,0.0,1.0);

	//glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);

}

/// Utility function for drawing a cube
void drawbox(GLdouble x0, GLdouble x1, GLdouble y0, GLdouble y1,
             GLdouble z0, GLdouble z1, GLenum type)
{
	static GLdouble n[6][3] = {
		{-1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {1.0, 0.0, 0.0},
		{0.0, -1.0, 0.0}, {0.0, 0.0, 1.0}, {0.0, 0.0, -1.0}
	};
	static GLint faces[6][4] = {
		{ 0, 1, 2, 3}, { 3, 2, 6, 7}, { 7, 6, 5, 4},
		{ 4, 5, 1, 0}, { 5, 6, 2, 1}, { 7, 4, 0, 3}
	};
	GLdouble v[8][3], tmp;
	GLint i;

	if (x0 > x1)
	{
		tmp = x0; x0 = x1; x1 = tmp;
	}
	if (y0 > y1)
	{
		tmp = y0; y0 = y1; y1 = tmp;
	}
	if (z0 > z1)
	{
		tmp = z0; z0 = z1; z1 = tmp;
	}
	v[0][0] = v[1][0] = v[2][0] = v[3][0] = x0;
	v[4][0] = v[5][0] = v[6][0] = v[7][0] = x1;
	v[0][1] = v[1][1] = v[4][1] = v[5][1] = y0;
	v[2][1] = v[3][1] = v[6][1] = v[7][1] = y1;
	v[0][2] = v[3][2] = v[4][2] = v[7][2] = z0;
	v[1][2] = v[2][2] = v[5][2] = v[6][2] = z1;

	for (i = 0; i < 6; i++)
	{
		glBegin(type);
		glNormal3dv(&n[i][0]);
		glVertex3dv(&v[faces[i][0]][0]);
		glNormal3dv(&n[i][0]);
		glVertex3dv(&v[faces[i][1]][0]);
		glNormal3dv(&n[i][0]);
		glVertex3dv(&v[faces[i][2]][0]);
		glNormal3dv(&n[i][0]);
		glVertex3dv(&v[faces[i][3]][0]);
		glEnd();
	}
}


void DemoApp::initGLState() {

}
