#include "decls.h"
extern float DAT_060c4648;
extern float DAT_060c4668;
extern long angCamTgt;
extern float DAT_060c4670;
extern int DAT_060c4660;
extern float DAT_060c4664;
extern float DAT_060c466c;
extern long angCam;
extern int flagMissile;

// GLOBAL: SADX 0x060c4630
static enum CAM_E101R_MODE camMode;

// GLOBAL: SADX 0x060c465c
static float fExpSize;

// GLOBAL: SADX 0x060c4678
static float fViewHeightTgt;

// FUNCTION: SADX 0x0070aa90
void CamE101R_Set()
{
	DAT_060c4670 = 20.0f;
	DAT_060c4660 = 0;
	camMode = (enum CAM_E101R_MODE)0;
	DAT_060c4664 = 23.0f;
	flagMissile = 0;
	fViewHeightTgt = 0.0f;
	DAT_060c466c = 0.0f;
}

// STUB: SADX 0x0070aad0
void CamE101R_SetPos(struct NJS_POINT3 *pPos)
{
}

// FUNCTION: SADX 0x0070ab50
void CamE101R_SetViewHeight(float fHeight)
{
	fViewHeightTgt = fHeight;
}

// FUNCTION: SADX 0x0070ab60
void CamE101R_SetPlayerSpd_Ang(float fSpd, long angTgt)
{
	DAT_060c4668 = fSpd;
	angCamTgt = angTgt;
}

// FUNCTION: SADX 0x0070ab80
void CamE101R_SetMissileFlag(long flag)
{
	flagMissile = flag;
}

// FUNCTION: SADX 0x0070ab90
void CamE101R_SetMode(enum CAM_E101R_MODE mode)
{
	camMode = mode;
}

// FUNCTION: SADX 0x0070aba0
long CamE101R_GetAngleDist()
{
	long iVar1;
	iVar1 = SubAngle(angCam, angCamTgt);
	if (iVar1 < 0) {
		iVar1 = SubAngle(angCam, angCamTgt);
		return -iVar1;
	}
	iVar1 = SubAngle(angCam, angCamTgt);
	return iVar1;
}

// FUNCTION: SADX 0x0070abf0
long CamE101R_GetAngle()
{
	return angCam;
}

// FUNCTION: SADX 0x0070b400
void CameraE101R(struct _OBJ_CAMERAPARAM *pParam)
{
	switch (camMode)
	{
		case 5:
			camWaveShotEnemy();
			break;
		case 6:
			DAT_060c4648 = 1.0f;
			fExpSize = 0.0f;
			camDeath();
			break;
		case 7:
			camDeath();
			break;
		default:
			camNormal();
			break;
	}
}
