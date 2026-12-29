#include "decls.h"
extern struct ___stcFog *pFogTable_Chaos02[1];
extern struct ___stcClip *pClipSky_Chaos02[1];
extern struct ___stcClip *pClipMap_Chaos02[1];
extern struct NJS_POINT3 *pScale_Chaos02[1];

// FUNCTION: SADX 0x006e7500
void FUN_006e7500(struct task *param_1)
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Chaos02[local_8][ClipLevel];
	gClipSky = pClipSky_Chaos02[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Chaos02[local_8][ClipLevel];
	gSkyScale = pScale_Chaos02[local_8][ClipLevel];
}

// STUB: SADX 0x006e7600
void Bg_Chaos2(struct task *tp)
{
}
