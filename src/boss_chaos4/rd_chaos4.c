#include "decls.h"
extern struct ___stcClip gClipMap;
extern struct ___stcClip gClipSky;
void FUN_004a0520(float param_1, float param_2);
void ___njFogEnable();
void ___njFogDisable();
void Dsp_Air();

// FUNCTION: SADX 0x006ede20
void FUN_006ede20(struct task *param_1)
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Chaos04[local_8][ClipLevel];
	gClipSky = pClipSky_Chaos04[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Chaos04[local_8][ClipLevel];
	gSkyScale = pScale_Chaos04[local_8][ClipLevel];
}

// FUNCTION: SADX 0x006edf00
void RdChaos4_Dsp_Air(struct task *tp)
{
	___njFogDisable();
	FUN_004a0520(gClipSky.f32Near, gClipSky.f32Far);
	Dsp_Air();
	FUN_004a0520(gClipMap.f32Near, gClipMap.f32Far);
	___njFogEnable();
}

// FUNCTION: SADX 0x006edf50
void Bg_Chaos4(struct task *tp)
{
	struct taskwk *var1;

	var1 = tp->twp;
	FUN_004a0520(gClipSky.f32Near, gClipSky.f32Far);
	switch (var1->mode)
	{
	case 0:
		___njSetBackColor(0x1040, 0x401074, 0x807474);
		var1->mode = 1;
		___njFogDisable();
		Dsp_Air();
		___njFogEnable();
		break;
	case 1:
		___njFogDisable();
		Dsp_Air();
		___njFogEnable();
		break;
	case 2:
		var1->mode = 0;
		break;
	default:
		Free(tp);
		break;
	}
	FUN_004a0520(gClipMap.f32Near, gClipMap.f32Far);
}
