#include "decls.h"
#include <string.h>
extern struct NJS_TEXLIST DAT_01c76eb0;
extern Uint16 DAT_01c6eeb0[];

// GLOBAL: SADX 0x05ada068
static char *DAT_05ada068;

// GLOBAL: SADX 0x05ada06c
static struct GJS_PRINTBUF *DAT_05ada06c;

// GLOBAL: SADX 0x05ada070
static Uint32 DAT_05ada070;

// GLOBAL: SADX 0x05ada074
static Uint32 DAT_05ada074;

// GLOBAL: SADX 0x05ada078
static struct NJS_TEXMEMLIST DAT_05ada078;

// GLOBAL: SADX 0x05ada0bc
static Uint32 DAT_05ada0bc;

// GLOBAL: SADX 0x05ada0c0
static struct NJS_TEXNAME DAT_05ada0c0;

// GLOBAL: SADX 0x05ada0cc
static int DAT_05ada0cc;

// GLOBAL: SADX 0x05ada0d0
static Uint32 DAT_05ada0d0;

// FUNCTION: SADX 0x004315a0
void gjPrint(struct GJS_PRINTBUF const *param_1)
{
	Uint32 var1;
	struct GJS_PRINTBUF *var2;

	if (param_1 != NULL && param_1->field_0xc != NULL)
	{
		var1 = strlen(param_1->field_0xc);
		if (DAT_05ada0d0 < DAT_05ada070 && var1 < DAT_05ada074 - DAT_05ada0bc)
		{
			var2 = &DAT_05ada06c[DAT_05ada0d0];
			var2->field_0x0 = param_1->field_0x0;
			var2->field_0x2 = param_1->field_0x2;
			var2->field_0x4 = param_1->field_0x4;
			var2->field_0x8 = param_1->field_0x8;
			var2->field_0xc = &DAT_05ada068[DAT_05ada0bc];
			strcpy((char *)var2->field_0xc, param_1->field_0xc);
			DAT_05ada0d0++;
			DAT_05ada0bc += var1 + 1;
		}
	}
}

// FUNCTION: SADX 0x00431640
void FUN_00431640(void)
{
	DAT_05ada078.globalIndex = -2;
	DAT_05ada078.bank = -1;
	DAT_05ada078.texaddr = 0;
	DAT_05ada078.count = 0;
	njSetTextureInfo(&DAT_05ada078.texinfo, DAT_01c6eeb0, 0x100, 128, 128);
	njSetTextureName(&DAT_05ada0c0, &DAT_05ada078.texinfo, -2, 0x40800000);
	if (DAT_05ada078.count == 0)
	{
		DAT_05ada078.texinfo.texsurface.pSurface = NULL;
		DAT_05ada078.texinfo.texsurface.PixelFormat = 0;
		stLoadTexture(&DAT_05ada078, DAT_05ada078.texinfo.texaddr);
	}
	DAT_05ada078.count++;
	DAT_05ada0c0.texaddr = (Uint32)&DAT_05ada078;
}

// FUNCTION: SADX 0x004316f0
void gjPrintInit(void *param_1, unsigned long param_2, unsigned long param_3)
{
	DAT_05ada06c = (struct GJS_PRINTBUF *)param_1;
	DAT_05ada068 = (char *)(DAT_05ada06c + param_2);
	DAT_05ada070 = param_2;
	DAT_05ada074 = param_3;
	DAT_05ada0d0 = 0;
	DAT_05ada0bc = 0;
	DAT_05ada0cc = 0;
	FUN_00431640();
}

// FUNCTION: SADX 0x00431730
void gjPrintExit(void)
{
	njReleaseTexture(&DAT_01c76eb0);
}

// DIFF: code: the text position and the character count lie in each other's registers.
// FUNCTION: SADX 0x00431740
void gjPrintFlush(int param_1)
{
	NJS_QUAD_TEXTURE var1;
	Uint32 var2;
	struct GJS_PRINTBUF *var3;
	const Uint8 *var4;
	int var5;
	Sint16 var6;
	Sint16 var7;
	Sint16 var8;
	float var9;
	float var10;

	if (param_1 == 1)
	{
		njFogDisable();
		njSetTexture(&DAT_01c76eb0);
		njQuadTextureStart(1);
		var3 = DAT_05ada06c;
		for (var2 = DAT_05ada0d0; var2 != 0; var2--, var3++)
		{
			njSetQuadTexture(0, var3->field_0x8);
			var4 = (const Uint8 *)var3->field_0xc;
			var5 = strlen((const char *)var4);
			var6 = var3->field_0x0;
			var7 = var3->field_0x2;
			var8 = var3->field_0x4;
			while (var5--)
			{
				var9 = (*var4 & 0xf) * 0.0625 + 0.0009765625;
				var10 = (*var4 >> 4) * 0.0625 + 0.0009765625;
				var1.x1 = var6;
				var1.y1 = var7;
				var1.x2 = (float)var6 + (float)var8;
				var1.y2 = (float)var7 + (float)var8;
				var1.u1 = var9;
				var1.v1 = var10;
				var1.u2 = var9 + 0.0625 - 0.0009765625;
				var1.v2 = var10 + 0.0625 - 0.0009765625;
				njDrawQuadTexture(&var1, 1.0f);
				var6 += var8;
				var4++;
			}
		}
		njQuadTextureEnd();
		njFogEnable();
	}
	DAT_05ada0d0 = 0;
	DAT_05ada0bc = 0;
}
