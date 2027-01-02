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
void FUN_00575050(unsigned int param_1, float *param_2);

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

// FUNCTION: SADX 0x00574140
void ghDrawPvrTexture(int index, float x, float y, float z)
{
	float local_40m;
	float local_3cq;
	int local_38g;
	float local_34l;
	struct NJS_TEXSURFACE *local_30j;
	struct NJS_TEXMEMLIST *local_2cg;
	float local_28;
	struct NJS_TEXINFO *local_24;
	int local_20;
	float local_1c;
	int local_18;
	struct NJS_TEXLIST *local_14;
	float local_10;
	float local_ci;
	long local_8g;

	if (loop_count != 0)
	{
		return;
	}
	local_38g = index & ~0x3fffffff;
	local_18 = index & 0xf000000;
	index &= 0x30ffffff;
	local_14 = _nj_current_texlist;
	local_2cg = (struct NJS_TEXMEMLIST *)local_14->textures[index].texaddr;
	local_24 = &local_2cg->texinfo;
	local_30j = &local_24->texsurface;
	ghSetPvrTexUV(local_38g);
	switch (local_18)
	{
	case 0:
		local_34l = x;
		local_1c = y;
		local_10 = local_30j->nWidth + x;
		local_ci = local_30j->nHeight + y;
		break;
	case 0x1000000:
		local_40m = local_30j->nWidth >> 1;
		local_34l = x - local_40m;
		local_1c = y;
		local_10 = x + local_40m;
		local_ci = local_30j->nHeight + y;
		break;
	case 0x2000000:
		local_34l = x - local_30j->nWidth;
		local_1c = y;
		local_10 = x;
		local_ci = local_30j->nHeight + y;
		break;
	case 0x3000000:
		local_3cq = local_30j->nHeight >> 1;
		local_34l = x;
		local_1c = y - local_3cq;
		local_10 = local_30j->nWidth + x;
		local_ci = y + local_3cq;
		break;
	case 0x4000000:
		local_40m = local_30j->nWidth >> 1;
		local_3cq = local_30j->nHeight >> 1;
		local_34l = x - local_40m;
		local_1c = y - local_3cq;
		local_10 = x + local_40m;
		local_ci = y + local_3cq;
		break;
	case 0x5000000:
		local_3cq = local_30j->nHeight >> 1;
		local_34l = x - local_30j->nWidth;
		local_1c = y - local_3cq;
		local_10 = x;
		local_ci = y + local_3cq;
		break;
	case 0x6000000:
		local_34l = x;
		local_1c = y - local_30j->nHeight;
		local_10 = local_30j->nWidth + x;
		local_ci = y;
		break;
	case 0x7000000:
		local_40m = local_30j->nWidth >> 1;
		local_34l = x - local_40m;
		local_1c = y - local_30j->nHeight;
		local_10 = x + local_40m;
		local_ci = y;
		break;
	case 0x8000000:
		local_34l = x - local_30j->nWidth;
		local_1c = y - local_30j->nHeight;
		local_10 = x;
		local_ci = y;
	}
	local_28 = 1.0f / z;
	ghPvrVertex[0].x = local_34l;
	ghPvrVertex[0].y = local_1c;
	ghPvrVertex[0].z = local_28;
	ghPvrVertex[1].x = local_34l;
	ghPvrVertex[1].y = local_ci;
	ghPvrVertex[1].z = local_28;
	ghPvrVertex[2].x = local_10;
	ghPvrVertex[2].y = local_1c;
	ghPvrVertex[2].z = local_28;
	ghPvrVertex[3].x = local_10;
	ghPvrVertex[3].y = local_ci;
	ghPvrVertex[3].z = local_28;
	local_8g = PvrAlphaFlag;
	if ((local_20 = local_30j->PixelFormat & 0x38000000) == 0 || local_20 == 0x10000000)
	{
		local_8g = 1;
	}
	___njDrawTexture(ghPvrVertex, 4, local_2cg->globalIndex, local_8g);
}

// FUNCTION: SADX 0x00574600
void ghDrawPvrTextureWH(int index, float x, float y, float z, float w, float h)
{
	float local_3cj;
	float local_38g;
	int local_34l;
	float local_30j;
	char *local_2cg;
	void *local_28;
	float local_24;
	int local_20;
	float local_1c;
	int local_18;
	struct NJS_TEXLIST *local_14;
	float local_10;
	float local_ci;
	long local_8g;

	if (loop_count != 0)
	{
		return;
	}
	local_34l = index & ~0x3fffffff;
	local_18 = index & 0xf000000;
	index &= 0x30ffffff;
	local_14 = _nj_current_texlist;
	local_28 = (void *)local_14->textures[index].texaddr;
	local_2cg = (char *)local_28 + 0x18;
	ghSetPvrTexUV(local_34l);
	switch (local_18)
	{
	case 0:
		local_30j = x;
		local_1c = y;
		local_10 = x + w;
		local_ci = y + h;
		break;
	case 0x1000000:
		local_3cj = w / 2.0f;
		local_30j = x - local_3cj;
		local_1c = y;
		local_10 = x + local_3cj;
		local_ci = y + h;
		break;
	case 0x2000000:
		local_30j = x - w;
		local_1c = y;
		local_10 = x;
		local_ci = y + h;
		break;
	case 0x3000000:
		local_38g = h / 2.0f;
		local_30j = x;
		local_1c = y - local_38g;
		local_10 = x + w;
		local_ci = y + local_38g;
		break;
	case 0x4000000:
		local_3cj = w / 2.0f;
		local_38g = h / 2.0f;
		local_30j = x - local_3cj;
		local_1c = y - local_38g;
		local_10 = x + local_3cj;
		local_ci = y + local_38g;
		break;
	case 0x5000000:
		local_38g = h / 2.0f;
		local_30j = x - w;
		local_1c = y - local_38g;
		local_10 = x;
		local_ci = y + local_38g;
		break;
	case 0x6000000:
		local_30j = x;
		local_1c = y - h;
		local_10 = x + w;
		local_ci = y;
		break;
	case 0x7000000:
		local_3cj = w / 2.0f;
		local_30j = x - local_3cj;
		local_1c = y - h;
		local_10 = x + local_3cj;
		local_ci = y;
		break;
	case 0x8000000:
		local_30j = x - w;
		local_1c = y - h;
		local_10 = x;
		local_ci = y;
	}
	local_24 = 1.0f / z;
	ghPvrVertex[0].x = local_30j;
	ghPvrVertex[0].y = local_1c;
	ghPvrVertex[0].z = local_24;
	ghPvrVertex[1].x = local_30j;
	ghPvrVertex[1].y = local_ci;
	ghPvrVertex[1].z = local_24;
	ghPvrVertex[2].x = local_10;
	ghPvrVertex[2].y = local_1c;
	ghPvrVertex[2].z = local_24;
	ghPvrVertex[3].x = local_10;
	ghPvrVertex[3].y = local_ci;
	ghPvrVertex[3].z = local_24;
	local_8g = PvrAlphaFlag;
	if ((local_20 = *(int *)(local_2cg + 8) & 0x38000000) == 0 || local_20 == 0x10000000)
	{
		local_8g = 1;
	}
	___njDrawTexture(ghPvrVertex, 4, *(int *)local_28, local_8g);
}

// FUNCTION: SADX 0x00574950
void ghDrawPvrTextureS(int index, float x, float y, float z, float sx, float sy)
{
	float local_3cj;
	float local_38g;
	int local_34l;
	float local_30j;
	char *local_2cg;
	void *local_28;
	float local_24;
	int local_20;
	float local_1c;
	int local_18;
	struct NJS_TEXLIST *local_14;
	float local_10;
	float local_ci;
	long local_8g;

	if (loop_count != 0)
	{
		return;
	}
	local_34l = index & ~0x3fffffff;
	local_18 = index & 0xf000000;
	index &= 0x30ffffff;
	local_14 = _nj_current_texlist;
	local_28 = (void *)local_14->textures[index].texaddr;
	local_2cg = (char *)local_28 + 0x18;
	ghSetPvrTexUV(local_34l);
	switch (local_18)
	{
	case 0:
		local_30j = x;
		local_1c = y;
		local_10 = (unsigned int)*(int *)(local_2cg + 0xc) * sx + x;
		local_ci = (unsigned int)*(int *)(local_2cg + 0x10) * sy + y;
		break;
	case 0x1000000:
		local_3cj = ((unsigned int)*(int *)(local_2cg + 0xc) >> 1) * sx;
		local_30j = x - local_3cj;
		local_1c = y;
		local_10 = x + local_3cj;
		local_ci = (unsigned int)*(int *)(local_2cg + 0x10) * sy + y;
		break;
	case 0x2000000:
		local_30j = x - (unsigned int)*(int *)(local_2cg + 0xc) * sx;
		local_1c = y;
		local_10 = x;
		local_ci = (unsigned int)*(int *)(local_2cg + 0x10) * sy + y;
		break;
	case 0x3000000:
		local_38g = ((unsigned int)*(int *)(local_2cg + 0x10) >> 1) * sy;
		local_30j = x;
		local_1c = y - local_38g;
		local_10 = (unsigned int)*(int *)(local_2cg + 0xc) * sx + x;
		local_ci = y + local_38g;
		break;
	case 0x4000000:
		local_3cj = ((unsigned int)*(int *)(local_2cg + 0xc) >> 1) * sx;
		local_38g = ((unsigned int)*(int *)(local_2cg + 0x10) >> 1) * sy;
		local_30j = x - local_3cj;
		local_1c = y - local_38g;
		local_10 = x + local_3cj;
		local_ci = y + local_38g;
		break;
	case 0x5000000:
		local_38g = ((unsigned int)*(int *)(local_2cg + 0x10) >> 1) * sy;
		local_30j = x - (unsigned int)*(int *)(local_2cg + 0xc) * sx;
		local_1c = y - local_38g;
		local_10 = x;
		local_ci = y + local_38g;
		break;
	case 0x6000000:
		local_30j = x;
		local_1c = y - (unsigned int)*(int *)(local_2cg + 0x10) * sy;
		local_10 = (unsigned int)*(int *)(local_2cg + 0xc) * sx + x;
		local_ci = y;
		break;
	case 0x7000000:
		local_3cj = ((unsigned int)*(int *)(local_2cg + 0xc) >> 1) * sx;
		local_30j = x - local_3cj;
		local_1c = y - (unsigned int)*(int *)(local_2cg + 0x10) * sy;
		local_10 = x + local_3cj;
		local_ci = y;
		break;
	case 0x8000000:
		local_30j = x - (unsigned int)*(int *)(local_2cg + 0xc) * sx;
		local_1c = y - (unsigned int)*(int *)(local_2cg + 0x10) * sy;
		local_10 = x;
		local_ci = y;
	}
	local_24 = 1.0f / z;
	ghPvrVertex[0].x = local_30j;
	ghPvrVertex[0].y = local_1c;
	ghPvrVertex[0].z = local_24;
	ghPvrVertex[1].x = local_30j;
	ghPvrVertex[1].y = local_ci;
	ghPvrVertex[1].z = local_24;
	ghPvrVertex[2].x = local_10;
	ghPvrVertex[2].y = local_1c;
	ghPvrVertex[2].z = local_24;
	ghPvrVertex[3].x = local_10;
	ghPvrVertex[3].y = local_ci;
	ghPvrVertex[3].z = local_24;
	local_8g = PvrAlphaFlag;
	if ((local_20 = *(int *)(local_2cg + 8) & 0x38000000) == 0 || local_20 == 0x10000000)
	{
		local_8g = 1;
	}
	___njDrawTexture(ghPvrVertex, 4, *(int *)local_28, local_8g);
}

// FUNCTION: SADX 0x00574e40
void ghSetPvrTexUV(int flipflag)
{
	switch (flipflag)
	{
	default:
		ghPvrVertex[0].u = 0.0f;
		ghPvrVertex[0].v = 0.0f;
		ghPvrVertex[1].u = 0.0f;
		ghPvrVertex[1].v = 1.0f;
		ghPvrVertex[2].u = 1.0f;
		ghPvrVertex[2].v = 0.0f;
		ghPvrVertex[3].u = 1.0f;
		ghPvrVertex[3].v = 1.0f;
		break;
	case 0x40000000:
		ghPvrVertex[0].u = 0.0f;
		ghPvrVertex[0].v = 1.0f;
		ghPvrVertex[1].u = 0.0f;
		ghPvrVertex[1].v = 0.0f;
		ghPvrVertex[2].u = 1.0f;
		ghPvrVertex[2].v = 1.0f;
		ghPvrVertex[3].u = 1.0f;
		ghPvrVertex[3].v = 0.0f;
		break;
	case 0x80000000:
		ghPvrVertex[0].u = 1.0f;
		ghPvrVertex[0].v = 0.0f;
		ghPvrVertex[1].u = 1.0f;
		ghPvrVertex[1].v = 1.0f;
		ghPvrVertex[2].u = 0.0f;
		ghPvrVertex[2].v = 0.0f;
		ghPvrVertex[3].u = 0.0f;
		ghPvrVertex[3].v = 1.0f;
		break;
	case 0xc0000000:
		ghPvrVertex[0].u = 1.0f;
		ghPvrVertex[0].v = 1.0f;
		ghPvrVertex[1].u = 1.0f;
		ghPvrVertex[1].v = 0.0f;
		ghPvrVertex[2].u = 0.0f;
		ghPvrVertex[2].v = 1.0f;
		ghPvrVertex[3].u = 0.0f;
		ghPvrVertex[3].v = 0.0f;
	}
}

// FUNCTION: SADX 0x00574f80
void ghDefaultBlendingMode()
{
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x00574fa0
unsigned long ghGetColor2Color(long mode, unsigned long sc, unsigned long dc, float rate)
{
	long local_44;
	float local_40;
	unsigned long local_3cl;
	struct NJS_POINT3 local_38i;
	struct NJS_POINT3 local_2c;
	struct NJS_POINT3 local_20r;
	struct NJS_POINT3 local_14;

	FUN_00575050(sc, &local_38i.x);
	FUN_00575050(dc, &local_2c.y);
	local_40 = 1.0f - rate;
	local_44 = mode;
	local_20r.z = local_38i.x * local_40 + local_2c.y * rate;
	local_14.x = local_38i.y * local_40 + local_2c.z * rate;
	local_14.y = local_38i.z * local_40 + local_20r.x * rate;
	local_14.z = local_2c.x * local_40 + local_20r.y * rate;
	local_3cl = FUN_005750b0(&local_20r.z);
	return local_3cl;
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

// FUNCTION: SADX 0x00575490
void DrawShadowWindow(float x, float y, float z, float w, float h)
{
	long local_28[4];
	unsigned long local_18[4];

	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	ResetMaterial();
	FUN_00574040(local_28);
	FUN_007d21b0(3);
	___njSetTexture(&texlist_adv_window);
	ghSetPvrTexMaterial(0xc0808080);
	local_18[0] = local_28[0];
	local_18[1] = ghGetColor2Color(0, local_28[0], local_28[1], 16.0f / h);
	local_18[2] = ghGetColor2Color(0, local_28[0], local_28[1], (h - 16.0f) / h);
	local_18[3] = local_28[1];
	ghSetPvrTexVertexColor(local_18[0], local_18[1], local_18[0], local_18[1]);
	ghDrawPvrTexture(0, x, y, z);
	ghDrawPvrTexture(0x82000000, x + w, y, z);
	ghSetPvrTexVertexColor(local_18[2], local_18[3], local_18[2], local_18[3]);
	ghDrawPvrTexture(0x46000000, x, y + h, z);
	ghDrawPvrTexture(0xc8000000, x + w, y + h, z);
	ghSetPvrTexVertexColor(local_18[1], local_18[2], local_18[1], local_18[2]);
	ghDrawPvrTextureWH(1, x, y + 16.0f, z, 16.0f, h - 32.0f);
	ghDrawPvrTextureWH(1, x + w - 16.0f, y + 16.0f, z, 16.0f, h - 32.0f);
	ghSetPvrTexVertexColor(local_18[0], local_18[3], local_18[0], local_18[3]);
	ghDrawPvrTextureWH(1, x + 16.0f, y, z, w - 32.0f, h);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	ResetMaterial();
}

// STUB: SADX 0x00575760
void DrawTitleBack(float x, float y, float z, float w, float h)
{
}
