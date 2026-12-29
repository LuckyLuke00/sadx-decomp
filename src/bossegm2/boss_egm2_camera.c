#include "decls.h"
extern struct taskwk *playertwp[8];

// GLOBAL: SADX 0x027dbb84
static struct CCL_INFO colliInfo[1];

extern struct NJS_POINT3 *colli_pos;
extern struct NJS_POINT3 camera_real_position;
extern int DAT_060b9aa0;
extern int DAT_060b9ab0;
void FUN_006c7ea0();
extern "C" double atan2(double v, double u);
extern int DAT_060b9abc;
extern struct _camcontwk *camcont_wp;
extern struct NJS_TEXLIST texlist_egm2_sky;
extern struct obj object_boss_em2_sky_n_sky_n[1];
extern struct ___stcClip gClipMap;
extern struct ___stcClip gClipSky;
extern int loop_count;
extern int DAT_060b9ab4;
extern long near_first;
extern long boss_look;
extern float DAT_060b9b2c;
extern long direction_plus;

#pragma optimize("", off)
// STUB: SADX 0x006c7740
void FUN_006c7740(void)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x006c7d40
void FUN_006c7d40(void)
{
	struct _camcontwk *var1;
	struct _camcontwk *var2;
	struct _camcontwk *var3;
	var1 = camcont_wp;
	if (*(float *)((char *)var1 + 0x10) < 2.5f)
	{
		*(float *)((char *)var1 + 0x10) = 2.5f;
	}
	var2 = camcont_wp;
	if (*(float *)((char *)var2 + 0xc) < -537.0f)
	{
		*(float *)((char *)var2 + 0xc) = -537.0f;
	}
	if (*(float *)((char *)var2 + 0xc) > -350.0f)
	{
		*(float *)((char *)var2 + 0xc) = -350.0f;
	}
	var3 = camcont_wp;
	if (*(float *)((char *)var3 + 0x14) < 910.0f)
	{
		*(float *)((char *)var3 + 0x14) = 910.0f;
	}
	if (*(float *)((char *)var3 + 0x14) > 1500.0f)
	{
		*(float *)((char *)var3 + 0x14) = 1500.0f;
	}
	camera_real_position.x = *(float *)((char *)var2 + 0xc);
	camera_real_position.y = *(float *)((char *)var1 + 0x10);
	camera_real_position.z = *(float *)((char *)var3 + 0x14);
}

// FUNCTION: SADX 0x006c7df0
void egm2_sky_display()
{
	if (loop_count)
	{
		return;
	}
	___njSetTexture(&texlist_egm2_sky);
	njPushMatrix(0);
	FUN_0067d830(0, camcont_wp->camxpos, camcont_wp->camypos, camcont_wp->camzpos);
	FUN_004a0520(gClipSky.f32Near, gClipSky.f32Far);
	ds_DrawObjectClip(&object_boss_em2_sky_n_sky_n[0], 1.0);
	FUN_004a0520(gClipMap.f32Near, gClipMap.f32Far);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x006c7e80
void Egm2CameraYurashi(unsigned char level)
{
	DAT_060b9b2c += (float)level * 0.5;
}

// FUNCTION: SADX 0x006c7f70
long Egm2CameraHumiCameraGet()
{
	return direction_plus;
}

// FUNCTION: SADX 0x006c7f80
void Egm2CameraTaoreSet()
{
	DAT_060b9ab4 = 1;
	near_first = 1;
	boss_look = 1;
}

// FUNCTION: SADX 0x006c82d0
void FUN_006c82d0(void)
{
	struct task *local_4;
	struct taskwk *local_8;

	local_4 = CreateElementalTask(2, 3, (void (__cdecl *)(struct task *))FUN_006877a0);
	if (local_4 != NULL)
	{
		local_8 = local_4->twp;
		EnemyInitialize(local_4, local_8);
		local_8->pos = playertwp[0]->pos;
		local_4->exec = (void (__cdecl *)(struct task *))FUN_006877a0;
		CCL_Init(local_4, (struct CCL_INFO *)&colliInfo, 1, 5);
		colli_pos = &local_8->pos;
	}
}

// FUNCTION: SADX 0x006c8330
struct taskwk *Egm2StartPositionTask(struct NJS_POINT3 *pos)
{
	struct task *var1;
	struct taskwk *var2;
	var1 = CreateElementalTask(2, 3, (void (__cdecl *)(struct task *))FUN_007d21b0);
	if (var1 != 0)
	{
		var2 = var1->twp;
		var2->pos = *pos;
		var2->pos.y += 40.0;
		var1->exec = (void (__cdecl *)(struct task *))FUN_007d21b0;
		return var2;
	}
	return 0;
}

// FUNCTION: SADX 0x006c8420
void egm2_camera(struct _OBJ_CAMERAPARAM *pParam)
{
	DAT_060b9ab0 = -16384 - (int)(atan2(camcont_wp->tgtzpos - camcont_wp->camzpos, camcont_wp->tgtxpos - camcont_wp->camxpos) * 65536.0 / 6.283184);
	egm2_player_position();
	FUN_006c7740();
	if (DAT_060b9abc == 1 || DAT_060b9ab4 == 1)
	{
		egm2_near_camera();
	}
	else
	{
		egm2_far_camera();
	}
	FUN_006c7ea0();
	egm2_calc_camera();
	FUN_006c7d40();
	DAT_060b9aa0 = 0;
	DAT_060b9ab4 = 0;
	boss_look = 0;
}
