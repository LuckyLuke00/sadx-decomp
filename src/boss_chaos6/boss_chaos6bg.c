#include "decls.h"

// FUNCTION: SADX 0x006f44f0
void DisplaySky(struct taskwk *twp)
{
	if (loop_count)
	{
		return;
	}
	FUN_004a0520(gClipSky.f32Near, gClipSky.f32Far);
	SaveControl3D();
	OffControl3D(0x40);
	___njFogDisable();
	___njSetTexture(&texlist_chaos6_bg);
	njPushMatrix(0);
	FUN_0067d830(0, camera_twp->pos.x, 0.0f, camera_twp->pos.z);
	njRotateY(0, 0xe000);
	njScaleV(0, &gSkyScale);
	___dsDrawObject((struct obj *)&object_ecsc_s_sora_s_sora);
	njPopMatrix(1);
	___njFogEnable();
	LoadControl3D();
	FUN_004a0520(gClipMap.f32Near, gClipMap.f32Far);
}

// STUB: SADX 0x006f4980
void Bg_Chaos6(struct task *tp)
{
}
