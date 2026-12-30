#include "decls.h"
#include "../advertise.h"
#include <math.h>
extern int chaos7_model_num;
extern int chaos7_mesh_num;
void FUN_004a2800();
void FUN_004a29c0();
void FUN_005b5aa0(...);
void FUN_004a0960(struct obj *param_1, struct NJS_MOTION *param_2, float param_3);
void FUN_004a0940(struct NJS_MODEL *param_1);
static float CHAOS7_MsZofsFnc(struct LATE_MDL_RQ *mrq, const struct NJS_MODEL *m, float z);
extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
extern void (*___DrawModel_func)(const struct NJS_MODEL *, int, float);
extern int DAT_05b3df24;
extern float ___DrawModel_scl;
static __inline int isTextureNG(struct NJS_TEXLIST *tl, int numChk);
extern float late_modelClipScl;
void njDrawPolygon3D(NJS_POINT3COL *param_1, Int param_2, Uint32 param_3);
static __inline void motion_init_param(struct NJS_MOTION *motion, float frame);
static __inline void DrawAction(struct NJS_ACTION *action, float frame, int flgs, float clpScl, void *drwMdlFnc);
void njSetZUpdateMode(long param_1);
void njSetZUpdateMode(long param_1);
void late_DrawObject(struct obj *obj, int flgs);
void ___DrawObject(struct obj *obj);
extern void (*_nj_motion_data_func_)(struct obj *obj);
void set_motion_func(struct obj *object);
extern unsigned short DAT_05b39e84;
extern unsigned short DAT_05b39e14;
void nlateBegin(int flgs);
void njSetZUpdateMode(long param_1);
int dsCheckViewV(struct NJS_POINT3 *ft, float radius);
void dsPushPopMotion(struct obj *obj);
extern struct NJS_TEXLIST *njds_texList;
void njSetZUpdateMode(long param_1);
extern void FUN_0067d830(float *param_1, float param_2, float param_3, float param_4);
void *late_setOdr(int sz, int odr, int no, int flgs);
void npSetZCompare();
void njSetZUpdateMode(long param_1);
void *late_alloca(unsigned int sz);
struct LATE_PO2D_RQ;
extern void *late_alloca(unsigned int sz);
extern struct LATE_FAR_Z_T late_far_z_dflt;
extern char late_chaos_no;
void FUN_004a5c80(struct obj *param_1, int param_2);
extern float (*late_calc_zofs_func_MS)(struct LATE_MDL_RQ *, const struct NJS_MODEL *, float);
extern float (*DAT_05b3df04)(struct LATE_MDL_RQ *, const struct NJS_MODEL *, float);
extern int late_suimen_draw_flag;
extern char late_suimen_draw_chaos4_flag;
extern int CHAOS_flgs;
extern float DAT_05b3df0c[3];
extern float DAT_05b3df10[3];
extern float DAT_05b3df14[3];
extern int DAT_05b39eb8[9];
extern float DAT_05b39dc0[9];
extern int motlnk_current_data;
extern void (*DAT_05b39e78[2])(struct obj *);
extern void (*DAT_05b39e08[2])(struct obj *);
extern void (*DAT_05b3dee4[2])(struct obj *);
extern char DAT_05b39e30[2][0x1c];
void FUN_0067d2d0(float *param_1, float param_2, float param_3, float param_4);
void FUN_0067d830(float *param_1, float param_2, float param_3, float param_4);
extern struct MOTIONDATA_INFO _nj_motion_data_info_;
extern void (*_nj_motion_translate_)(struct obj *obj);
extern void (*_nj_motion_rotate_)(struct obj *obj);
extern void (*_nj_motion_scale_)(struct obj *obj);
void FUN_004a3890();
extern struct LATE_FAR_Z_T late_far_z_chaos;
extern struct LATE_FAR_Z_T late_far_z_chaos0;
extern struct LATE_FAR_Z_T late_far_z_chaos7;
extern struct LATE_FAR_Z_T late_far_z;
void ___OutputDebugString(char *, ...);
void late_DrawSprite2D(struct NJS_SPRITE *sp, int n, float pri, unsigned long atr, int flgs);
int isTextureNG(struct NJS_TEXLIST *tl, int numChk);
void FUN_004a27c0();
void FUN_004a2960();
extern unsigned char *late_memEnd;
void late_DrawObjectClip(struct obj *obj, int flgs, float clipScl);
int isTextureNG(NJS_TEXLIST *tl, int numChk);
extern unsigned char *late_memBuf;
extern unsigned char *late_mem;
extern unsigned int late_memSz;
extern int late_mem_over_flag;
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
extern char CHAOS_meshMode;
extern float late_s3_z_ofs;
void late_DrawModelClip(struct NJS_MODEL *, int, float);
int isTextureNG(struct NJS_TEXLIST *, int);
long dsSimpleDrawModel(struct NJS_MODEL *);
extern char lig_dbgFlg;
extern float late_z_ofs___;
extern float DAT_05a922f8;
extern float DAT_05a922fc;
extern struct NJS_SCREEN _nj_screen_;
extern int late_execMode;
extern int lig_curGjPaletteNo___;
int isTextureNG(struct NJS_TEXLIST *tl, int numChk);
extern struct NJS_ARGB black_argb;
extern float sa_s3_z_ofs;

extern struct NJS_CAMERA View;
extern long ds_perspective_value;
extern struct NJS_ARGB cur_argb;
extern int njds_texNum;
extern unsigned char njds_alpMode;
extern unsigned char gu8FogEnbale;
extern int loop_count;

// FUNCTION: SADX 0x004a0220
void ___njSetPerspective(long a)
{
	if (View.ang != a)
	{
		njSetPerspective(a);
	}
	ds_perspective_value = a;
	View.ang = a;
}

// FUNCTION: SADX 0x004a0250
long ds_GetPerspective()
{
	return ds_perspective_value;
}

// FUNCTION: SADX 0x004a0260
void ___njSetBackColor(unsigned long c0, unsigned long c1, unsigned long c2)
{
	c0 |= 0xff000000;
	c1 |= 0xff000000;
	c2 |= 0xff000000;
	njSetBackColor(c0, c1, c2);
}

// FUNCTION: SADX 0x004a02a0
void ___njReleaseTextureAll()
{
	njReleaseTextureAll();
	late_execCancel();
	MSG_CloseRequestCls();
}

// FUNCTION: SADX 0x004a02c0
void ___njSetConstantMaterial(NJS_ARGB *argb)
{
	cur_argb = *argb;
	if (cur_argb.a > 1.0)
	{
		cur_argb.a = 1.0;
	}
	else if (cur_argb.a < -1.0)
	{
		cur_argb.a = -1.0;
	}
	if (cur_argb.r > 1.0)
	{
		cur_argb.r = 1.0;
	}
	else if (cur_argb.r < -1.0)
	{
		cur_argb.r = -1.0;
	}
	if (cur_argb.g > 1.0)
	{
		cur_argb.g = 1.0;
	}
	else if (cur_argb.g < -1.0)
	{
		cur_argb.g = -1.0;
	}
	if (cur_argb.b > 1.0)
	{
		cur_argb.b = 1.0;
	}
	else if (cur_argb.b < -1.0)
	{
		cur_argb.b = -1.0;
	}
	njSetConstantMaterial(&cur_argb);
}

// FUNCTION: SADX 0x004a03f0
void ___njSetTexture(NJS_TEXLIST *texlist)
{
	long local_8;

	njds_texList = texlist;
	njds_texNum = 0;
	local_8 = njSetTexture(texlist);
}

// FUNCTION: SADX 0x004a0420
void ___njSetTextureNum(int num)
{
	njds_texNum = num;
	if (njds_texList != 0)
	{
		njSetTextureNum(num);
	}
}

// FUNCTION: SADX 0x004a0450
int ___dsSetTexture()
{
	njSetTexture(njds_texList);
	return njds_texNum;
}

// FUNCTION: SADX 0x004a0470
void ___njColorBlendingMode(int tgt, int mode)
{
	if (tgt == 0)
	{
		njds_alpMode = (njds_alpMode & ~0xf) | (mode & 0xf);
	}
	else if (tgt == 1)
	{
		njds_alpMode = (njds_alpMode & 0xf) | ((mode & 0xf) << 4);
	}
	njColorBlendingMode(tgt, mode);
}

// FUNCTION: SADX 0x004a04d0
void ___njDrawTexture(struct NJS_TEXTURE_VTX *v, int num, int ind, int tf)
{
	int local_8;

	local_8 = gu8FogEnbale;
	if (loop_count)
	{
		return;
	}
	if (local_8)
	{
		___njFogDisable();
	}
	njDrawTexture(v, num, ind, tf);
	if (local_8)
	{
		___njFogEnable();
	}
}

// FUNCTION: SADX 0x004a0620
int FUN_004a0620(int param_1)
{
	unsigned int local_ci;
	unsigned int local_8g;
	int local_10;

	local_ci = *(unsigned int *)(*(int *)(param_1 + 0x10) + 0x10);
	local_10 = 0;
	if (local_ci & 0x100000)
	{
		local_10 = 1;
	}
	local_8g = local_ci & 0xfc000000;
	if (local_8g == 0x84000000 || local_8g == 0x24000000 || local_8g == 0x30000000)
	{
		local_10 = ((local_ci & 0x2000000) != 0) + 1;
	}
	return local_10;
}

// FUNCTION: SADX 0x004a0690
void late_ReleaseTexture(NJS_TEXLIST *tl)
{
	if (isTextureNG(tl, 0))
	{
		return;
	}
	njReleaseTexture(tl);
}

// FUNCTION: SADX 0x004a06c0
static __inline int isTextureNG(struct NJS_TEXLIST *tl, int numChk)
{
	struct NJS_TEXLIST *local_8g;
	unsigned int local_cj;
	int *local_10;

	local_8g = tl;
	if (local_8g == NULL)
	{
		return 1;
	}
	local_10 = *(int **)tl;
	if ((int)tl->nbTexture == 0)
	{
		return 1;
	}
	for (local_cj = 0; local_cj < (unsigned int)(int)tl->nbTexture; local_cj++)
	{
		if (*(int *)((char *)local_10 + local_cj * 12 + 8) == 0)
		{
			return 1;
		}
	}
	if (**(int **)tl == -1)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004a0740
int dsCheckView(float x, float y, float z, float radius)
{
	struct NJS_POINT3 ft;
	ft.x = x;
	ft.y = y;
	ft.z = z;
	return dsCheckViewV(&ft, radius);
}

// FUNCTION: SADX 0x004a0790
int dsCheckViewV(NJS_POINT3 *ft, float radius)
{
	float local_20k;
	float local_24;
	NJS_POINT3 fv;
	float local_ci;
	float local_8g;

	if (loop_count != 0)
	{
		return 0;
	}
	radius = radius * 1.2f;
	njCalcPoint(0, ft, &fv);
	if (clipZ_far > -fv.z + radius)
	{
		return 0;
	}
	if (-fv.z - radius > clipZ_near)
	{
		return 0;
	}
	local_20k = -fv.z - radius;
	local_24 = -1.0f / local_20k;
	local_ci = (fv.x + radius) * (DAT_05a922f8 * _nj_screen_.dist) * local_24 + _nj_screen_.cx;
	if (local_ci < 0.0f)
	{
		return 0;
	}
	local_ci = (fv.x - radius) * (DAT_05a922f8 * _nj_screen_.dist) * local_24 + _nj_screen_.cx;
	if (local_ci > ScreenRaitoX * 640.0f)
	{
		return 0;
	}
	local_8g = (fv.y - radius) * (-_nj_screen_.dist * DAT_05a922fc) * local_24 + _nj_screen_.cy;
	if (local_8g < 0.0f)
	{
		return 0;
	}
	local_8g = (fv.y + radius) * (-_nj_screen_.dist * DAT_05a922fc) * local_24 + _nj_screen_.cy;
	if (local_8g > ScreenRaitoY * 480.0f)
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x004a0920
void FUN_004a0920(struct obj *param_1)
{
	___dsDrawObject(param_1);
}

// FUNCTION: SADX 0x004a0940
void FUN_004a0940(struct NJS_MODEL *param_1)
{
	___dsDrawModel(param_1);
}

// FUNCTION: SADX 0x004a0960
void FUN_004a0960(struct obj *param_1, struct NJS_MOTION *param_2, float param_3)
{
	FUN_004a7cb0(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x004a0980
void FUN_004a0980(const struct obj *param_1, const struct NJS_MOTION *param_2, const struct NJS_MOTION *param_3, float param_4)
{
	___dsDrawShapeMotion(param_1, param_2, param_3, param_4);
}

// FUNCTION: SADX 0x004a09a0
int FUN_004a09a0(struct NJS_MODEL *param_1)
{
	njSetConstantMaterial(&black_argb);
	FUN_004a0940(param_1);
	njSetConstantMaterial(&cur_argb);
	return 0;
}

// FUNCTION: SADX 0x004a09d0
void FUN_004a09d0(struct obj *param_1, struct NJS_MOTION *param_2, float param_3)
{
	njSetConstantMaterial(&black_argb);
	FUN_004a0960(param_1, param_2, param_3);
	njSetConstantMaterial(&cur_argb);
}

// FUNCTION: SADX 0x004a0a10
void njEasyDrawObject(NJS_OBJECT *obj)
{
	njSetConstantMaterial(&black_argb);
	FUN_004a0920(obj);
	njSetConstantMaterial(&cur_argb);
}

// FUNCTION: SADX 0x004a0a40
void njEasyDrawShapeMotion(const struct obj *object, const struct NJS_MOTION *motion, const struct NJS_MOTION *shape, float frame)
{
	njSetConstantMaterial(&black_argb);
	FUN_004a0980(object, motion, shape, frame);
	njSetConstantMaterial(&cur_argb);
}

// FUNCTION: SADX 0x004a0a80
int FUN_004a0a80(struct NJS_MODEL *param_1)
{
	FUN_004a0940(param_1);
	return 0;
}

// FUNCTION: SADX 0x004a0aa0
void FUN_004a0aa0(struct obj *param_1, struct NJS_MOTION *param_2, float param_3)
{
	FUN_004a0960(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x004a0ac0
void ___SAnjSimpleDrawObject(struct obj *obj)
{
	FUN_004a0920(obj);
}

// FUNCTION: SADX 0x004a0ae0
void ___dsDrawModel(NJS_MODEL *model)
{
	if (((gFogEmu.u8Emulation & 2) >> 1) != 0 && (gFogEmu.u8Emulation & 1) != 0 && gu8FogEnbale == 0)
	{
		UNKNOWN_FOG_FLAG_MACRO(0);
		late_z_ofs___ = -47952.0f;
		late_DrawModel(model, 1);
		UNKNOWN_FOG_FLAG_MACRO(1);
	}
	if (loop_count != 0)
		return;
	if (isTextureNG(njds_texList, 0) != 0)
		return;
	if (((unsigned int)model < 0x100000) == 0)
	{
		if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
		{
			dsSimpleDrawModel(model);
		}
		else
		{
			njDrawModel(model);
		}
	}
}

// FUNCTION: SADX 0x004a0c10
void ___dsDrawObject(struct obj *obj)
{
	if (((gFogEmu.u8Emulation & 2) >> 1) != 0 && (gFogEmu.u8Emulation & 1) != 0 && gu8FogEnbale == 0)
	{
		UNKNOWN_FOG_FLAG_MACRO(0);
		late_z_ofs___ = -47952.0f;
		late_DrawObject(obj, 1);
		UNKNOWN_FOG_FLAG_MACRO(1);
	}
	if (loop_count != 0)
		return;
	if (isTextureNG(njds_texList, 0) != 0)
		return;
	___DrawObject(obj);
}

// FUNCTION: SADX 0x004a0d10
void ___DrawObject(struct obj *obj)
{
	unsigned long local_8;

	while (obj != (struct obj *)0)
	{
		local_8 = obj->evalflags;
		switch (local_8 & 7)
		{
		case 0:
			njPushMatrixEx();
			njTranslateEx((NJS_VECTOR *)obj->pos);
			if (local_8 & 0x20)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			njScaleEx((NJS_VECTOR *)obj->scl);
			if ((local_8 & 8) == 0)
			{
				unsigned long local_c = (unsigned long)obj->model;
				if ((local_c < 0x100000) == 0)
				{
					if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
					{
						dsSimpleDrawModel((NJS_MODEL *)local_c);
					}
					else
					{
						njDrawModel((NJS_MODEL *)local_c);
					}
				}
			}
			if ((local_8 & 0x10) == 0)
			{
				___DrawObject(obj->child);
			}
			njPopMatrixEx();
			break;
		case 1:
			njPushMatrixEx();
			if (local_8 & 0x20)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			njScaleEx((NJS_VECTOR *)obj->scl);
			if ((local_8 & 8) == 0)
			{
				unsigned long local_10 = (unsigned long)obj->model;
				if ((local_10 < 0x100000) == 0)
				{
					if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
					{
						dsSimpleDrawModel((NJS_MODEL *)local_10);
					}
					else
					{
						njDrawModel((NJS_MODEL *)local_10);
					}
				}
			}
			if ((local_8 & 0x10) == 0)
			{
				___DrawObject(obj->child);
			}
			njPopMatrixEx();
			break;
		case 2:
			njPushMatrixEx();
			njTranslateEx((NJS_VECTOR *)obj->pos);
			njScaleEx((NJS_VECTOR *)obj->scl);
			if ((local_8 & 8) == 0)
			{
				unsigned long local_14 = (unsigned long)obj->model;
				if ((local_14 < 0x100000) == 0)
				{
					if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
					{
						dsSimpleDrawModel((NJS_MODEL *)local_14);
					}
					else
					{
						njDrawModel((NJS_MODEL *)local_14);
					}
				}
			}
			if ((local_8 & 0x10) == 0)
			{
				___DrawObject(obj->child);
			}
			njPopMatrixEx();
			break;
		case 3:
			njPushMatrixEx();
			njScaleEx((NJS_VECTOR *)obj->scl);
			if ((local_8 & 8) == 0)
			{
				unsigned long local_18 = (unsigned long)obj->model;
				if ((local_18 < 0x100000) == 0)
				{
					if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
					{
						dsSimpleDrawModel((NJS_MODEL *)local_18);
					}
					else
					{
						njDrawModel((NJS_MODEL *)local_18);
					}
				}
			}
			if ((local_8 & 0x10) == 0)
			{
				___DrawObject(obj->child);
			}
			njPopMatrixEx();
			break;
		case 4:
			njPushMatrixEx();
			njTranslateEx((NJS_VECTOR *)obj->pos);
			if (local_8 & 0x20)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_8 & 8) == 0)
			{
				unsigned long local_1c = (unsigned long)obj->model;
				if ((local_1c < 0x100000) == 0)
				{
					if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
					{
						dsSimpleDrawModel((NJS_MODEL *)local_1c);
					}
					else
					{
						njDrawModel((NJS_MODEL *)local_1c);
					}
				}
			}
			if ((local_8 & 0x10) == 0)
			{
				___DrawObject(obj->child);
			}
			njPopMatrixEx();
			break;
		case 5:
			njPushMatrixEx();
			if (local_8 & 0x20)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_8 & 8) == 0)
			{
				unsigned long local_20 = (unsigned long)obj->model;
				if ((local_20 < 0x100000) == 0)
				{
					if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
					{
						dsSimpleDrawModel((NJS_MODEL *)local_20);
					}
					else
					{
						njDrawModel((NJS_MODEL *)local_20);
					}
				}
			}
			if ((local_8 & 0x10) == 0)
			{
				___DrawObject(obj->child);
			}
			njPopMatrixEx();
			break;
		case 6:
			njPushMatrixEx();
			njTranslateEx((NJS_VECTOR *)obj->pos);
			if ((local_8 & 8) == 0)
			{
				unsigned long local_24 = (unsigned long)obj->model;
				if ((local_24 < 0x100000) == 0)
				{
					if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
					{
						dsSimpleDrawModel((NJS_MODEL *)local_24);
					}
					else
					{
						njDrawModel((NJS_MODEL *)local_24);
					}
				}
			}
			if ((local_8 & 0x10) == 0)
			{
				___DrawObject(obj->child);
			}
			njPopMatrixEx();
			break;
		default:
			if ((local_8 & 8) == 0)
			{
				unsigned long local_28 = (unsigned long)obj->model;
				if ((local_28 < 0x100000) == 0)
				{
					if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
					{
						dsSimpleDrawModel((NJS_MODEL *)local_28);
					}
					else
					{
						njDrawModel((NJS_MODEL *)local_28);
					}
				}
			}
			if ((local_8 & 0x10) == 0)
			{
				___DrawObject(obj->child);
			}
			break;
		}
		obj = obj->sibling;
	}
}

// FUNCTION: SADX 0x004a1290
void ds_DrawModelClip(NJS_MODEL *mdl, float clipScl)
{
	if (((gFogEmu.u8Emulation & 2) >> 1) != 0 && (gFogEmu.u8Emulation & 1) != 0 && gu8FogEnbale == 0)
	{
		UNKNOWN_FOG_FLAG_MACRO(0);
		late_z_ofs___ = -47952.0f;
		late_DrawModelClip(mdl, 1, clipScl);
		UNKNOWN_FOG_FLAG_MACRO(1);
	}
	if (loop_count != 0)
		return;
	if (isTextureNG(njds_texList, 0) != 0)
		return;
	if (mdl != 0)
	{
		if (clipScl == 0.0 || mdl->r == 0.0 || dsCheckViewV(&mdl->center, mdl->r * clipScl) != 0)
		{
			if (((unsigned int)mdl < 0x100000) == 0)
			{
				if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
				{
					dsSimpleDrawModel(mdl);
				}
				else
				{
					njDrawModel(mdl);
				}
			}
		}
	}
}

// FUNCTION: SADX 0x004a1420
void ds_DrawObjectClip(struct obj *obj, float clipScl)
{
	if (((gFogEmu.u8Emulation & 2) >> 1) != 0 && (gFogEmu.u8Emulation & 1) != 0 && gu8FogEnbale == 0)
	{
		UNKNOWN_FOG_FLAG_MACRO(0);
		late_z_ofs___ = -47952.0f;
		late_DrawObjectClip(obj, 1, clipScl);
		UNKNOWN_FOG_FLAG_MACRO(1);
	}
	if (loop_count != 0)
		return;
	if (isTextureNG(njds_texList, 0) != 0)
		return;
	DrawObjectClip(obj, clipScl);
}

// FUNCTION: SADX 0x004a1e90
float FUN_004a1e90(float *param_1)
{
	float local_cg = fabsf(param_1[0]);
	float local_8g = fabsf(param_1[1]);
	float local_10g = fabsf(param_1[2]);

	local_cg = local_cg > local_8g ? (local_cg > local_10g ? local_cg : local_10g) : (local_8g > local_10g ? local_8g : local_10g);
	return local_cg;
}

// FUNCTION: SADX 0x004a1f70
void dsDrawModel_S(struct NJS_MODEL *m)
{
	if (m->r >= 900.0f)
	{
		ds_DrawModelClip(m, 1.0f);
	}
	else
	{
		late_DrawModelClipEx(m, 0, 1.0f);
	}
}

// FUNCTION: SADX 0x004a1fb0
void dsOpenDraw_S()
{
	UNKNOWN_PALETTE_MACRO(0);
}

// FUNCTION: SADX 0x004a1fd0
void ___njDrawSprite3D(struct NJS_SPRITE *sp, int n, unsigned long atr)
{
	int local_8;

	local_8 = (atr & 0x20) ? 4 : 1;
	late_DrawSprite3D(sp, n, atr, local_8);
}

// FUNCTION: SADX 0x004a2010
void ___njDrawLine3D(struct NJS_POINT3COL *p, int n, unsigned long atr)
{
	if (loop_count != 0)
		return;
	if (atr & 0x80000000)
	{
		if (isTextureNG(njds_texList, 0) != 0)
			return;
		if (isTextureNG(njds_texList, 1) != 0)
			return;
	}
	njDrawLine3D(p, n, atr);
}

// FUNCTION: SADX 0x004a2080
void ___njDrawTriangle3D(struct NJS_POINT3COL *p, int n, unsigned long atr)
{
	if (loop_count != 0)
		return;
	if (atr & 0x80000000)
	{
		if (isTextureNG(njds_texList, 0) != 0)
			return;
		if (isTextureNG(njds_texList, 1) != 0)
			return;
	}
	njDrawTriangle3D(p, n, atr);
}

// FUNCTION: SADX 0x004a20f0
void ___njDrawPolygon2D(struct NJS_POINT2COL *p, int n, float pri, unsigned long atr)
{
	if (loop_count != 0)
		return;
	if ((atr & 0x80000000) != 0)
	{
		if (isTextureNG(njds_texList, 0) != 0)
			return;
		if (isTextureNG(njds_texList, 1) != 0)
			return;
	}
	UNKNOWN_ZUPDATE_MACRO(7, 0);
	___SAnjDrawPolygon2D(p, n, pri, atr);
	njSetZUpdateMode(1);
	npSetZCompare();
}

// FUNCTION: SADX 0x004a2180
void ___njDrawPolygon3D(struct NJS_POINT3COL *p, int n, unsigned long atr)
{
	if (loop_count != 0)
		return;
	if ((0x80000000 & atr) != 0)
	{
		if (isTextureNG(njds_texList, 0) != 0)
			return;
		if (isTextureNG(njds_texList, 1) != 0)
			return;
	}
	njDrawPolygon3D(p, n, atr);
}

// FUNCTION: SADX 0x004a21f0
void dsDrawSprite2D(NJS_SPRITE *sp, int n, float pri, unsigned long atr)
{
	if (((gFogEmu.u8Emulation & 2) >> 1) != 0 && (gFogEmu.u8Emulation & 1) != 0 && gu8FogEnbale == 0)
	{
		UNKNOWN_FOG_FLAG_MACRO(0);
		late_z_ofs___ = -47952.0f;
		late_DrawSprite2D(sp, n, pri, atr, 1);
		UNKNOWN_FOG_FLAG_MACRO(1);
	}
	if (loop_count != 0)
		return;
	if ((unsigned long)sp < 0x100000)
		return;
	if (isTextureNG(sp->tlist, 1) != 0)
		return;
	njDrawSprite2D(sp, n, pri, atr);
}

// FUNCTION: SADX 0x004a2320
void dsDrawSprite3D(NJS_SPRITE *sp, int n, unsigned long atr)
{
	if (((gFogEmu.u8Emulation & 2) >> 1) != 0 && (gFogEmu.u8Emulation & 1) != 0 && gu8FogEnbale == 0)
	{
		UNKNOWN_FOG_FLAG_MACRO(0);
		late_z_ofs___ = -47952.0f;
		late_DrawSprite3D(sp, n, atr, 1);
		UNKNOWN_FOG_FLAG_MACRO(1);
	}
	if (loop_count != 0)
		return;
	if ((unsigned long)sp < 0x100000)
		return;
	if (isTextureNG(sp->tlist, 1) != 0)
		return;
	njDrawSprite3D(sp, n, atr);
}

// FUNCTION: SADX 0x004a2660
void saSetSpriteZOffset(float zoffset)
{
	sa_s3_z_ofs = zoffset;
}

// FUNCTION: SADX 0x004a2670
void saDrawSprite3D(struct NJS_SPRITE *r4_sp, int r5_n, unsigned long r6_attr)
{
	if (loop_count)
		return;
	late_s3_z_ofs = sa_s3_z_ofs;
	late_DrawSprite3D(r4_sp, r5_n, r6_attr, 0);
	late_s3_z_ofs = 0.0f;
}

// FUNCTION: SADX 0x004a26b0
void late_init()
{
	if (late_memBuf != 0)
	{
		syFree(late_memBuf);
	}
	late_memSz = 0x88000;
	late_memBuf = (unsigned char *)syMalloc(0x88000);
	late_memEnd = late_memBuf + 0x88000;
	FUN_004a2960();
	FUN_004a27c0();
}

// FUNCTION: SADX 0x004a2710
void *late_alloca(unsigned int sz)
{
	unsigned char *local_8;

	local_8 = 0;
	sz = (sz + 0x1f) & 0xffffffe0;
	if (late_mem + sz <= late_memEnd)
	{
		local_8 = late_mem;
		late_mem = late_mem + sz;
	}
	else
	{
		if (late_mem_over_flag == 0)
		{
			___OutputDebugString("late_alloca() : not enough memory!\n");
			late_mem_over_flag = 1;
		}
	}
	return local_8;
}

// FUNCTION: SADX 0x004a2780
void FUN_004a2780(int param_1)
{
	param_1 = param_1 + 0x1f & 0xffffffe0;
	if (late_mem - param_1 >= late_memBuf)
	{
		late_mem = late_mem - param_1;
	}
	else
	{
		late_mem = late_memBuf;
	}
}

// FUNCTION: SADX 0x004a27c0
void FUN_004a27c0()
{
	FUN_004a2800();
	ResetMaterial();
	FUN_004a29c0();
	FUN_005b5aa0();
	loop_count = 0;
	chaos7_model_num = 0;
	chaos7_mesh_num = 0;
}

// FUNCTION: SADX 0x004a2800
void FUN_004a2800(void)
{
	late_mem = (unsigned char *)((unsigned int)(late_memBuf + 0x1f) & 0xffffffe0);
	memset(late_memBuf, 0, late_memSz);
	late_mem_over_flag = 0;
}

// FUNCTION: SADX 0x004a2840
void late_DrawShadowObject(struct obj *obj, float clipScl)
{
	float local_8;
	local_8 = late_z_ofs___;
	late_z_ofs___ = -27952.0f;
	late_DrawObjectClip(obj, 6, clipScl);
	late_z_ofs___ = local_8;
}

// FUNCTION: SADX 0x004a2880
void late_DrawShadowModel(struct NJS_MODEL *mdl, float clipScl)
{
	float local_8;
	local_8 = late_z_ofs___;
	late_z_ofs___ = -27952.0;
	late_DrawModelClip(mdl, 6, clipScl);
	late_z_ofs___ = local_8;
}

// FUNCTION: SADX 0x004a28c0
void late_reset_far_z()
{
	late_far_z = late_far_z_dflt;
}

// FUNCTION: SADX 0x004a28f0
void late_set_far_z(float nor, float ex, float mesh)
{
	if (nor >= 0.0f)
	{
		nor = -3000.0f;
	}
	if (ex >= 0.0f)
	{
		ex = -1200.0f;
	}
	if (mesh >= 0.0f)
	{
		mesh = -1200.0f;
	}
	late_far_z.nor = nor;
	(&late_far_z)->ex = ex;
	(&late_far_z)->mesh = mesh;
}

// FUNCTION: SADX 0x004a2960
void FUN_004a2960()
{
	if (((void)0, 0) == 7)
	{
		late_far_z_chaos = late_far_z_chaos7;
	}
	else
	{
		late_far_z_chaos = late_far_z_chaos0;
	}
}

// FUNCTION: SADX 0x004a29c0
void FUN_004a29c0(void)
{
	npSetZCompare();
	njSetZUpdateMode(1);
	gjGXSetBlendMode(1);
	lig_resetGjPaletteNo(0);
	FUN_004a3890();
	late_reset_far_z();
	njSetConstantMaterial(&cur_argb);
	late_execMode = 0;
}

// FUNCTION: SADX 0x004a2a10
void late_execCancel()
{
	late_execMode = 2;
}

// FUNCTION: SADX 0x004a2a20
void late_execCancelNoErase()
{
	late_execMode = 1;
}

// FUNCTION: SADX 0x004a3890
void FUN_004a3890()
{
	char *local_8;
	for (local_8 = (char *)late_zentry; local_8 != (char *)late_zentry + 0x4000; local_8 += 8)
	{
		*(int *)local_8 = (int)local_8;
		*(int *)(local_8 + 4) = (int)local_8;
	}
}

// FUNCTION: SADX 0x004a38d0
static __inline void *late_addZEntry(float z, struct LATE_LNK *a, int md)
{
	int local_ci;
	int local_8g;
	char *local_18;
	char *local_14;
	char *local_10;

	local_8g = 0;
	*(float *)((char *)a + 4) = z;
	local_ci = (int)(z + 2048.0 + late_z_ofs___);
	if ((*(unsigned char *)((char *)a + 8) & 0x10) == 0)
		local_ci += 8;
	if (local_ci > 0x7fe)
	{
		*(float *)((char *)a + 4) = z + late_z_ofs___;
		if (md == 1 && local_ci >= 10000)
		{
			local_ci = 0x7ff;
			local_8g = 1;
		}
		else
			local_ci = 0x7fe;
	}
	else if (local_ci < 5)
	{
		*(float *)((char *)a + 4) = z + late_z_ofs___;
		if (local_ci > -7952)
			local_ci = 4;
		else if (local_ci > -17952)
			local_ci = 3;
		else if (local_ci > -27952)
			local_ci = 2;
		else if (local_ci > -37952)
			local_ci = 1;
		else
			local_ci = 0;
		local_8g = 1;
		md = local_8g;
	}
	local_10 = (char *)late_zentry + local_ci * 8;
	for (local_18 = local_10, local_14 = *(char **)local_10; local_14 != local_10;
		local_18 = local_14, local_14 = *(char **)local_14)
	{
		if (*(float *)((char *)a + 4) < *(float *)(local_14 + 4))
		{
			*(char **)a = local_14;
			*(struct LATE_LNK **)local_18 = a;
			break;
		}
	}
	if (local_14 == local_10)
	{
		*(char **)a = local_10;
		*(struct LATE_LNK **)local_18 = a;
		*(struct LATE_LNK **)(local_10 + 4) = a;
	}
	return a;
}

// FUNCTION: SADX 0x004a3a50
static __inline void *late_setOdr(int sz, int odr, int no, int flgs)
{
	int local_8g;
	void *local_cg;
	NJS_ARGB *local_10g;

	if (late_execMode != 0)
		return 0;
	if (flgs & 8)
		return 0;
	local_cg = late_alloca(sz);
	if (local_cg == 0)
		return 0;
	*(unsigned char *)((char *)local_cg + 8) = gu8FogEnbale << 5 | (flgs & 1) << 4 | odr;
	*(unsigned short *)((char *)local_cg + 0xa) = no;
	*(NJS_TEXLIST **)((char *)local_cg + 0xc) = njds_texList;
	*(unsigned char *)((char *)local_cg + 9) = njds_alpMode;
	*(int *)((char *)local_cg + 0x20) = _nj_control_3d_flag_;
	*(int *)((char *)local_cg + 0x24) = _nj_constant_attr_and_;
	*(int *)((char *)local_cg + 0x28) = _nj_constant_attr_or_;
	local_10g = (flgs & 2) ? &black_argb : &cur_argb;
	*(NJS_ARGB *)((char *)local_cg + 0x10) = *local_10g;
	local_8g = lig_curGjPaletteNo___;
	if (flgs & 4)
		*(unsigned short *)((char *)local_cg + 0xa) |= 0x8000;
	*(unsigned char *)((char *)local_cg + 8) |= local_8g << 6;
	return local_cg;
}

// STUB: SADX 0x004a3b80
int late_setPo2D(struct LATE_PO2D_RQ *s, struct NJS_POINT2COL *p, int n, float pri, unsigned long atr)
{
	return (int)0;
}

// FUNCTION: SADX 0x004a3cf0
static float nlateBegin2D(int flgs, float pri)
{
	if (pri >= 10000.0 || (flgs & 0x10))
	{
		UNKNOWN_ZUPDATE_MACRO(7, 0);
	}
	else if ((flgs & 1) == 0)
	{
		UNKNOWN_ZUPDATE_MACRO(3, 0);
	}
	else
	{
		UNKNOWN_ZUPDATE_MACRO(3, 1);
	}
	njSetConstantMaterial((flgs & 2) ? &black_argb : &cur_argb);
	if (pri > -1.0)
		pri = -1.0f;
	return pri;
}

// STUB: SADX 0x004a3db0
void late_DrawLine3D(struct NJS_POINT3COL *p, int n, unsigned long atr, int flgs)
{
}

// FUNCTION: SADX 0x004a3ea0
int late_setPo3D(struct LATE_PO3D_RQ *s, struct NJS_POINT3COL *p, int n, unsigned long atr)
{
	int local_8;

	*(unsigned long *)((char *)s + 0x80) = atr;
	*(int *)((char *)s + 0x84) = njds_texNum;
	*(struct NJS_POINT3COL *)((char *)s + 0x30) = *p;
	if (p->p != 0)
	{
		*(int *)((char *)s + 0x30) = (int)late_alloca(n * 0xc);
		if (*(int *)((char *)s + 0x30) == 0)
		{
			return 0;
		}
		memcpy(*(void **)((char *)s + 0x30), p->p, n * 0xc);
	}
	if (p->col != 0)
	{
		*(int *)((char *)s + 0x34) = (int)late_alloca(n * 4);
		if (*(int *)((char *)s + 0x34) == 0)
		{
			return 0;
		}
		for (local_8 = 0; local_8 < n; local_8++)
		{
			((int *)(*(int *)((char *)s + 0x34)))[local_8] = ((int *)p->col)[local_8];
		}
	}
	if (p->tex != 0)
	{
		*(int *)((char *)s + 0x38) = (int)late_alloca(n * 4);
		if (*(int *)((char *)s + 0x38) == 0)
		{
			return 0;
		}
		memcpy(*(void **)((char *)s + 0x38), p->tex, n * 4);
	}
	if ((atr & 0x80000000) == 0)
	{
		*(int *)((char *)s + 0xc) = 0;
	}
	njGetMatrix((NJS_MATRIX *)((char *)s + 0x40));
	return 1;
}

// FUNCTION: SADX 0x004a4000
static void nlateBegin(int flgs)
{
	if ((flgs & 1) == 0)
	{
		UNKNOWN_ZUPDATE_MACRO(3, 0);
	}
	if (flgs & 0x10)
	{
		UNKNOWN_ZUPDATE_MACRO(7, 0);
	}
	njSetConstantMaterial((flgs & 2) ? &black_argb : &cur_argb);
}

// STUB: SADX 0x004a4070
void late_DrawTriangle3D(struct NJS_POINT3COL *p, int n, unsigned long atr, int flgs)
{
}

// STUB: SADX 0x004a4160
void late_DrawBoxFill2D(float x, float y, float x2, float y2, float pri, unsigned long argb, int flgs)
{
}

// STUB: SADX 0x004a43c0
void late_DrawPolygon3D(struct NJS_POINT3COL *p, int n, unsigned long atr, int flgs)
{
}

// PLACEHOLDER: UNKNOWN_PRI_INLINE: likely an inline function, since the frame of late_DrawSprite2D has room for its argument.
static __inline float UNKNOWN_PRI_INLINE(float param_1)
{
	if (param_1 >= -2.0 && param_1 < 10000.0)
		param_1 += 12048.0;
	return param_1;
}

// FUNCTION: SADX 0x004a44b0
void late_DrawSprite2D(NJS_SPRITE *sp, int n, float pri, unsigned long atr, int flgs)
{
	void *local_8g;

	if (loop_count != 0)
		return;
	if ((unsigned int)sp < 0x100000)
		return;
	if (isTextureNG(sp->tlist, 1) != 0)
		return;
	pri = UNKNOWN_PRI_INLINE(pri);
	local_8g = late_setOdr(0x98, 2, n, flgs);
	if (local_8g != 0)
	{
		*(float *)((char *)local_8g + 0x54) = pri;
		*(unsigned long *)((char *)local_8g + 0x50) = atr;
		*(NJS_SPRITE *)((char *)local_8g + 0x30) = *sp;
		njGetMatrix((NJS_MATRIX *)((char *)local_8g + 0x58));
		late_addZEntry(pri, (struct LATE_LNK *)local_8g, 1);
	}
	else
	{
		pri = nlateBegin2D(flgs, pri);
		njDrawSprite2D(sp, n, pri, atr);
		npSetZCompare();
		njSetZUpdateMode(1);
		ResetMaterial();
	}
}

// FUNCTION: SADX 0x004a45e0
void late_DrawSprite3D(NJS_SPRITE *sp, int n, unsigned long atr, int flgs)
{
	float local_ci;
	void *local_8g;

	if (loop_count != 0)
		return;
	if ((unsigned int)sp < 0x100000)
		return;
	if (isTextureNG(sp->tlist, 1) != 0)
		return;
	local_8g = late_setOdr(0x98, 3, n, flgs);
	if (local_8g != 0)
	{
		*(unsigned long *)((char *)local_8g + 0x50) = atr;
		*(NJS_SPRITE *)((char *)local_8g + 0x30) = *sp;
		njGetMatrix((NJS_MATRIX *)((char *)local_8g + 0x58));
		local_ci = sp->p.x * *(float *)((char *)local_8g + 0x60) + sp->p.y * *(float *)((char *)local_8g + 0x70)
			+ sp->p.z * *(float *)((char *)local_8g + 0x80) + *(float *)((char *)local_8g + 0x90);
		local_ci = -local_ci;
		late_addZEntry(local_ci + late_s3_z_ofs, (struct LATE_LNK *)local_8g, 0);
	}
	else
	{
		nlateBegin(flgs);
		njDrawSprite3D(sp, n, atr);
		npSetZCompare();
		njSetZUpdateMode(1);
		ResetMaterial();
	}
}

// STUB: SADX 0x004a4710
void late_SetFunc(void (*fnc)(void *), void *arg, float zprio, int flgs)
{
}

// FUNCTION: SADX 0x004a47d0
void late_DrawObjectClip(struct obj *obj, int flgs, float clipScl)
{
	if (loop_count != 0)
		return;
	if (isTextureNG(njds_texList, 0) != 0)
		return;
	lateDrawObject(obj, flgs, clipScl);
}

// FUNCTION: SADX 0x004a4820
void late_DrawObject(struct obj *obj, int flgs)
{
	if (loop_count != 0)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	lateDrawObject(obj, flgs, late_modelClipScl);
}

// STUB: SADX 0x004a4ff0
void late_DrawModelClip(struct NJS_MODEL *mdl, int flgs, float clipScl)
{
}

// FUNCTION: SADX 0x004a5080
void late_DrawModel(struct NJS_MODEL *mdl, int flgs)
{
	if (loop_count != 0)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	if (mdl != 0)
	{
		if (late_modelClipScl == 0.0f || mdl->r == 0.0f || dsCheckViewV(&mdl->center, mdl->r * late_modelClipScl) != 0)
		{
			lateDrawModel(mdl, flgs);
		}
	}
}

// FUNCTION: SADX 0x004a51f0
void late_DrawObjectClipEx(struct obj *obj, int flgs, float clipScl)
{
	if (loop_count != 0)
		return;
	if (isTextureNG(njds_texList, 0) != 0)
		return;
	DrawObjectClipEx(obj, flgs, clipScl);
}

// FUNCTION: SADX 0x004a5240
void late_DrawObjectEx(struct obj *obj, int flgs)
{
	if (loop_count != 0)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	DrawObjectClipEx(obj, flgs, late_modelClipScl);
}

// STUB: SADX 0x004a5a10
void late_DrawModelEx(struct NJS_MODEL *mdl, int flgs)
{
}

// STUB: SADX 0x004a5aa0
void late_DrawModelClipEx(struct NJS_MODEL *mdl, int flgs, float clipScl)
{
}

// FUNCTION: SADX 0x004a5c80
void FUN_004a5c80(struct obj *param_1, int param_2)
{
	if (loop_count != 0)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	DrawObjectMS(param_1, param_2, late_modelClipScl);
}

// FUNCTION: SADX 0x004a5cd0
void late_DrawObjectClipMS(struct obj *obj, int flgs, float clipScl)
{
	if (loop_count != 0)
		return;
	if (isTextureNG(njds_texList, 0) != 0)
		return;
	DrawObjectMS(obj, flgs, clipScl);
}

// STUB: SADX 0x004a64a0
void late_DrawModelMS(struct NJS_MODEL *mdl, int flgs)
{
}

// STUB: SADX 0x004a6530
void late_DrawModelClipMS(struct NJS_MODEL *mdl, int flgs, float clipScl)
{
}

// FUNCTION: SADX 0x004a6900
float FUN_004a6900(void *param_1, float *param_2)
{
	float local_8 = *(float *)((char *)param_1 + 8) * *param_2 + *(float *)((char *)param_1 + 0x18) * param_2[1] + *(float *)((char *)param_1 + 0x28) * param_2[2] + *(float *)((char *)param_1 + 0x38);
	return -local_8;
}

// FUNCTION: SADX 0x004a6940
void late_DrawObjectMesh(struct obj *obj, int flgs)
{
	if (loop_count != 0)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	DrawObjectClipMesh(obj, flgs, late_modelClipScl);
}

// FUNCTION: SADX 0x004a6990
void late_DrawObjectClipMesh(struct obj *obj, int flgs, float clipScl)
{
	if (loop_count != 0)
		return;
	if (isTextureNG(njds_texList, 0) != 0)
		return;
	DrawObjectClipMesh(obj, flgs, clipScl);
}

// STUB: SADX 0x004a7160
void late_DrawModelMesh(struct NJS_MODEL *mdl, int flgs)
{
}

// STUB: SADX 0x004a71f0
void late_DrawModelClipMesh(struct NJS_MODEL *mdl, int flgs, float clipScl)
{
}

// FUNCTION: SADX 0x004a7620
void CHAOS_SetChaosNo(int no)
{

	late_chaos_no = no;
	if (no == 7)
	{
		late_far_z_chaos = late_far_z_chaos7;
	}
	else
	{
		late_far_z_chaos = late_far_z_chaos0;
	}
	DAT_05b3df04 = 0;
	late_suimen_draw_flag = 0;
	late_suimen_draw_chaos4_flag = 0;
	CHAOS_flgs = 0;
	CHAOS_meshMode = 0;
	switch (no)
	{
	case 4:
		late_suimen_draw_flag = 1;
		late_suimen_draw_chaos4_flag = 1;
		CHAOS_flgs = 1;
		break;
	case 7:
		late_suimen_draw_flag = 1;
		DAT_05b3df04 = CHAOS7_MsZofsFnc;
		break;
	}
}

// FUNCTION: SADX 0x004a76f0
float CHAOS7_MsZofsFnc(struct LATE_MDL_RQ *mrq, const struct NJS_MODEL *m, float z)
{
	switch (m->mats[0].attr_texId & 0xffff)
	{
		case 0:
			*(unsigned char *)((char *)mrq + 8) |= 0x10;
			return z + 10.0f;
		case 1:
			*(unsigned char *)((char *)mrq + 8) |= 0x10;
			return z - 300.0f;
		case 6:
		case 7:
			*(unsigned char *)((char *)mrq + 8) |= 0x10;
			return z - 200.0f;
	}
	if (m == model_c7_kihon_chaos7_c7_ago_u2_in || m == model_c7_kihon_chaos7_c7_ago_u1_in || m == model_c7_kihon_chaos7_c7_ago_t_in || m == model_c7_kihon_chaos7_c7_ago_u1 || m == model_c7_kihon_chaos7_c7_eye || m == model_c7_kihon_chaos7_c7_ago_t || m == model_c7_kihon_chaos7_c7_head_in || m == model_c7_kihon_chaos7_c7_head)
	{
		*(unsigned char *)((char *)mrq + 8) |= 0x10;
	}
	return z;
}

// FUNCTION: SADX 0x004a7800
void CHAOS_SetMeshMode(int sw)
{
	CHAOS_meshMode = sw;
}

// FUNCTION: SADX 0x004a7810
void CHAOS_DrawModel(struct NJS_MODEL *m)
{
	late_calc_zofs_func_MS = DAT_05b3df04;
	late_far_z = late_far_z_chaos;
	if ((char)late_suimen_draw_chaos4_flag != 0)
	{
		late_z_ofs___ = -7952.0f;
	}
	if ((char)CHAOS_meshMode != 0)
	{
		late_DrawModelMesh(m, CHAOS_flgs | 0x8000);
	}
	else
	{
		late_DrawModelMS(m, CHAOS_flgs);
	}
	if (late_suimen_draw_flag != 0)
	{
		late_z_ofs___ = 0.0f;
	}
	late_far_z = late_far_z_dflt;
	late_calc_zofs_func_MS = 0;
}

// FUNCTION: SADX 0x004a78d0
void CHAOS_DrawObject(struct obj *o)
{
	late_calc_zofs_func_MS = DAT_05b3df04;
	late_far_z = late_far_z_chaos;
	if ((char)late_suimen_draw_chaos4_flag != 0)
	{
		late_z_ofs___ = -7952.0f;
	}
	FUN_004a5c80(o, CHAOS_flgs);
	if (late_suimen_draw_flag != 0)
	{
		late_z_ofs___ = 0.0f;
	}
	late_far_z = late_far_z_dflt;
	late_calc_zofs_func_MS = 0;
}

// FUNCTION: SADX 0x004a7970
void CHAOS_Action(struct NJS_ACTION *a, float fr)
{
	late_calc_zofs_func_MS = DAT_05b3df04;
	late_far_z = late_far_z_chaos;
	if ((char)late_suimen_draw_chaos4_flag != 0)
	{
		late_z_ofs___ = -7952.0f;
	}
	late_ActionMS(a, fr, CHAOS_flgs);
	if (late_suimen_draw_flag != 0)
	{
		late_z_ofs___ = 0.0f;
	}
	late_far_z = late_far_z_dflt;
	late_calc_zofs_func_MS = 0;
}

// FUNCTION: SADX 0x004a7a10
void CHAOS_DrawShapeMotion(struct obj *o, struct NJS_MOTION *m, struct NJS_MOTION *shp, float fr)
{
	late_calc_zofs_func_MS = DAT_05b3df04;
	late_far_z = late_far_z_chaos;
	if ((char)late_suimen_draw_chaos4_flag != 0)
	{
		late_z_ofs___ = -7952.0f;
	}
	FUN_004a9a50(o, m, shp, fr, CHAOS_flgs);
	if (late_suimen_draw_flag != 0)
	{
		late_z_ofs___ = 0.0f;
	}
	late_far_z = late_far_z_dflt;
	late_calc_zofs_func_MS = 0;
}

// FUNCTION: SADX 0x004a7ac0
void njMotionData0(struct obj *obj)
{
	(*_nj_motion_translate_)(obj);
	(*_nj_motion_rotate_)(obj);
	(*_nj_motion_scale_)(obj);
}

// FUNCTION: SADX 0x004a7af0
void njMotionData1(struct obj *obj)
{
	void **local_8;

	local_8 = (void **)_nj_motion_data_info_.mdata;
	_nj_motion_data_info_.key = local_8;
	_nj_motion_data_info_.nbkeys = (unsigned long *)(local_8 + 1);
	_nj_motion_data_info_.cnt = 0;
	(*_nj_motion_translate_)(obj);
	(*_nj_motion_rotate_)(obj);
	(*_nj_motion_scale_)(obj);
	local_8 += 2;
	_nj_motion_data_info_.mdata = local_8;
}

// FUNCTION: SADX 0x004a7b60
void njMotionData2(struct obj *obj)
{
	void **local_8;

	local_8 = (void **)_nj_motion_data_info_.mdata;
	_nj_motion_data_info_.key = local_8;
	_nj_motion_data_info_.nbkeys = (unsigned long *)(local_8 + 2);
	_nj_motion_data_info_.cnt = 0;
	_nj_motion_translate_(obj);
	_nj_motion_rotate_(obj);
	_nj_motion_scale_(obj);
	local_8 += 4;
	_nj_motion_data_info_.mdata = local_8;
}

// FUNCTION: SADX 0x004a7bd0
void njMotionData3(struct obj *obj)
{
	void **iVar1;
	iVar1 = (void **)_nj_motion_data_info_.mdata;
	_nj_motion_data_info_.key = iVar1;
	_nj_motion_data_info_.nbkeys = (unsigned long *)(iVar1 + 3);
	_nj_motion_data_info_.cnt = 0;
	_nj_motion_translate_(obj);
	_nj_motion_rotate_(obj);
	_nj_motion_scale_(obj);
	iVar1 += 6;
	_nj_motion_data_info_.mdata = iVar1;
	return;
}

// FUNCTION: SADX 0x004a7c40
void njMotionData4(struct obj *obj)
{
	void **iVar1;

	iVar1 = (void **)_nj_motion_data_info_.mdata;
	_nj_motion_data_info_.key = iVar1;
	_nj_motion_data_info_.nbkeys = (unsigned long *)(iVar1 + 4);
	_nj_motion_data_info_.cnt = 0;
	_nj_motion_translate_(obj);
	_nj_motion_rotate_(obj);
	_nj_motion_scale_(obj);
	iVar1 = iVar1 + 8;
	_nj_motion_data_info_.mdata = iVar1;
}

// FUNCTION: SADX 0x004a7cb0
void FUN_004a7cb0(struct obj *param_1, struct NJS_MOTION *param_2, float param_3)
{
	DrawMotion(param_1, param_2, param_3, 0, 0, ___DrawModel);
}

// FUNCTION: SADX 0x004a7ce0
void ___DrawModel(struct NJS_MODEL *model)
{
	if (((unsigned long)model < 0x100000) == 0)
	{
		if ((signed char)lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
		{
			dsSimpleDrawModel(model);
		}
		else
		{
			njDrawModel(model);
		}
	}
}

// FUNCTION: SADX 0x004a7d20
void DrawMotion(struct obj *object, struct NJS_MOTION *motion, float frame, int flgs, float clpScl, void *drwMdlFnc)
{
	if (loop_count != 0)
	{
		return;
	}
	if ((unsigned long)object < 0x100000 || (unsigned long)motion < 0x100000)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	___DrawModel_func = (void (*)(const struct NJS_MODEL *, int, float))drwMdlFnc;
	DAT_05b3df24 = flgs;
	___DrawModel_scl = 0.0f;
	motion_init_param(motion, frame);
	set_motion_func(object);
	dsPushPopMotion(object);
	___DrawModel_scl = 0.0f;
}

// STUB: SADX 0x004a7db0
void dsPushPopMotion(struct obj *obj)
{
}

// FUNCTION: SADX 0x004a7f60
static __inline void motion_init_param(struct NJS_MOTION *motion, float frame)
{
	float local_8g;
	unsigned long local_cg;

	local_8g = frame;
	if (motion != 0)
	{
		local_cg = motion->nbFrame;
		local_8g -= (float)((unsigned long)frame / local_cg * local_cg);
		DAT_05b39e84 = motion->inp_fn & ~0xc0;
		DAT_05b39e14 = motion->type;
		_nj_motion_data_info_.mdata = motion->mdata;
		_nj_motion_data_info_.nbframes = motion->nbFrame;
	}
	else
	{
		DAT_05b39e84 = 0;
		DAT_05b39e14 = 0;
	}
	_nj_motion_data_info_.frame = local_8g;
	_nj_motion_data_info_.cnt = 0;
	_nj_motion_data_info_.mtrx = 0;
}

// FUNCTION: SADX 0x004a8020
void set_motion_func(struct obj *object)
{
	_nj_motion_data_func_ = motion_data_func_table[DAT_05b39e84];
	if ((DAT_05b39e14 & 1) != 0)
	{
		_nj_motion_translate_ = MotionIntTranslate;
	}
	else
	{
		_nj_motion_translate_ = MotionObjTranslate;
	}
	if ((DAT_05b39e14 & 2) != 0)
	{
		if ((object->evalflags & 0x20) != 0)
		{
			_nj_motion_rotate_ = MotionIntRotateZXY;
		}
		else
		{
			_nj_motion_rotate_ = MotionIntRotateXYZ;
		}
	}
	else
	{
		if ((object->evalflags & 0x20) != 0)
		{
			_nj_motion_rotate_ = MotionObjRotateZXY;
		}
		else
		{
			_nj_motion_rotate_ = MotionObjRotateXYZ;
		}
	}
	if ((DAT_05b39e14 & 4) != 0)
	{
		_nj_motion_scale_ = MotionIntScale;
	}
	else
	{
		_nj_motion_scale_ = MotionObjScale;
	}
}

// STUB: SADX 0x004a80d0
void MotionIntTranslate(struct obj *obj)
{
}

// STUB: SADX 0x004a8200
void LinearMotionF(struct NJS_MKEY_F *key, unsigned long keyno, unsigned long n, float *dst)
{
}

// STUB: SADX 0x004a8410
void MotionIntRotateXYZ(struct obj *obj)
{
}

// STUB: SADX 0x004a8530
void LinearMotionA(struct NJS_MKEY_A *key, unsigned long keyno, unsigned long n, long *dst)
{
}

// STUB: SADX 0x004a8620
void MotionIntRotateZXY(struct obj *obj)
{
}

// FUNCTION: SADX 0x004a8740
void MotionObjTranslate(struct obj *obj)
{
	FUN_0067d830(0, obj->pos[0], obj->pos[1], obj->pos[2]);
}

// FUNCTION: SADX 0x004a8770
void MotionObjRotateXYZ(struct obj *obj)
{
	njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
}

// FUNCTION: SADX 0x004a87a0
void MotionObjRotateZXY(struct obj *obj)
{
	njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
}

// FUNCTION: SADX 0x004a87d0
void MotionObjScale(struct obj *obj)
{
	FUN_0067d2d0(0, obj->scl[0], obj->scl[1], obj->scl[2]);
}

// FUNCTION: SADX 0x004a8800
void FUN_004a8800(struct obj *param_1, struct NJS_MOTION *param_2, float param_3, float param_4)
{
	DrawMotion(param_1, param_2, param_3, 0, param_4, ___DrawModel);
}

// FUNCTION: SADX 0x004a8830
void late_DrawMotionClip(struct obj *object, struct NJS_MOTION *motion, float frame, int flgs, float clipScl)
{
	DrawMotion(object, motion, frame, flgs, clipScl, lateDrawModel);
}

// FUNCTION: SADX 0x004a8860
void late_DrawMotionClipEx(struct obj *object, struct NJS_MOTION *motion, float frame, int flgs, float clipScl)
{
	DrawMotion(object, motion, frame, flgs, clipScl, DrawModelEx);
}

// FUNCTION: SADX 0x004a8890
void late_DrawMotionClipMesh(struct obj *object, struct NJS_MOTION *motion, float frame, int flgs, float clipScl)
{
	DrawMotion(object, motion, frame, flgs, clipScl, DrawModelMesh);
}

// FUNCTION: SADX 0x004a88c0
void FUN_004a88c0(NJS_ACTION *param_1, float param_2)
{
	DrawAction(param_1, param_2, 0, 0.0, ___DrawModel);
}

// FUNCTION: SADX 0x004a88f0
static __inline void DrawAction(struct NJS_ACTION *action, float frame, int flgs, float clpScl, void *drwMdlFnc)
{
	struct NJS_MOTION *local_8g;
	struct obj *local_cg;

	if (loop_count != 0)
		return;
	if ((unsigned long)action < 0x100000)
		return;
	local_8g = action->motion;
	local_cg = action->object;
	if ((unsigned long)local_cg < 0x100000 || (unsigned long)local_8g < 0x100000)
		return;
	if (isTextureNG(njds_texList, 0) != 0)
		return;
	g_pSOCRender->FUN_0041a370(0);
	___DrawModel_func = (void (*)(const struct NJS_MODEL *, int, float))drwMdlFnc;
	DAT_05b3df24 = flgs;
	___DrawModel_scl = 0.0f;
	motion_init_param(local_8g, frame);
	set_motion_func(local_cg);
	dsPushPopMotion(local_cg);
	___DrawModel_scl = 0.0f;
	g_pSOCRender->FUN_0041a370(-1);
}

// FUNCTION: SADX 0x004a89c0
void ds_ActionClip(NJS_ACTION *action, float frame, float clipScl)
{
	DrawAction(action, frame, 0, clipScl, (void *)___DrawModel);
}

// FUNCTION: SADX 0x004a89f0
void late_Action(NJS_ACTION *action, float frame, int flgs)
{
	DrawAction(action, frame, flgs, 0.0, (void *)lateDrawModel);
}

// FUNCTION: SADX 0x004a8a20
void late_ActionClip(NJS_ACTION *action, float frame, int flgs, float clipScl)
{
	DrawAction(action, frame, flgs, clipScl, (void *)lateDrawModel);
}

// FUNCTION: SADX 0x004a8a50
void late_ActionEx(NJS_ACTION *action, float frame, int flgs)
{
	DrawAction(action, frame, flgs, 0.0f, (void *)DrawModelEx);
}

// FUNCTION: SADX 0x004a8a80
void late_ActionClipEx(struct NJS_ACTION *action, float frame, int flgs, float clipScl)
{
	DrawAction(action, frame, flgs, clipScl, (void *)DrawModelEx);
}

// FUNCTION: SADX 0x004a8ab0
void late_ActionMS(NJS_ACTION *action, float frame, int flgs)
{
	DrawAction(action, frame, flgs, 0.0, (void *)DrawModelMS);
}

// FUNCTION: SADX 0x004a8ae0
void late_ActionClipMS(NJS_ACTION *action, float frame, int flgs, float clipScl)
{
	DrawAction(action, frame, flgs, clipScl, (void *)DrawModelMS);
}

// FUNCTION: SADX 0x004a8b10
void late_ActionMesh(NJS_ACTION *action, float frame, int flgs)
{
	DrawAction(action, frame, flgs, 0.0, (void *)DrawModelMesh);
}

// FUNCTION: SADX 0x004a8b40
void late_ActionClipMesh(NJS_ACTION *action, float frame, int flgs, float clipScl)
{
	DrawAction(action, frame, flgs, clipScl, (void *)DrawModelMesh);
}

// STUB: SADX 0x004a8b70
void njShapeData0(struct obj *obj)
{
}

// STUB: SADX 0x004a8de0
float GetKeyframeData(const struct NJS_MKEY_P *key, unsigned long keyno, unsigned long n, float **dst1, float **dst2)
{
	return (float)0;
}

// FUNCTION: SADX 0x004a8e90
void FUN_004a8e90(float *param_1, float *param_2, float *param_3, float param_4)
{
	*param_3 = (1.0 - param_4) * *param_1 + *param_2 * param_4;
	param_3[1] = (1.0 - param_4) * param_1[1] + param_2[1] * param_4;
	param_3[2] = (1.0 - param_4) * param_1[2] + param_2[2] * param_4;
}

// STUB: SADX 0x004a8ef0
void njShapeData1n(struct obj *obj)
{
}

// FUNCTION: SADX 0x004a90c0
void InterpolatesNormal(const float *srca, const float *srcb, float *dst, float t)
{
	float local_8g;
	float local_cg;

	dst[0] = (1.0f - t) * srca[0] + srcb[0] * t;
	dst[1] = (1.0f - t) * srca[1] + srcb[1] * t;
	dst[2] = (1.0f - t) * srca[2] + srcb[2] * t;
	local_8g = dst[0] * dst[0] + dst[1] * dst[1] + dst[2] * dst[2];
	if (local_8g > 1e-5f)
	{
		local_cg = 1.0f / sqrtf(local_8g);
		dst[0] = dst[0] * local_cg;
		dst[1] = dst[1] * local_cg;
		dst[2] = dst[2] * local_cg;
	}
	else
	{
		dst[0] = 0.0f;
		dst[1] = 0.0f;
		dst[2] = 1.0f;
	}
}

// STUB: SADX 0x004a9660
void DrawShapeMotion(struct obj *object, struct NJS_MOTION *motion, struct NJS_MOTION *shape, float frame, int flgs, float clpScl, void *drawModel)
{
}

// FUNCTION: SADX 0x004a99c0
void ___dsDrawShapeMotion(const struct obj *object, const struct NJS_MOTION *motion, const struct NJS_MOTION *shape, float frame)
{
	DrawShapeMotion((struct obj *)object, (struct NJS_MOTION *)motion, (struct NJS_MOTION *)shape, frame, 0, 0.0f, (void *)&___DrawModel);
}

// FUNCTION: SADX 0x004a99f0
void late_DrawShapeMotion(struct obj *object, struct NJS_MOTION *motion, struct NJS_MOTION *shape, float frame, int flgs)
{
	DrawShapeMotion(object, motion, shape, frame, flgs, 0.0, lateDrawModel);
}

// FUNCTION: SADX 0x004a9a20
void late_DrawShapeMotionEx(struct obj *object, struct NJS_MOTION *motion, struct NJS_MOTION *shape, float frame, int flgs)
{
	DrawShapeMotion(object, motion, shape, frame, flgs, 0.0f, DrawModelEx);
}

// FUNCTION: SADX 0x004a9a50
void FUN_004a9a50(struct obj *param_1, struct NJS_MOTION *param_2, struct NJS_MOTION *param_3, float param_4, int param_5)
{
	DrawShapeMotion(param_1, param_2, param_3, param_4, param_5, 0.0f, DrawModelMS);
}

// FUNCTION: SADX 0x004a9a80
void late_DrawShapeMotionMesh(struct obj *object, struct NJS_MOTION *motion, struct NJS_MOTION *shape, float frame, int flgs)
{
	DrawShapeMotion(object, motion, shape, frame, flgs, 0.0f, DrawModelMesh);
}

// FUNCTION: SADX 0x004a9ab0
void MotLnkData0(struct obj *obj)
{
	DAT_05b39e78[motlnk_current_data](obj);
	DAT_05b39e08[motlnk_current_data](obj);
	DAT_05b3dee4[motlnk_current_data](obj);
}

// FUNCTION: SADX 0x004a9b00
void MotLnkData1(struct obj *obj)
{
	int local_8;
	local_8 = *(int *)DAT_05b39e30[motlnk_current_data];
	*(int *)(DAT_05b39e30[motlnk_current_data] + 0x14) = local_8;
	*(int *)(DAT_05b39e30[motlnk_current_data] + 0x18) = local_8 + 4;
	*(int *)(DAT_05b39e30[motlnk_current_data] + 8) = 0;
	DAT_05b39e78[motlnk_current_data](obj);
	DAT_05b39e08[motlnk_current_data](obj);
	DAT_05b3dee4[motlnk_current_data](obj);
	local_8 += 8;
	*(int *)DAT_05b39e30[motlnk_current_data] = local_8;
}

// FUNCTION: SADX 0x004a9bb0
void MotLnkData2(struct obj *obj)
{
	int local_8;
	local_8 = *(int *)DAT_05b39e30[motlnk_current_data];
	*(int *)(DAT_05b39e30[motlnk_current_data] + 0x14) = local_8;
	*(int *)(DAT_05b39e30[motlnk_current_data] + 0x18) = local_8 + 8;
	*(int *)(DAT_05b39e30[motlnk_current_data] + 8) = 0;
	DAT_05b39e78[motlnk_current_data](obj);
	DAT_05b39e08[motlnk_current_data](obj);
	DAT_05b3dee4[motlnk_current_data](obj);
	local_8 = local_8 + 0x10;
	*(int *)DAT_05b39e30[motlnk_current_data] = local_8;
}

// FUNCTION: SADX 0x004a9c60
void MotLnkData3(struct obj *obj)
{
	int local_8;
	local_8 = *(int *)DAT_05b39e30[motlnk_current_data];
	*(int *)(DAT_05b39e30[motlnk_current_data] + 0x14) = local_8;
	*(int *)(DAT_05b39e30[motlnk_current_data] + 0x18) = local_8 + 0xc;
	*(int *)(DAT_05b39e30[motlnk_current_data] + 8) = 0;
	DAT_05b39e78[motlnk_current_data](obj);
	DAT_05b39e08[motlnk_current_data](obj);
	DAT_05b3dee4[motlnk_current_data](obj);
	local_8 += 0x18;
	*(int *)DAT_05b39e30[motlnk_current_data] = local_8;
}

// FUNCTION: SADX 0x004a9d10
void MotLnkData4(struct obj *obj)
{
	int local_8;

	local_8 = *(int *)DAT_05b39e30[motlnk_current_data];
	*(int *)(DAT_05b39e30[motlnk_current_data] + 0x14) = local_8;
	*(int *)(DAT_05b39e30[motlnk_current_data] + 0x18) = local_8 + 0x10;
	*(int *)(DAT_05b39e30[motlnk_current_data] + 8) = 0;
	DAT_05b39e78[motlnk_current_data](obj);
	DAT_05b39e08[motlnk_current_data](obj);
	DAT_05b3dee4[motlnk_current_data](obj);
	local_8 = local_8 + 0x20;
	*(int *)DAT_05b39e30[motlnk_current_data] = local_8;
}

// FUNCTION: SADX 0x004a9dc0
void ___dsDrawMotionLink(struct obj *object, struct NJS_MOTION_LINK *motionlink, float frame)
{
	DrawMotionLink(object, motionlink, frame, 0, 0.0f, ___DrawModel);
}

// STUB: SADX 0x004aa160
void FUN_004aa160(int param_1)
{
}

// STUB: SADX 0x004aa2b0
void FUN_004aa2b0(int param_1, int param_2, unsigned int param_3, float *param_4)
{
}

// STUB: SADX 0x004aa390
void FUN_004aa390(void *param_1)
{
}

// STUB: SADX 0x004aa630
void FUN_004aa630(int *param_1, int *param_2, int param_3, int param_4, int *param_5)
{
}

// FUNCTION: SADX 0x004aa720
void FUN_004aa720(float *param_1)
{
	DAT_05b39dc0[motlnk_current_data * 3] = param_1[2];
	DAT_05b39dc0[motlnk_current_data * 3 + 1] = param_1[3];
	DAT_05b39dc0[motlnk_current_data * 3 + 2] = param_1[4];
}

// FUNCTION: SADX 0x004aa770
void FUN_004aa770(struct NJS_POINT3 *param_1)
{
	DAT_05b39eb8[motlnk_current_data * 3] = *(int *)((char *)param_1 + 0x14);
	DAT_05b39eb8[motlnk_current_data * 3 + 1] = *(int *)((char *)param_1 + 0x18);
	DAT_05b39eb8[motlnk_current_data * 3 + 2] = *(int *)((char *)param_1 + 0x1c);
}

// FUNCTION: SADX 0x004aa7c0
void FUN_004aa7c0(float *param_1)
{
	DAT_05b3df0c[motlnk_current_data * 3] = param_1[8];
	DAT_05b3df10[motlnk_current_data * 3] = param_1[9];
	DAT_05b3df14[motlnk_current_data * 3] = param_1[10];
}

// FUNCTION: SADX 0x004aac20
void late_DrawMotionLinkEx(struct obj *object, struct NJS_MOTION_LINK *motionlink, float frame, int flgs)
{
	DrawMotionLink(object, motionlink, frame, flgs, 0.0f, DrawModelEx);
}

// FUNCTION: SADX 0x004aac50
void ___dsActionLink(NJS_ACTION_LINK *actionlink, float frame)
{
	ActionLink(actionlink, frame, 0, 0.0f, ___DrawModel);
}

// FUNCTION: SADX 0x004aaff0
void late_ActionLink(NJS_ACTION_LINK *actionlink, float frame, int flgs)
{
	ActionLink(actionlink, frame, flgs, 0.0, lateDrawModel);
}

// FUNCTION: SADX 0x004ab020
void late_ActionLinkEx(NJS_ACTION_LINK *actionlink, float frame, int flgs)
{
	ActionLink(actionlink, frame, flgs, 0.0f, DrawModelEx);
}

// FUNCTION: SADX 0x004ab050
void late_ActionLinkMesh(NJS_ACTION_LINK *actionlink, float frame, int flgs)
{
	ActionLink(actionlink, frame, flgs, 0.0f, DrawModelMesh);
}
