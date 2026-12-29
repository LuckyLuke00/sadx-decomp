#include "decls.h"
void FUN_0044d460(unsigned short *param_1);
void WcConvFromCStr(unsigned short *wstr, const char *cstr, long ja);
long AlMsgFontCreateWStr_Thread(struct SAlMsgFontStr *self, const unsigned short *wstr, int sx);
extern unsigned long gColorTable[16];
extern struct SCache gCacheTable[210];
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
extern unsigned long *gTexMem;
extern struct NJS_TEXNAME DAT_05b31040;
extern struct NJS_TEXLIST gTexlist;
extern int gRefCount;
void FPpInit();

// GLOBAL: SADX 0x05b2cab8
static struct NJS_TEXINFO gTexinfo;

// FUNCTION: SADX 0x0044caf0
void FUN_0044caf0()
{
	unsigned long *var1;

	var1 = (unsigned long *)syCalloc(0x40000, 1);
	gTexMem = var1;
	njSetTextureInfo(&gTexinfo, (Uint16 *)var1, 0x902, 0x200, 0x100);
	njSetTextureName(&DAT_05b31040, &gTexinfo, 0x30d36, 0x40800000);
	gTexlist.textures = &DAT_05b31040;
	gTexlist.nbTexture = 1;
	njLoadTexture(&gTexlist);
}

// FUNCTION: SADX 0x0044cb60
void FUN_0044cb60()
{
	if (DAT_05b31040.texaddr != 0)
	{
		late_ReleaseTexture(&gTexlist);
	}
	syFree(gTexMem);
}

// FUNCTION: SADX 0x0044cb90
void FUN_0044cb90()
{
	___njSetTexture(&gTexlist);
	njSetQuadTexture(0, -1);
}

// FUNCTION: SADX 0x0044ce30
void FUN_0044ce30()
{
	memset(gCacheTable, 0, sizeof(gCacheTable));
}

// STUB: SADX 0x0044cf90
int FUN_0044cf90(short param_1)
{
	return (int)0;
}

// FUNCTION: SADX 0x0044d070
int FUN_0044d070(int param_1)
{
	return gColorTable[param_1];
}

// FUNCTION: SADX 0x0044d080
void AlMsgFontColorSet(int id, unsigned long color)
{
	gColorTable[id] = (int)color;
}

// FUNCTION: SADX 0x0044d090
void FUN_0044d090(void)
{
	njQuadTextureStart(1);
	FUN_00422560(7);
	njSetZUpdateMode(0);
}

// FUNCTION: SADX 0x0044d0b0
void FUN_0044d0b0()
{
	FUN_00422560(1);
	njSetZUpdateMode(1);
	njQuadTextureEnd();
}

#pragma optimize("", off)
// STUB: SADX 0x0044d160
void FUN_0044d160()
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x0044d620
long AlMsgFontCreateCStr(struct SAlMsgFontStr *self, const char *cstr, long ja, int sx)
{
	unsigned short wstr[768];

	WcConvFromCStr(wstr, cstr, ja);
	FUN_0044d460(wstr);
	return AlMsgFontCreateWStr_Thread(self, wstr, sx);
}

// FUNCTION: SADX 0x0044daf0
void AlMsgFontInit()
{
	int var1 = gRefCount;
	gRefCount = gRefCount + 1;
	if (var1 == 0)
	{
		FPpInit();
		FUN_0044caf0();
		FUN_0044ce30();
		FUN_0044d160();
	}
}
