#include "decls.h"
extern struct _OBJ_CAMERAENTRY *missioncamera_obj;
extern struct _OBJ_CAMERAENTRY *pMiObjCameraEntry;
extern unsigned long *pMiNumCameraEntry;
int LoadFileWithMalloc(char *pcFileName, void **pBuff);
extern "C" int sprintf(char *param_1, const char *param_2, ...);

// FUNCTION: SADX 0x0049a4e0
void FUN_0049a4e0(int param_1, int param_2)
{
	char local_108[256];
	sprintf(local_108, "CamMi%04d%s.bin", param_1 * 100 + param_2, GetFnamesPlayerStr());
	if (LoadFileWithMalloc(local_108, (void **)&missioncamera_obj) != 0)
	{
		missioncamera_obj = 0;
		return;
	}
	pMiNumCameraEntry = (unsigned long *)missioncamera_obj;
	pMiObjCameraEntry = missioncamera_obj + 1;
}
