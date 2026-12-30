#include <windows.h>
#include "decls.h"
#include "../advertise.h"
#include <string.h>

typedef void FUN_0042aaa0_0(void *, void *, unsigned long, unsigned long, unsigned long);

struct FUN_0042ae90_0
{
	unsigned long field_0x0;
	int field_0x4;
	unsigned long field_0x8;
};
struct FUN_0042ace0_0
{
	unsigned long field_0x0;
	unsigned long field_0x4;
};

// GLOBAL: SADX 0x01c6e500
static const struct FUN_0042ae90_0 DAT_01c6e500[7] = {
	{ 0x00000000, 6, 2 },
	{ 0x08000000, 4, 2 },
	{ 0x10000000, 7, 2 },
	{ 0x18000000, 0, 0 },
	{ 0x20000000, 4, 2 },
	{ 0x28000000, 8, 1 },
	{ 0x30000000, 8, 1 }
};

// GLOBAL: SADX 0x01c6e580
static const struct FUN_0042ace0_0 DAT_01c6e580[16] = {
	{ 0x0100, 0 }, { 0x0200, 1 }, { 0x0300, 0 }, { 0x0400, 1 },
	{ 0x0500, 0 }, { 0x0600, 1 }, { 0x0700, 0 }, { 0x0800, 1 },
	{ 0x0900, 0 }, { 0x0b00, 0 }, { 0x0d00, 0 }, { 0x0e00, 0 },
	{ 0x0f00, 1 }, { 0x1000, 0 }, { 0x1100, 1 }, { 0x1200, 1 }
};

// GLOBAL: SADX 0x01c6e600
static const struct FUN_0042ace0_0 DAT_01c6e600[11] = {
	{ 1, 1 }, { 2, 2 }, { 4, 3 }, { 8, 4 },
	{ 16, 5 }, { 32, 6 }, { 64, 7 }, { 128, 8 },
	{ 256, 9 }, { 512, 10 }, { 1024, 11 }
};

// GLOBAL: SADX 0x01c6e6a0
static const unsigned long DAT_01c6e6a0[9] = { 0, 0x900, 0xb00, 0x100, 0xd00, 0x300, 0x1000, 0x500, 0x700 };

// GLOBAL: SADX 0x01c6e6e0
static const unsigned long DAT_01c6e6e0[7] = { 0, 0x200, 0x400, 0x1100, 0x600, 0x800, 0x1200 };

// GLOBAL: SADX 0x01c77540
static FUN_0042aaa0_0 *DAT_01c77540[9] = { 0, FUN_0042a7b0, 0, FUN_00429f70, 0, _stExpandVectorQuantizationLinear, _stExpandSmallVectorQuantizationLinear, _stTwiddledToLinear4bpp, FUN_00429f70 };

// GLOBAL: SADX 0x01c77580
static FUN_0042aaa0_0 *DAT_01c77580[7] = { 0, FUN_0042a020, _stExpandVectorQuantizationMMLinear, _stExpandSmallVectorQuantizationMMLinear, (FUN_0042aaa0_0 *)FUN_007d21b0, FUN_0042a020, FUN_0042a100 };

// GLOBAL: SADX 0x01c775a0
static FUN_0042aaa0_0 *DAT_01c775a0[9] = { 0, (FUN_0042aaa0_0 *)FUN_007d21b0, 0, _stRectangle, 0, (FUN_0042aaa0_0 *)FUN_007d21b0, (FUN_0042aaa0_0 *)FUN_007d21b0, 0, 0 };

// GLOBAL: SADX 0x05ada220
static FUN_0042aaa0_0 *DAT_05ada220[7];

// GLOBAL: SADX 0x05ab42fc
Magic::Base::CriticalSection g_lockSurfaceCS;

// GLOBAL: SADX 0x05ab42bc
Magic::RenderCore::LockedSurface g_lockSurface;

// STUB: SADX 0x00429f70
void FUN_00429f70(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042a020
void FUN_0042a020(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042a100
void FUN_0042a100(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042a1e0
void _stExpandVectorQuantizationLinear(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042a2c0
void _stExpandVectorQuantizationMMLinear(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042a430
void _stExpandSmallVectorQuantizationLinear(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042a540
void _stExpandSmallVectorQuantizationMMLinear(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042a6e0
void _stTwiddledToLinear4bpp(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// FUNCTION: SADX 0x0042a7b0
void FUN_0042a7b0(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	memcpy(param_1, param_2, param_3 * param_4 * param_5);
}

// STUB: SADX 0x0042a7e0
void _stRectangle(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042a930
void _stRectangleHalf(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042a9a0
void _stTwiddledToLinearHalf(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
}

// STUB: SADX 0x0042aa50
void FUN_0042aa50(void)
{
}

// PLACEHOLDER: UNKNOWN_TYPE_INDEX_INLINE: likely an inline function, since both callers hold the same search with its own not-found result.
static __inline int UNKNOWN_TYPE_INDEX_INLINE(const unsigned long *param_1, int param_2, unsigned long param_3)
{
	for (int i = 0; i != param_2; i++, param_1++)
	{
		if (*param_1 == param_3)
		{
			return i;
		}
	}
	return 0;
}

// PLACEHOLDER: UNKNOWN_LEVEL_COUNT_INLINE: likely an inline function, since the search has its own not-found result.
static __inline unsigned long UNKNOWN_LEVEL_COUNT_INLINE(unsigned long param_1)
{
	const struct FUN_0042ace0_0 *var1 = DAT_01c6e600;
	for (int i = 11; i != 0; i--, var1++)
	{
		if (var1->field_0x0 == param_1)
		{
			return var1->field_0x4;
		}
	}
	return 0;
}

// PLACEHOLDER: UNKNOWN_IS_MIPMAP_INLINE: likely an inline function, since the search has its own not-found result.
static __inline unsigned long UNKNOWN_IS_MIPMAP_INLINE(unsigned long param_1)
{
	const struct FUN_0042ace0_0 *var1 = DAT_01c6e580;
	for (int i = 0; i != 16; i++, var1++)
	{
		if (var1->field_0x0 == param_1)
		{
			return var1->field_0x4;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0042aaa0
static Magic::RenderCore::Texture *FUN_0042aaa0(struct NJS_TEXMEMLIST *param_1, void *param_2, int param_3, unsigned long param_4, unsigned long param_5, unsigned long param_6)
{
	Magic::RenderCore::Texture *var1 = (Magic::RenderCore::Texture *)param_1->texinfo.texsurface.pSurface;
	Magic::RenderCore::Texture *var2 = 0;
	FUN_0042aaa0_0 *local_8;
	if (var1 == 0)
	{
		var1 = new Magic::RenderCore::Texture;
		if (!var1->Create(1, param_1->texinfo.texsurface.nWidth, param_1->texinfo.texsurface.nHeight, 0, param_3, 0, 1, 0))
		{
			FUN_00422ba0();
		}
	}
	if (param_3 == 0xf)
	{
		var2 = var1;
		var1 = new Magic::RenderCore::Texture;
		if (!var1->Create(1, param_1->texinfo.texsurface.nWidth, param_1->texinfo.texsurface.nHeight, 0, 6, 0, 1, 0))
		{
			FUN_00422ba0();
		}
	}
	else if (param_3 == 0x10)
	{
		var2 = var1;
		var1 = new Magic::RenderCore::Texture;
		if (!var1->Create(1, param_1->texinfo.texsurface.nWidth, param_1->texinfo.texsurface.nHeight, 0, 7, 0, 1, 0))
		{
			FUN_00422ba0();
		}
	}
	float w = (float)var1->GetWidth();
	float h = (float)var1->GetHeight();
	Magic::RenderCore::GRect_t rect(0.0f, 0.0f, w, h);
	g_lockSurfaceCS.Acquire();
	if (var1->Lock(0, &g_lockSurface, &rect, 0) == true)
	{
		void *base = g_lockSurface.GetBaseAddr();
		int i = UNKNOWN_TYPE_INDEX_INLINE(DAT_01c6e6a0, 9, param_5);
		if (param_4 != 0x20000000)
		{
			local_8 = DAT_01c77540[i];
		}
		else
		{
			local_8 = DAT_01c775a0[i];
		}
		if (local_8 == 0)
		{
			FUN_00422ba0();
		}
		local_8(base, param_2, param_1->texinfo.texsurface.nWidth, param_1->texinfo.texsurface.nHeight, param_6);
		var1->Unlock();
	}
	else
	{
		FUN_00422ba0();
	}
	g_lockSurfaceCS.Release();
	if (var2 != 0)
	{
		if (!var2->CopyFromTexture(var1))
		{
			FUN_00422ba0();
		}
		if (var1 != 0)
		{
			delete var1;
		}
		var1 = var2;
	}
	if (!g_bNotBuildMipMap)
	{
		g_pRenderDevice->BuildMipmaps(var1);
	}
	return var1;
}

// FUNCTION: SADX 0x0042ace0
static Magic::RenderCore::Texture *FUN_0042ace0(struct NJS_TEXMEMLIST *param_1, void *param_2, int param_3, unsigned long param_4, unsigned long param_5, unsigned long param_6)
{
	Magic::RenderCore::Texture *var1 = (Magic::RenderCore::Texture *)param_1->texinfo.texsurface.pSurface;
	FUN_0042aaa0_0 *local_8;
	if (var1 == 0)
	{
		var1 = new Magic::RenderCore::Texture;
		if (!var1->Create(1, param_1->texinfo.texsurface.nWidth, param_1->texinfo.texsurface.nHeight, 0, param_3, 0, 1, 0))
		{
			FUN_00422ba0();
		}
	}
	unsigned long var2 = param_1->texinfo.texsurface.nWidth;
	int var3 = UNKNOWN_TYPE_INDEX_INLINE(DAT_01c6e6e0, 7, param_5);
	unsigned long var4 = UNKNOWN_LEVEL_COUNT_INLINE(var2);
	if (param_4 != 0x20000000)
	{
		local_8 = DAT_01c77580[var3];
	}
	else
	{
		local_8 = DAT_05ada220[var3];
	}
	if (local_8 == 0)
	{
		FUN_00422ba0();
	}
	for (unsigned long var5 = 1; var5 <= var4; var5++)
	{
		g_lockSurfaceCS.Acquire();
		if (var1->Lock(var5 - 1, &g_lockSurface, 0, 0) == true)
		{
			void *var6 = g_lockSurface.GetBaseAddr();
			local_8(var6, param_2, param_1->texinfo.texsurface.nWidth, param_6, var4 - var5);
			var1->Unlock();
		}
		else
		{
			FUN_00422ba0();
		}
		g_lockSurfaceCS.Release();
	}
	return var1;
}

// FUNCTION: SADX 0x0042ae90
void stLoadTexture(struct NJS_TEXMEMLIST *param_1, void *param_2)
{
	if (param_1 == 0)
	{
		FUN_00422ba0();
		return;
	}
	unsigned long var1 = (param_1->texinfo.texsurface.Type >> 16) & 0xff00;
	unsigned long var2 = var1 & 0xff00;
	const struct FUN_0042ae90_0 *var3 = DAT_01c6e500;
	for (unsigned int var6 = 0; var6 < 7; var6++, var3++)
	{
		if (param_1->texinfo.texsurface.PixelFormat == var3->field_0x0)
		{
			int var4 = var3->field_0x4;
			unsigned long var5 = var3->field_0x8;
			if (var4 != 0)
			{
				Magic::RenderCore::Texture *var6;
				if (UNKNOWN_IS_MIPMAP_INLINE(var2) == 0)
				{
					var6 = FUN_0042aaa0(param_1, param_2, var4, param_1->texinfo.texsurface.PixelFormat, var1, var5);
				}
				else
				{
					var6 = FUN_0042ace0(param_1, param_2, var4, param_1->texinfo.texsurface.PixelFormat, var1, var5);
				}
				param_1->texinfo.texsurface.pSurface = (Uint32 *)var6;
				param_1->texinfo.texsurface.TextureSize = param_1->texinfo.texsurface.nHeight * param_1->texinfo.texsurface.nWidth * var5;
			}
			return;
		}
	}
}

// FUNCTION: SADX 0x0042b010
void stSetPaletteBank(long param_1)
{
	int var1;
	int *var2;
	var2 = &_st_texture_palette_[0];
	var1 = 0;
	do
	{
		if (*var2 == param_1)
		{
			_st_texture_loadpalette_ = var2[2];
			return;
		}
		var1++;
		var2 += 3;
	} while (var1 != 0x80);
}

// STUB: SADX 0x0042b040
void stTextureInit(void)
{
}
