#include "decls.h"

// FUNCTION: SADX 0x006cc5e0
void FUN_006cc5e0()
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Egm03[local_8][ClipLevel];
	gClipSky = pClipSky_Egm03[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Egm03[local_8][ClipLevel];
	gSkyScale = pScale_Egm03[local_8][ClipLevel];
}
