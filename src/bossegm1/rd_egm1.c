#include "decls.h"
extern int Egm1_TikalDamage;
extern struct stcWaterSurface gasPoolStat[2];

// FUNCTION: SADX 0x006c13a0
void BgDisplayer(struct task *tp)
{
	FUN_004a0520(gClipSky.f32Near, gClipSky.f32Far);
	___njFogDisable();
	___njSetTexture(&texlist_egm1sora);
	njPushMatrix(NULL);
	FUN_0067d830((float *)0, camera_twp->pos.x, 0.0f, camera_twp->pos.z);
	njScaleV(NULL, &gSkyScale);
	ds_DrawObjectClip((struct obj *)&object_mra_s_sora_hare_s_sora_hare, FUN_004a1e90((float *)&gSkyScale));
	njPopMatrix(1);
	___njFogEnable();
	FUN_004a0520(gClipMap.f32Near, gClipMap.f32Far);
	late_SetFunc((void (__cdecl *)(void *))DrawSaltWater3D_20, gasPoolStat, -7952.0f, 1);
}

// FUNCTION: SADX 0x006c1470
void Rd_Bossegm1(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	SetFreeCameraMode(0);
	switch (var1->mode)
	{
	case 0:
		var1 = tp->twp;
		setBoss_egm1();
		SetDisplayBossName("EGG HORNET", -1, 0xf0, 0x78);
		SetEgm1Bgm();
		var1->mode = 1;
		SetFreeCameraMode(0);
		InitIndirectEffect3D_20();
		if (GetCountKilledPlayer() == 0)
		{
			Egm1_TikalDamage = 0;
		}
		break;
	case 2:
		FUN_007d21b0();
		___njFogDisable();
		break;
	}
}

// STUB: SADX 0x006c14e0
void Bg_Bossegm1(struct task *tp)
{
}
