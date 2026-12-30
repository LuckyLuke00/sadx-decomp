#include "decls.h"
extern void *DAT_0387c630;
extern void *DAT_0387c634;
extern void *DAT_0387c638;
extern void *DAT_0387c63c;

// FUNCTION: SADX 0x007f2dd0
void FUN_007f2dd0(void)
{
	gFog = *(struct ___stcFog *)((char *)DAT_0387c63c + ClipLevel * 0x10);
	gClipSky = *(struct ___stcClip *)((char *)DAT_0387c634 + ClipLevel * 8);
	gClipSky.f32Far -= 1000.0;
	gClipMap = *(struct ___stcClip *)((char *)DAT_0387c638 + ClipLevel * 8);
	gSkyScale = *(struct NJS_POINT3 *)((char *)DAT_0387c630 + ClipLevel * 0xc);
}
