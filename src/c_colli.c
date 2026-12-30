#include "decls.h"
extern signed char DAT_025d9b80[];
float FUN_004d55a0(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4);
float FUN_004d5a50(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4);
void FUN_004d60d0(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4);
float FUN_004d6810(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4);
float FUN_004d6f00(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4);
extern signed char DAT_025d9b68[10];
extern signed char DAT_025d9b74[10];
struct CCL_INFO;
struct taskwk *CCL_GetNearestKindDir(struct taskwk *twp, long dir_ang, long range_ang, short kind);
float FUN_004d5370(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4);
void CCL_SelectColliFunctionPONormal(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2);
void FUN_004d1730(struct taskwk *param_1, struct CCL_INFO *param_2, struct NJS_POINT3 *param_3);
void ConvertPositionGlobalToLocal(struct NJS_POINT3 *center1, struct NJS_POINT3 *center2, long angy, struct NJS_POINT3 *v);
void ConvertPositionLocalToGlobal(struct NJS_POINT3 *center1, struct NJS_POINT3 *center2, long angy, struct NJS_POINT3 *v);
int FUN_004d0a20(struct taskwk *param_1, struct taskwk *param_2);
int FUN_004d0a20(struct taskwk *param_1, struct taskwk *param_2);
extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
int FUN_004d0a20(struct taskwk *param_1, struct taskwk *param_2);
int FUN_004d97c0(struct taskwk *param_1, void *param_2);
void FUN_004d9850(int param_1);
static __inline float FUN_004d0ad0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2);
void FUN_004d0b30(struct taskwk *param_1, struct taskwk *param_2, float param_3);
int FUN_004d0a20(struct taskwk *param_1, struct taskwk *param_2);
extern float _nj_unit_matrix_[16];
void FreeColliWork(struct taskwk *twp);
extern long GrvDir;
int FUN_004d9b30(int param_1);
int FUN_004d9a50(int param_1);
extern struct taskwk *DAT_05b9ecd8[16];
extern struct taskwk *DAT_05ba2490[16];
int FUN_004da3f0(char *param_1);
extern int DAT_025d9b40[10];
extern struct taskwk *DAT_05ba0bb0[16];
extern long IsChaoGarden;
extern unsigned short ael_num0;
extern unsigned short arl_num0;
extern unsigned short ael_num1;
extern unsigned short arl_num1;
extern struct colaround around_enemy_list_p0[];
extern struct colaround around_ring_list_p0[];
extern struct colaround around_enemy_list_p1[];
extern struct colaround around_ring_list_p1[];
extern unsigned short DAT_05ba248c;
extern unsigned short DAT_05b9e4c4;
extern unsigned short enemy_entry_num;
extern unsigned short enemy_entry_num_pre;
extern unsigned short enemy2_entry_num;
extern unsigned short enemy2_entry_num_pre;
extern unsigned short DAT_05b9f320;
extern unsigned short object2_entry_num;
extern unsigned short DAT_05ba2488;
extern unsigned short item2_entry_num;
extern unsigned short DAT_05b9f2dc;
extern unsigned short chao_entry_num;
void FUN_004d05a0();
void FUN_004d0520();
void FUN_004da540(long param_1);
extern struct CCL_SEARCH Search;

// FUNCTION: SADX 0x004cfb80
long CCL_Init(struct task *tp, struct CCL_INFO *info, long nbInfo, unsigned char id)
{
	struct colliwk *local_8g;
	struct CCL_INFO *local_cg;

	if (tp->twp == 0)
	{
		return 0;
	}
	if (tp->twp->cwp != 0)
	{
		FreeColliWork(tp->twp);
	}
	local_8g = (struct colliwk *)CAlloc(1, 0xa8);
	if (local_8g == 0)
	{
		return 0;
	}
	local_cg = (struct CCL_INFO *)CAlloc(nbInfo, 0x30);
	if (local_cg == 0)
	{
		FUN_004da8f0(tp);
		return 0;
	}
	memcpy(local_cg, info, nbInfo * 0x30);
	local_8g->info = local_cg;
	local_8g->flag |= 0x8000;
	if (id == 2 || id == 3 || id == 7)
	{
		local_8g->flag |= 0x40;
	}
	local_8g->id = id;
	local_8g->nbInfo = (short)nbInfo;
	tp->twp->cwp = local_8g;
	local_8g->mytask = tp;
	CCL_ClearInfo(tp->twp);
	CCL_CalcRange(tp->twp);
	return 1;
}

// FUNCTION: SADX 0x004cfcb0
long CCL_InitShare(struct task *tp, struct CCL_INFO *info, long nbInfo, unsigned char id)
{
	struct colliwk *local_8;

	if (tp->twp == (struct taskwk *)0)
	{
		return 0;
	}
	local_8 = (struct colliwk *)CAlloc(1, 0xa8);
	if (local_8 == (struct colliwk *)0)
	{
		return 0;
	}
	*(int *)((char *)local_8 + 0xc) = (int)info;
	local_8->flag = (short)(local_8->flag & ~0x8000);
	if (id == 2 || id == 3 || id == 7)
	{
		local_8->flag = (short)(local_8->flag | 0x40);
	}
	local_8->id = id;
	local_8->nbInfo = (unsigned short)nbInfo;
	tp->twp->cwp = local_8;
	local_8->mytask = tp;
	CCL_ClearInfo(tp->twp);
	CCL_CalcRange(tp->twp);
	return 1;
}

// STUB: SADX 0x004cfd90
void CCL_ClearInfo(struct taskwk *twp)
{
}

// STUB: SADX 0x004cfe90
void CCL_CalcColliCenterS(struct taskwk *twp, struct CCL_INFO *info, struct NJS_POINT3 *center)
{
}

// STUB: SADX 0x004d00f0
void CCL_CalcColliCenterSEX(struct taskwk *twp, struct CCL_INFO *info, struct NJS_POINT3 *center)
{
}

// FUNCTION: SADX 0x004d0320
void CCL_CalcColliCenterR(struct taskwk *twp, struct CCL_INFO *info, struct NJS_POINT3 *center)
{
	if ((info->attr & 0x20) != 0)
	{
		center->x = info->center.x;
		center->y = info->center.y;
		center->z = info->center.z;
		return;
	}
	njPushMatrix(&_nj_unit_matrix_);
	njTranslateEx(&twp->pos);
	if ((info->attr & 0x8000) == 0)
	{
		if ((info->attr & 0x200) != 0)
		{
			if (twp->ang.y != 0)
			{
				njRotateY(0, (Uint16)twp->ang.y);
			}
			if (twp->ang.z != 0)
			{
				njRotateZ(0, (unsigned short)twp->ang.z);
			}
			if (twp->ang.x != 0)
			{
				njRotateX(0, (Uint16)twp->ang.x);
			}
		}
		else
		{
			if (twp->ang.z != 0)
			{
				njRotateZ(0, (unsigned short)twp->ang.z);
			}
			if (twp->ang.x != 0)
			{
				njRotateX(0, (Uint16)twp->ang.x);
			}
			if (twp->ang.y != 0)
			{
				njRotateY(0, (Uint16)twp->ang.y);
			}
		}
	}
	njCalcPoint(0, &info->center, center);
	njPopMatrixEx();
}

// FUNCTION: SADX 0x004d0460
void FUN_004d0460(struct taskwk *param_1, struct CCL_INFO *param_2, struct NJS_POINT3 *param_3)
{
	if ((param_2->attr & 0x20) != 0)
	{
		param_3->x = param_2->center.x;
		param_3->y = param_2->center.y;
		param_3->z = param_2->center.z;
	}
	else
	{
		param_3->x = param_1->pos.x + param_2->center.x;
		param_3->y = param_1->pos.y + param_2->center.y;
		param_3->z = param_1->pos.z + param_2->center.z;
	}
}

// FUNCTION: SADX 0x004d04d0
void CCL_ClearSearch()
{
	Search.pTaskwk = 0;
	Search.FuncAddr = 0;
	Search.CurrNum = 0xffffffff;
	Search.Kind = 0xffffffff;
}

// FUNCTION: SADX 0x004d0500
void FUN_004d0500()
{
	CCL_ClearSearch();
	FUN_004d05a0();
	FUN_004d0520();
	FUN_004da540(3);
}

// FUNCTION: SADX 0x004d0520
void FUN_004d0520()
{
	DAT_05ba248c = 0;
	DAT_05b9e4c4 = 0;
	enemy_entry_num_pre = enemy_entry_num;
	enemy2_entry_num_pre = enemy2_entry_num;
	enemy_entry_num = 0;
	enemy2_entry_num = 0;
	DAT_05b9f320 = 0;
	object2_entry_num = 0;
	DAT_05ba2488 = 0;
	item2_entry_num = 0;
	DAT_05b9f2dc = 0;
	chao_entry_num = 0;
}

// FUNCTION: SADX 0x004d05a0
void FUN_004d05a0()
{
	ael_num0 = 0;
	arl_num0 = 0;
	ael_num1 = 0;
	arl_num1 = 0;
	around_enemy_list_p0[0].twp = 0;
	around_ring_list_p0[0].twp = 0;
	around_enemy_list_p1[0].twp = 0;
	around_ring_list_p1[0].twp = 0;
}

// FUNCTION: SADX 0x004d05f0
void CCL_Analyze()
{
	int local_8;

	if (IsChaoGarden)
	{
		for (local_8 = 0; local_8 < DAT_05ba248c; local_8++)
		{
			CCL_ClearInfo(DAT_05ba0bb0[local_8]);
		}
	}
	CCL_ClearSearch();
	FUN_004d05a0();
	njPushMatrixEx();
	CCL_PCheckColli();
	CCL_BCheckColli();
	CCL_CCheckColli();
	CCL_E2CheckColli();
	CCL_OCheckColli();
	CCL_O2CheckColli();
	njPopMatrixEx();
	FUN_004d0520();
}

// STUB: SADX 0x004d0670
void CCL_PCheckColli()
{
}

// STUB: SADX 0x004d0930
void CCL_CalcColli(struct taskwk *twp1, struct taskwk *twp2)
{
}

// FUNCTION: SADX 0x004d0a20
int FUN_004d0a20(struct taskwk *param_1, struct taskwk *param_2)
{
	float local_ci;
	float local_18;
	float local_14;
	float local_10;
	int local_8g;

	local_8g = 0;
	if (param_1 != 0)
	{
		if (param_1->cwp != 0)
		{
			if (param_2 != 0)
			{
				if (param_2->cwp != 0)
				{
					local_10 = param_1->cwp->colli_range;
					local_14 = param_2->cwp->colli_range;
					local_18 = (local_10 + local_14) * (local_10 + local_14);
					local_ci = FUN_004d0ad0(&param_1->pos, &param_2->pos);
					if (local_ci < local_18)
					{
						local_8g = 1;
					}
					FUN_004d0b30(param_1, param_2, local_ci);
				}
			}
		}
	}
	return local_8g;
}

// PLACEHOLDER: UNKNOWN_LENGTH_SQUARED_INLINE: likely an inline function, since the code subtracts in the order in which an inlined call evaluates its arguments.
static __inline float UNKNOWN_LENGTH_SQUARED_INLINE(float param_1, float param_2, float param_3)
{
	return param_1 * param_1 + param_2 * param_2 + param_3 * param_3;
}

// FUNCTION: SADX 0x004d0ad0
static __inline float FUN_004d0ad0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2)
{
	return UNKNOWN_LENGTH_SQUARED_INLINE(param_1->x - param_2->x, param_1->y - param_2->y, param_1->z - param_2->z);
}

// STUB: SADX 0x004d0b30
void FUN_004d0b30(struct taskwk *param_1, struct taskwk *param_2, float param_3)
{
}

// FUNCTION: SADX 0x004d0ca0
int FUN_004d0ca0(int param_1, int param_2, int param_3, int param_4)
{
	int local_cg;
	int local_8g;

	local_cg = *(int *)(param_1 + 0x38);
	local_8g = *(int *)(param_3 + 0x38);
	if (((*(int *)(param_4 + 4)) & DAT_025d9b40[*(unsigned short *)local_cg]) != 0)
	{
		return 1;
	}
	if (((*(int *)(param_2 + 4)) & DAT_025d9b40[*(unsigned short *)local_8g]) != 0)
	{
		return 1;
	}
	return 0;
}

// STUB: SADX 0x004d10b0
void FUN_004d10b0(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
}

// FUNCTION: SADX 0x004d1330
long CCL_CheckPushOut(struct colliwk *cwp1, struct CCL_INFO *info1, struct colliwk *cwp2, struct CCL_INFO *info2)
{
	int local_14;
	int local_ci;
	unsigned short local_10;
	unsigned short local_8g;

	local_14 = cwp1->id;
	local_ci = cwp2->id;
	local_10 = info1->push;
	local_8g = info2->push;
	if ((local_8g & DAT_025d9b74[local_14]) == 0)
	{
		return 0;
	}
	if ((info1->attr & 0x4000) != 0)
	{
		if ((info2->attr & 0x4000) != 0)
		{
			if ((info2->damage & 0x10) != 0)
			{
				return 0;
			}
		}
	}
	if ((local_10 & DAT_025d9b68[local_ci]) != 0)
	{
		return 0;
	}
	cwp1->flag |= 0x10;
	return 1;
}

// PLACEHOLDER: UNKNOWN_DAMAGE_MACRO: likely a macro, since a do-while loop with a constant test wraps the two flag sets.
#define UNKNOWN_DAMAGE_MACRO(param_1, param_2) \
	do \
	{ \
		(param_1)->flag |= 0x20; \
		(param_2)->damage |= 0x10; \
	} while (0)

// FUNCTION: SADX 0x004d13e0
void CCL_CheckDamage(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
	struct colliwk *local_cg;
	struct colliwk *local_8g;

	local_cg = twp1->cwp;
	local_8g = twp2->cwp;
	{
		int local_14;
		unsigned char local_e;
		unsigned char local_dg;
		local_14 = local_8g->id;
		local_e = info1->damage & 3;
		local_dg = (info2->damage & 0xc) >> 2;
		if ((info2->attr & 0x400) != 0 && local_e > local_dg
			&& (info1->damage & DAT_025d9b80[local_14]) != 0)
		{
			UNKNOWN_DAMAGE_MACRO(local_8g, info2);
			twp2->flag |= 4;
		}
	}
	{
		int local_1c;
		unsigned char local_15;
		unsigned char local_16l;
		local_1c = local_cg->id;
		local_15 = info2->damage & 3;
		local_16l = (info1->damage & 0xc) >> 2;
		if ((info1->attr & 0x400) != 0 && local_15 > local_16l
			&& (info2->damage & DAT_025d9b80[local_1c]) != 0)
		{
			UNKNOWN_DAMAGE_MACRO(local_cg, info1);
			twp1->flag |= 4;
		}
	}
}

// STUB: SADX 0x004d1520
void CCL_ExchangeInfo(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
}

// PLACEHOLDER: UNKNOWN_COPY_VECTOR_MACRO: likely a macro, since the copy walks two float pointers through the vector.
#define UNKNOWN_COPY_VECTOR_MACRO(param_1, param_2) \
	{ \
		float *local_cg; \
		float *local_8g; \
		local_cg = (float *)(param_2); \
		local_8g = (float *)(param_1); \
		*local_8g = *local_cg; \
		local_8g++; \
		local_cg++; \
		*local_8g = *local_cg; \
		local_8g++; \
		local_cg++; \
		*local_8g = *local_cg; \
	}

// PLACEHOLDER: UNKNOWN_MATRIX_MACRO: likely a macro, since a do-while loop with a constant test wraps the two matrix calls.
#define UNKNOWN_MATRIX_MACRO() \
	do \
	{ \
		njPopMatrixEx(); \
		njPushMatrixEx(); \
	} while (0)

// PLACEHOLDER: UNKNOWN_ADD_VECTOR_MACRO: likely a macro, since the sum loads and stores the vectors through one walking float pointer.
#define UNKNOWN_ADD_VECTOR_MACRO(param_1, param_2, param_3) \
	{ \
		float local_28; \
		float local_24; \
		float local_20; \
		float local_1c; \
		float local_18; \
		float local_14; \
		float *local_10; \
		local_10 = (float *)(param_2); \
		local_24 = *local_10++; \
		local_14 = *local_10++; \
		local_20 = *local_10++; \
		local_10 -= 3; \
		local_10 = (float *)(param_3); \
		local_1c = *local_10++; \
		local_18 = *local_10++; \
		local_28 = *local_10++; \
		local_10 -= 3; \
		local_24 += local_1c; \
		local_14 += local_18; \
		local_20 += local_28; \
		local_10 = (float *)(param_1); \
		local_10 += 3; \
		*--local_10 = local_20; \
		*--local_10 = local_14; \
		*--local_10 = local_24; \
	}

// FUNCTION: SADX 0x004d1730
void FUN_004d1730(struct taskwk *param_1, struct CCL_INFO *param_2, struct NJS_POINT3 *param_3)
{
	if (param_2->attr & 0x20)
	{
		UNKNOWN_COPY_VECTOR_MACRO(param_3, &param_2->center);
	}
	else if (!(param_2->attr & 0x8000))
	{
		njUnitMatrix(0);
		njTranslateEx(&param_1->pos);
		if (param_2->attr & 0x200)
		{
			if (param_1->ang.y != 0)
			{
				njRotateY(0, (Uint16)param_1->ang.y);
			}
			if (param_1->ang.z != 0)
			{
				njRotateZ(0, (Uint16)param_1->ang.z);
			}
			if (param_1->ang.x != 0)
			{
				njRotateX(0, (Uint16)param_1->ang.x);
			}
		}
		else
		{
			if (param_1->ang.z != 0)
			{
				njRotateZ(0, (Uint16)param_1->ang.z);
			}
			if (param_1->ang.x != 0)
			{
				njRotateX(0, (Uint16)param_1->ang.x);
			}
			if (param_1->ang.y != 0)
			{
				njRotateY(0, (Uint16)param_1->ang.y);
			}
		}
		njCalcPoint(0, &param_2->center, param_3);
		UNKNOWN_MATRIX_MACRO();
	}
	else
	{
		UNKNOWN_ADD_VECTOR_MACRO(param_3, &param_1->pos, &param_2->center);
	}
}

// STUB: SADX 0x004d1e60
void CCL_SetRideFlag(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
}

// STUB: SADX 0x004d1f80
long CCL_GetRectSideNum(struct NJS_POINT3 *pos, float a, float c)
{
	return (long)0;
}

// STUB: SADX 0x004d2660
int FUN_004d2660(void *param_1, void *param_2, void *param_3, void *param_4, float *param_5, void *param_6, float param_7)
{
	return (int)0;
}

// STUB: SADX 0x004d28b0
void ColliPushOutFromRectangle(struct colliwk *cwp1, struct NJS_POINT3 *center1, struct CCL_INFO *info1, struct colliwk *cwp2, struct NJS_POINT3 *center2, struct CCL_INFO *info2)
{
}

// FUNCTION: SADX 0x004d2a50
void ConvertPositionGlobalToLocal(struct NJS_POINT3 *center1, struct NJS_POINT3 *center2, long angy, struct NJS_POINT3 *v)
{
	struct NJS_POINT3 v2;
	struct NJS_POINT3 v1;

	v1.x = center1->x - center2->x;
	v1.y = center1->y - center2->y;
	v1.z = center1->z - center2->z;
	njPushMatrix(&_nj_unit_matrix_);
	if (angy != 0)
	{
		njRotateY(0, (Uint16)angy);
	}
	njCalcVector(0, &v1, &v2);
	njPopMatrix(1);
	v->x = v2.x;
	v->y = v2.y;
	v->z = v2.z;
}

// STUB: SADX 0x004d2b00
void ConvertPositionLocalToGlobal(struct NJS_POINT3 *center1, struct NJS_POINT3 *center2, long angy, struct NJS_POINT3 *v)
{
}

// FUNCTION: SADX 0x004d3180
void CCL_CalcColliVectorC(struct taskwk *twp, struct CCL_INFO *info, struct NJS_POINT3 *v)
{
	struct NJS_POINT3 tmpv;

	tmpv.x = 0.0f;
	tmpv.y = 1.0f;
	tmpv.z = 0.0f;
	njPushMatrix(&_nj_unit_matrix_);
	njTranslateEx((NJS_VECTOR *)&twp->pos);
	if ((info->attr & 0x200) != 0)
	{
		if (((info->attr & 0x20) == 0) && ((info->attr & 0x8000) == 0))
		{
			if (twp->ang.y != 0)
			{
				njRotateY(0, (Uint16)twp->ang.y);
			}
			if (twp->ang.z != 0)
			{
				njRotateZ(0, (Uint16)twp->ang.z);
			}
			if (twp->ang.x != 0)
			{
				njRotateX(0, (Uint16)twp->ang.x);
			}
		}
		if (info->angy != 0)
		{
			njRotateY(0, (Uint16)info->angy);
		}
		if (info->angz != 0)
		{
			njRotateZ(0, (Uint16)info->angz);
		}
		if (info->angx != 0)
		{
			njRotateX(0, (Uint16)info->angx);
		}
	}
	else
	{
		if (((info->attr & 0x20) == 0) && ((info->attr & 0x8000) == 0))
		{
			if (twp->ang.z != 0)
			{
				njRotateZ(0, (Uint16)twp->ang.z);
			}
			if (twp->ang.x != 0)
			{
				njRotateX(0, (Uint16)twp->ang.x);
			}
			if (twp->ang.y != 0)
			{
				njRotateY(0, (Uint16)twp->ang.y);
			}
		}
		if (info->angz != 0)
		{
			njRotateZ(0, (Uint16)info->angz);
		}
		if (info->angx != 0)
		{
			njRotateX(0, (Uint16)info->angx);
		}
		if (info->angy != 0)
		{
			njRotateY(0, (Uint16)info->angy);
		}
	}
	njCalcVector(0, &tmpv, (struct NJS_POINT3 *)v);
	njPopMatrixEx();
}

// STUB: SADX 0x004d5160
int FUN_004d5160(float *param_1, float param_2, float param_3)
{
	return (int)0;
}

// FUNCTION: SADX 0x004d52d0
void FUN_004d52d0(char *param_1, char *param_2, NJS_POINT3 *param_3)
{
	switch (FUN_004da3f0(param_1))
	{
	case 0:
		GetPlayerPosition(*(unsigned char *)(*(int *)(*(int *)(param_2 + 0x9c) + 0x20) + 8), 1, param_3, 0);
		break;
	default:
		*param_3 = *(NJS_POINT3 *)(param_1 + 0x20);
		break;
	}
}

// FUNCTION: SADX 0x004d5330
void FUN_004d5330(char *param_1, int param_2, struct NJS_POINT3 *param_3)
{
	switch (FUN_004da3f0(param_1))
	{
	case 0:
		SetPlayerPosition(*(unsigned char *)(*(int *)(*(int *)(param_2 + 0x9c) + 0x20) + 8), 0, param_3, 0);
		break;
	}
}

// STUB: SADX 0x004d5370
float FUN_004d5370(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	return 0.0f;
}

// STUB: SADX 0x004d7dd0
void CCL_CalcColliPO(struct taskwk *twp1, struct taskwk *twp2)
{
}

// STUB: SADX 0x004d7f60
void FUN_004d7f60(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
}

// FUNCTION: SADX 0x004d8050
void CCL_SelectColliFunctionPONormal(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
	switch (info1->form)
	{
	case 0:
		switch (info2->form)
		{
		case 0:
			FUN_004d5370(twp1, info1, twp2, info2);
			break;
		case 1:
			FUN_004d55a0(twp1, info1, twp2, info2);
			break;
		case 3:
			FUN_004d60d0(twp1, info1, twp2, info2);
			break;
		case 6:
			FUN_004d6810(twp1, info1, twp2, info2);
			break;
		}
		break;
	case 1:
		switch (info2->form)
		{
		case 0:
			FUN_004d55a0(twp2, info2, twp1, info1);
			break;
		case 1:
			FUN_004d6f00(twp1, info1, twp2, info2);
			break;
		}
		break;
	case 3:
		switch (info2->form)
		{
		case 0:
			FUN_004d60d0(twp2, info2, twp1, info1);
			break;
		}
		break;
	case 2:
		switch (info2->form)
		{
		case 0:
			FUN_004d5a50(twp2, info2, twp1, info1);
			break;
		}
		break;
	case 6:
		switch (info2->form)
		{
		case 0:
			FUN_004d6810(twp2, info2, twp1, info1);
			break;
		}
		break;
	}
}

// STUB: SADX 0x004d8210
void CCL_CalcColliPW(struct taskwk *twp1, struct taskwk *twp2)
{
}

// STUB: SADX 0x004d8330
float CCL_ColliPlayer2PlaneWall(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
	return (float)0;
}

// STUB: SADX 0x004d86d0
void CCL_ColliPlayer2CircleWall(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
}

// STUB: SADX 0x004d8860
void CCL_BCheckColli()
{
}

// STUB: SADX 0x004d8ab0
void CCL_CCheckColli()
{
}

// STUB: SADX 0x004d8d20
void CCL_E2CheckColli()
{
}

// FUNCTION: SADX 0x004d8e80
void CCL_OCheckColli()
{
	struct taskwk **local_ci;
	struct taskwk **local_14;
	struct taskwk **local_8g;
	struct taskwk **local_10;

	local_ci = &DAT_05b9ecd8[DAT_05b9f320];
	for (local_14 = &DAT_05b9ecd8[0]; local_14 < local_ci; local_14++)
	{
		local_8g = &DAT_05ba2490[object2_entry_num];
		for (local_10 = &DAT_05ba2490[0]; local_10 < local_8g; local_10++)
		{
			CCL_CalcColli(*local_14, *local_10);
		}
	}
}

// FUNCTION: SADX 0x004d8f00
void CCL_O2CheckColli()
{
	struct taskwk **local_8g;
	struct taskwk **local_cj;
	struct taskwk **local_10m;
	struct taskwk **local_14;

	local_cj = &DAT_05ba2490[object2_entry_num - 1];
	local_14 = DAT_05ba2490;
	for (; local_14 < local_cj; local_14++)
	{
		local_8g = &DAT_05ba2490[object2_entry_num];
		local_10m = local_14 + 1;
		for (; local_10m < local_8g; local_10m++)
		{
			CCL_CalcColli(*local_14, *local_10m);
		}
	}
}

// STUB: SADX 0x004d8f80
void CCL_CalcRange(struct taskwk *twp)
{
}

// FUNCTION: SADX 0x004d90f0
void CalcColliRange(struct colliwk *cwp)
{
	CCL_CalcRange(cwp->mytask->twp);
}

// FUNCTION: SADX 0x004d9110
long CCL_GetHitFaceNormal(struct taskwk *twp, struct NJS_POINT3 *norm)
{
	return (long)(signed char)_GetColliFaceNormalPO(twp, norm);
}

// FUNCTION: SADX 0x004d9680
long CCL_IsPushed(struct taskwk *twp)
{
	if (twp == 0)
	{
		return 0;
	}
	if (twp->cwp != 0 && (twp->cwp->flag & 0x10) != 0)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004d96b0
long CCL_IsHit(struct taskwk *twp)
{
	if (!twp)
	{
		return 0;
	}
	if (twp->cwp && (twp->cwp->flag & 1))
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004d96e0
taskwk *CCL_IsHitPlayer(taskwk *twp)
{
	c_colli_hit_info *local_8;

	local_8 = CCL_IsHitPlayerEx(twp);
	if (local_8 != NULL)
	{
		return local_8->hit_twp;
	}
	else
	{
		return NULL;
	}
}

// STUB: SADX 0x004d9710
struct c_colli_hit_info *CCL_IsHitPlayerEx(struct taskwk *twp)
{
	return (struct c_colli_hit_info *)0;
}

// FUNCTION: SADX 0x004d97c0
int FUN_004d97c0(struct taskwk *param_1, void *param_2)
{
	if (Search.pTaskwk != param_1)
	{
		Search.pTaskwk = param_1;
		Search.FuncAddr = 0;
		Search.Kind = 0xffffffff;
		Search.CurrNum = 0xffffffff;
	}
	if (Search.FuncAddr != param_2)
	{
		Search.FuncAddr = param_2;
		Search.Kind = 0xffffffff;
		Search.CurrNum = 0xffffffff;
	}
	Search.CurrNum++;
	if (Search.CurrNum > 0x10)
	{
		Search.CurrNum = 0x10;
	}
	return Search.CurrNum;
}

// FUNCTION: SADX 0x004d9850
void FUN_004d9850(int param_1)
{
	Search.CurrNum = param_1;
}

// FUNCTION: SADX 0x004d9860
taskwk *CCL_IsHitBullet(taskwk *twp)
{
	c_colli_hit_info *local_8;

	local_8 = CCL_IsHitBulletEx(twp);
	if (local_8 != 0)
	{
		return local_8->hit_twp;
	}
	else
	{
		return 0;
	}
}

// STUB: SADX 0x004d9890
struct c_colli_hit_info *CCL_IsHitBulletEx(struct taskwk *twp)
{
	return (struct c_colli_hit_info *)0;
}

// FUNCTION: SADX 0x004d9940
taskwk *CCL_IsHitEnemy(taskwk *twp)
{
	c_colli_hit_info *local_8;

	local_8 = CCL_IsHitEnemyEx(twp);
	if (local_8 != 0)
	{
		return local_8->hit_twp;
	}
	else
	{
		return 0;
	}
}

// STUB: SADX 0x004d9970
struct c_colli_hit_info *CCL_IsHitEnemyEx(struct taskwk *twp)
{
	return (struct c_colli_hit_info *)0;
}

// FUNCTION: SADX 0x004d9a20
int FUN_004d9a20(int param_1)
{
	int local_8;

	local_8 = FUN_004d9a50(param_1);
	if (local_8 != 0)
	{
		return *(int *)(local_8 + 4);
	}
	else
	{
		return 0;
	}
}

// STUB: SADX 0x004d9a50
int FUN_004d9a50(int param_1)
{
	return (int)0;
}

// FUNCTION: SADX 0x004d9b00
int FUN_004d9b00(int param_1)
{
	int local_8;

	local_8 = FUN_004d9b30(param_1);
	if (local_8 != 0)
	{
		return *(int *)(local_8 + 4);
	}
	else
	{
		return 0;
	}
}

// STUB: SADX 0x004d9b30
int FUN_004d9b30(int param_1)
{
	return (int)0;
}

// FUNCTION: SADX 0x004d9be0
struct taskwk *CCL_IsHitKind(struct taskwk *twp, unsigned char kind)
{
	struct c_colli_hit_info *local_8;

	local_8 = CCL_IsHitKindEx(twp, kind);
	if (local_8 != NULL)
	{
		return local_8->hit_twp;
	}
	else
	{
		return NULL;
	}
}

// FUNCTION: SADX 0x004d9c10
struct task *CCL_IsHitKind2(struct taskwk *twp, unsigned char kind)
{
	struct c_colli_hit_info *local_8;

	local_8 = CCL_IsHitKindEx(twp, kind);
	if (local_8)
	{
		if (local_8->hit_twp)
		{
			if (local_8->hit_twp->cwp)
			{
				return local_8->hit_twp->cwp->mytask;
			}
		}
	}
	return 0;
}

// STUB: SADX 0x004d9c60
struct c_colli_hit_info *CCL_IsHitKindEx(struct taskwk *twp, unsigned char kind)
{
	return (struct c_colli_hit_info *)0;
}

// FUNCTION: SADX 0x004d9d50
int FUN_004d9d50(struct taskwk *param_1, void *param_2, int param_3)
{
	if (Search.pTaskwk != param_1)
	{
		Search.pTaskwk = param_1;
		Search.FuncAddr = 0;
		Search.Kind = -1;
		Search.CurrNum = -1;
	}
	if (Search.FuncAddr != param_2)
	{
		Search.FuncAddr = param_2;
		Search.Kind = -1;
		Search.CurrNum = -1;
	}
	if (Search.Kind != param_3)
	{
		Search.Kind = -1;
		Search.CurrNum = -1;
	}
	Search.CurrNum = Search.CurrNum + 1;
	if (Search.CurrNum > 0x10)
	{
		Search.CurrNum = 0x10;
	}
	return Search.CurrNum;
}

// FUNCTION: SADX 0x004d9e00
struct taskwk *CCL_IsHitPlayerWithNum(struct taskwk *twp, long info_num)
{
	struct c_colli_hit_info *local_8;
	local_8 = CCL_IsHitPlayerWithNumEx(twp, info_num);
	if (local_8 != 0)
		return local_8->hit_twp;
	else
		return 0;
}

// FUNCTION: SADX 0x004d9e30
struct task *CCL_IsHitPlayerWithNum2(struct taskwk *twp, long info_num)
{
	struct c_colli_hit_info *local_8;

	local_8 = CCL_IsHitPlayerWithNumEx(twp, info_num);
	if (local_8 != 0 && local_8->hit_twp != 0 && local_8->hit_twp->cwp != 0)
		return local_8->hit_twp->cwp->mytask;
	return 0;
}

// STUB: SADX 0x004d9e80
struct c_colli_hit_info *CCL_IsHitPlayerWithNumEx(struct taskwk *twp, long info_num)
{
	return (struct c_colli_hit_info *)0;
}

// FUNCTION: SADX 0x004d9f30
struct taskwk *CCL_IsHitObjectWithNum(struct taskwk *twp, long info_num)
{
	struct c_colli_hit_info *local_8;
	local_8 = CCL_IsHitObjectWithNumEx(twp, info_num);
	if (local_8 != 0)
		return local_8->hit_twp;
	else
		return 0;
}

// STUB: SADX 0x004d9f60
struct c_colli_hit_info *CCL_IsHitObjectWithNumEx(struct taskwk *twp, long info_num)
{
	return (struct c_colli_hit_info *)0;
}

// FUNCTION: SADX 0x004da020
struct task *CCL_IsHitKindWithNum2(struct taskwk *twp, long info_num, unsigned char kind)
{
	struct c_colli_hit_info *local_8g = CCL_IsHitKindWithNumEx(twp, info_num, kind);

	if (local_8g != NULL)
	{
		if (local_8g->hit_twp != NULL)
		{
			if (local_8g->hit_twp->cwp != NULL)
			{
				return local_8g->hit_twp->cwp->mytask;
			}
		}
	}
	return NULL;
}

// STUB: SADX 0x004da070
struct c_colli_hit_info *CCL_IsHitKindWithNumEx(struct taskwk *twp, long info_num, unsigned char kind)
{
	return (struct c_colli_hit_info *)0;
}

// FUNCTION: SADX 0x004da160
struct taskwk *CCL_IsHitWithNum(struct taskwk *twp, long info_num)
{
	struct c_colli_hit_info *local_8;

	local_8 = CCL_IsHitWithNumEx(twp, info_num);
	if (local_8 != 0)
		return local_8->hit_twp;
	else
		return 0;
}

// STUB: SADX 0x004da190
struct c_colli_hit_info *CCL_IsHitWithNumEx(struct taskwk *twp, long info_num)
{
	return (struct c_colli_hit_info *)0;
}

// STUB: SADX 0x004da260
struct taskwk *CCL_GetNearestKindDir(struct taskwk *twp, long dir_ang, long range_ang, short kind)
{
	return (struct taskwk *)0;
}

// FUNCTION: SADX 0x004da3f0
int FUN_004da3f0(char *param_1)
{
	int iVar1;

	if (param_1 == (char *)0x0)
	{
		return -1;
	}
	iVar1 = *(int *)(param_1 + 0x38);
	if (iVar1 == 0)
	{
		return -1;
	}
	return *(unsigned short *)(int *)iVar1;
}

// FUNCTION: SADX 0x004da420
int FUN_004da420(int param_1, int param_2)
{
	int local_8;

	if (param_2 < 0)
	{
		return -1;
	}
	if (param_2 >= 0x10)
	{
		return -1;
	}
	if (param_1 == 0)
	{
		return -1;
	}
	local_8 = *(int *)(param_1 + 0x38);
	if (local_8 == 0)
	{
		return -1;
	}
	return *(unsigned char *)(*(int *)(local_8 + 0xc) + param_2 * 0x30 + 1);
}

// FUNCTION: SADX 0x004da470
void CCL_Enable(struct taskwk *twp, long info_num)
{
	struct colliwk *local_8;
	if (!twp)
	{
		return;
	}
	local_8 = twp->cwp;
	if (!local_8)
	{
		return;
	}
	local_8->info[info_num].attr &= 0xffffffef;
}

// FUNCTION: SADX 0x004da4c0
void CCL_Disable(struct taskwk *twp, long info_num)
{
	struct colliwk *local_8;

	if (!twp)
	{
		return;
	}
	local_8 = twp->cwp;
	if (!local_8)
	{
		return;
	}
	local_8->info[info_num].attr |= 0x10;
}

// FUNCTION: SADX 0x004da510
struct CCL_INFO *CCL_GetInfo(struct taskwk *twp, long info_num)
{
	if (twp == 0)
		return 0;
	if (twp->cwp == 0)
		return 0;
	return (struct CCL_INFO *)((char *)twp->cwp->info + info_num * 0x30);
}

// FUNCTION: SADX 0x004da540
void FUN_004da540(long param_1)
{
	GrvDir = param_1;
}

// FUNCTION: SADX 0x004da550
long FUN_004da550()
{
	return GrvDir;
}

// FUNCTION: SADX 0x004da560
long CCL_Entry(struct task *tp)
{
	return EntryColliList(tp->twp);
}

// FUNCTION: SADX 0x004da8f0
void FUN_004da8f0(struct task *param_1)
{
	if (param_1 != 0)
	{
		FreeColliWork(param_1->twp);
	}
}

// FUNCTION: SADX 0x004da910
void FreeColliWork(struct taskwk *twp)
{
	struct colliwk *local_8;

	if (twp == 0)
	{
		return;
	}
	local_8 = twp->cwp;
	if (local_8 != 0)
	{
		if ((local_8->flag & 0x8000) != 0 && local_8->info != 0)
		{
			Free(local_8->info);
			local_8->info = 0;
		}
		Free(local_8);
		twp->cwp = 0;
	}
}

// FUNCTION: SADX 0x004da980
void SET_COLLI_RANGE(struct colliwk *cwp, float range)
{
	if (cwp != 0)
	{
		cwp->colli_range = range;
	}
}
