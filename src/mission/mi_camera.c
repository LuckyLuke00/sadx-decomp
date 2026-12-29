#include "decls.h"
extern struct _OBJ_CAMERAENTRY *missioncamera_obj;
extern struct _OBJ_CAMERAENTRY *pMiObjCameraEntry;
extern unsigned long *pMiNumCameraEntry;

// FUNCTION: SADX 0x0049a580
void ReleaseMissionCamera()
{
	if (missioncamera_obj)
	{
		syFree(missioncamera_obj);
		missioncamera_obj = 0;
	}
	pMiNumCameraEntry = 0;
	pMiObjCameraEntry = 0;
}
