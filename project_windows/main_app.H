// Mark McKelvy (jmm0468)
// CMPS615

#ifndef _MAIN_APP_H
#define _MAIN_APP_H

#include <cstdlib>
#include "milkshapeModel.H"
#include "common.H"
#include "candle.H"
#include <iostream>
#include <iomanip>
#include <GL/gl.h>

#include <vrj/vrjConfig.h>
#include <vrj/Draw/OGL/GlApp.h>

#include <boost/shared_ptr.hpp>
#include <gadget/Type/PositionInterface.h>
#include <gadget/Type/DigitalInterface.h>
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
using namespace utils;

//VR Juggler Applications are represented as Classes that can be passed to the Kernel
//for execution.
class main_app_t : public GlApp
{
public:
	main_app_t (conf_t &conf);
	virtual ~main_app_t ();

	//These member functions are listed pretty much in the order they're called
	//The first three should only be called once
	//(Except contextInit, which is called once per context.
	virtual void init ();
	virtual void apiInit ();
	virtual void contextInit ();

	//The rest of these are called each frame, with draw() and intraFrame() running concurrently.
	virtual void preFrame ();
	virtual void bufferPreDraw ();
	virtual void draw ();
	virtual void intraFrame ();
	virtual void postFrame ();
	virtual float getDrawScaleFactor ();
private:
	void initGLState ();

	//These are interfaces to the device proxies (see the cpp file for more information)
	gadget::KeyboardMouseInterface mKeyboard;

  double last_time;
	bool m_init;
	conf_t m_conf;
	bool m_draw_axes;
  bool m_print_positions;
	unsigned m_sleep_after_preframe;
	Model *m_ground_model;
	float m_ground_ref;

	gadget::PositionInterface m_wand;
	gadget::PositionInterface m_head;
	Matrix44f m_wand_matrix;
	Matrix44f m_head_matrix;
	candle_t *m_candle;
};

#endif
