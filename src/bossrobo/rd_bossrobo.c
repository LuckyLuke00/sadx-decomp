#include "decls.h"
extern struct ___stcClip gClipMap;
extern struct ___stcClip gClipSky;
extern struct taskwk *camera_twp;
extern struct obj object_ecsc_s_sora_hare_robo[];
extern int loop_count;
extern struct NJS_TEXLIST texlist_b_robo_bg;

// FUNCTION: SADX 0x006d6660
void BgDestructor(struct task *tp)
{
	late_ReleaseTexture(&texlist_b_robo_bg);
}

// FUNCTION: SADX 0x006d6670
void DisplayFineSky(struct taskwk *twp)
{
	if (!loop_count)
	{
		FUN_004a0520(gClipSky.f32Near, gClipSky.f32Far);
		SaveControl3D();
		SaveConstantAttr();
		OffControl3D(0x40);
		OnControl3D(0x14);
		OnConstantAttr(0, 0x2000000);
		___njFogDisable();
		___njSetTexture(&texlist_b_robo_bg);
		SetMaterial(0, 0.8f, 0.8f, 0.8f);
		njPushMatrix(0);
		FUN_0067d830(0, camera_twp->pos.x, 0, camera_twp->pos.z);
		ds_DrawObjectClip(object_ecsc_s_sora_hare_robo, 1.0f);
		njPopMatrix(1);
		___njFogEnable();
		LoadConstantAttr();
		LoadControl3D();
		FUN_004a0520(gClipMap.f32Near, gClipMap.f32Far);
	}
	ResetMaterial();
}

// FUNCTION: SADX 0x006d6800
void Rd_BossRobo(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetFreeCameraMode(0);
	var1->mode++;
	if (var1->mode >= 2)
	{
		var1->mode = 0;
		tp->exec = BossRoboExec;
	}
}
