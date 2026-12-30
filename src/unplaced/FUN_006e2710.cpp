#include "decls.h"
extern struct ___stcFog *DAT_0286d3a0[];
extern struct ___stcClip *DAT_0286d398[];
extern struct ___stcClip *DAT_0286d39c[];
extern struct NJS_POINT3 *DAT_0286d394[];

// FUNCTION: SADX 0x006e2710
void FUN_006e2710(struct task *param_1)
{
	unsigned int local_8 = (unsigned char)ssActNumber * 4;
	gFog = (*(struct ___stcFog **)((char *)DAT_0286d3a0 + local_8))[ClipLevel];
	gClipSky = (*(struct ___stcClip **)((char *)DAT_0286d398 + local_8))[ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = (*(struct ___stcClip **)((char *)DAT_0286d39c + local_8))[ClipLevel];
	gSkyScale = (*(struct NJS_POINT3 **)((char *)DAT_0286d394 + local_8))[ClipLevel];
}
