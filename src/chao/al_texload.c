#include "decls.h"
extern struct LOADED_TEX_INFO TexEntry[4][256];

// STUB: SADX 0x00442460
void AL_LoadTex(char *filename, struct NJS_TEXLIST *pTexlist, unsigned short lev)
{
}

// FUNCTION: SADX 0x004424c0
void AL_ReleaseTex(unsigned short lev)
{
	struct LOADED_TEX_INFO *var1;
	struct LOADED_TEX_INFO *var2;

	var1 = TexEntry[lev];
	var2 = TexEntry[lev + 1];
	while (var1->pTexlist != NULL && var1 < var2)
	{
		late_ReleaseTexture(var1->pTexlist);
		___OutputDebugString("Release TEXLIST_%s\n", var1->filename);
		var1->pTexlist = NULL;
		var1->filename = NULL;
		var1++;
	}
}

// FUNCTION: SADX 0x00442520
void FUN_00442520()
{
	int var1;
	for (var1 = 0; var1 < 4; var1++)
		AL_ReleaseTex((unsigned short)var1);
}

// FUNCTION: SADX 0x00442540
void AL_InitTexLoad()
{
	int var1;
	int var2;

	for (var1 = 0; var1 < 4; var1++)
	{
		for (var2 = 0; var2 < 256; var2++)
		{
			TexEntry[var1][var2].pTexlist = NULL;
			TexEntry[var1][var2].filename = NULL;
		}
	}
}
