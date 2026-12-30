#include "decls.h"
extern float DAT_060bd18c;
extern float DAT_060bd180;
extern int DAT_060bd17c;
extern float DAT_060bd188;
extern int DAT_060bd190;
extern float DAT_060bd164;

// GLOBAL: SADX 0x060bd14c
static enum CAM_ROBO_MODE camMode;

// GLOBAL: SADX 0x060bd178
static float fExpSize;

// GLOBAL: SADX 0x060bd198
static float fViewHeightTgt;

// STUB: SADX 0x006e01b0
void CamRobo_SetPos(struct NJS_POINT3 *pPos)
{
}

// FUNCTION: SADX 0x006e0230
void CamRobo_SetExpSize(float fSize)
{
	fExpSize = fSize;
}

// FUNCTION: SADX 0x006e0240
void CamRobo_SetMode(enum CAM_ROBO_MODE mode)
{
	camMode = mode;
	if (mode == 5)
	{
		DAT_060bd164 = 0.7f;
		fExpSize = 0.0f;
	}
}

// STUB: SADX 0x006e0950
void CameraRobo(struct _OBJ_CAMERAPARAM *pParam)
{
}

// FUNCTION: SADX 0x006e09b0
void CamRobo_Set()
{
	DAT_060bd18c = 40.0f;
	DAT_060bd180 = 29.0f;
	DAT_060bd17c = 0;
	DAT_060bd188 = 0.0f;
	camMode = (enum CAM_ROBO_MODE)0;
	fViewHeightTgt = 0.0f;
	DAT_060bd190 = 0;
	CameraSetEventCameraFunc(CameraRobo, 0, 2);
}
