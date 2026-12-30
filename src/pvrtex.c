#include "decls.h"
void ghSetPvrTexUV(int flipflag);
extern long PvrInitFlag;
extern struct NJS_TEXTURE_VTX ghPvrVertex[4];
extern float DAT_05cd258c;
extern struct NJS_TEXLIST *_nj_current_texlist;
unsigned long FUN_005750b0(float *param_1);
unsigned long FUN_004951c0(unsigned long param_1, unsigned long param_2);
extern unsigned long FadeColor;
extern int PvrAlphaFlag;
extern int FadeFlag;
extern unsigned long PvrBaseColor;

// FUNCTION: SADX 0x00573e60
void ghInitPvrTexture()
{
	int local_8;
	for (local_8 = 0; local_8 < 4; local_8++)
	{
		ghPvrVertex[local_8].col = 0xffffffff;
	}
	ghPvrVertex[0].u = 0.0f;
	ghPvrVertex[0].v = 0.0f;
	ghPvrVertex[1].u = 0.0f;
	ghPvrVertex[1].v = 1.0f;
	ghPvrVertex[2].u = 1.0f;
	ghPvrVertex[2].v = 0.0f;
	ghPvrVertex[3].u = 1.0f;
	ghPvrVertex[3].v = 1.0f;
	PvrBaseColor = 0xffffffff;
	PvrAlphaFlag = 0;
	PvrInitFlag = 1;
	FadeColor = 0;
	DAT_05cd258c = 1.0f;
	FadeFlag = 0;
}

// FUNCTION: SADX 0x00573f10
long FUN_00573f10()
{
	return PvrBaseColor;
}

// FUNCTION: SADX 0x00573f20
void ghSetPvrTexMaterial(unsigned long color)
{
	unsigned long local_cg;
	int local_8g;

	local_cg = FUN_004951c0(color, PvrBaseColor);
	for (local_8g = 0; local_8g < 4; local_8g++)
	{
		ghPvrVertex[local_8g].col = local_cg;
	}
	if ((local_cg & 0xff000000) == 0xff000000)
	{
		PvrAlphaFlag = 0;
	}
	else
	{
		PvrAlphaFlag = 1;
	}
}

// FUNCTION: SADX 0x00573f90
void ghSetPvrTexVertexColor(unsigned long c0, unsigned long c1, unsigned long c2, unsigned long c3)
{
	c0 = FUN_004951c0(c0, PvrBaseColor);
	c1 = FUN_004951c0(c1, PvrBaseColor);
	c2 = FUN_004951c0(c2, PvrBaseColor);
	c3 = FUN_004951c0(c3, PvrBaseColor);
	ghPvrVertex[0].col = c0;
	ghPvrVertex[1].col = c1;
	ghPvrVertex[2].col = c2;
	ghPvrVertex[3].col = c3;
	if ((c0 & c1 & c2 & c3 & 0xff000000) == 0xff000000)
	{
		PvrAlphaFlag = 0;
	}
	else
	{
		PvrAlphaFlag = 1;
	}
}

// FUNCTION: SADX 0x00574040
long FUN_00574040(long *param_1)
{
	long local_8;
	if (param_1 != 0)
	{
		param_1[0] = ghPvrVertex[0].col;
		local_8 = ghPvrVertex[0].col;
		param_1[1] = ghPvrVertex[1].col;
		param_1[2] = ghPvrVertex[2].col;
		param_1[3] = ghPvrVertex[3].col;
	}
	else
	{
		local_8 = ghPvrVertex[0].col;
	}
	return local_8;
}

// FUNCTION: SADX 0x005740a0
void ghSetPvrTexBaseColor(unsigned long color)
{
	int local_8g;
	unsigned long local_cg;

	PvrBaseColor = color;
	local_cg = 0xff000000;
	for (local_8g = 0; local_8g < 4; local_8g++)
	{
		ghPvrVertex[local_8g].col = FUN_004951c0(ghPvrVertex[local_8g].col, color);
		local_cg &= ghPvrVertex[local_8g].col;
	}
	if ((local_cg & 0xff000000) == 0xff000000)
	{
		PvrAlphaFlag = 0;
	}
	else
	{
		PvrAlphaFlag = 1;
	}
}

// STUB: SADX 0x00574600
void ghDrawPvrTextureWH(int index, float x, float y, float z, float w, float h)
{
}

// STUB: SADX 0x00574e40
void ghSetPvrTexUV(int flipflag)
{
}

// FUNCTION: SADX 0x00574f80
void ghDefaultBlendingMode()
{
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// STUB: SADX 0x00574fa0
unsigned long ghGetColor2Color(long mode, unsigned long sc, unsigned long dc, float rate)
{
	return (unsigned long)0;
}

// FUNCTION: SADX 0x00575050
void FUN_00575050(unsigned int param_1, float *param_2)
{
	int local_8g;
	int local_cg;
	local_8g = (unsigned char)param_1;
	param_2[3] = (float)local_8g;
	local_cg = (unsigned char)(param_1 >> 8);
	param_2[2] = (float)local_cg;
	param_2[1] = (float)((unsigned char)(param_1 >> 0x10));
	*param_2 = (float)((unsigned char)(param_1 >> 0x18));
}

// FUNCTION: SADX 0x005750b0
unsigned long FUN_005750b0(float *param_1)
{
	return (unsigned long)(unsigned char)param_1[0] << 0x18 | (unsigned long)(unsigned char)param_1[1] << 0x10 | (unsigned long)(unsigned char)param_1[2] << 8 | (unsigned long)(unsigned char)param_1[3];
}

// FUNCTION: SADX 0x00575150
void ghGetPvrTextureSize(struct NJS_TEXLIST *texlist, int index, int *w, int *h)
{
	int local_8g;
	int local_cg;
	if (texlist == 0)
	{
		texlist = _nj_current_texlist;
	}
	local_8g = texlist->textures[index].texaddr;
	local_cg = local_8g + 0x18;
	if (w != 0)
	{
		*w = *(int *)(local_cg + 0xc);
	}
	if (h != 0)
	{
		*h = *(int *)(local_cg + 0x10);
	}
}

// STUB: SADX 0x005751b0
unsigned long ghGetPvrTexGlobalIndex(struct NJS_TEXLIST *texlist, int index)
{
	return (unsigned long)0;
}

// FUNCTION: SADX 0x005751e0
void ghSetFadeColor(unsigned long color)
{
	FadeColor = color | 0xff000000;
}

// FUNCTION: SADX 0x00575200
void ghSetFadeFlag(int flag)
{
	FadeFlag = flag;
}

// STUB: SADX 0x00575210
void ghFade(float rate)
{
}

// FUNCTION: SADX 0x00575360
void ghAdvertiseCamera(struct task *tp)
{
	struct NJS_POINT3 local_20g;
	struct NJS_POINT3 local_14m;
	struct taskwk *local_24;
	local_24 = tp->twp;
	local_14m.x = 0.0f;
	local_14m.y = 0.0f;
	local_14m.z = -1.0f;
	njPushMatrix(&_nj_unit_matrix_);
	if ((unsigned short)local_24->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_24->ang.y);
	}
	if ((unsigned short)local_24->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_24->ang.x);
	}
	if ((unsigned short)(-local_24->ang.z) != 0)
	{
		njRotateZ(0, (unsigned short)(-local_24->ang.z));
	}
	njCalcVector(0, &local_14m, &local_20g);
	njPopMatrix(1);
	View.roll = -local_24->ang.z;
	View.px = local_24->pos.x;
	View.py = local_24->pos.y;
	View.pz = local_24->pos.z;
	View.vx = local_20g.x;
	View.vy = local_20g.y;
	View.vz = local_20g.z;
	njSetCamera(&View);
	FUN_005b5aa0();
}

// STUB: SADX 0x00575490
void DrawShadowWindow(float x, float y, float z, float w, float h)
{
}

// STUB: SADX 0x00575760
void DrawTitleBack(float x, float y, float z, float w, float h)
{
}
