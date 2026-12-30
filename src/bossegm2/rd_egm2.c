#include "decls.h"

// FUNCTION: SADX 0x006c55e0
void FUN_006c55e0()
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Egm02[local_8][ClipLevel];
	gClipSky = pClipSky_Egm02[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Egm02[local_8][ClipLevel];
	gSkyScale = pScale_Egm02[local_8][ClipLevel];
}

// STUB: SADX 0x006c56d0
void FUN_006c56d0(struct task *param_1)
{
}
