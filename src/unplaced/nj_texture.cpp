#include "decls.h"
#include "../advertise.h"
#include <string.h>

// FUNCTION: SADX 0x00423140
void njInitTextureBuffer(signed char *param_1, unsigned long param_2)
{
	_nj_texture_buffer_st = param_1;
	_nj_texture_buffer_max_size = param_2 & 0xfffff800;
}

// FUNCTION: SADX 0x00423160
void njSetPaletteMode(unsigned long param_1)
{
	_nj_current_texture_bank = param_1;
}

// STUB: SADX 0x00423170
void njSetPaletteData(long param_1, long param_2, void *param_3)
{
}

// FUNCTION: SADX 0x00423200
Sint32 njSetTexture(NJS_TEXLIST *param_1)
{
	_nj_current_texlist = (struct NJS_TEXLIST *)param_1;
	if (param_1 != (struct NJS_TEXLIST *)0)
	{
		_nj_texture_current_memlist_ = (int)param_1->textures->texaddr;
		stSetTexture((struct NJS_TEXMEMLIST *)_nj_texture_current_memlist_);
	}
	return 1;
}

// FUNCTION: SADX 0x00423230
Sint32 njSetTextureNum(Uint32 param_1)
{
	if (_nj_current_texlist != 0)
	{
		int var1 = *(int *)((int)_nj_current_texlist->textures + param_1 * 12 + 8);
		_nj_texture_current_memlist_ = var1;
		stSetTexture((struct NJS_TEXMEMLIST *)var1);
		return 1;
	}
	return -1;
}

// FUNCTION: SADX 0x00423270
long _njCheckFileName(char *param_1, const char *param_2, const char *param_3)
{
	char var1[8];

	strcpy(var1, param_2 + strlen(param_2) - 4);
	_strupr(var1);
	if (var1[0] == '.')
	{
		if (_stricmp(var1, param_3) != 0)
		{
			strcpy(param_1, param_2);
			strcat(param_1, param_3);
		}
		else
		{
			strcpy(param_1, param_2);
		}
	}
	else
	{
		strcpy(param_1, param_2);
		strcat(param_1, param_3);
	}
	return 1;
}

// FUNCTION: SADX 0x00423360
struct NJS_TEXMEMLIST *_njSearchEmptyTexMemList(unsigned long param_1)
{
	struct NJS_TEXMEMLIST *var1;
	struct NJS_TEXMEMLIST *var2;
	unsigned long var3;

	var1 = NULL;
	var2 = _nj_texmemlist;
	for (var3 = 0; var3 < _nj_texmemsize; var3++)
	{
		if (var2->globalIndex == param_1)
		{
			var1 = var2;
			break;
		}
		var2++;
	}
	var2 = _nj_texmemlist;
	if (var1 == NULL)
	{
		for (var3 = 0; var3 < _nj_texmemsize; var3++)
		{
			if (var2->count == 0)
			{
				var1 = var2;
				break;
			}
			var2++;
		}
	}
	return var1;
}

// PLACEHOLDER: UNKNOWN_INIT_TEXSURFACE_INLINE: the init and release functions clear the same fields with the same instructions, and the compiler does it only for nested inline functions.
static __inline void UNKNOWN_INIT_TEXSURFACE_INLINE(struct NJS_TEXSURFACE *param_1)
{
	param_1->Type = 0;
	param_1->BitDepth = 0;
	param_1->PixelFormat = 0;
	param_1->nWidth = 0;
	param_1->nHeight = 0;
	param_1->TextureSize = 0;
	param_1->fSurfaceFlags = 0;
	param_1->pSurface = NULL;
	param_1->pVirtual = NULL;
	param_1->pPhysical = NULL;
}

// PLACEHOLDER: UNKNOWN_INIT_TEXINFO_INLINE: the init and release functions clear the same fields with the same instructions, and the compiler does it only for nested inline functions.
static __inline void UNKNOWN_INIT_TEXINFO_INLINE(struct NJS_TEXINFO *param_1)
{
	param_1->texaddr = NULL;
	UNKNOWN_INIT_TEXSURFACE_INLINE(&param_1->texsurface);
}

// PLACEHOLDER: UNKNOWN_INIT_TEXMEMLIST_INLINE: the init and release functions clear the same fields with the same instructions, and the compiler does it only for nested inline functions.
static __inline void UNKNOWN_INIT_TEXMEMLIST_INLINE(struct NJS_TEXMEMLIST *param_1)
{
	param_1->globalIndex = -1;
	param_1->bank = -1;
	param_1->tspparambuffer = 0;
	param_1->texparambuffer = 0;
	param_1->texaddr = 0;
	param_1->count = 0;
	param_1->dummy = 0;
	UNKNOWN_INIT_TEXINFO_INLINE(&param_1->texinfo);
}

// FUNCTION: SADX 0x004233c0
void njInitTexture(NJS_TEXMEMLIST *param_1, Uint32 param_2)
{
	Uint32 var1;

	_nj_texmemlist = param_1;
	_nj_texmemsize = param_2;
	for (var1 = 0; var1 < _nj_texmemsize; var1++, param_1++)
	{
		UNKNOWN_INIT_TEXMEMLIST_INLINE(param_1);
	}
	_nj_current_texlist = NULL;
	_nj_tex_count = 0;
	_nj_current_texture_path[0] = 0;
	_nj_loadtexreq_mode_ = 2;
	_nj_loadtexreq_i_ = 0;
	_nj_tex_err_surface.n = 0;
	_nj_tex_err_surface.globalIndex = 0;
	_nj_tex_err_surface.texerr = 0;
	_nj_tex_err_surface.gdstat = 0;
	_nj_tex_err_surface.gderr = 0;
	_nj_tex_err_surface.reserved0 = 0;
	_nj_tex_err_surface.reserved1 = 0;
	_nj_tex_err_surface.reserved2 = 0;
	_nj_texture_current_memlist_ = 0;
}

// FUNCTION: SADX 0x00423490
void njSetPaletteBankNum(Uint32 param_1, Sint32 param_2)
{
	if (_nj_current_texlist != 0)
	{
		int *var1 = (int *)_nj_current_texlist;
		int *var2 = (int *)*var1;
		int *var3 = (int *)(var2 + param_1 * 3 + 2);
		int *var4 = (int *)*var3;
		*(long *)(var4 + 1) = param_2;
	}
}

// FUNCTION: SADX 0x004234c0
Sint32 njLoadPaletteFile(const char *param_1, NJS_TEXPALETTE *param_2)
{
	char var1[256];
	int var2;

	var2 = param_1 != 0;
	var2 = var2 & (param_2 != 0);
	if (var2)
	{
		_njCheckFileName(var1, param_1, ".pvp");
		Sint8 *var3 = njOpenBinary(var1);
		param_2->mode = *(unsigned short *)(var3 + 8);
		param_2->bank = *(short *)(var3 + 10);
		param_2->offset = *(short *)(var3 + 12);
		if ((param_2->mode & 6) == 6)
		{
			param_2->count = *(short *)(var3 + 14) * 4;
			memcpy(param_2->palette, var3 + 16, *(unsigned short *)(var3 + 14) * 4);
		}
		else
		{
			param_2->count = *(short *)(var3 + 14) * 2;
			memcpy(param_2->palette, var3 + 16, *(unsigned short *)(var3 + 14) * 2);
		}
		njCloseBinary(var3);
		return 1;
	}
	return -1;
}

// FUNCTION: SADX 0x004235b0
struct NJS_TEXMEMLIST *_njLoadTextureTextureMemory(struct NJS_TEXINFO *param_1, unsigned long param_2)
{
	struct NJS_TEXMEMLIST var1;
	struct NJS_TEXMEMLIST *var2;
	void *var3;
	int var4;

	var1.globalIndex = param_2;
	var1.bank = -1;
	var1.texaddr = 0;
	var1.count = 0;
	var1.texinfo = *param_1;
	var2 = _njSearchEmptyTexMemList(param_2);
	if (var2 != NULL)
	{
		if (var2->count == 0)
		{
			*var2 = var1;
			var3 = param_1->texaddr;
			var4 = var2->texinfo.texsurface.Type >> 16;
			var2->texinfo.texsurface.pSurface = NULL;
			switch (var4 & 0xff00)
			{
			case 0x500:
			case 0x600:
				var2->texinfo.texsurface.PixelFormat = 0x28000000;
				break;
			case 0x700:
			case 0x800:
				var2->texinfo.texsurface.PixelFormat = 0x30000000;
				break;
			default:
				switch (var4 & 0xff)
				{
				case 0:
					var2->texinfo.texsurface.PixelFormat = 0;
					break;
				case 1:
					var2->texinfo.texsurface.PixelFormat = 0x8000000;
					break;
				case 2:
					var2->texinfo.texsurface.PixelFormat = 0x10000000;
					break;
				case 3:
					var2->texinfo.texsurface.PixelFormat = 0x18000000;
					break;
				case 4:
					var2->texinfo.texsurface.PixelFormat = 0x20000000;
					break;
				}
				break;
			}
			stLoadTexture(var2, var3);
		}
		var2->count++;
	}
	return var2;
}

static void _njLoadTexturePVRTAnalize(struct NJS_TEXMEMLIST *param_1, struct sStChunkHeader *param_2)
{
	param_1->texinfo.texsurface.BitDepth = 0;
	param_1->texinfo.texsurface.Type = param_2->field_0x8 << 16;
	param_1->texinfo.texsurface.fSurfaceFlags = 0;
	switch (param_2->field_0x8 & 0xff00)
	{
	case 0x500:
	case 0x600:
		param_1->texinfo.texsurface.PixelFormat = 0x28000000;
		break;
	case 0x700:
	case 0x800:
		param_1->texinfo.texsurface.PixelFormat = 0x30000000;
		break;
	default:
		switch (param_2->field_0x8 & 0xff)
		{
		case 0:
			param_1->texinfo.texsurface.PixelFormat = 0;
			break;
		case 1:
			param_1->texinfo.texsurface.PixelFormat = 0x8000000;
			break;
		case 2:
			param_1->texinfo.texsurface.PixelFormat = 0x10000000;
			break;
		case 3:
			param_1->texinfo.texsurface.PixelFormat = 0x18000000;
			break;
		case 4:
			param_1->texinfo.texsurface.PixelFormat = 0x20000000;
			break;
		}
		break;
	}
	param_1->texinfo.texsurface.nWidth = param_2->field_0xc;
	param_1->texinfo.texsurface.nHeight = param_2->field_0xe;
	param_1->texinfo.texsurface.TextureSize = param_2->field_0x4 - 8;
	param_1->texinfo.texsurface.pSurface = (Uint32 *)&param_2[1];
	param_1->texinfo.texsurface.pVirtual = NULL;
	param_1->texinfo.texsurface.pPhysical = NULL;
}

// FUNCTION: SADX 0x004236c0
void _njLoadTextureTexMemListAnalize(struct NJS_TEXMEMLIST *param_1)
{
	TSTChunk var1(param_1->texinfo.texaddr);
	struct sStChunkHeader *var2;
	int var3;

	var2 = var1.Get();
	var3 = 1;
	while ((var2 != NULL) & (var3 != 0))
	{
		switch (var2->field_0x0)
		{
		case 0x58494247:
			param_1->globalIndex = var2->field_0x8;
			break;
		case 0x54525650:
			_njLoadTexturePVRTAnalize(param_1, var2);
			var3 = 0;
			break;
		}
		var2 = var1.Get();
	}
}

// FUNCTION: SADX 0x00423840
long njSetTextureG(unsigned long param_1)
{
	struct NJS_TEXMEMLIST * var1;
	unsigned long var2;
	unsigned long var3;

	var1 = _nj_texmemlist;
	var2 = _nj_texmemsize;
	var3 = 0;
	if (var2 != 0)
	{
		do
		{
			if ((int)var1->globalIndex == param_1)
			{
				_nj_texture_current_memlist_ = (int)var1;
				stSetTexture(var1);
				return 1;
			}
			var3++;
			var1 = (struct NJS_TEXMEMLIST *)((char *)var1 + 0x44);
		}
		while (var3 < var2);
	}
	return -1;
}

// FUNCTION: SADX 0x00423890
long njReLoadTextureNumG(unsigned long param_1, void *param_2, unsigned long param_3, unsigned long param_4)
{
	struct NJS_TEXMEMLIST *var1;
	unsigned long var2;

	var1 = _nj_texmemlist;
	var2 = 0;
	if (_nj_texmemsize != 0)
	{
		while (var2 < _nj_texmemsize)
		{
			if (var1->globalIndex == param_1)
			{
				stSetPaletteBank((long)var1->bank);
				stLoadTexture(var1, param_2);
				return 1;
			}
			var2++;
			var1 = (struct NJS_TEXMEMLIST *)((char *)var1 + 0x44);
		}
	}
	return -1;
}

// FUNCTION: SADX 0x00423920
Sint32 njReleaseTexture(NJS_TEXLIST *param_1)
{
	struct NJS_TEXMEMLIST *var1;
	struct NJS_TEXNAME *var2;
	Uint32 var3;

	if (param_1 != NULL)
	{
		if (_nj_current_texlist == param_1)
		{
			_nj_current_texlist = NULL;
			stResetTexture();
		}
		FUN_004b6520((int)param_1);
		var2 = param_1->textures;
		for (var3 = 0; var3 != param_1->nbTexture; var3++, var2++)
		{
			var1 = (struct NJS_TEXMEMLIST *)var2->texaddr;
			if (var1->count != 0)
			{
				var1->count--;
				if (var1->count == 0)
				{
					stReleaseTexture(var1);
					UNKNOWN_INIT_TEXMEMLIST_INLINE(var1);
				}
			}
		}
		return 1;
	}
	return -1;
}

// FUNCTION: SADX 0x004239f0
void njReleaseTextureAll(void)
{
	struct NJS_TEXMEMLIST *var1;
	Uint32 var2;

	var1 = _nj_texmemlist;
	for (var2 = 0; var2 != _nj_texmemsize; var2++, var1++)
	{
		if (var1->count != 0)
		{
			var1->count--;
			if (var1->count == 0)
			{
				stReleaseTexture(var1);
				UNKNOWN_INIT_TEXMEMLIST_INLINE(var1);
			}
		}
	}
}

// FUNCTION: SADX 0x00423a90
struct NJS_TEXMEMLIST *_njLoadTextureTexMemList(void *param_1, unsigned long param_2)
{
	struct NJS_TEXMEMLIST var1;
	struct NJS_TEXMEMLIST *var2;
	void *var3;

	var1.globalIndex = param_2;
	var1.bank = -1;
	var1.texaddr = 0;
	var1.count = 0;
	var1.texinfo.texaddr = param_1;
	_njLoadTextureTexMemListAnalize(&var1);
	var2 = _njSearchEmptyTexMemList(var1.globalIndex);
	if (var2 != NULL)
	{
		if (var2->count == 0)
		{
			*var2 = var1;
			var3 = var2->texinfo.texsurface.pSurface;
			var2->texinfo.texsurface.pSurface = NULL;
			stLoadTexture(var2, var3);
		}
		var2->count++;
	}
	return var2;
}

// FUNCTION: SADX 0x00423b10
void njExitTexture(void)
{
	njReleaseTextureAll();
	_nj_tex_err_surface.n = 0;
	_nj_tex_err_surface.globalIndex = 0;
	_nj_tex_err_surface.texerr = 0;
	_nj_tex_err_surface.gdstat = 0;
	_nj_tex_err_surface.gderr = 0;
	_nj_tex_err_surface.reserved0 = 0;
	_nj_tex_err_surface.reserved1 = 0;
	_nj_tex_err_surface.reserved2 = 0;
}

// FUNCTION: SADX 0x00423b40
Sint32 njLoadTexture(NJS_TEXLIST *param_1)
{
	char var1[256];
	struct NJS_TEXNAME *var2;
	Uint32 var3;
	Uint32 var4;
	unsigned long var5;
	struct NJS_TEXMEMLIST *var6;
	Sint8 *var7;
	struct NJS_TEXINFO *var8;

	if (param_1 != NULL)
	{
		var4 = param_1->nbTexture;
		var2 = param_1->textures;
		for (var3 = 0; var3 != var4; var3++)
		{
			var5 = -17;
			if ((var2->attr & 0x800000) != 0)
			{
				var5 = var2->texaddr;
			}
			stSetPaletteBank(_ne_palette_bank_[var3]);
			if ((var2->attr & 0x40000000) != 0)
			{
				var8 = (struct NJS_TEXINFO *)var2->filename;
				if ((var2->attr & 0x800000) != 0)
				{
					var6 = _njLoadTextureTextureMemory(var8, var5);
				}
				else
				{
					var6 = _njLoadTextureTexMemList(var8->texaddr, var5);
				}
			}
			else
			{
				_njCheckFileName(var1, (char *)var2->filename, ".pvr");
				var7 = njOpenBinary(var1);
				var6 = _njLoadTextureTexMemList(var7, var5);
				njCloseBinary(var7);
			}
			var2->texaddr = (Uint32)var6;
			var2++;
		}
		return 1;
	}
	return -1;
}

static unsigned long _njGetGlobalIndexFromPVMH(struct sStChunkPVMH *param_1, unsigned short param_2)
{
	int var1;

	if (param_2 < param_1->field_0xa)
	{
		if ((param_1->field_0x8 & 8) != 0)
		{
			var1 = 6;
			if ((param_1->field_0x8 & 1) != 0)
			{
				var1 = 0x22;
			}
			if ((param_1->field_0x8 & 2) != 0)
			{
				var1 += 2;
			}
			if ((param_1->field_0x8 & 4) != 0)
			{
				var1 += 2;
			}
			return *(unsigned long *)((char *)param_1 + (param_2 + 1) * var1 + 8);
		}
	}
	return -1;
}

// DIFF: code: the inlined index lookup uses other registers.
// FUNCTION: SADX 0x00423c50
Sint32 njLoadTexturePvmMemory(Uint8 *param_1, NJS_TEXLIST *param_2)
{
	struct sStChunkHeader *var2;
	struct sStChunkPVMH *var3;
	unsigned short var4;
	unsigned long var5;

	if ((param_1 != NULL) & (param_2 != NULL))
	{
		TSTChunk var1(param_1);

		var2 = var1.Get();
		var4 = 0;
		var3 = NULL;
		for (; var2 != NULL; var2 = var1.Get())
		{
			switch (var2->field_0x0)
			{
			case 0x484d5650:
				var3 = (struct sStChunkPVMH *)var2;
				param_2->nbTexture = var3->field_0xa;
				break;
			case 0x54525650:
				var5 = _njGetGlobalIndexFromPVMH(var3, var4);
				stSetPaletteBank(_ne_palette_bank_[var4]);
				param_2->textures[var4].texaddr = (Uint32)_njLoadTextureTexMemList(var2, var5);
				var4++;
				if (var4 == param_2->nbTexture)
				{
					return 1;
				}
				break;
			}
		}
	}
	return -1;
}
