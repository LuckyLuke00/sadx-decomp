#include "decls.h"

// FUNCTION: SADX 0x006fb070
void FUN_006fb070(struct task *param_1)
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Chaos07[local_8][ClipLevel];
	gClipSky = pClipSky_Chaos07[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Chaos07[local_8][ClipLevel];
	gSkyScale = pScale_Chaos07[local_8][ClipLevel];
}
