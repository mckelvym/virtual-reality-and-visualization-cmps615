#ifndef _DEMO_APP_H
#define _DEMO_APP_H

#include <vrj/vrjConfig.h>

#include <iostream>
#include <iomanip>
#include <GL/gl.h>

#include <vrj/Draw/OGL/GlApp.h>

#include <gadget/Type/PositionInterface.h>
#include <gadget/Type/DigitalInterface.h>

#include <boost/shared_ptr.hpp>
#include <gadget/Type/KeyboardMouseInterface.h>
#include <gadget/Type/KeyboardMouse/KeyEvent.h>
#include <gadget/Type/KeyboardMouse/MouseEvent.h>
#include <gadget/Type/AnalogInterface.h>
#include <gadget/Type/DigitalInterface.h>

#include <gmtl/Matrix.h>
#include <gmtl/Generate.h>
#include <gmtl/Vec.h>

#include <vpr/Thread/Thread.h>


// This is here to shorten the use of the function in preFrame()
// boost::dynamic_pointer_cast<T,U>() below.
using namespace boost;
using namespace vrj;
using namespace gmtl;

void drawbox( GLdouble x0, GLdouble x1, GLdouble y0, GLdouble y1,
              GLdouble z0, GLdouble z1, GLenum type );

//VR Juggler Applications are represented as Classes that can be passed to the Kernel
//for execution.
class DemoApp : public GlApp {
public:
	DemoApp();
	virtual ~DemoApp();
	//These member functions are listed pretty much in the order they're called
	//The first three should only be called once
	//(Except contextInit, which is called once per context.
	virtual void init();
	virtual void apiInit();
	virtual void contextInit();

	//The rest of these are called each frame, with draw() and intraFrame() running concurrently.
	virtual void preFrame();
	virtual void bufferPreDraw();
	virtual void draw();
	virtual void intraFrame();
	virtual void postFrame();
	virtual float getDrawScaleFactor();
private:
	void initGLState();

	void drawCube()
		{
			drawbox(-0.5, 0.5, -0.5, 0.5, -0.5, 0.5, GL_QUADS);
		}

	//These are interfaces to the device proxies (see the cpp file for more information)
	gadget::KeyboardMouseInterface mKeyboard;
	gadget::AnalogInterface mJoyAxis0;
	gadget::AnalogInterface mJoyAxis1;
	gadget::AnalogInterface mJoyAxis2;
	gadget::DigitalInterface mButton0;
	gadget::DigitalInterface mButton4;
	gadget::DigitalInterface mButton5;
	gadget::PositionInterface mPointer0;

	//Variables to store joystick axis readings.
	GLfloat Joy0X;
	GLfloat Joy0Y;
	GLfloat CubeZ;

	//Some matrices to describe the rotation/position of a box
	//and a tracked sensor.
	Matrix44f box_offset;
	Matrix44f pointer_transform;
	//Flags for digital input
	bool rot_left,rot_right,rot_up,rot_down,rot_cwis,rot_ccwise;

	//A thread pointer.
	vpr::Thread* myThread;

};


//#define USE_PHANTOM

#endif
