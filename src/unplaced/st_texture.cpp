#include <windows.h>
#include "decls.h"
#include "../advertise.h"
#include <math.h>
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

struct FUN_0042b0f0_0
{
	int field_0x0;
	int field_0x4;
	struct PaletteEntry_t *field_0x8;
};

struct sSTVQPixel
{
	unsigned short field_0x0[4];

	void TwiddledToLinear(unsigned short *param_1, unsigned long param_2)
	{
		param_1[0] = field_0x0[0];
		param_1[1] = field_0x0[2];
		param_1 += param_2;
		param_1[0] = field_0x0[1];
		param_1[1] = field_0x0[3];
	}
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

// GLOBAL: SADX 0x01c6e660
static const struct FUN_0042ace0_0 DAT_01c6e660[3] = { { 16, 0x80 }, { 32, 0x100 }, { 64, 0x400 } };

// GLOBAL: SADX 0x01c6e680
static const struct FUN_0042ace0_0 DAT_01c6e680[2] = { { 16, 0x80 }, { 32, 0x200 } };

// GLOBAL: SADX 0x01c6e6a0
static const unsigned long DAT_01c6e6a0[9] = { 0, 0x900, 0xb00, 0x100, 0xd00, 0x300, 0x1000, 0x500, 0x700 };

// GLOBAL: SADX 0x01c6e6e0
static const unsigned long DAT_01c6e6e0[7] = { 0, 0x200, 0x400, 0x1100, 0x600, 0x800, 0x1200 };

// GLOBAL: SADX 0x01c77540
static FUN_0042aaa0_0 *DAT_01c77540[9] = { 0, _stRectangle, 0, _stTwiddledToLinear, 0, _stExpandVectorQuantizationLinear, _stExpandSmallVectorQuantizationLinear, _stTwiddledToLinear4bpp, _stTwiddledToLinear };

// GLOBAL: SADX 0x01c77580
static FUN_0042aaa0_0 *DAT_01c77580[7] = { 0, _stTwiddledToLinearMM, _stExpandVectorQuantizationMMLinear, _stExpandSmallVectorQuantizationMMLinear, (FUN_0042aaa0_0 *)FUN_007d21b0, _stTwiddledToLinearMM, _stTwiddledToLinearMMDMA };

// GLOBAL: SADX 0x01c775a0
static FUN_0042aaa0_0 *DAT_01c775a0[9] = { 0, (FUN_0042aaa0_0 *)FUN_007d21b0, 0, _stTwiddledToLinearBump, 0, (FUN_0042aaa0_0 *)FUN_007d21b0, (FUN_0042aaa0_0 *)FUN_007d21b0, 0, 0 };

// GLOBAL: SADX 0x05ada220
static FUN_0042aaa0_0 *DAT_05ada220[7];

// GLOBAL: SADX 0x05ad9a90
static int DAT_05ad9a90;

// GLOBAL: SADX 0x05ad9680
static Magic::RenderCore::Texture *DAT_05ad9680[260];

// GLOBAL: SADX 0x05ab42fc
Magic::Base::CriticalSection g_lockSurfaceCS;

// GLOBAL: SADX 0x05ab42bc
Magic::RenderCore::LockedSurface g_lockSurface;

// GLOBAL: SADX 0x01c6e560
static const int DAT_01c6e560[4] = { 1, 0, 1, 0 };

// FUNCTION: SADX 0x00429e30
void stResetTexture(void)
{
	g_pSOCRender->SetTexture(0, NULL);
	if (_st_texture_last_globalindex_ != -1)
	{
		_st_texture_last_globalindex_ = -1;
		_st_texture_cache_ = NULL;
	}
}

// FUNCTION: SADX 0x00429f10
static void FUN_00429f10(int param_1)
{
	int var1;
	int *var2;

	if (param_1 != -1)
	{
		var2 = _st_texture_palette_;
		for (var1 = 0; var1 != 128; var1++)
		{
			if (var2[0] == param_1)
			{
				g_pSOCRender->SetCurrentTexturePalette(var2[1]);
				g_pSOCRender->SetPaletteEnable(1);
				_st_texture_last_bankid_ = param_1;
				return;
			}
			var2 += 3;
		}
	}
	else
	{
		g_pSOCRender->SetPaletteEnable(0);
	}
}

// PLACEHOLDER: UNKNOWN_TWIDDLE_INLINE: likely an inline function, since ten functions hold the same loop that turns two coordinates into the place in a twiddled texture.
static __inline unsigned long UNKNOWN_TWIDDLE_INLINE(unsigned long param_1, unsigned long param_2, unsigned long param_3)
{
	unsigned long var1 = (param_3 >> 1) * (param_3 >> 1);
	unsigned long var2 = 0;
	for (unsigned long var3 = param_3 >> 1; var3 != 0; var3 >>= 1, var1 >>= 2)
	{
		unsigned long var4 = 0;
		if ((param_1 & var3) != 0)
		{
			var4 = 2;
		}
		if ((param_2 & var3) != 0)
		{
			var4++;
		}
		var2 += var4 * var1;
	}
	return var2;
}

// PLACEHOLDER: UNKNOWN_FIND_SIZE_INLINE: likely an inline function, since both callers hold the same search with its own not-found result.
static __inline const struct FUN_0042ace0_0 *UNKNOWN_FIND_SIZE_INLINE(const struct FUN_0042ace0_0 *param_1, unsigned long param_2, unsigned long param_3)
{
	for (unsigned long i = 0; i != param_2; i++, param_1++)
	{
		if (param_1->field_0x0 == param_3)
		{
			return param_1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x00429f70
void _stTwiddledToLinear(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	unsigned long var1 = 0;
	for (unsigned long var2 = 0; var2 != param_3; var2++)
	{
		for (unsigned long var3 = 0; var3 != param_3; var3++)
		{
			void *var4 = (char *)param_1 + var1;
			memcpy(var4, (char *)param_2 + UNKNOWN_TWIDDLE_INLINE(var3, var2, param_3) * param_5, param_5);
			var1 += param_5;
		}
	}
}

// FUNCTION: SADX 0x0042a020
void _stTwiddledToLinearMM(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	char *var5 = (char *)param_2 + 2;
	const struct FUN_0042ace0_0 *var7 = DAT_01c6e600;
	for (unsigned long var9 = 0; var9 != param_5; var9++, var7++)
	{
		unsigned long var8 = var7->field_0x0 * var7->field_0x0 * param_4;
		if (var8 == 0)
		{
			var8 = 1;
		}
		var5 += var8;
	}
	unsigned long var6 = DAT_01c6e600[param_5].field_0x0;
	unsigned long var1 = 0;
	for (unsigned long var2 = 0; var2 != var6; var2++)
	{
		for (unsigned long var3 = 0; var3 != var6; var3++)
		{
			void *var4 = (char *)param_1 + var1;
			memcpy(var4, var5 + UNKNOWN_TWIDDLE_INLINE(var3, var2, var6) * param_4, param_4);
			var1 += param_4;
		}
	}
}

// FUNCTION: SADX 0x0042a100
void _stTwiddledToLinearMMDMA(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	char *var5 = (char *)param_2 + 6;
	const struct FUN_0042ace0_0 *var7 = DAT_01c6e600;
	for (unsigned long var9 = 0; var9 != param_5; var9++, var7++)
	{
		unsigned long var8 = var7->field_0x0 * var7->field_0x0 * param_4;
		if (var8 == 0)
		{
			var8 = 1;
		}
		var5 += var8;
	}
	unsigned long var6 = DAT_01c6e600[param_5].field_0x0;
	unsigned long var1 = 0;
	for (unsigned long var2 = 0; var2 != var6; var2++)
	{
		for (unsigned long var3 = 0; var3 != var6; var3++)
		{
			void *var4 = (char *)param_1 + var1;
			memcpy(var4, var5 + UNKNOWN_TWIDDLE_INLINE(var3, var2, var6) * param_4, param_4);
			var1 += param_4;
		}
	}
}

// FUNCTION: SADX 0x0042a1e0
void _stExpandVectorQuantizationLinear(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	unsigned long var1 = 0;
	unsigned long var2 = param_3 >> 1;
	unsigned char *var6 = (unsigned char *)param_2 + 0x800;
	for (unsigned long var3 = 0; var3 != var2; var3++)
	{
		for (unsigned long var4 = 0; var4 != var2; var4++)
		{
			unsigned short *var7 = (unsigned short *)param_1 + var1;
			((struct sSTVQPixel *)param_2)[var6[UNKNOWN_TWIDDLE_INLINE(var4, var3, var2)]].TwiddledToLinear(var7, param_3);
			var1 += 2;
		}
		var1 += param_3;
	}
}

// FUNCTION: SADX 0x0042a2c0
void _stExpandVectorQuantizationMMLinear(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	unsigned char *var6 = (unsigned char *)param_2 + 0x800;
	const struct FUN_0042ace0_0 *var8 = DAT_01c6e600;
	for (unsigned long i = 0; i != param_5; i++, var8++)
	{
		unsigned long var9 = (var8->field_0x0 * var8->field_0x0) >> 2;
		if (var9 == 0)
		{
			var9 = 1;
		}
		var6 += var9;
	}
	if (DAT_01c6e600[param_5].field_0x0 > 1)
	{
		unsigned long var1 = 0;
		unsigned long var2 = DAT_01c6e600[param_5].field_0x0 >> 1;
		for (unsigned long var3 = 0; var3 != var2; var3++)
		{
			for (unsigned long var4 = 0; var4 != var2; var4++)
			{
				unsigned short *var7 = (unsigned short *)param_1 + var1;
				((struct sSTVQPixel *)param_2)[var6[UNKNOWN_TWIDDLE_INLINE(var4, var3, var2)]].TwiddledToLinear(var7, DAT_01c6e600[param_5].field_0x0);
				var1 += 2;
			}
			var1 += DAT_01c6e600[param_5].field_0x0;
		}
	}
	else
	{
		unsigned short local_c[4];
		((struct sSTVQPixel *)param_2)[*var6].TwiddledToLinear(local_c, 2);
		*(unsigned short *)param_1 = local_c[3];
	}
}

// FUNCTION: SADX 0x0042a430
void _stExpandSmallVectorQuantizationLinear(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	const struct FUN_0042ace0_0 *var5 = UNKNOWN_FIND_SIZE_INLINE(DAT_01c6e660, 3, param_3);
	if (var5 != 0)
	{
		unsigned long var1 = 0;
		unsigned long var2 = param_3 >> 1;
		unsigned char *var6 = (unsigned char *)param_2 + var5->field_0x4;
		for (unsigned long var3 = 0; var3 != var2; var3++)
		{
			for (unsigned long var4 = 0; var4 != var2; var4++)
			{
				unsigned short *var7 = (unsigned short *)param_1 + var1;
				((struct sSTVQPixel *)param_2)[var6[UNKNOWN_TWIDDLE_INLINE(var4, var3, var2)]].TwiddledToLinear(var7, param_3);
				var1 += 2;
			}
			var1 += param_3;
		}
	}
	else
	{
		FUN_00422ba0();
	}
}

// FUNCTION: SADX 0x0042a540
void _stExpandSmallVectorQuantizationMMLinear(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	const struct FUN_0042ace0_0 *var5 = UNKNOWN_FIND_SIZE_INLINE(DAT_01c6e680, 2, param_3);
	if (var5 != 0)
	{
		unsigned char *var6 = (unsigned char *)param_2 + var5->field_0x4;
		const struct FUN_0042ace0_0 *var8 = DAT_01c6e600;
		for (unsigned long i = 0; i != param_5; i++, var8++)
		{
			unsigned long var9 = (var8->field_0x0 * var8->field_0x0) >> 2;
			if (var9 == 0)
			{
				var9 = 1;
			}
			var6 += var9;
		}
		if (DAT_01c6e600[param_5].field_0x0 > 1)
		{
			unsigned long var1 = 0;
			unsigned long var2 = DAT_01c6e600[param_5].field_0x0 >> 1;
			for (unsigned long var3 = 0; var3 != var2; var3++)
			{
				for (unsigned long var4 = 0; var4 != var2; var4++)
				{
					unsigned short *var7 = (unsigned short *)param_1 + var1;
					((struct sSTVQPixel *)param_2)[var6[UNKNOWN_TWIDDLE_INLINE(var4, var3, var2)]].TwiddledToLinear(var7, DAT_01c6e600[param_5].field_0x0);
					var1 += 2;
				}
				var1 += DAT_01c6e600[param_5].field_0x0;
			}
		}
		else
		{
			unsigned short local_c[4];
			((struct sSTVQPixel *)param_2)[*var6].TwiddledToLinear(local_c, 2);
			*(unsigned short *)param_1 = local_c[3];
		}
	}
	else
	{
		FUN_00422ba0();
	}
}

// DIFF: code: the registers differ, and the game adds the source pointer to the offset in place.
// FUNCTION: SADX 0x0042a6e0
void _stTwiddledToLinear4bpp(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	unsigned long var1 = 0;
	unsigned long var6 = param_3 >> 1;
	for (unsigned long var2 = 0; var2 != var6; var2++)
	{
		for (unsigned long var3 = 0; var3 != var6; var3++)
		{
			unsigned char *var4 = (unsigned char *)param_1 + var1;
			unsigned long var5 = UNKNOWN_TWIDDLE_INLINE(var3 * 2, var2 * 2, param_3);
			var4[0] = *(unsigned short *)((unsigned char *)param_2 + (var5 >> 1)) & 0xf;
			var4[1] = (*(unsigned short *)((unsigned char *)param_2 + (var5 >> 1)) >> 8) & 0xf;
			var4[param_3] = (*(unsigned short *)((unsigned char *)param_2 + (var5 >> 1)) >> 4) & 0xf;
			var4[param_3 + 1] = (*(unsigned short *)((unsigned char *)param_2 + (var5 >> 1)) >> 12) & 0xf;
			var1 += 2;
		}
		var1 += param_3;
	}
}

// FUNCTION: SADX 0x0042a7b0
void _stRectangle(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	memcpy(param_1, param_2, param_3 * param_4 * param_5);
}

// FUNCTION: SADX 0x0042a7e0
void _stTwiddledToLinearBump(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	unsigned long var1 = 0;
	for (unsigned long var2 = 0; var2 != param_3; var2++)
	{
		for (unsigned long var3 = 0; var3 != param_3; var3++)
		{
			unsigned short *var7 = (unsigned short *)param_1 + var1;
			float local_8 = (float)sin((double)(((unsigned char *)param_2)[UNKNOWN_TWIDDLE_INLINE(var3, var2, param_3) * 2 + 1] * 1.4117647f * 0.017453292f));
			local_8 = -local_8;
			local_8 += 1.0f;
			local_8 = local_8 * 7.5f;
			if (local_8 > 15.0f)
			{
				local_8 = 15.0f;
			}
			else if (local_8 < 0.0f)
			{
				local_8 = 0.0f;
			}
			unsigned short var4 = (unsigned short)local_8;
			*var7 = (unsigned short)((((((var4 << 4) | var4) << 4) | var4) << 4) | var4);
			var1++;
		}
	}
}

// FUNCTION: SADX 0x0042a930
void _stRectangleHalf(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	param_4 >>= 1;
	param_3 >>= 1;
	for (unsigned long var1 = 0; var1 != param_4; var1++)
	{
		for (unsigned long var2 = 0; var2 != param_3; var2++)
		{
			memcpy((char *)param_1 + var1 * var2 * param_5, (char *)param_2 + var1 * var2 * 4 * param_5, param_5);
		}
	}
}

// FUNCTION: SADX 0x0042a9a0
void _stTwiddledToLinearHalf(void *param_1, void *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5)
{
	unsigned long var1 = 0;
	unsigned long var6 = param_3 >> 1;
	for (unsigned long var2 = 0; var2 != var6; var2++)
	{
		for (unsigned long var3 = 0; var3 != var6; var3++)
		{
			void *var4 = (char *)param_1 + var1;
			memcpy(var4, (char *)param_2 + UNKNOWN_TWIDDLE_INLINE(var3 * 2, var2 * 2, param_3) * param_5, param_5);
			var1 += param_5;
		}
	}
}

// FUNCTION: SADX 0x0042aa50
void FUN_0042aa50(void)
{
	for (int var1 = 0; var1 < DAT_05ad9a90; var1++)
	{
		g_pRenderDevice->BuildMipmaps(DAT_05ad9680[var1]);
	}
	DAT_05ad9a90 = 0;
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
	float var3 = (float)var1->GetWidth();
	float var4 = (float)var1->GetHeight();
	Magic::RenderCore::GRect_t rect(0.0f, 0.0f, var3, var4);
	g_lockSurfaceCS.Acquire();
	if (var1->Lock(0, &g_lockSurface, &rect, 0) == true)
	{
		void *base = g_lockSurface.GetBaseAddr();
		int var5 = UNKNOWN_TYPE_INDEX_INLINE(DAT_01c6e6a0, 9, param_5);
		if (param_4 != 0x20000000)
		{
			local_8 = DAT_01c77540[var5];
		}
		else
		{
			local_8 = DAT_01c775a0[var5];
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

// FUNCTION: SADX 0x0042ae50
void stTextureFinish(void)
{
	if (_st_texture_last_bankid_ != -1)
	{
		_st_texture_last_bankid_ = -1;
	}
	stResetTexture();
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

// FUNCTION: SADX 0x0042af50
void stReleaseTexture(struct NJS_TEXMEMLIST *param_1)
{
	if (param_1 != NULL)
	{
		if (_st_texture_last_globalindex_ == param_1->globalIndex)
		{
			stResetTexture();
		}
		FUN_004b5e70((Magic::RenderCore::Texture **)&param_1->texinfo.texsurface.pSurface);
		if (param_1->texinfo.texsurface.pSurface != NULL)
		{
			delete (Magic::RenderCore::Texture *)param_1->texinfo.texsurface.pSurface;
		}
		param_1->texinfo.texsurface.pSurface = NULL;
	}
}

// FUNCTION: SADX 0x0042afb0
int stSetTexture(struct NJS_TEXMEMLIST *param_1)
{
	unsigned long var1 = param_1->globalIndex;
	int var2 = param_1->bank;

	if (_st_texture_last_globalindex_ != var1)
	{
		if (param_1->texinfo.texsurface.pSurface != NULL)
		{
			g_pSOCRender->SetTexture(0, param_1->texinfo.texsurface.pSurface);
			_st_texture_last_globalindex_ = var1;
			_st_texture_cache_ = param_1;
		}
		FUN_00429f10(var2);
	}
	return DAT_01c6e560[(param_1->texinfo.texsurface.PixelFormat >> 27) & 3];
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

// FUNCTION: SADX 0x0042b040
void stTextureInit(void)
{
	int var1;
	int *var2;
	union NJS_COLOR *var3;

	_st_texture_flag_ = 0;
	_st_texture_last_globalindex_ = -1;
	_st_texture_last_bankid_ = -1;
	_st_texture_loadpalette_ = 0;
	var2 = _st_texture_palette_;
	for (var1 = 0; var1 != 128; var1++)
	{
		var2[1] = var1;
		var2[0] = -1;
		var2[2] = 0;
		var2 += 3;
	}
	var3 = _st_texture_palette_color_;
	for (var1 = 0; var1 != 2048; var1++)
	{
		var3->argb.a = 0;
		var3->argb.r = 0;
		var3->argb.g = 0;
		var3->argb.b = 0;
		var3++;
	}
}

// FUNCTION: SADX 0x0042b090
int stSetTexture(unsigned long param_1)
{
	return stSetTexture((struct NJS_TEXMEMLIST *)_nj_current_texlist->textures[param_1].texaddr);
}

// PLACEHOLDER: UNKNOWN_FIND_PALETTE_INLINE: likely an inline function, since the search has its own not-found result.
static __inline struct FUN_0042b0f0_0 *UNKNOWN_FIND_PALETTE_INLINE(long param_1)
{
	struct FUN_0042b0f0_0 *var1;
	int var2;

	var1 = (struct FUN_0042b0f0_0 *)_st_texture_palette_;
	for (var2 = 0; var2 != 128; var2++, var1++)
	{
		if (var1->field_0x0 == param_1)
		{
			return var1;
		}
	}
	return NULL;
}

// PLACEHOLDER: UNKNOWN_PALETTE_ENTRY_INLINE: likely an inline function, since a free entry and a found one leave through the same test.
static __inline struct FUN_0042b0f0_0 *UNKNOWN_PALETTE_ENTRY_INLINE(long param_1)
{
	struct FUN_0042b0f0_0 *var1;
	int var2;

	var1 = UNKNOWN_FIND_PALETTE_INLINE(param_1);
	if (var1 == NULL)
	{
		var1 = (struct FUN_0042b0f0_0 *)_st_texture_palette_;
		for (var2 = 0; var2 != 128; var2++, var1++)
		{
			if (var1->field_0x0 == -1)
			{
				var1->field_0x0 = param_1;
				return var1;
			}
		}
		return NULL;
	}
	return var1;
}

// FUNCTION: SADX 0x0042b0f0
void stSetPaletteData(long param_1, long param_2, unsigned long param_3, void *param_4)
{
	struct PaletteEntry_t *var1;
	struct PaletteEntry_t *var2;
	struct FUN_0042b0f0_0 *var4;
	unsigned short *var5;
	int var3;
	long var7;

	var5 = (unsigned short *)param_4;
	var7 = param_1 * 16;
	var1 = (struct PaletteEntry_t *)&_st_texture_palette_color_[var7];
	var2 = (struct PaletteEntry_t *)&_st_texture_palette_color_[var7];
	if (param_2 != 0)
	{
		for (var3 = param_2; var3 != 0; var3--)
		{
			switch (param_3)
			{
			case 0:
				var2->peFlags = ((*var5 >> 15) & 1) * 255;
				var2->peRed = (unsigned char)(((*var5 >> 10) & 0x1f) * 7.96875);
				var2->peGreen = (unsigned char)(((*var5 >> 5) & 0x1f) * 7.96875);
				var2->peBlue = (unsigned char)((*var5 & 0x1f) * 7.96875);
				break;
			case 1:
				var2->peFlags = 255;
				var2->peRed = (unsigned char)((*var5 >> 11) * 7.96875);
				var2->peGreen = (unsigned char)(((*var5 >> 5) & 0x3f) * 3.984375);
				var2->peBlue = (unsigned char)((*var5 & 0x1f) * 7.96875);
				break;
			case 2:
				var2->peFlags = ((*var5 >> 12) & 0xf) * 17;
				var2->peRed = ((*var5 >> 8) & 0xf) * 17;
				var2->peGreen = ((*var5 >> 4) & 0xf) * 17;
				var2->peBlue = (*var5 & 0xf) * 17;
				break;
			case 6:
				var2->peFlags = ((unsigned char *)var5)[3];
				var2->peRed = ((unsigned char *)var5)[2];
				var2->peGreen = ((unsigned char *)var5)[1];
				var2->peBlue = ((unsigned char *)var5)[0];
				break;
			}
			if (param_3 == 6)
			{
				var5 += 2;
			}
			else
			{
				var5++;
			}
			var2++;
		}
	}
	var4 = UNKNOWN_PALETTE_ENTRY_INLINE(param_1);
	if (var4 != NULL)
	{
		if (var4->field_0x8 == NULL)
		{
			var4->field_0x8 = var1;
		}
		g_pSOCRender->SetPaletteEntries(var4->field_0x4, var4->field_0x8, param_2);
	}
	else
	{
		FUN_00422ba0();
	}
}
