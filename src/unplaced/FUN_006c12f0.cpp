#include "decls.h"

// FUNCTION: SADX 0x006c12f0
void FUN_006c12f0()
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Egm01[local_8][ClipLevel];
	gClipSky = pClipSky_Egm01[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Egm01[local_8][ClipLevel];
	gSkyScale = pScale_Egm01[local_8][ClipLevel];
}
