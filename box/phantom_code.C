#include "DemoApp.H"

#ifdef USE_PHANTOM

#include "phantom_code.h"

HDCallbackCode HDCALLBACK DeviceStateCallBack (void *pUserData) {

	DeviceDisplayState *pDisplayState =
		static_cast<DeviceDisplayState *>(pUserData);

	hdGetDoublev(HD_CURRENT_POSITION, pDisplayState->position);

	return HD_CALLBACK_DONE;

}

#endif
