#include "decls.h"
extern struct CAM_ANYPARAM CamAnyParam;

// FUNCTION: SADX 0x00484cb0
void CameraALRcam(struct _OBJ_CAMERAPARAM *pParam)
{
	*(float *)((char *)camcont_wp + 0xc) = CamAnyParam.camAnyParamPos.x;
	*(float *)((char *)camcont_wp + 0x10) = CamAnyParam.camAnyParamPos.y;
	*(float *)((char *)camcont_wp + 0x14) = CamAnyParam.camAnyParamPos.z;
	*(int *)((char *)camcont_wp + 0x24) = CamAnyParam.camAnyParamAng.x;
	*(int *)((char *)camcont_wp + 0x28) = CamAnyParam.camAnyParamAng.y;
	*(int *)((char *)camcont_wp + 0x2c) = CamAnyParam.camAnyParamAng.z;
}

// FUNCTION: SADX 0x00484d10
void CameraALRlok(struct _OBJ_CAMERAPARAM *pParam)
{
	*(float *)((char *)camcont_wp + 0xc) = CamAnyParam.camAnyParamPos.x;
	*(float *)((char *)camcont_wp + 0x10) = CamAnyParam.camAnyParamPos.y;
	*(float *)((char *)camcont_wp + 0x14) = CamAnyParam.camAnyParamPos.z;
	*(float *)((char *)camcont_wp + 0x18) = CamAnyParam.camAnyParamTgt.x;
	*(float *)((char *)camcont_wp + 0x1c) = CamAnyParam.camAnyParamTgt.y;
	*(float *)((char *)camcont_wp + 0x20) = CamAnyParam.camAnyParamTgt.z;
	*(int *)((char *)camcont_wp + 0x2c) = 0;
}

// FUNCTION: SADX 0x00484d80
void AlrCam_Ini(struct AlrCam *___this)
{
	___this->mode = 0;
	___this->old_mode = 0;
}

// FUNCTION: SADX 0x00484d90
int FUN_00484d90(struct AlrCam *param_1)
{
	return param_1->mode;
}

// FUNCTION: SADX 0x00484da0
void AlrCam_CheckAndRelease(struct AlrCam *___this)
{
	if (___this->flag & 1)
	{
		CameraReleaseEventCamera();
		___this->flag &= 0xfffe;
	}
}

// FUNCTION: SADX 0x004861e0
void AlrCam_ConstraintAroundAng(struct AlrCam *___this, long angle)
{
	___this->flag |= 4;
	___this->aim_angle = angle;
}
