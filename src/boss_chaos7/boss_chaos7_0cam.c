#include "decls.h"
extern float c7advcam_nframe;
extern struct C7ACAM_PARAM *DAT_060c3654;
extern signed char c7advcam_stop_flag;
extern struct _camcontwk *camcont_wp;
extern struct taskwk *playertwp[8];

// FUNCTION: SADX 0x006fd550
void CameraChaos7_0Normal(struct _OBJ_CAMERAPARAM *pParam)
{
	CameraChaos7_0Normal_sub(pParam);
}

// FUNCTION: SADX 0x006fd780
void SetCameraChaos7_0Adv(struct C7ACAM_PARAM *cp)
{
	DAT_060c3654 = cp;
	c7advcam_nframe = 0.0f;
	CameraSetCollisionCameraFunc(CameraChaos7_0Adv, 0, 2);
	c7advcam_stop_flag = 0;
}

// FUNCTION: SADX 0x006fd7b0
void CameraChaos7_0Path(struct _OBJ_CAMERAPARAM *pParam)
{
	short *var1 = (short *)playertwp[0];
	camcont_wp->tgtxpos = *(float *)((char *)var1 + 0x20);
	camcont_wp->tgtypos = *(float *)((char *)var1 + 0x24);
	camcont_wp->tgtzpos = *(float *)((char *)var1 + 0x28);
	*(float *)((char *)pParam + 8) = *(float *)((char *)var1 + 0x24);
	camcont_wp->camxpos = *(float *)((char *)pParam + 4);
	camcont_wp->camypos = *(float *)((char *)pParam + 8);
	camcont_wp->camzpos = *(float *)((char *)pParam + 0xc);
}
