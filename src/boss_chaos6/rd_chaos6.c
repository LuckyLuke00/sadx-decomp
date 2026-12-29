#include "decls.h"
extern struct ___stcFog *pFogTable_Chaos06[2];
extern struct ___stcClip *pClipSky_Chaos06[2];
extern struct ___stcClip *pClipMap_Chaos06[2];
extern struct NJS_POINT3 *pScale_Chaos06[2];

// FUNCTION: SADX 0x006f4b60
void FUN_006f4b60()
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Chaos06[local_8][ClipLevel];
	gClipSky = pClipSky_Chaos06[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Chaos06[local_8][ClipLevel];
	gSkyScale = pScale_Chaos06[local_8][ClipLevel];
}

// FUNCTION: SADX 0x006f4c10
void chaos6_gdcontrol(struct task *tp)
{
	struct taskwk *var1;

	var1 = tp->twp;
	var1->wtimer--;
	if ((short)var1->wtimer < 0)
	{
		ADXTaskInit();
		RoundBGM_Play(var1->mode);
		DestroyTask(tp);
		___njFogDisable();
	}
}

// STUB: SADX 0x006f4c50
void Rd_Chaos6(struct task *tp)
{
}
