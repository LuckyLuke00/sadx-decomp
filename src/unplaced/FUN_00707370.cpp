#include "decls.h"

// FUNCTION: SADX 0x00707370
void FUN_00707370(struct task *param_1)
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_E101r[local_8][ClipLevel];
	gClipSky = pClipSky_E101r[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_E101r[local_8][ClipLevel];
	gSkyScale = pScale_E101r[local_8][ClipLevel];
}
