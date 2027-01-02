#include "decls.h"

// GLOBAL: SADX 0x05b3df28
static struct NJS_ARGB black_argb;

#include "../advertise.h"
#include <math.h>
#include "___draw.h"
#include <string.h>

// GLOBAL: SADX 0x05b39e88
static void (*_nj_motion_callback_)(struct obj *);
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
extern float DAT_05b3df0c[6];
extern long DAT_05b39eb8[9];
extern float DAT_05b39dc0[6];
extern int motlnk_current_data;
extern void (*DAT_05b39e78[2])(struct obj *);
extern void (*DAT_05b39e08[2])(struct obj *);
extern void (*DAT_05b3dee4[2])(struct obj *);
extern struct MOTLNK_INFO DAT_05b39e30[2];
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
extern unsigned short DAT_05b3df08;
extern float DAT_05b3defc;
extern int DAT_05b39e8c;
extern unsigned short DAT_05b39e80;
extern int DAT_05b39e28;
extern int DAT_05b39e00;
extern int DAT_05b39dfc;
extern int DAT_05b39de0;
extern int DAT_05b39ddc;
extern int DAT_05b39dd8;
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
extern struct NES_LIB_PARAM nesparam;
extern struct NJS_SCREEN _nj_screen_;
extern int late_execMode;
extern int lig_curGjPaletteNo___;
int isTextureNG(struct NJS_TEXLIST *tl, int numChk);
extern float sa_s3_z_ofs;

extern struct NJS_CAMERA View;
extern long ds_perspective_value;
extern struct NJS_ARGB cur_argb;
extern int njds_texNum;
extern unsigned char njds_alpMode;
extern unsigned char gu8FogEnbale;
extern int loop_count;
static __inline void *late_setOdr(int sz, int odr, int no, int flgs);

static __inline float UNKNOWN_PRI_INLINE(float param_1);
static __inline void LinearMotionF(struct NJS_MKEY_F *key, unsigned long keyno, unsigned long n, float *dst);

static __inline void LinearMotionA(struct NJS_MKEY_A *key, unsigned long keyno, unsigned long n, long *dst);
static __inline float GetKeyframeData(const struct NJS_MKEY_P *key, unsigned long keyno, unsigned long n, float **dst1, float **dst2);

static __inline void MotLnk_LinearMotionF(struct NJS_MKEY_F *key, unsigned long keyno, unsigned long n, float *dst);
static __inline void MotLnk_LinearMotionA(struct NJS_MKEY_A *key, unsigned long keyno, unsigned long n, long *dst);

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

// FUNCTION: SADX 0x004a0520
void ___njClipZ(float param_1, float param_2)
{
	njClipZ(param_1, param_2);
	param_1 = -_nj_near_clip_;
	param_2 = -_nj_far_clip_;
	clipZ_near = param_1;
	clipZ_far = param_2;
	if (View.n_clip != param_1 || View.f_clip != param_2)
	{
		View.n_clip = param_1;
		View.f_clip = param_2;
		Magic::MATH::Matrix4<float> local_44;
		param_1 = -param_1;
		param_2 = -param_2;
		g_pSOCRender->GetProjectionMatrix(local_44);
		local_44(2, 2) = param_2 / (param_2 - param_1);
		local_44(3, 2) = -local_44(2, 2) * param_1;
		g_pSOCRender->SetProjectionMatrix(local_44);
	}
}

// FUNCTION: SADX 0x004a0620
static __inline int FUN_004a0620(int param_1)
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
	local_ci = (fv.x + radius) * (nesparam.AspectX * _nj_screen_.dist) * local_24 + _nj_screen_.cx;
	if (local_ci < 0.0f)
	{
		return 0;
	}
	local_ci = (fv.x - radius) * (nesparam.AspectX * _nj_screen_.dist) * local_24 + _nj_screen_.cx;
	if (local_ci > ScreenRaitoX * 640.0f)
	{
		return 0;
	}
	local_8g = (fv.y - radius) * (-_nj_screen_.dist * nesparam.AspectY) * local_24 + _nj_screen_.cy;
	if (local_8g < 0.0f)
	{
		return 0;
	}
	local_8g = (fv.y + radius) * (-_nj_screen_.dist * nesparam.AspectY) * local_24 + _nj_screen_.cy;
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

// PLACEHOLDER: UNKNOWN_DRAW_MODEL_INLINE: likely an inline function, since the model pointers of DrawObjectClip lie between the bytes that the calls of FUN_004a1e90 reserve.
static __inline void UNKNOWN_DRAW_MODEL_INLINE(struct NJS_MODEL *param_1)
{
	if (((unsigned int)param_1 < 0x100000) == 0)
	{
		if (lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
		{
			dsSimpleDrawModel(param_1);
		}
		else
		{
			njDrawModel(param_1);
		}
	}
}

// FUNCTION: SADX 0x004a1530
void DrawObjectClip(struct obj *obj, float clipScl)
{
	unsigned long local_ci;
	float local_8g;

	while (obj != 0)
	{
		local_ci = obj->evalflags;
		local_8g = clipScl;
		switch (local_ci & 7)
		{
		case 0:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_ci & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_ci & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				UNKNOWN_DRAW_MODEL_INLINE(obj->model);
			}
			if ((local_ci & 0x10) == 0)
			{
				DrawObjectClip(obj->child, local_8g);
			}
			njPopMatrixEx();
			break;
		case 1:
			njPushMatrixEx();
			if ((local_ci & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_ci & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				UNKNOWN_DRAW_MODEL_INLINE(obj->model);
			}
			if ((local_ci & 0x10) == 0)
			{
				DrawObjectClip(obj->child, local_8g);
			}
			njPopMatrixEx();
			break;
		case 2:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_ci & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				UNKNOWN_DRAW_MODEL_INLINE(obj->model);
			}
			if ((local_ci & 0x10) == 0)
			{
				DrawObjectClip(obj->child, local_8g);
			}
			njPopMatrixEx();
			break;
		case 3:
			njPushMatrixEx();
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_ci & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				UNKNOWN_DRAW_MODEL_INLINE(obj->model);
			}
			if ((local_ci & 0x10) == 0)
			{
				DrawObjectClip(obj->child, local_8g);
			}
			njPopMatrixEx();
			break;
		case 4:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_ci & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_ci & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				UNKNOWN_DRAW_MODEL_INLINE(obj->model);
			}
			if ((local_ci & 0x10) == 0)
			{
				DrawObjectClip(obj->child, local_8g);
			}
			njPopMatrixEx();
			break;
		case 5:
			njPushMatrixEx();
			if ((local_ci & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_ci & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				UNKNOWN_DRAW_MODEL_INLINE(obj->model);
			}
			if ((local_ci & 0x10) == 0)
			{
				DrawObjectClip(obj->child, local_8g);
			}
			njPopMatrixEx();
			break;
		case 6:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_ci & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				UNKNOWN_DRAW_MODEL_INLINE(obj->model);
			}
			if ((local_ci & 0x10) == 0)
			{
				DrawObjectClip(obj->child, local_8g);
			}
			njPopMatrixEx();
			break;
		default:
			if ((local_ci & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				UNKNOWN_DRAW_MODEL_INLINE(obj->model);
			}
			if ((local_ci & 0x10) == 0)
			{
				DrawObjectClip(obj->child, local_8g);
			}
		}
		obj = obj->sibling;
	}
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

// FUNCTION: SADX 0x004a2440
void ds_DrawBoxFill2D(float x, float y, float x2, float y2, float pri, unsigned long argb)
{
	struct NJS_POINT2COL *local_14;
	int local_10;
	struct NJS_POINT2 *local_ci;
	union NJS_COLOR *local_8g;

	if ((gFogEmu.u8Emulation & 2) >> 1 != 0 && (gFogEmu.u8Emulation & 1) != 0 && gu8FogEnbale == 0)
	{
		UNKNOWN_FOG_FLAG_MACRO(0);
		late_z_ofs___ = -47952.0f;
		late_DrawBoxFill2D(x, y, x2, y2, pri, argb, 1);
		UNKNOWN_FOG_FLAG_MACRO(1);
	}
	if ((loop_count != 0) == 0)
	{
		local_14 = (struct NJS_POINT2COL *)late_alloca(0x10);
		local_ci = (struct NJS_POINT2 *)late_alloca(0x20);
		local_8g = (union NJS_COLOR *)late_alloca(0x10);
		local_10 = 0x22;
		local_14->p = local_ci;
		local_14->col = local_8g;
		local_14->tex = 0;
		local_14->num = 4;
		argb = argb;
		if ((argb & ~0xffffff) != 0xff000000)
		{
			local_10 |= 0x40;
		}
		local_ci->x = x;
		local_ci->y = y;
		local_8g->color = argb;
		local_ci[1].x = x;
		local_ci[1].y = y2;
		local_8g[1].color = argb;
		local_ci[2].x = x2;
		local_ci[2].y = y;
		local_8g[2].color = argb;
		local_ci[3].x = x2;
		local_ci[3].y = y2;
		local_8g[3].color = argb;
		if (pri > -1.0f)
		{
			pri = -1.0f;
		}
		___SAnjDrawPolygon2D(local_14, 4, pri, local_10);
	}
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

// FUNCTION: SADX 0x004a2a30
void late_exec()
{
	struct LATE_LNK *local_e4g;
	struct LATE_LNK *local_e0l;
	struct LATE_LNK *local_dcm;
	struct LATE_LNK *local_d8l;
	struct LATE_LNK *local_d4i;
	struct LATE_LNK *local_d0u;
	struct LATE_LNK *local_cc;
	struct LATE_LNK *local_c8k;
	float local_c4g;
	struct LATE_LNK *local_c0j;
	struct LATE_LNK *local_bch;
	struct LATE_LNK *local_b8;
	float local_b4;
	struct LATE_LNK *local_b0;
	struct LATE_LNK *local_ac;
	float local_a8i;
	struct LATE_LNK *local_a4z;
	struct LATE_LNK *local_a0g;
	struct NJS_MODEL *local_9cl;
	struct LATE_LNK *local_98m;
	int local_94p;
	struct LATE_LNK *local_90l;
	struct LATE_LNK *local_8cq;
	int local_88p;
	int local_84h;
	int local_80n;
	struct NJS_TEXLIST *local_7co;
	long local_78h;
	long local_74i;
	int local_70y;
	unsigned long local_6cl;
	int local_68;
	NJS_MATRIX local_64;
	int local_20g;
	unsigned long local_1cp;
	int local_18o;
	int local_14s;
	int local_10l;
	unsigned long local_ci;
	long local_8g;

	local_14s = -1;
	local_ci = _nj_control_3d_flag_;
	local_1cp = _nj_constant_attr_and_;
	local_6cl = _nj_constant_attr_or_;
	local_78h = lig_curGjPaletteNo___;
	local_70y = -1;
	local_10l = gu8FogEnbale;
	local_74i = ds_perspective_value;
	local_8g = local_74i;
	local_68 = gFogEmu.u8Emulation;
	ResetMaterial();
	if (loop_count != 0 || late_execMode != 0)
	{
		if (late_execMode == 2)
		{
			FUN_00422560(7);
			ds_DrawBoxFill2D(0.0f, 0.0f, ScreenRaitoX * 640.0f, ScreenRaitoY * 480.0f, -1.0f, 0xff000000);
			npSetZCompare();
		}
		late_execMode = 1;
		return;
	}
	late_execMode = 1;
	if (chaos7_model_max < chaos7_model_num)
	{
		chaos7_model_max = chaos7_model_num;
	}
	if (chaos7_mesh_max < chaos7_mesh_num)
	{
		chaos7_mesh_max = chaos7_mesh_num;
	}
	UNKNOWN_PALETTE_MACRO(0);
	njGetMatrix(&local_64);
	for (local_84h = (gFogEmu.u8Emulation & 2) >> 1 != 0 && (gFogEmu.u8Emulation & 1) != 0; local_84h >= 0; local_84h--)
	{
		for (local_80n = 0; local_80n < 0x800; local_80n++)
		{
			local_90l = late_zentry + local_80n;
			for (local_8cq = local_90l->lnk; local_8cq != local_90l; local_8cq = local_8cq->lnk)
			{
				local_98m = local_8cq;
				local_94p = *(unsigned char *)((char *)local_98m + 8);
				_nj_control_3d_flag_ = (unsigned long)local_98m[4].lnk;
				_nj_constant_attr_and_ = (unsigned long)local_98m[4].last;
				_nj_constant_attr_or_ = (int)local_98m[5].lnk | 0x800000;
				local_18o = *(unsigned short *)((char *)local_98m + 0xa);
				local_88p = *(unsigned char *)((char *)local_98m + 8) >> 6 & 3;
				if ((local_94p & 0x20) != 0 && (local_18o & 0x8000) == 0)
				{
					if ((gFogEmu.u8Emulation & 2) >> 1 != 0 && (gFogEmu.u8Emulation & 1) != 0 && local_84h != 1)
					{
						continue;
					}
					if (local_70y == 0)
					{
						___njFogEnable();
					}
					local_70y = 1;
				}
				else
				{
					if ((gFogEmu.u8Emulation & 2) >> 1 != 0 && (gFogEmu.u8Emulation & 1) != 0 && local_84h == 1)
					{
						continue;
					}
					if (local_70y != 0)
					{
						___njFogDisable();
					}
					local_70y = 0;
				}
				if (local_88p != local_14s)
				{
					if ((local_18o & 0x8000) != 0)
					{
						_nj_constant_attr_or_ = _nj_constant_attr_or_ | 0x2080000;
						local_88p = 0;
					}
					UNKNOWN_PALETTE_MACRO(local_88p);
					lig_setLight4gjpalNo(local_88p);
				}
				local_18o &= 0x7fff;
				local_20g = 1;
				njds_texList = (struct NJS_TEXLIST *)local_98m[1].last;
				local_7co = njds_texList;
				if (local_7co != 0 && isTextureNG(local_7co, 0) != 0)
				{
					local_20g = 0;
					local_7co = 0;
				}
				if (local_7co != 0)
				{
					njSetTexture(local_7co);
				}
				if (local_80n == 0x7ff)
				{
					UNKNOWN_ZUPDATE_MACRO(7, 0);
				}
				else if ((local_94p & 0x10) == 0)
				{
					UNKNOWN_ZUPDATE_MACRO(3, 0);
				}
				else
				{
					UNKNOWN_ZUPDATE_MACRO(3, 1);
				}
				njSetConstantMaterial((struct NJS_ARGB *)(local_98m + 2));
				njColorBlendingMode(0, *(unsigned char *)((char *)local_98m + 9) & 0xf);
				njColorBlendingMode(1, *(unsigned char *)((char *)local_98m + 9) >> 4 & 0xf);
				if ((gFogEmu.u8Emulation & 2) >> 1 != 0 && (gFogEmu.u8Emulation & 1) != 0)
				{
					UNKNOWN_FOG_FLAG_MACRO(0);
				}
				switch (local_94p & 0xf)
				{
				case 1:
					if (local_7co != 0)
					{
						local_a0g = local_98m;
						local_9cl = (struct NJS_MODEL *)local_a0g[5].last;
						if (local_74i != local_8g)
						{
							local_8g = local_74i;
							njSetPerspective(local_8g);
						}
						njSetMatrix(0, (NJS_MATRIX *)(local_a0g + 6));
						if (((unsigned int)(int)local_9cl < 0x100000) == 0)
						{
							if (lig_dbgFlg != 0 && lig_curGjPaletteNo___ <= 0)
							{
								dsSimpleDrawModel(local_9cl);
							}
							else
							{
								njDrawModel(local_9cl);
							}
						}
					}
					break;
				case 2:
					local_a4z = local_98m;
					local_a8i = *(float *)((char *)local_a4z + 0x54);
					if (isTextureNG((struct NJS_TEXLIST *)local_a4z[9].lnk, 1) != 0)
					{
						break;
					}
					if (local_8g != 0x31c7)
					{
						local_8g = 0x31c7;
						njSetPerspective(local_8g);
					}
					njSetMatrix(0, (NJS_MATRIX *)(local_a4z + 0xb));
					if (local_a8i > -1.0f)
					{
						local_a8i = -1.0f;
					}
					njDrawSprite2D((struct NJS_SPRITE *)(local_a4z + 6), local_18o, local_a8i, (unsigned long)local_a4z[0xa].lnk);
					break;
				case 3:
					local_ac = local_98m;
					if (isTextureNG((struct NJS_TEXLIST *)local_ac[9].lnk, 1) != 0)
					{
						break;
					}
					if (local_74i != local_8g)
					{
						local_8g = local_74i;
						njSetPerspective(local_8g);
					}
					njSetMatrix(0, (NJS_MATRIX *)(local_ac + 0xb));
					njDrawSprite3D((struct NJS_SPRITE *)(local_ac + 6), local_18o, (unsigned long)local_ac[0xa].lnk);
					break;
				case 0xe:
					local_b0 = local_98m;
					local_b4 = *(float *)((char *)local_b0 + 0x88);
					if (((int)local_b0[0x10].lnk & ~0x7fffffff) != 0 && local_98m[1].last != 0)
					{
						njSetTextureNum((unsigned long)local_b0[0x10].last);
					}
					if (local_8g != 0x31c7)
					{
						local_8g = 0x31c7;
						njSetPerspective(local_8g);
					}
					njSetMatrix(0, (NJS_MATRIX *)(local_b0 + 8));
					if (local_b4 > -1.0f)
					{
						local_b4 = -1.0f;
					}
					njDrawLine2D((struct NJS_POINT2COL *)(local_b0 + 6), local_18o, local_b4, (unsigned long)local_b0[0x10].lnk);
					break;
				case 4:
					local_b8 = local_98m;
					if (local_74i != local_8g)
					{
						local_8g = local_74i;
						njSetPerspective(local_8g);
					}
					if (((int)local_b8[0x10].lnk & ~0x7fffffff) != 0 && local_98m[1].last != 0)
					{
						njSetTextureNum((unsigned long)local_b8[0x10].last);
					}
					njSetMatrix(0, (NJS_MATRIX *)(local_b8 + 8));
					njDrawLine3D((struct NJS_POINT3COL *)(local_b8 + 6), local_18o, (unsigned long)local_b8[0x10].lnk);
					break;
				case 5:
					local_bch = local_98m;
					if (local_74i != local_8g)
					{
						local_8g = local_74i;
						njSetPerspective(local_8g);
					}
					if (((int)local_bch[0x10].lnk & ~0x7fffffff) != 0 && local_98m[1].last != 0)
					{
						njSetTextureNum((unsigned long)local_bch[0x10].last);
					}
					njSetMatrix(0, (NJS_MATRIX *)(local_bch + 8));
					njDrawTriangle3D((struct NJS_POINT3COL *)(local_bch + 6), local_18o, (unsigned long)local_bch[0x10].lnk);
					break;
				case 6:
					local_c0j = local_98m;
					local_c4g = *(float *)((char *)local_c0j + 0x88);
					if (((int)local_c0j[0x10].lnk & ~0x7fffffff) != 0 && local_98m[1].last != 0)
					{
						njSetTextureNum((unsigned long)local_c0j[0x10].last);
					}
					if (local_8g != 0x31c7)
					{
						local_8g = 0x31c7;
						njSetPerspective(local_8g);
					}
					njSetMatrix(0, (NJS_MATRIX *)(local_c0j + 8));
					if (local_c4g > -1.0f)
					{
						local_c4g = -1.0f;
					}
					___SAnjDrawPolygon2D((struct NJS_POINT2COL *)(local_c0j + 6), local_18o, local_c4g, (unsigned long)local_c0j[0x10].lnk);
					break;
				case 7:
					local_c8k = local_98m;
					if (local_74i != local_8g)
					{
						local_8g = local_74i;
						njSetPerspective(local_8g);
					}
					if (((int)local_c8k[0x10].lnk & ~0x7fffffff) != 0 && local_98m[1].last != 0)
					{
						njSetTextureNum((unsigned long)local_c8k[0x10].last);
					}
					njSetMatrix(0, (NJS_MATRIX *)(local_c8k + 8));
					njDrawPolygon3D((struct NJS_POINT3COL *)(local_c8k + 6), local_18o, (unsigned long)local_c8k[0x10].lnk);
					break;
				case 8:
					if (local_7co != 0)
					{
						local_cc = local_98m;
						if (local_74i != local_8g)
						{
							local_8g = local_74i;
							njSetPerspective(local_8g);
						}
						njSetMatrix(0, (NJS_MATRIX *)(local_cc + 6));
						FUN_004a88c0((struct NJS_ACTION *)local_cc[0xe].lnk, *(float *)((char *)local_cc + 0x74));
					}
					break;
				case 0xb:
					if (local_7co != 0)
					{
						local_d0u = local_98m;
						if (local_74i != local_8g)
						{
							local_8g = local_74i;
							njSetPerspective(local_8g);
						}
						njSetMatrix(0, (NJS_MATRIX *)(local_d0u + 6));
						___dsActionLink((struct NJS_ACTION_LINK *)&local_d0u[0xe].last, *(float *)((char *)local_d0u + 0x70));
					}
					break;
				case 9:
					if (local_20g != 0)
					{
						local_d4i = local_98m;
						if (local_8g != 0x31c7)
						{
							local_8g = 0x31c7;
							njSetPerspective(local_8g);
						}
						ds_DrawBoxFill2D(*(float *)((char *)local_d4i + 0x30), *(float *)((char *)local_d4i + 0x34), *(float *)((char *)local_d4i + 0x38), *(float *)((char *)local_d4i + 0x3c), *(float *)((char *)local_d4i + 0x40), (unsigned long)local_d4i[8].last);
					}
					break;
				case 0xa:
					if (local_7co != 0)
					{
						local_d8l = local_98m;
						if (local_74i != local_8g)
						{
							local_8g = local_74i;
							njSetPerspective(local_8g);
						}
						njSetMatrix(0, (NJS_MATRIX *)(local_d8l + 6));
						___dsDrawObject((struct obj *)local_d8l[5].last);
					}
					break;
				case 0xf:
					if (local_7co != 0)
					{
						local_dcm = local_98m;
						if (local_74i != local_8g)
						{
							local_8g = local_74i;
							njSetPerspective(local_8g);
						}
						njSetMatrix(0, (NJS_MATRIX *)(local_dcm + 6));
						DrawShapeMotion((struct obj *)local_dcm[0xe].last, (struct NJS_MOTION *)local_dcm[0xf].lnk, (struct NJS_MOTION *)local_dcm[0xf].last, *(float *)((char *)local_dcm + 0x70), (int)local_dcm[0x10].lnk, *(float *)((char *)local_dcm + 0x84), local_dcm[0x11].lnk);
					}
					break;
				case 0xc:
					local_e0l = local_98m;
					if (local_e0l[0xe].lnk != 0)
					{
						njSetMatrix(0, (NJS_MATRIX *)(local_e0l + 6));
						if (local_74i != local_8g)
						{
							local_8g = local_74i;
							njSetPerspective(local_8g);
						}
						UNKNOWN_ZUPDATE_MACRO(1, 1);
						((void (*)(struct LATE_LNK *))local_e0l[0xe].lnk)(local_e0l[0xe].last);
					}
					break;
				case 0xd:
					local_e4g = local_98m;
					if (local_8g != 0x31c7)
					{
						local_8g = 0x31c7;
						njSetPerspective(local_8g);
					}
					njSetMatrix(0, &local_64);
					njDrawTexture((struct NJS_TEXTURE_VTX *)local_e4g[0xe].lnk, (int)local_e4g[0xe].last, (int)local_e4g[0xf].lnk, (int)local_e4g[0xf].last);
				}
				gFogEmu.u8Emulation = (signed char)local_68;
			}
		}
	}
	njSetMatrix(0, &local_64);
	njds_texList = 0;
	___njSetConstantMaterial(&cur_argb);
	lig_resetGjPaletteNo(local_78h);
	lig_setLight4gjpalNo(local_78h);
	UNKNOWN_ZUPDATE_MACRO(1, 1);
	_nj_control_3d_flag_ = local_ci;
	_nj_constant_attr_and_ = local_1cp;
	_nj_constant_attr_or_ = local_6cl;
	if (local_8g != local_74i)
	{
		njSetPerspective(local_74i);
	}
	if (local_10l != 0)
	{
		___njFogEnable();
		return;
	}
	___njFogDisable();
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

// FUNCTION: SADX 0x004a3b80
static __inline int late_setPo2D(struct LATE_PO2D_RQ *s, struct NJS_POINT2COL *p, int n, float pri, unsigned long atr)
{
	int local_8;

	s->atr = atr;
	s->texNum = njds_texNum;
	s->p2c = *p;
	s->pri = pri;
	if (p->p != 0)
	{
		s->p2c.p = (struct NJS_POINT2 *)late_alloca(n << 3);
		if (s->p2c.p == 0)
		{
			return 0;
		}
		memcpy(s->p2c.p, p->p, n << 3);
	}
	if (p->col != 0)
	{
		s->p2c.col = (union NJS_COLOR *)late_alloca(n << 2);
		if (s->p2c.col == 0)
		{
			return 0;
		}
		for (local_8 = 0; local_8 < n; local_8++)
		{
			s->p2c.col[local_8].color = p->col[local_8].color;
		}
	}
	if (p->tex != 0)
	{
		s->p2c.tex = (union NJS_COLOR *)late_alloca(n << 2);
		if (s->p2c.tex == 0)
		{
			return 0;
		}
		memcpy(s->p2c.tex, p->tex, n << 2);
	}
	if ((atr & ~0x7fffffff) == 0)
	{
		s->cmn.texLst = 0;
	}
	njGetMatrix((NJS_MATRIX *)s->mtx);
	return 1;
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
static __inline int late_setPo3D(struct LATE_PO3D_RQ *s, struct NJS_POINT3COL *p, int n, unsigned long atr)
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

// FUNCTION: SADX 0x004a4070
void late_DrawTriangle3D(struct NJS_POINT3COL *p, int n, unsigned long atr, int flgs)
{
	struct LATE_PO3D_RQ *local_8;

	if (loop_count != 0)
	{
		return;
	}
	if ((atr & ~0x7fffffff) != 0)
	{
		if (isTextureNG(njds_texList, 0) != 0)
		{
			return;
		}
		if (isTextureNG(njds_texList, 1) != 0)
		{
			return;
		}
	}
	local_8 = (struct LATE_PO3D_RQ *)late_setOdr(0x88, 5, n, flgs);
	if (local_8 != 0)
	{
		if (late_setPo3D(local_8, p, n + 2, atr) == 0)
		{
			goto LAB_004a4121;
		}
		late_addZEntry((-local_8->mtx[0xe]), (struct LATE_LNK *)local_8, 0);
		return;
	}
LAB_004a4121:
	nlateBegin(flgs);
	njDrawTriangle3D(p, n, atr);
	npSetZCompare();
	njSetZUpdateMode(1);
	ResetMaterial();
}

// FUNCTION: SADX 0x004a4160
void late_DrawBoxFill2D(float x, float y, float x2, float y2, float pri, unsigned long argb, int flgs)
{
	float local_cg;
	struct LATE_LNK *local_8g;

	if (loop_count != 0)
	{
		return;
	}
	local_cg = pri;
	if (local_cg >= -2.0f && local_cg < 10000.0f)
	{
		local_cg += 12048.0f;
	}
	pri = local_cg;
	local_8g = (struct LATE_LNK *)late_setOdr(0x48, 9, 0, flgs);
	if (local_8g != 0)
	{
		*(float *)((char *)local_8g + 0x30) = x;
		*(float *)((char *)local_8g + 0x34) = y;
		*(float *)((char *)local_8g + 0x38) = x2;
		*(float *)((char *)local_8g + 0x3c) = y2;
		*(float *)((char *)local_8g + 0x40) = pri;
		local_8g[8].last = (struct LATE_LNK *)argb;
		local_8g[1].last = 0;
		late_addZEntry(pri, local_8g, 1);
		return;
	}
	pri = nlateBegin2D(flgs, pri);
	ds_DrawBoxFill2D(x, y, x2, y2, pri, argb);
	npSetZCompare();
	njSetZUpdateMode(1);
	ResetMaterial();
}

// FUNCTION: SADX 0x004a4280
void late_DrawPolygon2D(struct NJS_POINT2COL *p, int n, float pri, unsigned long atr, int flgs)
{
	struct LATE_PO2D_RQ *local_8g;

	if (loop_count != 0)
	{
		return;
	}
	if ((atr & ~0x7fffffff) != 0)
	{
		if (isTextureNG(njds_texList, 0) != 0)
		{
			return;
		}
		if (isTextureNG(njds_texList, 1) != 0)
		{
			return;
		}
	}
	pri = UNKNOWN_PRI_INLINE(pri);
	local_8g = (struct LATE_PO2D_RQ *)late_setOdr(0x8c, 6, n, flgs);
	if (local_8g != 0)
	{
		if (late_setPo2D(local_8g, p, n, pri, atr) == 0)
		{
			goto LAB_004a4368;
		}
		late_addZEntry(pri, (struct LATE_LNK *)local_8g, 1);
		return;
	}
LAB_004a4368:
	pri = nlateBegin2D(flgs, pri);
	___SAnjDrawPolygon2D(p, n, pri, atr);
	npSetZCompare();
	njSetZUpdateMode(1);
	ResetMaterial();
}

// FUNCTION: SADX 0x004a43c0
void late_DrawPolygon3D(struct NJS_POINT3COL *p, int n, unsigned long atr, int flgs)
{
	struct LATE_PO3D_RQ *local_8;

	if (loop_count != 0)
	{
		return;
	}
	if ((atr & ~0x7fffffff) != 0)
	{
		if (isTextureNG(njds_texList, 0) != 0)
		{
			return;
		}
		if (isTextureNG(njds_texList, 1) != 0)
		{
			return;
		}
	}
	local_8 = (struct LATE_PO3D_RQ *)late_setOdr(0x88, 7, n, flgs);
	if (local_8 != 0)
	{
		if (late_setPo3D(local_8, p, n, atr) == 0)
		{
			goto LAB_004a446e;
		}
		late_addZEntry((-local_8->mtx[0xe]), (struct LATE_LNK *)local_8, 0);
		return;
	}
LAB_004a446e:
	nlateBegin(flgs);
	njDrawPolygon3D(p, n, atr);
	npSetZCompare();
	njSetZUpdateMode(1);
	ResetMaterial();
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

// FUNCTION: SADX 0x004a4710
void late_SetFunc(void (*fnc)(void *), void *arg, float zprio, int flgs)
{
	struct LATE_LNK *local_8;

	if (loop_count != 0)
	{
		return;
	}
	if ((unsigned int)(int)fnc < 0x100000)
	{
		return;
	}
	local_8 = (struct LATE_LNK *)late_setOdr(0x78, 0xc, 0, flgs);
	if (local_8 != 0)
	{
		local_8[0xe].lnk = (struct LATE_LNK *)fnc;
		local_8[0xe].last = (struct LATE_LNK *)arg;
		njGetMatrix((NJS_MATRIX *)(local_8 + 6));
		if (zprio == -100000.0f)
		{
			zprio = -(*(float *)((char *)local_8 + 0x68));
		}
		late_addZEntry(zprio, local_8, 1);
		return;
	}
	nlateBegin(flgs);
	fnc(arg);
	npSetZCompare();
	njSetZUpdateMode(1);
	ResetMaterial();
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

// FUNCTION: SADX 0x004a4870
void lateDrawObject(struct obj *obj, int flgs, float clipScl)
{
	unsigned long local_cg;
	float local_8g;

	while (obj != 0)
	{
		local_cg = obj->evalflags;
		local_8g = clipScl;
		switch (local_cg & 7)
		{
		case 0:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				lateDrawModel(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				lateDrawObject(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 1:
			njPushMatrixEx();
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				lateDrawModel(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				lateDrawObject(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 2:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				lateDrawModel(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				lateDrawObject(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 3:
			njPushMatrixEx();
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				lateDrawModel(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				lateDrawObject(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 4:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				lateDrawModel(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				lateDrawObject(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 5:
			njPushMatrixEx();
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				lateDrawModel(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				lateDrawObject(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 6:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				lateDrawModel(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				lateDrawObject(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		default:
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				lateDrawModel(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				lateDrawObject(obj->child, flgs, local_8g);
			}
		}
		obj = obj->sibling;
	}
}

// FUNCTION: SADX 0x004a4ff0
void late_DrawModelClip(struct NJS_MODEL *mdl, int flgs, float clipScl)
{
	if (loop_count != 0)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	if (mdl != 0 && (clipScl == 0.0f || mdl->r == 0.0f || dsCheckViewV(&mdl->center, mdl->r * clipScl) != 0))
	{
		lateDrawModel(mdl, flgs);
	}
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

// FUNCTION: SADX 0x004a5110
void lateDrawModel(struct NJS_MODEL *mdl, int flgs)
{
	float local_cg;
	struct LATE_LNK *local_8g;

	local_8g = (struct LATE_LNK *)late_setOdr(0x70, 1, 0, flgs);
	if (local_8g != 0)
	{
		local_8g[5].last = (struct LATE_LNK *)mdl;
		njGetMatrix((NJS_MATRIX *)(local_8g + 6));
		local_cg = -(*(float *)((char *)local_8g + 0x68));
		if (local_cg > late_far_z.nor || (flgs & 1) == 0)
		{
			late_addZEntry(local_cg, local_8g, 0);
		}
		else
		{
			nlateBegin(flgs);
			___dsDrawModel(mdl);
			npSetZCompare();
			njSetZUpdateMode(1);
			ResetMaterial();
		}
		return;
	}
	nlateBegin(flgs);
	___dsDrawModel(mdl);
	npSetZCompare();
	njSetZUpdateMode(1);
	ResetMaterial();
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

// FUNCTION: SADX 0x004a5290
void DrawObjectClipEx(struct obj *obj, int flgs, float clipScl)
{
	unsigned long local_cg;
	float local_8g;

	while (obj != 0)
	{
		local_cg = obj->evalflags;
		local_8g = clipScl;
		switch (local_cg & 7)
		{
		case 0:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelEx(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipEx(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 1:
			njPushMatrixEx();
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelEx(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipEx(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 2:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelEx(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipEx(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 3:
			njPushMatrixEx();
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelEx(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipEx(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 4:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelEx(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipEx(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 5:
			njPushMatrixEx();
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelEx(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipEx(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 6:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelEx(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipEx(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		default:
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelEx(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipEx(obj->child, flgs, local_8g);
			}
		}
		obj = obj->sibling;
	}
}

// STUB: SADX 0x004a5a10
void late_DrawModelEx(struct NJS_MODEL *mdl, int flgs)
{
}

// FUNCTION: SADX 0x004a5aa0
void late_DrawModelClipEx(struct NJS_MODEL *mdl, int flgs, float clipScl)
{
	if (loop_count != 0)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	if (mdl != 0 && (clipScl == 0.0f || mdl->r == 0.0f || dsCheckViewV(&mdl->center, mdl->r * clipScl) != 0))
	{
		DrawModelEx(mdl, flgs);
	}
}

// FUNCTION: SADX 0x004a5b30
void DrawModelEx(struct NJS_MODEL *mdl, int flgs)
{
	float local_10;
	struct LATE_LNK *local_ci;
	float local_8g;

	local_8g = FUN_004a0620((int)mdl);
	if (local_8g != 0.0f)
	{
		if (local_8g == 1.0f)
		{
			flgs |= 1;
		}
		else if (local_8g == 2.0f)
		{
			flgs |= 4;
		}
		local_ci = (struct LATE_LNK *)late_setOdr(0x70, 1, 0, flgs);
		if (local_ci != 0)
		{
			njGetMatrix((NJS_MATRIX *)(local_ci + 6));
			local_10 = -(*(float *)((char *)local_ci + 0x68));
			if (local_10 >= late_far_z.ex || (flgs & 1) == 0)
			{
				local_ci[5].last = (struct LATE_LNK *)mdl;
				late_addZEntry(local_10, local_ci, 0);
			}
			else
			{
				FUN_004a2780(0x70);
				nlateBegin(flgs);
				___dsDrawModel(mdl);
				npSetZCompare();
				njSetZUpdateMode(1);
				ResetMaterial();
			}
		}
		else
		{
			nlateBegin(flgs);
			___dsDrawModel(mdl);
			npSetZCompare();
			njSetZUpdateMode(1);
			ResetMaterial();
		}
		return;
	}
	___dsDrawModel(mdl);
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
static __inline float FUN_004a6900(void *param_1, float *param_2)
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

// FUNCTION: SADX 0x004a69e0
void DrawObjectClipMesh(struct obj *obj, int flgs, float clipScl)
{
	unsigned long local_cg;
	float local_8g;

	while (obj != 0)
	{
		local_cg = obj->evalflags;
		local_8g = clipScl;
		switch (local_cg & 7)
		{
		case 0:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelMesh(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipMesh(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 1:
			njPushMatrixEx();
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelMesh(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipMesh(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 2:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelMesh(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipMesh(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 3:
			njPushMatrixEx();
			local_8g = FUN_004a1e90(obj->scl) * local_8g;
			njScaleEx((struct NJS_POINT3 *)obj->scl);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelMesh(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipMesh(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 4:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelMesh(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipMesh(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 5:
			njPushMatrixEx();
			if ((local_cg & 0x20) != 0)
			{
				njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			else
			{
				njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
			}
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelMesh(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipMesh(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		case 6:
			njPushMatrixEx();
			njTranslateEx((struct NJS_POINT3 *)obj->pos);
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelMesh(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipMesh(obj->child, flgs, local_8g);
			}
			njPopMatrixEx();
			break;
		default:
			if ((local_cg & 8) == 0 && obj->model != 0 && (local_8g == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * local_8g) != 0))
			{
				DrawModelMesh(obj->model, flgs);
			}
			if ((local_cg & 0x10) == 0)
			{
				DrawObjectClipMesh(obj->child, flgs, local_8g);
			}
		}
		obj = obj->sibling;
	}
}

// FUNCTION: SADX 0x004a7160
void late_DrawModelMesh(struct NJS_MODEL *mdl, int flgs)
{
	if (loop_count != 0)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	if (mdl != 0 && (late_modelClipScl == 0.0f || mdl->r == 0.0f || dsCheckViewV(&mdl->center, mdl->r * late_modelClipScl) != 0))
	{
		DrawModelMesh(mdl, flgs);
	}
}

// FUNCTION: SADX 0x004a71f0
void late_DrawModelClipMesh(struct NJS_MODEL *mdl, int flgs, float clipScl)
{
	if (loop_count != 0)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	if (mdl != 0 && (clipScl == 0.0f || mdl->r == 0.0f || dsCheckViewV(&mdl->center, mdl->r * clipScl) != 0))
	{
		DrawModelMesh(mdl, flgs);
	}
}

// FUNCTION: SADX 0x004a7280
void DrawModelMesh(struct NJS_MODEL *mdl, int flgs)
{
	struct LATE_MDL_RQ *local_88j;
	float local_84i;
	struct NJS_MODEL *local_80p;
	int local_7c;
	struct NJS_MODEL *local_78k;
	int local_74t;
	struct NJS_POINT3 *local_70m;
	struct NJS_MATERIAL *local_6cj;
	short *local_68o;
	struct NJS_MESHSET *local_64j;
	int local_60j;
	float mtx[16];
	long local_14s;
	float local_10l;
	int local_ci;
	int local_8g;

	njGetMatrix((NJS_MATRIX *)mtx);
	local_10l = -mtx[0xe];
	if (local_10l < late_far_z.mesh)
	{
		DrawModelEx(mdl, flgs);
		return;
	}
	for (local_ci = 0; local_ci < mdl->nbMeshset; local_ci++)
	{
		local_70m = mdl->points;
		local_64j = mdl->meshsets + local_ci;
		local_68o = local_64j->meshes;
		local_6cj = mdl->mats + (local_64j->type_matId & 0x3fff);
		local_74t = 0;
		if ((local_6cj->attrflags & ~0x3efffff) == 0x94000000 && (flgs & 0x8000) == 0)
		{
			local_78k = (struct NJS_MODEL *)late_alloca(0x48);
			if (local_78k == 0)
			{
				return;
			}
			*local_78k = *mdl;
			local_78k->nbMeshset = 1;
			*(struct NJS_MESHSET *)(local_78k + 1) = *local_64j;
			local_78k->meshsets = (struct NJS_MESHSET *)(local_78k + 1);
			___dsDrawModel(local_78k);
		}
		else
		{
			local_7c = flgs;
			if ((local_6cj->attrflags & 0x1c000000) == 0x4000000)
			{
				local_7c |= 4;
			}
			njTranslateEx(&mdl->center);
			for (local_60j = 0; local_60j < local_64j->nbMesh; local_60j++)
			{
				local_80p = (struct NJS_MODEL *)late_alloca(0x48);
				if (local_80p == 0)
				{
					break;
				}
				*local_80p = *mdl;
				local_80p->nbMeshset = 1;
				*(struct NJS_MESHSET *)(local_80p + 1) = *local_64j;
				((struct NJS_MESHSET *)(local_80p + 1))->nbMesh = 1;
				local_80p->meshsets = (struct NJS_MESHSET *)(local_80p + 1);
				((struct NJS_MESHSET *)(local_80p + 1))->meshes = local_68o;
				if (((struct NJS_MESHSET *)(local_80p + 1))->attrs != 0)
				{
					((struct NJS_MESHSET *)(local_80p + 1))->normals += local_74t;
				}
				if (((struct NJS_MESHSET *)(local_80p + 1))->normals != 0)
				{
					((struct NJS_MESHSET *)(local_80p + 1))->normals += local_74t;
				}
				if (((struct NJS_MESHSET *)(local_80p + 1))->vertcolor != 0)
				{
					((struct NJS_MESHSET *)(local_80p + 1))->vertcolor += local_74t;
				}
				if (((struct NJS_MESHSET *)(local_80p + 1))->vertuv != 0)
				{
					((struct NJS_MESHSET *)(local_80p + 1))->vertuv += local_74t;
				}
				switch (local_64j->type_matId >> 0xe & 3)
				{
				case 0:
					local_8g = 3;
					break;
				case 1:
					local_8g = 4;
					break;
				case 2:
				case 3:
					local_8g = *local_68o & 0x3fff;
					local_68o++;
				}
				local_14s = local_8g;
				local_10l = 0.0f;
				while (--local_14s >= 0)
				{
					local_84i = FUN_004a6900(mtx, &(local_70m + *local_68o)->x);
					if (local_10l > local_84i)
					{
						local_10l = local_84i;
					}
					local_68o++;
				}
				local_74t += local_8g;
				local_88j = (struct LATE_MDL_RQ *)late_setOdr(0x70, 1, 0, local_7c);
				if (local_88j != 0)
				{
					local_88j->cmn.etc = (unsigned long)local_80p;
					njSetMatrix((NJS_MATRIX *)local_88j->mtx, (NJS_MATRIX *)mtx);
					late_addZEntry(local_10l, (struct LATE_LNK *)local_88j, 2);
				}
				else
				{
					break;
				}
			}
			njSetMatrix(0, (NJS_MATRIX *)mtx);
		}
	}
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

// FUNCTION: SADX 0x004a7db0
void dsPushPopMotion(struct obj *obj)
{
	njPushMatrixEx();
	if ((obj->evalflags & 0x40) == 0)
	{
		_nj_motion_data_func_(obj);
	}
	else
	{
		FUN_0067d830(0, obj->pos[0], obj->pos[1], obj->pos[2]);
		if ((obj->evalflags & 0x20) != 0)
		{
			njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
		}
		else
		{
			njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
		}
		FUN_0067d2d0(0, obj->scl[0], obj->scl[1], obj->scl[2]);
	}
	if (_nj_motion_callback_ != 0)
	{
		_nj_motion_callback_(obj);
	}
	if (obj->model != 0 && (obj->evalflags & 8) == 0 && obj->model != 0 && (___DrawModel_scl == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * ___DrawModel_scl) != 0))
	{
		___DrawModel_func(obj->model, DAT_05b3df24, ___DrawModel_scl);
	}
	if (obj->child != 0)
	{
		dsPushPopMotion(obj->child);
	}
	njPopMatrixEx();
	if (obj->sibling != 0)
	{
		dsPushPopMotion(obj->sibling);
	}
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

// FUNCTION: SADX 0x004a80d0
void MotionIntTranslate(struct obj *obj)
{
	unsigned int local_30i;
	unsigned long local_2cg;
	unsigned long local_28;
	unsigned long local_24;
	struct NJS_POINT3 local_20;
	unsigned long local_10;
	struct NJS_MKEY_F *local_ci;
	unsigned long local_8g;

	local_ci = (struct NJS_MKEY_F *)_nj_motion_data_info_.key[_nj_motion_data_info_.cnt];
	if (local_ci != 0)
	{
		local_8g = _nj_motion_data_info_.nbkeys[_nj_motion_data_info_.cnt];
		local_28 = 0;
		local_2cg = local_8g;
		local_24 = (unsigned long)_nj_motion_data_info_.frame;
		while (local_2cg - local_28 > 1)
		{
			local_30i = local_28 + local_2cg >> 1;
			if (local_24 >= local_ci[local_30i].keyframe)
			{
				local_28 = local_30i;
			}
			else
			{
				local_2cg = local_30i;
			}
		}
		local_10 = local_28;
		LinearMotionF(local_ci, local_10, local_8g, &local_20.x);
		FUN_0067d830(0, local_20.x, local_20.y, local_20.z);
	}
	else
	{
		FUN_0067d830(0, obj->pos[0], obj->pos[1], obj->pos[2]);
	}
	_nj_motion_data_info_.cnt++;
}

// FUNCTION: SADX 0x004a8200
static __inline void LinearMotionF(struct NJS_MKEY_F *key, unsigned long keyno, unsigned long n, float *dst)
{
	float local_1c;
	float local_18;
	struct NJS_MKEY_F *local_14;
	float step[2];
	struct NJS_MKEY_F *local_8g;

	step[0] = 1.0f;
	step[1] = 1.0f;
	local_8g = key + keyno;
	local_14 = key + (keyno + 1) % n;
	step[1] = local_14->keyframe - local_8g->keyframe;
	local_18 = (_nj_motion_data_info_.frame - local_8g->keyframe) / step[((int)(local_14->keyframe - local_8g->keyframe) > 0)];
	local_1c = 1.0f - local_18;
	*dst = local_8g->key[0] * local_1c + local_14->key[0] * local_18;
	dst[1] = local_8g->key[1] * local_1c + local_14->key[1] * local_18;
	dst[2] = local_8g->key[2] * local_1c + local_14->key[2] * local_18;
}

// FUNCTION: SADX 0x004a82e0
void MotionIntScale(struct obj *obj)
{
	unsigned int local_30i;
	unsigned long local_2cg;
	unsigned long local_28;
	unsigned long local_24;
	unsigned long local_20;
	struct NJS_MKEY_F *local_1c;
	struct NJS_POINT3 local_18;
	unsigned long local_8g;

	local_1c = (struct NJS_MKEY_F *)_nj_motion_data_info_.key[_nj_motion_data_info_.cnt];
	if (local_1c != 0)
	{
		local_8g = _nj_motion_data_info_.nbkeys[_nj_motion_data_info_.cnt];
		local_28 = 0;
		local_2cg = local_8g;
		local_24 = (unsigned long)_nj_motion_data_info_.frame;
		while (local_2cg - local_28 > 1)
		{
			local_30i = local_28 + local_2cg >> 1;
			if (local_24 >= local_1c[local_30i].keyframe)
			{
				local_28 = local_30i;
			}
			else
			{
				local_2cg = local_30i;
			}
		}
		local_20 = local_28;
		LinearMotionF(local_1c, local_20, local_8g, &local_18.x);
		FUN_0067d2d0(0, local_18.x, local_18.y, local_18.z);
	}
	else
	{
		FUN_0067d2d0(0, obj->scl[0], obj->scl[1], obj->scl[2]);
	}
	_nj_motion_data_info_.cnt++;
}

// FUNCTION: SADX 0x004a8410
void MotionIntRotateXYZ(struct obj *obj)
{
	unsigned int local_30i;
	unsigned long local_2cg;
	unsigned long local_28;
	unsigned long local_24;
	unsigned long local_20;
	struct NJS_MKEY_A *local_1c;
	unsigned long local_18;
	long ang[3];

	local_1c = (struct NJS_MKEY_A *)_nj_motion_data_info_.key[_nj_motion_data_info_.cnt];
	if (local_1c != 0)
	{
		local_18 = _nj_motion_data_info_.nbkeys[_nj_motion_data_info_.cnt];
		local_28 = 0;
		local_2cg = local_18;
		local_24 = (unsigned long)_nj_motion_data_info_.frame;
		while (local_2cg - local_28 > 1)
		{
			local_30i = local_28 + local_2cg >> 1;
			if (local_24 >= local_1c[local_30i].keyframe)
			{
				local_28 = local_30i;
			}
			else
			{
				local_2cg = local_30i;
			}
		}
		local_20 = local_28;
		LinearMotionA(local_1c, local_20, local_18, ang);
		njRotateXYZ(0, ang[0], ang[1], ang[2]);
	}
	else
	{
		njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
	}
	_nj_motion_data_info_.cnt++;
}

// FUNCTION: SADX 0x004a8530
static __inline void LinearMotionA(struct NJS_MKEY_A *key, unsigned long keyno, unsigned long n, long *dst)
{
	float local_1c;
	float local_18;
	struct NJS_MKEY_A *local_14;
	float step[2];
	struct NJS_MKEY_A *local_8g;

	step[0] = 1.0f;
	step[1] = 1.0f;
	local_8g = key + keyno;
	local_14 = key + (keyno + 1) % n;
	step[1] = local_14->keyframe - local_8g->keyframe;
	local_18 = (_nj_motion_data_info_.frame - local_8g->keyframe) / step[((int)(local_14->keyframe - local_8g->keyframe) > 0)];
	local_1c = 1.0f - local_18;
	*dst = (long)(local_8g->key[0] * local_1c + local_14->key[0] * local_18);
	dst[1] = (long)(local_8g->key[1] * local_1c + local_14->key[1] * local_18);
	dst[2] = (long)(local_8g->key[2] * local_1c + local_14->key[2] * local_18);
}

// FUNCTION: SADX 0x004a8620
void MotionIntRotateZXY(struct obj *obj)
{
	unsigned int local_30i;
	unsigned long local_2cg;
	unsigned long local_28;
	unsigned long local_24;
	unsigned long local_20;
	struct NJS_MKEY_A *local_1c;
	unsigned long local_18;
	long ang[3];

	local_1c = (struct NJS_MKEY_A *)_nj_motion_data_info_.key[_nj_motion_data_info_.cnt];
	if (local_1c != 0)
	{
		local_18 = _nj_motion_data_info_.nbkeys[_nj_motion_data_info_.cnt];
		local_28 = 0;
		local_2cg = local_18;
		local_24 = (unsigned long)_nj_motion_data_info_.frame;
		while (local_2cg - local_28 > 1)
		{
			local_30i = local_28 + local_2cg >> 1;
			if (local_24 >= local_1c[local_30i].keyframe)
			{
				local_28 = local_30i;
			}
			else
			{
				local_2cg = local_30i;
			}
		}
		local_20 = local_28;
		LinearMotionA(local_1c, local_20, local_18, ang);
		njRotateZXY(0, ang[0], ang[1], ang[2]);
	}
	else
	{
		njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
	}
	_nj_motion_data_info_.cnt++;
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

// FUNCTION: SADX 0x004a8b70
void njShapeData0(struct obj *obj)
{
	if (obj->model != 0 && (obj->evalflags & 8) == 0 && obj->model != 0 && (___DrawModel_scl == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * ___DrawModel_scl) != 0))
	{
		___DrawModel_func(obj->model, DAT_05b3df24, ___DrawModel_scl);
	}
}

// FUNCTION: SADX 0x004a8c10
void njShapeData1p(struct obj *obj)
{
	unsigned int local_44h;
	unsigned long local_40m;
	unsigned long local_3cq;
	unsigned long local_38g;
	float *local_34l;
	float local_30j;
	float *local_2cg;
	struct NJS_POINT3 *local_28;
	unsigned long local_24;
	struct NJS_POINT3 *local_20;
	struct NJS_MKEY_P *local_1c;
	struct NJS_MDATA1 *local_18;
	int local_14;
	long local_10;
	int local_ci;
	unsigned long local_8g;

	local_30j = 0.0f;
	local_14 = 0;
	local_18 = _nj_shape_data_info_.mdata;
	if (obj->model == 0 || (obj->evalflags & 8) != 0)
	{
		local_18++;
		_nj_shape_data_info_.mdata = local_18;
		return;
	}
	local_20 = obj->model->points;
	local_10 = obj->model->nbPoint;
	local_28 = (struct NJS_POINT3 *)late_alloca(local_10 * 3);
	local_1c = (struct NJS_MKEY_P *)local_18->p[0];
	if (local_1c != 0 && local_28 != 0)
	{
		local_8g = local_18->nb[0];
		local_3cq = 0;
		local_40m = local_8g;
		local_38g = (unsigned long)_nj_shape_data_info_.frame;
		while (local_40m - local_3cq > 1)
		{
			local_44h = local_3cq + local_40m >> 1;
			if (local_38g >= local_1c[local_44h].keyframe)
			{
				local_3cq = local_44h;
			}
			else
			{
				local_40m = local_44h;
			}
		}
		local_24 = local_3cq;
		local_30j = GetKeyframeData(local_1c, local_24, local_8g, &local_34l, &local_2cg);
		local_14 = 1;
		for (local_ci = 0; local_ci < local_10; local_ci++)
		{
			FUN_004a8e90(local_34l + local_ci * 3, local_2cg + local_ci * 3, (float *)((char *)local_28 + local_ci * 3 * 4), local_30j);
		}
		obj->model->points = local_28;
	}
	___DrawModel_func(obj->model, DAT_05b3df24, ___DrawModel_scl);
	obj->model->points = local_20;
	local_18++;
	_nj_shape_data_info_.mdata = local_18;
}

// FUNCTION: SADX 0x004a8de0
static __inline float GetKeyframeData(const struct NJS_MKEY_P *key, unsigned long keyno, unsigned long n, float **dst1, float **dst2)
{
	unsigned int local_1c;
	const struct NJS_MKEY_P *local_18;
	float step[2];
	const struct NJS_MKEY_P *local_ci;
	float local_8g;

	local_ci = key + keyno;
	local_18 = key + (keyno + 1) % n;
	step[0] = _nj_shape_data_info_.nbframes - local_18->keyframe;
	local_1c = local_18->keyframe - local_ci->keyframe;
	step[1] = local_1c;
	local_8g = (_nj_shape_data_info_.frame - local_ci->keyframe) / step[(0 < local_1c)];
	*dst1 = (float *)local_ci->key;
	*dst2 = (float *)local_18->key;
	return local_8g;
}

// FUNCTION: SADX 0x004a8e90
void FUN_004a8e90(float *param_1, float *param_2, float *param_3, float param_4)
{
	*param_3 = (1.0 - param_4) * *param_1 + *param_2 * param_4;
	param_3[1] = (1.0 - param_4) * param_1[1] + param_2[1] * param_4;
	param_3[2] = (1.0 - param_4) * param_1[2] + param_2[2] * param_4;
}

// FUNCTION: SADX 0x004a8ef0
void njShapeData1n(struct obj *obj)
{
	unsigned int local_44h;
	unsigned long local_40m;
	unsigned long local_3cq;
	unsigned long local_38g;
	struct NJS_POINT3 *local_34l;
	struct NJS_POINT3 *local_30j;
	float local_2cg;
	unsigned long local_28;
	struct NJS_MKEY_P *local_24;
	struct NJS_MDATA1 *local_20;
	float *local_1c;
	float *local_18;
	int local_14;
	long local_10;
	int local_ci;
	unsigned long local_8g;

	local_2cg = 0.0f;
	local_14 = 0;
	local_20 = _nj_shape_data_info_.mdata;
	if (obj->model == 0 || (obj->evalflags & 8) != 0)
	{
		local_20++;
		_nj_shape_data_info_.mdata = local_20;
		return;
	}
	local_30j = obj->model->normals;
	local_10 = obj->model->nbPoint;
	local_34l = (struct NJS_POINT3 *)late_alloca(local_10 * 3);
	local_24 = (struct NJS_MKEY_P *)local_20->p[0];
	if (local_24 != 0 && local_34l != 0)
	{
		local_8g = local_20->nb[0];
		local_3cq = 0;
		local_40m = local_8g;
		local_38g = (unsigned long)_nj_shape_data_info_.frame;
		while (local_40m - local_3cq > 1)
		{
			local_44h = local_3cq + local_40m >> 1;
			if (local_38g >= local_24[local_44h].keyframe)
			{
				local_3cq = local_44h;
			}
			else
			{
				local_40m = local_44h;
			}
		}
		local_28 = local_3cq;
		local_2cg = GetKeyframeData(local_24, local_28, local_8g, &local_1c, &local_18);
		local_14 = 2;
		for (local_ci = 0; local_ci < local_10; local_ci++)
		{
			InterpolatesNormal(local_1c + local_ci * 3, local_18 + local_ci * 3, (float *)((char *)local_34l + local_ci * 3 * 4), local_2cg);
		}
		obj->model->normals = local_34l;
	}
	___DrawModel_func(obj->model, DAT_05b3df24, ___DrawModel_scl);
	obj->model->normals = local_30j;
	local_20++;
	_nj_shape_data_info_.mdata = local_20;
}

// FUNCTION: SADX 0x004a90c0
__inline void InterpolatesNormal(const float *srca, const float *srcb, float *dst, float t)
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

// PLACEHOLDER: UNKNOWN_SHAPE_KEY_INLINE: likely an inline function, since its locals lie between the bytes that the two calls of GetKeyframeData reserve in njShapeData2.
static __inline unsigned long UNKNOWN_SHAPE_KEY_INLINE(const struct NJS_MKEY_P *param_1, unsigned long param_2)
{
	unsigned int local_84;
	unsigned long local_80;
	unsigned long local_7cu;
	unsigned long local_78;

	local_7cu = 0;
	local_80 = param_2;
	local_78 = (unsigned long)_nj_shape_data_info_.frame;
	while (local_80 - local_7cu > 1)
	{
		local_84 = local_7cu + local_80 >> 1;
		if (local_78 >= param_1[local_84].keyframe)
		{
			local_7cu = local_84;
		}
		else
		{
			local_80 = local_84;
		}
	}
	return local_7cu;
}

// FUNCTION: SADX 0x004a91c0
void njShapeData2(struct obj *obj)
{
	int local_4cq;
	float local_48;
	void *local_44;
	int local_40;
	float local_3cm;
	void *local_38n;
	unsigned long local_34m;
	struct NJS_MDATA1 *local_30g;
	void *local_2c;
	void *local_28g;
	struct NJS_MKEY_P *local_24g;
	int local_20r;
	int local_1cm;
	int local_18;
	long local_14;
	int local_10;
	int local_ci;
	void *local_8g;

	local_28g = 0;
	local_48 = 0.0f;
	local_3cm = 0.0f;
	local_18 = 0;
	local_30g = _nj_shape_data_info_.mdata;
	if (obj->model == 0 || (obj->evalflags & 8) != 0)
	{
		local_30g = local_30g + 2;
		_nj_shape_data_info_.mdata = local_30g;
		return;
	}
	local_14 = obj->model->nbPoint;
	local_24g = (struct NJS_MKEY_P *)local_30g->p[0];
	if (local_24g != 0)
	{
		local_8g = local_30g[1].p[0];
		local_34m = UNKNOWN_SHAPE_KEY_INLINE(local_24g, (unsigned long)local_8g);
		local_48 = GetKeyframeData(local_24g, local_34m, (unsigned long)local_8g, (float **)&local_4cq, (float **)&local_40);
		local_18++;
	}
	local_24g = (struct NJS_MKEY_P *)local_30g->nb[0];
	if (local_24g != 0)
	{
		local_8g = (void *)local_30g[1].nb[0];
		local_34m = UNKNOWN_SHAPE_KEY_INLINE(local_24g, (unsigned long)local_8g);
		local_3cm = GetKeyframeData(local_24g, local_34m, (unsigned long)local_8g, (float **)&local_20r, (float **)&local_1cm);
		local_18 += 2;
	}
	local_44 = 0;
	local_38n = local_44;
	local_ci = local_14 * 3;
	local_2c = obj->model;
	switch (local_18)
	{
		break;
	case 1:
		local_28g = late_alloca(0x2c);
		if (local_28g == 0)
		{
			break;
		}
		local_2c = local_28g;
		*(struct NJS_MODEL *)((char *)local_2c) = *obj->model;
		local_38n = late_alloca(local_ci << 2);
		if (local_38n != 0)
		{
			for (local_10 = 0; local_10 < local_ci; local_10 += 3)
			{
				FUN_004a8e90((float *)(local_4cq + local_10 * 4), (float *)(local_40 + local_10 * 4), (float *)((char *)local_38n + local_10 * 4), local_48);
			}
			*(int *)local_2c = (int)local_38n;
		}
		break;
	case 2:
		local_28g = late_alloca(0x2c);
		if (local_28g == 0)
		{
			break;
		}
		local_2c = local_28g;
		*(struct NJS_MODEL *)((char *)local_2c) = *obj->model;
		local_44 = late_alloca(local_ci << 2);
		if (local_44 != 0)
		{
			for (local_10 = 0; local_10 < local_ci; local_10 += 3)
			{
				InterpolatesNormal((float *)(local_20r + local_10 * 4), (float *)(local_1cm + local_10 * 4), (float *)((char *)local_44 + local_10 * 4), local_3cm);
			}
			*(int *)((char *)local_2c + 4) = (int)local_44;
		}
		break;
	case 3:
		local_28g = late_alloca(0x2c);
		if (local_28g == 0)
		{
			break;
		}
		local_2c = local_28g;
		*(struct NJS_MODEL *)((char *)local_2c) = *obj->model;
		local_38n = late_alloca(local_ci << 2);
		local_44 = late_alloca(local_ci << 2);
		if (local_38n != 0 && local_44 != 0)
		{
			for (local_10 = 0; local_10 < local_ci; local_10 += 3)
			{
				FUN_004a8e90((float *)(local_4cq + local_10 * 4), (float *)(local_40 + local_10 * 4), (float *)((char *)local_38n + local_10 * 4), local_48);
				InterpolatesNormal((float *)(local_20r + local_10 * 4), (float *)(local_1cm + local_10 * 4), (float *)((char *)local_44 + local_10 * 4), local_3cm);
			}
			*(int *)local_2c = (int)local_38n;
			*(int *)((char *)local_2c + 4) = (int)local_44;
		}
	}
	___DrawModel_func((struct NJS_MODEL *)local_2c, DAT_05b3df24, ___DrawModel_scl);
	local_30g = local_30g + 2;
	_nj_shape_data_info_.mdata = local_30g;
}

// FUNCTION: SADX 0x004a9660
void DrawShapeMotion(struct obj *object, struct NJS_MOTION *motion, struct NJS_MOTION *shape, float frame, int flgs, float clpScl, void *drawModel)
{
	float local_8;

	if (loop_count != 0)
	{
		return;
	}
	if ((unsigned int)(int)object < 0x100000 || (unsigned int)(int)motion < 0x100000 || (unsigned int)(int)shape < 0x100000)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	___DrawModel_func = (void (*)(const struct NJS_MODEL *, int, float))drawModel;
	DAT_05b3df24 = flgs;
	___DrawModel_scl = clpScl;
	motion_init_param(motion, frame);
	local_8 = frame;
	if (shape != 0)
	{
		local_8 -= (unsigned int)frame / shape->nbFrame * shape->nbFrame;
		DAT_05b3df08 = shape->type;
		_nj_shape_data_info_.mdata = (struct NJS_MDATA1 *)shape->mdata;
		_nj_shape_data_info_.nbframes = shape->nbFrame;
	}
	else
	{
		_nj_shape_data_info_.mdata = 0;
		_nj_shape_data_info_.nbframes = 0;
		DAT_05b3df08 = 0;
	}
	_nj_shape_data_info_.frame = local_8;
	_nj_shape_data_info_.mtrx = 0;
	DAT_05b39e80 = 0;
	if ((DAT_05b3df08 & 0x10) != 0)
	{
		DAT_05b39e80 += 1;
	}
	if ((DAT_05b3df08 & 0x20) != 0)
	{
		DAT_05b39e80 += 2;
	}
	_nj_shape_data_func_ = shape_data_func_table[DAT_05b39e80];
	set_motion_func(object);
	dsPushPopShape(object);
}

// FUNCTION: SADX 0x004a97f0
void dsPushPopShape(struct obj *obj)
{
	njPushMatrixEx();
	if ((obj->evalflags & 0x40) == 0)
	{
		_nj_motion_data_func_(obj);
	}
	else
	{
		FUN_0067d830(0, obj->pos[0], obj->pos[1], obj->pos[2]);
		if ((obj->evalflags & 0x20) != 0)
		{
			njRotateZXY(0, obj->ang[0], obj->ang[1], obj->ang[2]);
		}
		else
		{
			njRotateXYZ(0, obj->ang[0], obj->ang[1], obj->ang[2]);
		}
		FUN_0067d2d0(0, obj->scl[0], obj->scl[1], obj->scl[2]);
	}
	if (_nj_motion_callback_ != 0)
	{
		_nj_motion_callback_(obj);
	}
	if ((obj->evalflags & 0x80) == 0)
	{
		_nj_shape_data_func_(obj);
	}
	else if (obj->model != 0 && (obj->evalflags & 8) == 0 && obj->model != 0 && (___DrawModel_scl == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * ___DrawModel_scl) != 0))
	{
		___DrawModel_func(obj->model, DAT_05b3df24, ___DrawModel_scl);
	}
	if (obj->child != 0)
	{
		dsPushPopShape(obj->child);
	}
	njPopMatrixEx();
	if (obj->sibling != 0)
	{
		dsPushPopShape(obj->sibling);
	}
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
	void **local_8;
	local_8 = (void **)DAT_05b39e30[motlnk_current_data].mdata;
	DAT_05b39e30[motlnk_current_data].key = local_8;
	DAT_05b39e30[motlnk_current_data].nbkeys = (unsigned long *)(local_8 + 1);
	DAT_05b39e30[motlnk_current_data].cnt = 0;
	DAT_05b39e78[motlnk_current_data](obj);
	DAT_05b39e08[motlnk_current_data](obj);
	DAT_05b3dee4[motlnk_current_data](obj);
	local_8 += 2;
	DAT_05b39e30[motlnk_current_data].mdata = local_8;
}

// FUNCTION: SADX 0x004a9bb0
void MotLnkData2(struct obj *obj)
{
	void **local_8;
	local_8 = (void **)DAT_05b39e30[motlnk_current_data].mdata;
	DAT_05b39e30[motlnk_current_data].key = local_8;
	DAT_05b39e30[motlnk_current_data].nbkeys = (unsigned long *)(local_8 + 2);
	DAT_05b39e30[motlnk_current_data].cnt = 0;
	DAT_05b39e78[motlnk_current_data](obj);
	DAT_05b39e08[motlnk_current_data](obj);
	DAT_05b3dee4[motlnk_current_data](obj);
	local_8 = local_8 + 4;
	DAT_05b39e30[motlnk_current_data].mdata = local_8;
}

// FUNCTION: SADX 0x004a9c60
void MotLnkData3(struct obj *obj)
{
	void **local_8;
	local_8 = (void **)DAT_05b39e30[motlnk_current_data].mdata;
	DAT_05b39e30[motlnk_current_data].key = local_8;
	DAT_05b39e30[motlnk_current_data].nbkeys = (unsigned long *)(local_8 + 3);
	DAT_05b39e30[motlnk_current_data].cnt = 0;
	DAT_05b39e78[motlnk_current_data](obj);
	DAT_05b39e08[motlnk_current_data](obj);
	DAT_05b3dee4[motlnk_current_data](obj);
	local_8 += 6;
	DAT_05b39e30[motlnk_current_data].mdata = local_8;
}

// FUNCTION: SADX 0x004a9d10
void MotLnkData4(struct obj *obj)
{
	void **local_8;

	local_8 = (void **)DAT_05b39e30[motlnk_current_data].mdata;
	DAT_05b39e30[motlnk_current_data].key = local_8;
	DAT_05b39e30[motlnk_current_data].nbkeys = (unsigned long *)(local_8 + 4);
	DAT_05b39e30[motlnk_current_data].cnt = 0;
	DAT_05b39e78[motlnk_current_data](obj);
	DAT_05b39e08[motlnk_current_data](obj);
	DAT_05b3dee4[motlnk_current_data](obj);
	local_8 = local_8 + 8;
	DAT_05b39e30[motlnk_current_data].mdata = local_8;
}

// FUNCTION: SADX 0x004a9dc0
void ___dsDrawMotionLink(struct obj *object, struct NJS_MOTION_LINK *motionlink, float frame)
{
	DrawMotionLink(object, motionlink, frame, 0, 0.0f, ___DrawModel);
}

// FUNCTION: SADX 0x004aa160
void MotLnk_IntTranslateData(struct obj *obj)
{
	unsigned int local_24;
	unsigned long local_20;
	unsigned long local_1c;
	unsigned long local_18;
	unsigned long local_14;
	struct NJS_MKEY_F *local_10;
	struct MOTLNK_INFO *local_ci;
	unsigned long local_8g;

	local_ci = &DAT_05b39e30[motlnk_current_data];
	local_10 = (struct NJS_MKEY_F *)local_ci->key[local_ci->cnt];
	if (local_10 != 0)
	{
		local_8g = local_ci->nbkeys[local_ci->cnt];
		local_1c = 0;
		local_20 = local_8g;
		local_18 = (unsigned long)local_ci->frame;
		while (local_20 - local_1c > 1)
		{
			local_24 = local_1c + local_20 >> 1;
			if (local_18 >= local_10[local_24].keyframe)
			{
				local_1c = local_24;
			}
			else
			{
				local_20 = local_24;
			}
		}
		local_14 = local_1c;
		MotLnk_LinearMotionF(local_10, local_14, local_8g, &DAT_05b39dc0[motlnk_current_data * 3]);
		DAT_05b39e8c = (unsigned short)(motlnk_current_data + 1) | DAT_05b39e8c;
	}
	else
	{
		DAT_05b39dc0[motlnk_current_data * 3] = obj->pos[0];
		DAT_05b39dc0[motlnk_current_data * 3 + 1] = obj->pos[1];
		DAT_05b39dc0[motlnk_current_data * 3 + 2] = obj->pos[2];
	}
	local_ci->cnt++;
}

// FUNCTION: SADX 0x004aa2b0
static __inline void MotLnk_LinearMotionF(struct NJS_MKEY_F *key, unsigned long keyno, unsigned long n, float *dst)
{
	float local_1c;
	float local_18;
	struct NJS_MKEY_F *local_14;
	float step[2];
	struct NJS_MKEY_F *local_8g;

	step[0] = 1.0f;
	step[1] = 1.0f;
	local_8g = key + keyno;
	local_14 = key + (keyno + 1) % n;
	step[1] = local_14->keyframe - local_8g->keyframe;
	local_18 = (DAT_05b39e30[motlnk_current_data].frame - local_8g->keyframe) / step[((int)(local_14->keyframe - local_8g->keyframe) > 0)];
	local_1c = 1.0f - local_18;
	*dst = local_8g->key[0] * local_1c + local_14->key[0] * local_18;
	dst[1] = local_8g->key[1] * local_1c + local_14->key[1] * local_18;
	dst[2] = local_8g->key[2] * local_1c + local_14->key[2] * local_18;
}

// FUNCTION: SADX 0x004aa390
void MotLnk_IntScaleData(struct obj *obj)
{
	unsigned int local_24;
	unsigned long local_20;
	unsigned long local_1c;
	unsigned long local_18;
	unsigned long local_14;
	struct NJS_MKEY_F *local_10;
	struct MOTLNK_INFO *local_ci;
	unsigned long local_8g;

	local_ci = &DAT_05b39e30[motlnk_current_data];
	local_10 = (struct NJS_MKEY_F *)local_ci->key[local_ci->cnt];
	if (local_10 != 0)
	{
		local_8g = local_ci->nbkeys[local_ci->cnt];
		local_1c = 0;
		local_20 = local_8g;
		local_18 = (unsigned long)local_ci->frame;
		while (local_20 - local_1c > 1)
		{
			local_24 = local_1c + local_20 >> 1;
			if (local_18 >= local_10[local_24].keyframe)
			{
				local_1c = local_24;
			}
			else
			{
				local_20 = local_24;
			}
		}
		local_14 = local_1c;
		MotLnk_LinearMotionF(local_10, local_14, local_8g, &DAT_05b3df0c[motlnk_current_data * 3]);
		DAT_05b39dd8 = (unsigned short)(motlnk_current_data + 1) | DAT_05b39dd8;
	}
	else
	{
		DAT_05b3df0c[motlnk_current_data * 3] = obj->scl[0];
		DAT_05b3df0c[motlnk_current_data * 3 + 1] = obj->scl[1];
		DAT_05b3df0c[motlnk_current_data * 3 + 2] = obj->scl[2];
	}
	local_ci->cnt++;
}

// FUNCTION: SADX 0x004aa4e0
void MotLnk_IntRotateData(struct obj *obj)
{
	unsigned int local_24;
	unsigned long local_20;
	unsigned long local_1c;
	unsigned long local_18;
	unsigned long local_14;
	struct NJS_MKEY_A *local_10;
	struct MOTLNK_INFO *local_ci;
	unsigned long local_8g;

	local_ci = &DAT_05b39e30[motlnk_current_data];
	local_10 = (struct NJS_MKEY_A *)local_ci->key[local_ci->cnt];
	if (local_10 != 0)
	{
		local_8g = local_ci->nbkeys[local_ci->cnt];
		local_1c = 0;
		local_20 = local_8g;
		local_18 = (unsigned long)local_ci->frame;
		while (local_20 - local_1c > 1)
		{
			local_24 = local_1c + local_20 >> 1;
			if (local_18 >= local_10[local_24].keyframe)
			{
				local_1c = local_24;
			}
			else
			{
				local_20 = local_24;
			}
		}
		local_14 = local_1c;
		MotLnk_LinearMotionA(local_10, local_14, local_8g, &DAT_05b39eb8[motlnk_current_data * 3]);
		DAT_05b39e28 = (unsigned short)(motlnk_current_data + 1) | DAT_05b39e28;
	}
	else
	{
		DAT_05b39eb8[motlnk_current_data * 3] = obj->ang[0];
		DAT_05b39eb8[motlnk_current_data * 3 + 1] = obj->ang[1];
		DAT_05b39eb8[motlnk_current_data * 3 + 2] = obj->ang[2];
	}
	local_ci->cnt++;
}

// FUNCTION: SADX 0x004aa630
static __inline void MotLnk_LinearMotionA(struct NJS_MKEY_A *key, unsigned long keyno, unsigned long n, long *dst)
{
	float local_1c;
	float local_18;
	struct NJS_MKEY_A *local_14;
	float step[2];
	struct NJS_MKEY_A *local_8g;

	step[0] = 1.0f;
	step[1] = 1.0f;
	local_8g = key + keyno;
	local_14 = key + (keyno + 1) % n;
	step[1] = local_14->keyframe - local_8g->keyframe;
	local_18 = (DAT_05b39e30[motlnk_current_data].frame - local_8g->keyframe) / step[((int)(local_14->keyframe - local_8g->keyframe) > 0)];
	local_1c = 1.0f - local_18;
	*dst = (long)(local_8g->key[0] * local_1c + local_14->key[0] * local_18);
	dst[1] = (long)(local_8g->key[1] * local_1c + local_14->key[1] * local_18);
	dst[2] = (long)(local_8g->key[2] * local_1c + local_14->key[2] * local_18);
}

// FUNCTION: SADX 0x004aa720
void MotLnk_ObjTranslateData(struct obj *obj)
{
	DAT_05b39dc0[motlnk_current_data * 3] = obj->pos[0];
	DAT_05b39dc0[motlnk_current_data * 3 + 1] = obj->pos[1];
	DAT_05b39dc0[motlnk_current_data * 3 + 2] = obj->pos[2];
}

// FUNCTION: SADX 0x004aa770
void MotLnk_ObjRotateData(struct obj *obj)
{
	DAT_05b39eb8[motlnk_current_data * 3] = obj->ang[0];
	DAT_05b39eb8[motlnk_current_data * 3 + 1] = obj->ang[1];
	DAT_05b39eb8[motlnk_current_data * 3 + 2] = obj->ang[2];
}

// FUNCTION: SADX 0x004aa7c0
void MotLnk_ObjScaleData(struct obj *obj)
{
	DAT_05b3df0c[motlnk_current_data * 3] = obj->scl[0];
	DAT_05b3df0c[motlnk_current_data * 3 + 1] = obj->scl[1];
	DAT_05b3df0c[motlnk_current_data * 3 + 2] = obj->scl[2];
}

// FUNCTION: SADX 0x004aa810
void MotLnk_PushPop(struct obj *obj)
{
	njPushMatrixEx();
	if ((obj->evalflags & 0x40) == 0)
	{
		DAT_05b39e8c = 0;
		DAT_05b39e28 = 0;
		DAT_05b39dd8 = 0;
		motlnk_current_data = 0;
		motlnk_data_fnc[0](obj);
		motlnk_current_data = 1;
		motlnk_data_fnc[1](obj);
		MotLnk_Make();
	}
	else
	{
		FUN_0067d830((float *)_nj_motion_data_info_.mtrx, obj->pos[0], obj->pos[1], obj->pos[2]);
		if ((obj->evalflags & 0x20) != 0)
		{
			njRotateZXY((NJS_MATRIX *)_nj_motion_data_info_.mtrx, obj->ang[0], obj->ang[1], obj->ang[2]);
		}
		else
		{
			njRotateXYZ((NJS_MATRIX *)_nj_motion_data_info_.mtrx, obj->ang[0], obj->ang[1], obj->ang[2]);
		}
		FUN_0067d2d0((float *)_nj_motion_data_info_.mtrx, obj->scl[0], obj->scl[1], obj->scl[2]);
	}
	if (_nj_motion_callback_ != 0)
	{
		_nj_motion_callback_(obj);
	}
	if (obj->model != 0 && (obj->evalflags & 8) == 0 && obj->model != 0 && (___DrawModel_scl == 0.0f || obj->model->r == 0.0f || dsCheckViewV(&obj->model->center, obj->model->r * ___DrawModel_scl) != 0))
	{
		___DrawModel_func(obj->model, DAT_05b3df24, ___DrawModel_scl);
	}
	if (obj->child != 0)
	{
		MotLnk_PushPop(obj->child);
	}
	njPopMatrixEx();
	if (obj->sibling != 0)
	{
		MotLnk_PushPop(obj->sibling);
	}
}

// FUNCTION: SADX 0x004aaa10
void MotLnk_Make()
{
	float local_34l;
	float local_30j;
	float local_2cg;
	float local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	struct Angle3 local_14;

	if (DAT_05b39e8c > 0)
	{
		local_24 = DAT_05b3defc;
		local_28 = 1.0f - DAT_05b3defc;
		local_34l = DAT_05b39dc0[0] * local_28 + DAT_05b39dc0[3] * local_24;
		local_30j = DAT_05b39dc0[1] * local_28 + DAT_05b39dc0[4] * local_24;
		local_2cg = DAT_05b39dc0[2] * local_28 + DAT_05b39dc0[5] * local_24;
	}
	else
	{
		local_34l = DAT_05b39dc0[0];
		local_30j = DAT_05b39dc0[1];
		local_2cg = DAT_05b39dc0[2];
	}
	if (DAT_05b39e28 > 0)
	{
		local_24 = DAT_05b3defc;
		local_28 = 1.0f - DAT_05b3defc;
		local_14.x = (long)(DAT_05b39eb8[0] * local_28 + DAT_05b39eb8[3] * local_24);
		local_14.y = (long)(DAT_05b39eb8[1] * local_28 + DAT_05b39eb8[4] * local_24);
		local_14.z = (long)(DAT_05b39eb8[2] * local_28 + DAT_05b39eb8[5] * local_24);
	}
	else
	{
		local_14 = *(struct Angle3 *)DAT_05b39eb8;
	}
	if (DAT_05b39dd8 > 0)
	{
		local_24 = DAT_05b3defc;
		local_28 = 1.0f - DAT_05b3defc;
		local_20 = DAT_05b3df0c[0] * local_28 + DAT_05b3df0c[3] * local_24;
		local_1c = DAT_05b3df0c[1] * local_28 + DAT_05b3df0c[4] * local_24;
		local_18 = DAT_05b3df0c[2] * local_28 + DAT_05b3df0c[5] * local_24;
	}
	else
	{
		local_20 = DAT_05b3df0c[0];
		local_1c = DAT_05b3df0c[1];
		local_18 = DAT_05b3df0c[2];
	}
	FUN_0067d830(0, local_34l, local_30j, local_2cg);
	motlnk_rotate_func(0, local_14.x, local_14.y, local_14.z);
	FUN_0067d2d0(0, local_20, local_1c, local_18);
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

// FUNCTION: SADX 0x004aac80
void ActionLink(struct NJS_ACTION_LINK *actionlink, float frame, int flgs, float clpScl, void *drwMdlFnc)
{
	unsigned int local_14;
	unsigned int local_10;
	struct obj *local_ci;
	struct NJS_MOTION_LINK *local_8g;

	if (loop_count != 0)
	{
		return;
	}
	if ((unsigned int)(int)actionlink < 0x100000)
	{
		return;
	}
	if (isTextureNG(njds_texList, 0) != 0)
	{
		return;
	}
	if (frame > 1.0f)
	{
		return;
	}
	local_8g = actionlink->motionlink;
	local_ci = actionlink->object;
	___DrawModel_func = (void (*)(const struct NJS_MODEL *, int, float))drwMdlFnc;
	DAT_05b3df24 = flgs;
	___DrawModel_scl = clpScl;
	motlnk_current_data = 0;
	DAT_05b3defc = frame;
	if (local_8g->motion[0] != 0)
	{
		local_10 = (unsigned int)local_8g->frame[0] / local_8g->motion[0]->nbFrame;
		local_8g->frame[0] -= local_10 * local_8g->motion[0]->nbFrame;
		DAT_05b39ddc = local_8g->motion[0]->inp_fn & ~0xc0;
		DAT_05b39dfc = local_8g->motion[0]->type;
		DAT_05b39e30[0].mdata = local_8g->motion[0]->mdata;
		DAT_05b39e30[0].nbframes = local_8g->motion[0]->nbFrame;
		DAT_05b39e30[0].frame = local_8g->frame[0];
	}
	else
	{
		DAT_05b39ddc = 0;
		DAT_05b39dfc = 0;
	}
	DAT_05b39e30[0].cnt = 0;
	DAT_05b39e30[0].mtrx = 0;
	if (local_8g->motion[1] != 0)
	{
		local_14 = (unsigned int)local_8g->frame[1] / local_8g->motion[1]->nbFrame;
		local_8g->frame[1] -= local_14 * local_8g->motion[1]->nbFrame;
		DAT_05b39de0 = local_8g->motion[1]->inp_fn & ~0xc0;
		DAT_05b39e00 = local_8g->motion[1]->type;
		DAT_05b39e30[1].mdata = local_8g->motion[1]->mdata;
		DAT_05b39e30[1].nbframes = local_8g->motion[1]->nbFrame;
		DAT_05b39e30[1].frame = local_8g->frame[1];
	}
	else
	{
		DAT_05b39de0 = 0;
		DAT_05b39e00 = 0;
	}
	DAT_05b39e30[1].cnt = 0;
	DAT_05b39e30[1].mtrx = 0;
	motlnk_data_fnc[0] = motlnk_data_func_table[DAT_05b39ddc];
	if ((local_ci->evalflags & 0x20) != 0)
	{
		motlnk_rotate_func = (void (*)(float (*)[16], long, long, long))njRotateZXY;
	}
	else
	{
		motlnk_rotate_func = (void (*)(float (*)[16], long, long, long))njRotateXYZ;
	}
	if ((DAT_05b39dfc & 1) != 0)
	{
		DAT_05b39e78[0] = MotLnk_IntTranslateData;
	}
	else
	{
		DAT_05b39e78[0] = MotLnk_ObjTranslateData;
	}
	if ((DAT_05b39dfc & 2) != 0)
	{
		DAT_05b39e08[0] = MotLnk_IntRotateData;
	}
	else
	{
		DAT_05b39e08[0] = MotLnk_ObjRotateData;
	}
	if ((DAT_05b39dfc & 4) != 0)
	{
		DAT_05b3dee4[0] = MotLnk_IntScaleData;
	}
	else
	{
		DAT_05b3dee4[0] = MotLnk_ObjScaleData;
	}
	motlnk_data_fnc[1] = motlnk_data_func_table[DAT_05b39de0];
	if ((local_ci->evalflags & 0x20) != 0)
	{
		motlnk_rotate_func = (void (*)(float (*)[16], long, long, long))njRotateZXY;
	}
	else
	{
		motlnk_rotate_func = (void (*)(float (*)[16], long, long, long))njRotateXYZ;
	}
	if ((DAT_05b39e00 & 1) != 0)
	{
		DAT_05b39e78[1] = MotLnk_IntTranslateData;
	}
	else
	{
		DAT_05b39e78[1] = MotLnk_ObjTranslateData;
	}
	if ((DAT_05b39e00 & 2) != 0)
	{
		DAT_05b39e08[1] = MotLnk_IntRotateData;
	}
	else
	{
		DAT_05b39e08[1] = MotLnk_ObjRotateData;
	}
	if ((DAT_05b39e00 & 4) != 0)
	{
		DAT_05b3dee4[1] = MotLnk_IntScaleData;
	}
	else
	{
		DAT_05b3dee4[1] = MotLnk_ObjScaleData;
	}
	MotLnk_PushPop(local_ci);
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
