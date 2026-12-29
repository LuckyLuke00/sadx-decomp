#include "decls.h"
extern struct ___stcClip gClipMap;
extern short ssActNumber;
extern struct ___stcFog *pFogTable_Adv01C[6];
extern struct ___stcClip *pClipSky_Adv01C[6];
extern struct ___stcClip *pClipMap_Adv01C[6];
extern struct NJS_POINT3 *pScale_Adv01C[6];

// GLOBAL: SADX 0x060b85a8
static void *TaskPointerTable[8];

// FUNCTION: SADX 0x0069da90
void FUN_0069da90(struct task *param_1)
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Adv01C[local_8][ClipLevel];
	gClipSky = pClipSky_Adv01C[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Adv01C[local_8][ClipLevel];
	gSkyScale = pScale_Adv01C[local_8][ClipLevel];
}

// FUNCTION: SADX 0x0069db40
void FUN_0069db40(void)
{
	int var1;

	for (var1 = 0; var1 < 8; var1++)
	{
		if (TaskPointerTable[var1] != 0)
		{
			DestroyTask((struct task *)TaskPointerTable[var1]);
			TaskPointerTable[var1] = 0;
		}
	}
}

// STUB: SADX 0x0069dbe0
void BgActInit(struct task *tp)
{
}

// FUNCTION: SADX 0x0069dc30
long LoadMapECH(unsigned short act)
{
	if (act > 5)
		return 0;
	texLoadTexturePvmFile("map_ec_h", &texlist_mapECH);
	FUN_004b6460(&texlist_mapECH, "map_ec_h");
	return 1;
}

// FUNCTION: SADX 0x0069ddd0
void DestroyMapECH(unsigned short act)
{
	FUN_004b6520((int)&texlist_mapECH);
	late_ReleaseTexture(&texlist_mapECH);
}

// STUB: SADX 0x0069dec0
void Bg_EggCarrierC(struct task *tp)
{
}
