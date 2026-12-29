#include "decls.h"
extern struct ___stcFog *pFogTable_Robo[1];
extern struct ___stcClip *pClipSky_Robo[1];
extern struct ___stcClip *pClipMap_Robo[1];
extern struct NJS_POINT3 *pScale_Robo[1];

// FUNCTION: SADX 0x006d65c0
void FUN_006d65c0()
{
	gFog = pFogTable_Robo[0][ClipLevel];
	gClipSky = pClipSky_Robo[0][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Robo[0][ClipLevel];
	gSkyScale = pScale_Robo[0][ClipLevel];
}
