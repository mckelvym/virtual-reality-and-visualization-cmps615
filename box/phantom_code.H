#ifndef __PHANTOM_CODE_H_
#define __PHANTOM_CODE_H_
#ifdef USE_PHANTOM
#include <HD/hd.h>
#include <HL/hl.h>

#include <HD/hdScheduler.h>

HDCallbackCode HDCALLBACK DeviceStateCallBack (void *pUserData);

struct DeviceDisplayState {
	HDdouble position[3];
	HDdouble force[3];
};
#endif
#endif
