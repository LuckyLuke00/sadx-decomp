#include "decls.h"

// FUNCTION: SADX 0x006bc5b0
void FUN_006bc5b0()
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Adv03[local_8][ClipLevel];
	gClipSky = pClipSky_Adv03[local_8][ClipLevel];
	gClipSky.f32Far -= 3000.0;
	gClipMap = pClipMap_Adv03[local_8][ClipLevel];
	gSkyScale = pScale_Adv03[local_8][ClipLevel];
}
