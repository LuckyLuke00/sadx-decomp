#include "decls.h"
extern float DAT_025d4f40;
extern struct AL_CAMERA_WORK AL_CameraWork[];
extern long IsLookingAtHomepage;
extern struct task *pCamTask;

// FUNCTION: SADX 0x00714c00
long ALCAM_SetLookingFlag(long flag)
{
	return IsLookingAtHomepage = flag;
}

// STUB: SADX 0x00714c10
long AL_NormalCameraCheckSwingingTree()
{
	return (long)0;
}

// FUNCTION: SADX 0x007151f0
void AL_NormalCameraDestructor(struct task *tp)
{
	pCamTask = 0;
	if (tp->mwp != 0)
	{
		syFree(tp->mwp);
		tp->mwp = 0;
	}
}

// FUNCTION: SADX 0x00715330
void ALCAM_CameraManagerExecutor(struct task *tp)
{
	tp->twp->wtimer++;
}

// FUNCTION: SADX 0x00715340
void ALCAM_ClearCameraWork()
{
	AL_CameraWork[0].pos.x = 0.0;
	AL_CameraWork[0].pos.y = 0.0;
	AL_CameraWork[0].pos.z = 0.0;
	AL_CameraWork[0].target.x = 0.0;
	AL_CameraWork[0].target.y = 0.0;
	AL_CameraWork[0].target.z = -1.0;
}

// FUNCTION: SADX 0x00715370
void ALCAM_ModeSystem(struct _OBJ_CAMERAPARAM *pParam)
{
	struct AL_CAMERA_WORK *var1;
	if (pCamTask != 0)
	{
		var1 = (struct AL_CAMERA_WORK *)pCamTask->twp;
	}
	else
	{
		var1 = AL_CameraWork;
	}
	*(float *)((char *)camcont_wp + 0xc) = var1->pos.x;
	*(float *)((char *)camcont_wp + 0x10) = var1->pos.y;
	*(float *)((char *)camcont_wp + 0x14) = var1->pos.z;
	*(float *)((char *)camcont_wp + 0x18) = var1->target.x;
	*(float *)((char *)camcont_wp + 0x1c) = var1->target.y;
	*(float *)((char *)camcont_wp + 0x20) = var1->target.z;
	*(int *)((char *)camcont_wp + 0x24) = var1->ang.x;
	*(int *)((char *)camcont_wp + 0x28) = var1->ang.y;
	*(int *)((char *)camcont_wp + 0x2c) = var1->ang.z;
	*(float *)((char *)camcont_wp + 8) = var1->dist * DAT_025d4f40;
}

// STUB: SADX 0x00715410
void ALCAM_CreateCameraManager()
{
}
