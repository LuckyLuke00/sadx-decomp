#include "decls.h"
extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
extern struct NJS_TEXMEMLIST *_nj_texmemsize;
extern struct NJS_TEXMEMLIST *_nj_texmemlist;
extern struct NJS_TEXLIST *_nj_current_texlist;
struct NJS_TEXMEMLIST;
extern int _nj_tex_err_surface;
extern int DAT_0629c4c4;
extern int DAT_0629c4c8;
extern int DAT_0629c4cc;
extern int DAT_0629c4d0;
extern int DAT_0629c4d4;
extern int DAT_0629c4d8;
extern int DAT_0629c4dc;
struct NJS_TEXMEMLIST * _njSearchEmptyTexMemList(unsigned long);
void stLoadTexture(struct NJS_TEXMEMLIST *,void *);
extern struct NJS_TEXMEMLIST * _nj_texmemsize;
extern struct NJS_TEXMEMLIST * _nj_texmemlist;
int stSetTexture(struct NJS_TEXMEMLIST *param_1);
extern int _nj_texture_current_memlist_;
extern signed char *_nj_texture_buffer_st;
extern unsigned long _nj_texture_buffer_max_size;
extern int _nj_current_texture_bank;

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

#pragma optimize("", off)
// STUB: SADX 0x00423270
long _njCheckFileName(char *param_1, char const *param_2, char const *param_3)
{
	return (long)0;
}
#pragma optimize("", on)

// STUB: SADX 0x00423360
struct NJS_TEXMEMLIST * _njSearchEmptyTexMemList(unsigned long param_1)
{
	return (struct NJS_TEXMEMLIST *)0;
}

// STUB: SADX 0x004233c0
void njInitTexture(struct NJS_TEXMEMLIST *param_1, unsigned long param_2)
{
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

// FUNCTION: SADX 0x00423840
long njSetTextureG(unsigned long param_1)
{
	struct NJS_TEXMEMLIST * var1;
	unsigned long var2;
	unsigned long var3;

	var1 = _nj_texmemlist;
	var2 = (unsigned long)_nj_texmemsize;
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
		while (var2 < (unsigned long)_nj_texmemsize)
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

// STUB: SADX 0x00423920
Sint32 njReleaseTexture(NJS_TEXLIST *param_1)
{
	return (long)0;
}

#pragma optimize("", off)
// STUB: SADX 0x004239f0
void njReleaseTextureAll(void)
{
}
#pragma optimize("", on)

// STUB: SADX 0x00423a90
struct NJS_TEXMEMLIST * _njLoadTextureTexMemList(void *param_1, unsigned long param_2)
{
	return (struct NJS_TEXMEMLIST *)0;
}

// FUNCTION: SADX 0x00423b10
void njExitTexture(void)
{
	njReleaseTextureAll();
	_nj_tex_err_surface = 0;
	DAT_0629c4c4 = 0;
	DAT_0629c4c8 = 0;
	DAT_0629c4cc = 0;
	DAT_0629c4d0 = 0;
	DAT_0629c4d4 = 0;
	DAT_0629c4d8 = 0;
	DAT_0629c4dc = 0;
}
