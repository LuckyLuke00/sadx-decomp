#include "decls.h"
#include "___now/___draw.h"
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
int FUN_004d9a50(struct taskwk *param_1);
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
extern struct taskwk *DAT_05b9e0c0[256];
extern struct taskwk *DAT_05b9f2e0[16];
extern struct taskwk *DAT_05ba2eb0[128];
extern struct taskwk *DAT_05ba30b0[128];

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

// FUNCTION: SADX 0x004cfd90
void CCL_ClearInfo(struct taskwk *twp)
{
	struct CCL_INFO *local_18;
	struct colliwk *local_14;
	float *local_10;
	struct NJS_POINT3 *local_ci;
	unsigned short local_8g;

	local_14 = twp->cwp;
	local_18 = local_14->info;
	local_8g = local_14->nbInfo;
	local_10 = (float *)local_14->hit_info;
	local_ci = &local_14->normal;
	local_14->nbHit = 0;
	local_14->flag &= ~0x3f;
	twp->flag &= ~0x3c;
	local_14->my_num = -1;
	local_14->hit_num = -1;
	local_14->hit_cwp = 0;
	while (local_8g-- != 0)
	{
		local_18->damage &= ~0x10;
		local_18++;
	}
	while (local_10 != (float *)local_ci)
	{
		*(unsigned short *)((char *)local_10 + 2) &= ~3;
		*(signed char *)local_10 = -1;
		*(signed char *)((char *)local_10 + 1) = -1;
		*(int *)((char *)local_10 + 4) = 0;
		local_10 += 2;
	}
}

// FUNCTION: SADX 0x004cfe90
void CCL_CalcColliCenterS(struct taskwk *twp, struct CCL_INFO *info, struct NJS_POINT3 *center)
{
	float local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	float local_14;
	float *local_10;
	float *local_ci;
	float *local_8g;

	if ((info->attr & 0x20) != 0)
	{
		local_ci = &info->center.x;
		local_8g = &center->x;
		*local_8g = *local_ci;
		local_8g++;
		local_ci++;
		*local_8g = *local_ci;
		local_8g++;
		local_ci++;
		*local_8g = *local_ci;
		return;
	}
	if ((info->attr & 0x8000) == 0)
	{
		njPushMatrixEx();
		njUnitMatrix(0);
		njTranslateEx(&twp->pos);
		if ((info->attr & 0x200) != 0)
		{
			if (twp->ang.y != 0)
			{
				njRotateY(0, (unsigned short)twp->ang.y);
			}
			if (twp->ang.z != 0)
			{
				njRotateZ(0, (unsigned short)twp->ang.z);
			}
			if (twp->ang.x != 0)
			{
				njRotateX(0, (unsigned short)twp->ang.x);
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
				njRotateX(0, (unsigned short)twp->ang.x);
			}
			if (twp->ang.y != 0)
			{
				njRotateY(0, (unsigned short)twp->ang.y);
			}
		}
		njCalcPoint(0, &info->center, center);
		njPopMatrixEx();
		return;
	}
	local_10 = &twp->pos.x;
	local_24 = *local_10;
	local_10++;
	local_14 = *local_10;
	local_10++;
	local_20 = *local_10;
	local_10++;
	local_10 -= 3;
	local_10 = &info->center.x;
	local_1c = *local_10;
	local_10++;
	local_18 = *local_10;
	local_10++;
	local_28 = *local_10;
	local_10++;
	local_10 -= 3;
	local_24 += local_1c;
	local_14 += local_18;
	local_20 += local_28;
	local_10 = &center->x;
	local_10 += 3;
	local_10--;
	*local_10 = local_20;
	local_10--;
	*local_10 = local_14;
	local_10--;
	*local_10 = local_24;
}

// FUNCTION: SADX 0x004d00f0
void CCL_CalcColliCenterSEX(struct taskwk *twp, struct CCL_INFO *info, struct NJS_POINT3 *center)
{
	float local_20;
	float local_1c;
	float local_18;
	float local_14;
	float local_10;
	float local_ci;
	float *local_8g;

	if ((info->attr & 0x20) != 0)
	{
		center->x = info->center.x;
		center->y = info->center.y;
		center->z = info->center.z;
		return;
	}
	if ((info->attr & 0x8000) == 0)
	{
		njPushMatrixEx();
		njUnitMatrix(0);
		njTranslateEx(&twp->pos);
		if ((info->attr & 0x200) != 0)
		{
			if (twp->ang.y != 0)
			{
				njRotateY(0, (unsigned short)twp->ang.y);
			}
			if (twp->ang.z != 0)
			{
				njRotateZ(0, (unsigned short)twp->ang.z);
			}
			if (twp->ang.x != 0)
			{
				njRotateX(0, (unsigned short)twp->ang.x);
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
				njRotateX(0, (unsigned short)twp->ang.x);
			}
			if (twp->ang.y != 0)
			{
				njRotateY(0, (unsigned short)twp->ang.y);
			}
		}
		njCalcPoint(0, &info->center, center);
		njPopMatrixEx();
		return;
	}
	local_8g = &twp->pos.x;
	local_1c = *local_8g;
	local_8g++;
	local_ci = *local_8g;
	local_8g++;
	local_18 = *local_8g;
	local_8g++;
	local_8g -= 3;
	local_8g = &info->center.x;
	local_14 = *local_8g;
	local_8g++;
	local_10 = *local_8g;
	local_8g++;
	local_20 = *local_8g;
	local_8g++;
	local_8g -= 3;
	local_1c += local_14;
	local_ci += local_10;
	local_18 += local_20;
	local_8g = &center->x;
	local_8g += 3;
	local_8g--;
	*local_8g = local_18;
	local_8g--;
	*local_8g = local_ci;
	local_8g--;
	*local_8g = local_1c;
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

// FUNCTION: SADX 0x004d0670
void CCL_PCheckColli()
{
	struct taskwk **local_14;
	struct taskwk **local_10;
	struct taskwk **local_ci;
	struct taskwk **local_8g;

	local_10 = &enemy2_entry_list[DAT_05ba248c + 0x7f];
	for (local_ci = DAT_05ba0bb0; local_ci < local_10; local_ci++)
	{
		local_8g = &DAT_05ba0bb0[DAT_05ba248c];
		for (local_14 = local_ci + 1; local_14 < local_8g; local_14++)
		{
			CCL_CalcColli(*local_ci, *local_14);
		}
	}
	local_10 = &DAT_05ba0bb0[DAT_05ba248c];
	for (local_ci = DAT_05ba0bb0; local_ci < local_10; local_ci++)
	{
		local_8g = &enemy_entry_list[enemy_entry_num];
		for (local_14 = enemy_entry_list; local_14 < local_8g; local_14++)
		{
			CCL_CalcColli(*local_ci, *local_14);
		}
		local_8g = &enemy2_entry_list[enemy2_entry_num];
		for (local_14 = enemy2_entry_list; local_14 < local_8g; local_14++)
		{
			CCL_CalcColli(*local_ci, *local_14);
		}
		local_8g = &DAT_05b9ecd8[DAT_05b9f320];
		for (local_14 = DAT_05b9ecd8; local_14 < local_8g; local_14++)
		{
			CCL_CalcColliPO(*local_ci, *local_14);
		}
		local_8g = &DAT_05ba2490[object2_entry_num];
		for (local_14 = DAT_05ba2490; local_14 < local_8g; local_14++)
		{
			CCL_CalcColliPO(*local_ci, *local_14);
		}
		local_8g = &DAT_05ba2eb0[DAT_05ba2488];
		for (local_14 = DAT_05ba2eb0; local_14 < local_8g; local_14++)
		{
			CCL_CalcColli(*local_ci, *local_14);
		}
		local_8g = &DAT_05ba30b0[item2_entry_num];
		for (local_14 = DAT_05ba30b0; local_14 < local_8g; local_14++)
		{
			CCL_CalcColli(*local_ci, *local_14);
		}
		local_8g = &DAT_05b9e0c0[DAT_05b9f2dc];
		for (local_14 = DAT_05b9e0c0; local_14 < local_8g; local_14++)
		{
			CCL_CalcColliPW(*local_ci, *local_14);
		}
		local_8g = &DAT_05b9f2e0[chao_entry_num];
		for (local_14 = DAT_05b9f2e0; local_14 < local_8g; local_14++)
		{
			CCL_CalcColli(*local_ci, *local_14);
		}
	}
}

// FUNCTION: SADX 0x004d0930
void CCL_CalcColli(struct taskwk *twp1, struct taskwk *twp2)
{
	struct colliwk *local_1c;
	struct CCL_INFO *local_18;
	struct CCL_INFO *local_14;
	struct CCL_INFO *local_10;
	struct CCL_INFO *local_ci;
	struct colliwk *local_8g;

	local_1c = twp1->cwp;
	local_8g = twp2->cwp;
	if (FUN_004d0a20(twp1, twp2) == 0)
	{
		return;
	}
	local_10 = local_1c->info + local_1c->nbInfo;
	for (local_18 = local_1c->info; local_18 < local_10; local_18++)
	{
		local_14 = local_8g->info + local_8g->nbInfo;
		for (local_ci = local_8g->info; local_ci < local_14; local_ci++)
		{
			if (FUN_004d0ca0((int)twp1, (int)local_18, (int)twp2, (int)local_ci) != 0)
			{
				continue;
			}
			if ((local_18->attr & 0x10) != 0)
			{
				continue;
			}
			if ((local_ci->attr & 0x10) != 0)
			{
				continue;
			}
			FUN_004d0d00(twp1, local_18, twp2, local_ci);
		}
	}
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

// FUNCTION: SADX 0x004d0b30
void FUN_004d0b30(struct taskwk *param_1, struct taskwk *param_2, float param_3)
{
	struct colaround *local_8;

	if (param_3 >= 10000.0f)
	{
		return;
	}
	if (param_1->cwp->id == 0 && (param_2->cwp->flag & 0x40) != 0)
	{
		if (param_1 == playertwp[0])
		{
			if (param_2->id == 0xb)
			{
				if (arl_num0 >= 0x100)
				{
					return;
				}
				local_8 = &around_ring_list_p0[arl_num0];
				arl_num0++;
			}
			else
			{
				if (ael_num0 >= 0x290)
				{
					return;
				}
				local_8 = &around_enemy_list_p0[ael_num0];
				ael_num0++;
			}
		}
		else if (param_1 == playertwp[1])
		{
			if (param_2->id == 0xb)
			{
				if (arl_num1 >= 0x100)
				{
					return;
				}
				local_8 = &around_ring_list_p1[arl_num1];
				arl_num1++;
			}
			else
			{
				if (ael_num1 >= 0x290)
				{
					return;
				}
				local_8 = &around_enemy_list_p1[ael_num1];
				ael_num1++;
			}
		}
		else
		{
			return;
		}
		local_8->twp = param_2;
		local_8->dist = param_3;
		local_8++;
		local_8->twp = 0;
	}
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

// FUNCTION: SADX 0x004d0d00
void FUN_004d0d00(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	switch (param_2->form)
	{
	case 7:
		switch (param_4->form)
		{
		case 0:
			FUN_004d5370(param_1, param_2, param_3, param_4);
			break;
		case 7:
			FUN_004d10b0(param_1, param_2, param_3, param_4);
			break;
		case 1:
			if ((param_4->push & 1) != 0)
			{
				FUN_004d1990(param_1, param_2, param_3, param_4);
			}
			else
			{
				FUN_004d55a0(param_1, param_2, param_3, param_4);
			}
			break;
		case 3:
			if ((param_4->push & 1) != 0)
			{
				FUN_004d20d0(param_1, param_2, param_3, param_4);
			}
			else
			{
				FUN_004d20d0(param_1, param_2, param_3, param_4);
			}
			break;
		case 2:
			CCL_ColliPlayer2Cylinder2(param_1, param_2, param_3, param_4);
			break;
		case 4:
			CCL_ColliPlayer2Rectangle2(param_1, param_2, param_3, param_4);
			break;
		case 5:
			FUN_004d3e40(param_1, param_2, param_3, param_4);
			break;
		case 6:
			FUN_004d6810(param_1, param_2, param_3, param_4);
		}
		break;
	case 0:
		switch (param_4->form)
		{
		case 0:
		case 7:
			FUN_004d5370(param_1, param_2, param_3, param_4);
			break;
		case 1:
			FUN_004d55a0(param_1, param_2, param_3, param_4);
			break;
		case 3:
			FUN_004d60d0(param_1, param_2, param_3, param_4);
			break;
		case 2:
			FUN_004d5a50(param_1, param_2, param_3, param_4);
			break;
		case 6:
			FUN_004d6810(param_1, param_2, param_3, param_4);
		}
		break;
	case 1:
		switch (param_4->form)
		{
		case 0:
			FUN_004d55a0(param_3, param_4, param_1, param_2);
			break;
		case 1:
			FUN_004d6f00(param_1, param_2, param_3, param_4);
			break;
		case 3:
			FUN_004d7420(param_1, param_2, param_3, param_4);
		}
		break;
	case 3:
		switch (param_4->form)
		{
		case 0:
			FUN_004d60d0(param_3, param_4, param_1, param_2);
		}
		break;
	case 2:
		switch (param_4->form)
		{
		case 0:
			FUN_004d5a50(param_3, param_4, param_1, param_2);
		}
		break;
	case 6:
		switch (param_4->form)
		{
		default:
			break;
		}
		break;
	case 8:
		switch (param_4->form)
		{
		case 7:
			FUN_004d7b10(param_1, param_2, param_3, param_4);
			break;
		case 0:
			FUN_004d7b10(param_1, param_2, param_3, param_4);
		}
	}
}

// FUNCTION: SADX 0x004d10b0
float FUN_004d10b0(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	int local_58;
	int local_54;
	struct NJS_POINT3 local_50;
	struct NJS_POINT3 local_44h;
	float local_38g;
	struct colliwk *local_34l;
	struct NJS_POINT3 local_30j;
	float local_24;
	struct NJS_POINT3 local_20;
	float local_10;
	struct colliwk *local_ci;
	float local_8g;

	local_34l = param_1->cwp;
	local_ci = param_3->cwp;
	local_8g = param_2->a;
	local_24 = param_4->a;
	FUN_004d1730(param_1, param_2, &local_20);
	FUN_004d1730(param_3, param_4, &local_30j);
	local_10 = (local_20.x - local_30j.x) * (local_20.x - local_30j.x) + (local_20.y - local_30j.y) * (local_20.y - local_30j.y) + (local_20.z - local_30j.z) * (local_20.z - local_30j.z);
	if ((local_8g + local_24) * (local_8g + local_24) > local_10)
	{
		CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
		CCL_CheckDamage(param_1, param_2, param_3, param_4);
		local_44h.x = local_20.x - local_30j.x;
		local_44h.y = 0.0f;
		local_44h.z = local_20.z - local_30j.z;
		local_50.x = local_8g + local_24 - njSqrt(local_10);
		if (njScalor(&local_44h) == 0.0f)
		{
			local_44h.y = 0.0f;
			local_44h.x = local_44h.y;
			local_44h.z = 0.1f;
		}
		else
		{
			___njUnitVector(&local_44h);
		}
		local_50.x *= 0.49f;
		local_38g = local_44h.x * local_50.x;
		local_50.y = local_44h.y * local_50.x;
		local_50.z = local_44h.z * local_50.x;
		local_34l->normal.x = local_44h.x;
		local_34l->normal.z = local_44h.z;
		local_58 = param_1->cwp->mytask->twp->counter.b[1];
		local_54 = param_3->cwp->mytask->twp->counter.b[1];
		if ((local_58 == 0 && local_54 == 2) || (local_58 == 2 && local_54 == 0))
		{
			UNKNOWN_NO_CODE();
		}
		else
		{
			if (CCL_CheckPushOut(local_34l, param_2, local_ci, param_4) != 0)
			{
				param_1->pos.x += local_38g;
				param_1->pos.y += local_50.y;
				param_1->pos.z += local_50.z;
			}
			if (CCL_CheckPushOut(local_ci, param_4, local_34l, param_2) != 0)
			{
				param_3->pos.x -= local_38g;
				param_3->pos.y -= local_50.y;
				param_3->pos.z -= local_50.z;
			}
		}
	}
	return local_10;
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

// FUNCTION: SADX 0x004d1520
void CCL_ExchangeInfo(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
	float *local_28;
	struct NJS_POINT3 *local_24;
	float *local_20;
	struct NJS_POINT3 *local_1c;
	struct CCL_INFO *local_18;
	struct colliwk *local_14;
	int local_10;
	struct colliwk *local_ci;
	int local_8g;

	local_14 = twp1->cwp;
	local_ci = twp2->cwp;
	local_18 = local_14->info;
	local_10 = 0;
	while (local_18 < info1)
	{
		local_10++;
		local_18++;
	}
	local_18 = local_ci->info;
	local_8g = 0;
	while (local_18 < info2)
	{
		local_8g++;
		local_18++;
	}
	if ((info1->attr & 8) == 0 && (info2->attr & 4) == 0)
	{
		local_1c = &local_14->normal;
		local_14->flag |= 1;
		twp1->flag |= 8;
		for (local_20 = (float *)local_14->hit_info; local_20 < (float *)local_1c; local_20 += 2)
		{
			if (*(signed char *)((char *)local_20 + 1) == -1)
			{
				local_14->nbHit++;
				*(signed char *)local_20 = (signed char)local_10;
				*(signed char *)((char *)local_20 + 1) = (signed char)local_8g;
				*(int *)((char *)local_20 + 4) = (int)twp2;
				break;
			}
		}
		local_14->hit_cwp = local_ci;
		local_14->hit_num = (short)local_8g;
		local_14->my_num = (short)local_10;
	}
	if ((info2->attr & 8) == 0 && (info1->attr & 4) == 0)
	{
		local_24 = &local_ci->normal;
		local_ci->flag |= 1;
		twp2->flag |= 8;
		for (local_28 = (float *)local_ci->hit_info; local_28 < (float *)local_24; local_28 += 2)
		{
			if (*(signed char *)((char *)local_28 + 1) == -1)
			{
				local_ci->nbHit++;
				*(signed char *)local_28 = (signed char)local_8g;
				*(signed char *)((char *)local_28 + 1) = (signed char)local_10;
				*(int *)((char *)local_28 + 4) = (int)twp1;
				break;
			}
		}
		local_ci->hit_cwp = local_14;
		local_ci->hit_num = (short)local_10;
		local_ci->my_num = (short)local_8g;
	}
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

// FUNCTION: SADX 0x004d1990
float FUN_004d1990(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	struct NJS_POINT3 local_68o;
	struct NJS_POINT3 local_5cn;
	struct NJS_POINT3 local_50l;
	float local_44r;
	struct colliwk *local_40w;
	float local_3c;
	float local_38o;
	struct NJS_POINT3 local_34q;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	float local_14;
	struct colliwk *local_10;
	float local_ci;
	float local_8g;

	local_40w = param_1->cwp;
	local_10 = param_3->cwp;
	local_ci = param_2->a;
	local_38o = param_4->a;
	local_3c = param_2->b;
	local_1c = param_4->b;
	local_18 = param_2->c;
	FUN_004d1f80(&param_1->pos, param_2, &local_34q);
	CCL_CalcColliCenterSEX(param_3, param_4, &local_50l);
	local_24 = (local_34q.x - local_50l.x) * (local_34q.x - local_50l.x) + (local_34q.z - local_50l.z) * (local_34q.z - local_50l.z);
	local_14 = local_34q.y + local_3c;
	local_20 = local_34q.y - local_3c;
	local_8g = local_50l.y + local_1c;
	local_44r = local_50l.y - local_1c;
	if (local_20 < local_8g && local_20 * 0.6f + local_14 * 0.4f > local_8g && (local_18 + local_38o) * (local_18 + local_38o) > local_24)
	{
		CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
		CCL_CheckDamage(param_1, param_2, param_3, param_4);
		local_40w->flag |= 8;
		local_10->flag |= 2;
		if (CCL_CheckPushOut(local_40w, param_2, local_10, param_4) != 0)
		{
			if (local_40w->id == 0 && FUN_004d9b00(param_1) != 0)
			{
				param_1->flag |= 0x20;
			}
			param_3->flag |= 0x10;
			param_1->pos.y = local_8g - 0.01f - local_20 + param_1->pos.y;
			param_1->ang.x = 0;
			param_1->ang.z = 0;
		}
		CCL_SetRideFlag(param_1, param_2, param_3, param_4);
	}
	else if ((local_ci + local_38o) * (local_ci + local_38o) > local_24)
	{
		if (local_14 > local_44r && local_44r + 2.0f > local_14)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_40w->flag |= 2;
			local_10->flag |= 8;
			if (CCL_CheckPushOut(local_40w, param_2, local_10, param_4) != 0)
			{
				if (local_40w->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag |= 0x10;
				}
				param_3->flag |= 0x20;
				param_1->pos.y = local_44r + 0.01f - local_14 + param_1->pos.y;
			}
		}
		else if (local_20 < local_8g && local_44r < local_14 && local_20 * 0.6f + local_14 * 0.4f < local_8g)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_40w->flag |= 4;
			local_10->flag |= 4;
			local_5cn.x = local_34q.x - local_50l.x;
			local_5cn.y = 0.0f;
			local_5cn.z = local_34q.z - local_50l.z;
			local_68o.z = njScalor(&local_5cn);
			local_68o.z -= param_2->a;
			local_68o.z -= param_4->a;
			if (local_68o.z < 0.0f)
			{
				if (njScalor(&local_5cn) == 0.0f)
				{
					local_5cn.y = 0.0f;
					local_5cn.x = local_5cn.y;
					local_5cn.z = 0.1f;
				}
				else
				{
					___njUnitVector(&local_5cn);
				}
				local_68o.z = -local_68o.z - 0.1f;
				local_68o.y = local_5cn.x * local_68o.z * 0.5f;
				local_68o.x = local_5cn.z * local_68o.z * 0.5f;
				local_40w->normal.x = local_5cn.x;
				local_40w->normal.z = local_5cn.z;
				if (CCL_CheckPushOut(local_40w, param_2, local_10, param_4) != 0)
				{
					param_1->pos.x += local_68o.y;
					param_1->pos.z += local_68o.x;
				}
			}
		}
	}
	return local_24;
}

// FUNCTION: SADX 0x004d1e60
void CCL_SetRideFlag(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
	char *local_14;
	char *local_10;
	struct colliwk *local_ci;
	struct colliwk *local_8g;

	local_ci = twp1->cwp;
	local_8g = twp2->cwp;
	if (local_ci->nbHit < 1)
	{
		return;
	}
	if ((info1->attr & 8) == 0 && (info2->attr & 4) == 0)
	{
		local_10 = (char *)local_ci + local_ci->nbHit * 8 + 8;
		if (*(int *)(local_10 + 4) == (int)twp2 && local_ci->info + *local_10 == info1 && local_8g->info + local_10[1] == info2)
		{
			*(unsigned short *)(local_10 + 2) |= 1;
		}
	}
	if (local_8g->nbHit < 1)
	{
		return;
	}
	if ((info1->attr & 4) == 0 && (info2->attr & 8) == 0)
	{
		local_14 = (char *)local_8g + local_8g->nbHit * 8 + 8;
		if (*(int *)(local_14 + 4) == (int)twp1 && local_8g->info + *local_14 == info2 && local_ci->info + local_14[1] == info1)
		{
			*(unsigned short *)(local_14 + 2) |= 2;
		}
	}
}

// FUNCTION: SADX 0x004d1f80
void FUN_004d1f80(struct NJS_POINT3 *param_1, struct CCL_INFO *param_2, struct NJS_POINT3 *param_3)
{
	struct NJS_POINT3 *local_8;

	local_8 = &param_2->center;
	switch (FUN_004da550())
	{
	case 0:
		param_3->x = param_1->x - param_2->b;
		param_3->y = param_1->y;
		param_3->z = param_1->z;
		return;
	case 1:
		param_3->x = param_1->x + param_2->b;
		param_3->y = param_1->y;
		param_3->z = param_1->z;
		return;
	case 2:
		param_3->x = param_1->x;
		param_3->y = param_1->y - param_2->b;
		param_3->z = param_1->z;
		return;
	case 3:
		param_3->x = param_1->x;
		param_3->y = param_1->y + param_2->b;
		param_3->z = param_1->z;
		return;
	case 4:
		param_3->x = param_1->x;
		param_3->y = param_1->y;
		param_3->z = param_1->z - param_2->b;
		return;
	case 5:
		param_3->x = param_1->x;
		param_3->y = param_1->y;
		param_3->z = param_1->z + param_2->b;
	}
}

// FUNCTION: SADX 0x004d20d0
void FUN_004d20d0(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	struct NJS_POINT3 local_78k;
	struct colliwk *local_6cj;
	float local_68o;
	long local_64j;
	struct NJS_POINT3 local_60r;
	struct NJS_POINT3 local_54;
	struct NJS_POINT3 local_48w;
	struct NJS_POINT3 local_3c;
	float local_2cl;
	float local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	float local_14;
	float local_10;
	struct colliwk *local_ci;
	float local_8g;

	local_6cj = param_1->cwp;
	local_ci = param_3->cwp;
	local_8g = param_2->a;
	local_54.x = param_4->a;
	local_68o = param_2->b;
	local_1c = param_4->b;
	local_18 = param_2->c;
	local_20 = param_4->c;
	local_54.y = local_8g + local_54.x;
	local_24 = local_8g + local_20;
	GetPlayerPosition(local_6cj->mytask->twp->counter.b[0], 1, &local_48w, 0);
	local_60r.x = param_1->pos.x - local_48w.x;
	local_60r.y = param_1->pos.y - local_48w.y;
	local_60r.z = param_1->pos.z - local_48w.z;
	local_2cl = njSqrt(local_60r.x * local_60r.x + local_60r.y * local_60r.y + local_60r.z * local_60r.z);
	if (local_2cl > 0.0f)
	{
		local_60r.x /= local_2cl;
		local_60r.y /= local_2cl;
		local_60r.z /= local_2cl;
		local_60r.x *= 2.5f;
		local_60r.y *= 2.5f;
		local_60r.z *= 2.5f;
	}
	else
	{
		local_2cl = 0.01f;
		local_60r.x = 0.0f;
		local_60r.y = 0.0f;
		local_60r.z = 0.0f;
	}
	local_64j = (long)(float)ceil(local_2cl / 2.5);
	local_3c.x = local_48w.x;
	local_3c.y = local_48w.y + local_68o;
	local_3c.z = local_48w.z;
	CCL_CalcColliCenterSEX(param_3, param_4, &local_78k);
	local_28 = local_78k.y + local_1c;
	local_54.z = local_78k.y - local_1c;
	while (local_64j > 0)
	{
		local_64j--;
		if (local_64j > 0)
		{
			local_3c.x += local_60r.x;
			local_3c.y += local_60r.y;
			local_3c.z += local_60r.z;
		}
		else
		{
			local_3c.x = param_1->pos.x;
			local_3c.y = param_1->pos.y + local_68o;
			local_3c.z = param_1->pos.z;
		}
		local_14 = local_3c.y + local_68o;
		local_10 = local_3c.y - local_68o;
		if (local_10 < local_28 && local_28 - 4.0f < local_10 && FUN_004d2660(local_6cj, &local_3c, param_2, local_ci, &local_78k, param_4, local_18) != 0)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			param_3->flag |= 0x10;
			local_6cj->flag |= 8;
			local_ci->flag |= 2;
			if (CCL_CheckPushOut(local_6cj, param_2, local_ci, param_4) != 0)
			{
				param_1->pos.y = local_28 - 0.01f;
				param_1->ang.x = 0;
				param_1->ang.z = 0;
				param_1->flag |= 0x20;
				param_1->flag &= ~8;
			}
			SetPlayerPosition(local_6cj->mytask->twp->counter.b[0], 0, &param_1->pos, 0);
			return;
		}
		else if (FUN_004d2660(local_6cj, &local_3c, param_2, local_ci, &local_78k, param_4, local_8g) != 0)
		{
			if (local_14 > local_54.z && local_54.z + 2.0f > local_14)
			{
				CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
				CCL_CheckDamage(param_1, param_2, param_3, param_4);
				param_3->flag |= 0x20;
				local_6cj->flag |= 2;
				local_ci->flag |= 8;
				if (CCL_CheckPushOut(local_6cj, param_2, local_ci, param_4) != 0)
				{
					param_1->pos.y = local_54.z + 0.01f - local_68o * 2.0f;
					param_1->flag &= ~8;
					param_1->flag |= 0x10;
				}
				SetPlayerPosition(local_6cj->mytask->twp->counter.b[0], 0, &param_1->pos, 0);
				return;
			}
			else if (local_28 - 4.0f > local_10 && local_54.z < local_14)
			{
				CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
				CCL_CheckDamage(param_1, param_2, param_3, param_4);
				local_6cj->flag |= 4;
				local_ci->flag |= 4;
				if (CCL_CheckPushOut(local_6cj, param_2, local_ci, param_4) != 0)
				{
					ColliPushOutFromRectangle(local_6cj, &local_3c, param_2, local_ci, &local_78k, param_4);
				}
				SetPlayerPosition(local_6cj->mytask->twp->counter.b[0], 0, &param_1->pos, 0);
				return;
			}
		}
	}
}

// FUNCTION: SADX 0x004d2660
int FUN_004d2660(struct colliwk *param_1, struct NJS_POINT3 *param_2, struct CCL_INFO *param_3, struct colliwk *param_4, struct NJS_POINT3 *param_5, struct CCL_INFO *param_6, float param_7)
{
	float local_9ci;
	struct NJS_POINT3 local_98i;
	struct taskwk *local_8cl;
	float local_88;
	struct NJS_POINT3 local_84[4];
	struct taskwk *local_54i;
	float local_50k;
	unsigned char local_49k;
	float local_48;
	struct NJS_POINT3 local_44;
	struct NJS_POINT3 local_38[4];

	local_8cl = param_1->mytask->twp;
	local_54i = param_4->mytask->twp;
	local_48 = param_3->a;
	local_50k = param_3->c;
	local_9ci = param_6->a;
	local_88 = param_6->c;
	local_98i.x = param_2->x;
	local_98i.y = param_2->y;
	local_98i.z = param_2->z;
	local_38[0].x = local_9ci + param_7;
	local_38[0].y = local_98i.y;
	local_38[0].z = local_88 + param_7;
	local_38[1].x = local_9ci + param_7;
	local_38[1].y = local_98i.y;
	local_38[1].z = -(local_88 + param_7);
	local_38[2].x = -(local_9ci + param_7);
	local_38[2].y = local_98i.y;
	local_38[2].z = -(local_88 + param_7);
	local_38[3].x = -(local_9ci + param_7);
	local_38[3].y = local_98i.y;
	local_38[3].z = local_88 + param_7;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	UNKNOWN_ROTATE_Y_MACRO(0, param_6->angy + local_54i->ang.y);
	for (local_49k = 0; local_49k < 4; local_49k++)
	{
		njCalcPoint(0, &local_38[local_49k], &local_84[local_49k]);
		local_38[local_49k].x = param_5->x + local_84[local_49k].x;
		local_38[local_49k].y = local_98i.y;
		local_38[local_49k].z = param_5->z + local_84[local_49k].z;
	}
	njPopMatrix(1);
	for (local_49k = 0; local_49k < 4; local_49k++)
	{
		FUN_004fb150(&local_98i, &local_38[local_49k], &local_38[(local_49k + 1) % 4], &local_44);
		if (local_44.y <= 0.0f)
		{
			return 0;
		}
	}
	return 1;
}

// FUNCTION: SADX 0x004d28b0
void ColliPushOutFromRectangle(struct colliwk *cwp1, struct NJS_POINT3 *center1, struct CCL_INFO *info1, struct colliwk *cwp2, struct NJS_POINT3 *center2, struct CCL_INFO *info2)
{
	float local_44h;
	float local_40m;
	float local_3cq;
	float local_38g;
	int local_34l;
	float local_30j;
	struct taskwk *local_2cg;
	float local_28;
	float local_24;
	struct taskwk *local_20;
	float local_1c;
	struct NJS_POINT3 v;
	float local_8g;

	local_2cg = cwp1->mytask->twp;
	local_20 = cwp2->mytask->twp;
	local_1c = info1->a;
	local_30j = info2->a;
	local_24 = info2->c;
	if ((info2->attr & 0x20) != 0 || (info2->attr & 0x8000) != 0)
	{
		local_34l = -info2->angy;
	}
	else
	{
		local_34l = -(local_20->ang.y + info2->angy);
	}
	ConvertPositionGlobalToLocal(center1, center2, local_34l, &v);
	local_38g = (local_30j + local_1c) * v.z;
	local_3cq = (local_24 + local_1c) * v.x;
	local_8g = local_38g - local_3cq;
	local_28 = local_38g + local_3cq;
	if (local_8g > 0.0f)
	{
		if (local_28 > 0.0f)
		{
			v.z = (local_24 + local_1c) * 0.999f;
		}
		else
		{
			v.x = -(local_30j + local_1c) * 0.999f;
		}
	}
	else if (local_28 > 0.0f)
	{
		v.x = local_1c * 0.999f + local_30j;
	}
	else
	{
		v.z = -(local_24 + local_1c) * 0.999f;
	}
	ConvertPositionLocalToGlobal(center1, center2, local_34l, &v);
	local_44h = v.x - center1->x;
	local_40m = v.z - center1->z;
	local_2cg->pos.x = center1->x + local_44h;
	local_2cg->pos.z = center1->z + local_40m;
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

// FUNCTION: SADX 0x004d2b00
void ConvertPositionLocalToGlobal(struct NJS_POINT3 *center1, struct NJS_POINT3 *center2, long angy, struct NJS_POINT3 *v)
{
	struct NJS_POINT3 v1;

	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (-angy != 0)
	{
		njRotateY(0, (unsigned short)-angy);
	}
	njCalcVector(0, v, &v1);
	njPopMatrixEx();
	v->x = v1.x + center2->x;
	v->y = v1.y + center2->y;
	v->z = v1.z + center2->z;
}

// FUNCTION: SADX 0x004d2b90
float CCL_ColliPlayer2Cylinder2(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
	struct NJS_POINT3 local_cc;
	struct NJS_POINT3 local_c0j;
	float local_b4;
	struct NJS_POINT3 local_b0;
	float local_a4l;
	struct NJS_POINT3 local_a0g;
	struct NJS_POINT3 local_94p;
	struct NJS_LINE line;
	struct NJS_POINT3 local_70g;
	struct colliwk *local_64h;
	struct NJS_POINT3 local_60g;
	float local_54l;
	float local_50x;
	struct NJS_POINT3 local_4cz;
	float local_40l;
	struct NJS_POINT3 local_3cgh;
	float local_30;
	float local_2cj;
	struct colliwk *local_28gv;
	float local_24s;
	struct NJS_POINT3 local_20h;
	struct NJS_POINT3 local_14m;

	local_64h = twp1->cwp;
	local_28gv = twp2->cwp;
	local_24s = info1->a;
	local_50x = info2->a;
	local_54l = info1->b;
	local_30 = info2->b;
	local_2cj = info1->c;
	CCL_CalcColliCenterS(twp1, info1, &local_4cz);
	CCL_CalcColliVectorC(twp2, info2, &local_3cgh);
	CCL_CalcColliCenterSEX(twp2, info2, &local_60g);
	local_20h.x = (local_54l + local_30) * local_3cgh.x + local_60g.x;
	local_20h.y = (local_54l + local_30) * local_3cgh.y + local_60g.y;
	local_20h.z = (local_54l + local_30) * local_3cgh.z + local_60g.z;
	local_14m.x = local_60g.x - (local_54l + local_30) * local_3cgh.x;
	local_14m.y = local_60g.y - (local_54l + local_30) * local_3cgh.y;
	local_14m.z = local_60g.z - (local_54l + local_30) * local_3cgh.z;
	line.px = local_14m.x;
	line.py = local_14m.y;
	line.pz = local_14m.z;
	line.vx = local_3cgh.x;
	line.vy = local_3cgh.y;
	line.vz = local_3cgh.z;
	local_40l = njDistanceP2L(&local_4cz, &line, &local_a0g);
	local_94p.x = local_20h.x - local_a0g.x;
	local_94p.y = local_20h.y - local_a0g.y;
	local_94p.z = local_20h.z - local_a0g.z;
	local_70g.x = local_14m.x - local_a0g.x;
	local_70g.y = local_14m.y - local_a0g.y;
	local_70g.z = local_14m.z - local_a0g.z;
	if (local_24s + local_50x > local_40l && njInnerProduct(&local_94p, &local_70g) < 0.0f)
	{
		local_a4l = (local_60g.x - local_a0g.x) * (local_60g.x - local_a0g.x) + (local_60g.y - local_a0g.y) * (local_60g.y - local_a0g.y) + (local_60g.z - local_a0g.z) * (local_60g.z - local_a0g.z);
		CCL_ExchangeInfo(twp1, info1, twp2, info2);
		CCL_CheckDamage(twp1, info1, twp2, info2);
		local_28gv->flag |= 4;
		if ((local_30 + local_54l - 3.0f) * (local_30 + local_54l - 3.0f) > local_a4l)
		{
			local_b0.x = local_4cz.x - local_a0g.x;
			local_b0.y = local_4cz.y - local_a0g.y;
			local_b0.z = local_4cz.z - local_a0g.z;
			local_b4 = local_24s + local_50x - local_40l - 0.1f;
			if (njScalor(&local_b0) == 0.0f)
			{
				local_b0.y = 0.0f;
				local_b0.x = local_b0.y;
				local_b0.z = 0.1f;
			}
			else
			{
				___njUnitVector(&local_b0);
			}
			local_b0.x *= local_b4;
			local_b0.y *= local_b4;
			local_b0.z *= local_b4;
			if (CCL_CheckPushOut(local_64h, info1, local_28gv, info2) != 0)
			{
				twp1->pos.x += local_b0.x;
				twp1->pos.y += local_b0.y;
				twp1->pos.z += local_b0.z;
			}
			if (CCL_CheckPushOut(local_28gv, info2, local_64h, info1) != 0)
			{
				twp2->pos.x -= local_b0.x;
				twp2->pos.y -= local_b0.y;
				twp2->pos.z -= local_b0.z;
			}
		}
		else if (local_2cj + local_50x > local_40l)
		{
			local_cc.x = 0.0f;
			local_cc.y = 1.0f;
			local_cc.z = 0.0f;
			local_c0j = local_a0g;
			njSubVector(&local_c0j, &local_60g);
			if (njScalor(&local_c0j) == 0.0f)
			{
				local_c0j.y = 0.0f;
				local_c0j.x = local_c0j.y;
				local_c0j.z = 0.1f;
			}
			else
			{
				___njUnitVector(&local_c0j);
			}
			if (njInnerProduct(&local_cc, &local_c0j) > 0.65)
			{
				twp1->flag |= 0x20;
				twp2->flag |= 0x10;
				local_64h->flag |= 8;
				local_28gv->flag |= 2;
			}
			local_c0j.x = (local_54l + local_30 - njSqrt(local_a4l)) * local_c0j.x;
			local_c0j.y = (local_54l + local_30 - njSqrt(local_a4l)) * local_c0j.y;
			local_c0j.z = (local_54l + local_30 - njSqrt(local_a4l)) * local_c0j.z;
			CCL_SetRideFlag(twp1, info1, twp2, info2);
			if (CCL_CheckPushOut(local_64h, info1, local_28gv, info2) != 0)
			{
				njAddVector(&twp1->pos, &local_c0j);
				twp1->flag &= ~8;
			}
		}
	}
	return local_40l;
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

// FUNCTION: SADX 0x004d3370
float CCL_ColliPlayer2Rectangle2(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
	struct NJS_POINT3 local_d4g;
	float local_c8;
	struct NJS_POINT3 local_c4;
	struct NJS_POINT3 local_b8j;
	struct NJS_POINT3 local_acm;
	float local_a0t;
	struct NJS_POINT3 local_9cp;
	struct NJS_POINT3 local_90p;
	struct NJS_POINT3 local_84j;
	struct NJS_POINT3 local_78;
	struct colliwk *local_6c;
	struct NJS_POINT3 local_68i;
	float local_5cr;
	long local_58p;
	float local_54i;
	float local_50k;
	float local_4cq;
	float local_48;
	struct NJS_POINT3 local_44;
	struct NJS_POINT3 local_38n;
	float local_2c;
	struct NJS_POINT3 local_28g;
	struct colliwk *local_1cm;
	float local_18;
	struct Angle3 local_14;

	local_6c = twp1->cwp;
	local_1cm = twp2->cwp;
	local_18 = info1->a;
	local_48 = info2->a;
	local_5cr = info1->b;
	local_28g.y = info2->b;
	local_28g.z = info1->c;
	local_28g.x = info2->c;
	GetPlayerPosition(local_6c->mytask->twp->counter.b[0], 1, &local_44, 0);
	local_54i = twp1->pos.x - local_44.x;
	local_50k = twp1->pos.y - local_44.y;
	local_4cq = twp1->pos.z - local_44.z;
	local_2c = njSqrt(local_54i * local_54i + local_50k * local_50k + local_4cq * local_4cq);
	if (local_2c > 0.0f)
	{
		local_54i /= local_2c;
		local_50k /= local_2c;
		local_4cq /= local_2c;
		local_54i *= 2.5f;
		local_50k *= 2.5f;
		local_4cq *= 2.5f;
	}
	else
	{
		local_2c = 0.01f;
		local_54i = 0.0f;
		local_50k = 0.0f;
		local_4cq = 0.0f;
	}
	local_58p = (long)(float)ceil(local_2c / 2.5);
	local_38n.x = local_44.x;
	local_38n.y = local_44.y + local_5cr;
	local_38n.z = local_44.z;
	CCL_CalcColliCenterR(twp2, info2, &local_68i);
	if ((info2->attr & 0x20) != 0 || (info2->attr & 0x8000) != 0)
	{
		local_14.y = info2->angy;
		local_14.z = info2->angz;
	}
	else
	{
		local_14.y = twp2->ang.y + info2->angy;
		local_14.z = info2->angz;
	}
	local_14.x = local_14.z + 0x2000 & 0xffff;
	if (local_14.x >= 0x4000 && local_14.x < 0x8000)
	{
		local_48 = info2->b;
		local_28g.y = info2->a;
		local_14.z -= 0x4000;
	}
	else if (local_14.x >= 0x8000 && local_14.x < 0xc000)
	{
		local_14.z -= 0x8000;
	}
	else if (local_14.x >= 0xc000 && local_14.x <= 0xffff)
	{
		local_48 = info2->b;
		local_28g.y = info2->a;
		local_14.z -= 0xc000;
	}
	while (local_58p > 0)
	{
		local_58p--;
		if (local_58p > 0)
		{
			local_38n.x += local_54i;
			local_38n.y += local_50k;
			local_38n.z += local_4cq;
		}
		else
		{
			local_38n.x = twp1->pos.x;
			local_38n.y = twp1->pos.y + local_5cr;
			local_38n.z = twp1->pos.z;
		}
		ConvertPositionGlobalToLocal(&local_38n, &local_68i, -local_14.y, &local_9cp);
		if (-(local_28g.x + local_18) < local_9cp.z && local_28g.x + local_18 > local_9cp.z)
		{
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			if (local_14.z != 0)
			{
				njRotateZ(0, (unsigned short)local_14.z);
			}
			local_acm.x = -local_48 - local_28g.z;
			local_acm.y = local_28g.y;
			local_acm.z = 0.0f;
			njCalcPoint(0, &local_acm, &local_84j);
			local_acm.x = local_48 + local_28g.z;
			local_acm.y = local_28g.y;
			local_acm.z = 0.0f;
			njCalcPoint(0, &local_acm, &local_78);
			njPopMatrix(1);
			local_90p.y = local_9cp.y + local_5cr;
			local_90p.z = local_9cp.y - local_5cr;
			local_90p.x = njTan(local_14.z) * (local_9cp.x - local_84j.x) + local_84j.y;
			local_a0t = njTan(local_14.z) * (local_9cp.x + local_84j.x) - local_84j.y;
			if (-(local_28g.x + local_28g.z) < local_9cp.z && local_28g.x + local_28g.z > local_9cp.z && local_84j.x < local_9cp.x && local_9cp.x < local_78.x && local_90p.x - 3.0f < local_90p.z && local_90p.z <= local_90p.x)
			{
				CCL_ExchangeInfo(twp1, info1, twp2, info2);
				CCL_CheckDamage(twp1, info1, twp2, info2);
				twp2->flag |= 0x10;
				local_6c->flag |= 8;
				local_1cm->flag |= 2;
				if (CCL_CheckPushOut(local_6c, info1, local_1cm, info2) != 0)
				{
					twp1->pos.y = local_90p.x - local_90p.z - 0.001f + twp1->pos.y;
					twp1->ang.x = 0;
					twp1->ang.z = 0;
					twp1->flag &= ~8;
					if (local_6c->id == 0 && FUN_004d9b00(twp1) != 0)
					{
						twp1->flag |= 0x20;
					}
				}
				CCL_SetRideFlag(twp1, info1, twp2, info2);
				SetPlayerPosition(local_6c->mytask->twp->counter.b[0], 0, &twp1->pos, 0);
				return 0.0f;
			}
			if (-local_78.x < local_9cp.x && -local_84j.x > local_9cp.x && local_a0t <= local_90p.y && local_a0t + 3.0f >= local_90p.y)
			{
				CCL_ExchangeInfo(twp1, info1, twp2, info2);
				CCL_CheckDamage(twp1, info1, twp2, info2);
				twp2->flag |= 0x20;
				local_6c->flag |= 2;
				local_1cm->flag |= 8;
				if (CCL_CheckPushOut(local_6c, info1, local_1cm, info2) != 0)
				{
					if ((twp1->flag & 1) == 0)
					{
						twp1->pos.y = local_a0t - local_9cp.y - local_5cr + twp1->pos.y;
					}
					twp1->flag &= ~8;
					if (local_6c->id == 0 && FUN_004d9b00(twp1) != 0)
					{
						twp1->flag |= 0x10;
					}
				}
				SetPlayerPosition(local_6c->mytask->twp->counter.b[0], 0, &twp1->pos, 0);
				return 0.0f;
			}
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			if (-local_14.z != 0)
			{
				njRotateZ(0, (unsigned short)-local_14.z);
			}
			njCalcVector(0, &local_9cp, &local_b8j);
			njPopMatrix(1);
			if (-local_48 - local_18 < local_b8j.x && local_48 + local_18 > local_b8j.x && local_28g.y + local_18 - 4.0f > local_b8j.y && -local_28g.y - local_18 + 2.0f < local_b8j.y)
			{
				CCL_ExchangeInfo(twp1, info1, twp2, info2);
				CCL_CheckDamage(twp1, info1, twp2, info2);
				local_6c->flag |= 4;
				local_1cm->flag |= 4;
				if (CCL_CheckPushOut(local_6c, info1, local_1cm, info2) != 0)
				{
					local_c4.y = (local_48 + local_18) * local_b8j.z;
					local_c8 = (local_28g.x + local_18) * local_b8j.x;
					local_c4.z = local_c4.y - local_c8;
					local_c4.x = local_c4.y + local_c8;
					if (local_c4.z > 0.0f)
					{
						if (local_c4.x > 0.0f)
						{
							local_d4g.x = 0.0f;
							local_d4g.y = 0.0f;
							local_d4g.z = (local_28g.x + local_18) * 0.999f - local_b8j.z;
						}
						else
						{
							local_d4g.x = -(local_48 + local_18) * 0.999f - local_b8j.x;
							local_d4g.y = 0.0f;
							local_d4g.z = 0.0f;
						}
					}
					else if (local_c4.x < 0.0f)
					{
						local_d4g.x = 0.0f;
						local_d4g.y = 0.0f;
						local_d4g.z = -(local_28g.x + local_18) * 0.999f - local_b8j.z;
					}
					else
					{
						local_d4g.x = (local_48 + local_18) * 0.999f - local_b8j.x;
						local_d4g.y = 0.0f;
						local_d4g.z = 0.0f;
					}
					njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
					if (local_14.z != 0)
					{
						njRotateZ(0, (unsigned short)local_14.z);
					}
					if (local_14.y != 0)
					{
						njRotateY(0, (unsigned short)local_14.y);
					}
					njCalcVector(0, &local_d4g, &local_9cp);
					njPopMatrix(1);
					twp1->pos.x = local_9cp.x * 0.3f + twp1->pos.x;
					if ((twp1->flag & 1) == 0)
					{
						twp1->pos.y = local_9cp.y * 0.3f + twp1->pos.y;
					}
					twp1->pos.z = local_9cp.z * 0.3f + twp1->pos.z;
					if (njScalor(&local_9cp) > 0.0f)
					{
						local_6c->normal = local_9cp;
						___njUnitVector(&local_6c->normal);
					}
				}
				SetPlayerPosition(local_6c->mytask->twp->counter.b[0], 0, &twp1->pos, 0);
				return 0.0f;
			}
		}
	}
	return 0.0f;
}

// PLACEHOLDER: UNKNOWN_INSIDE_INLINE: likely an inline function, since the code has a second jump after the first result, as a return in both branches of an inlined call leaves it.
static __inline int UNKNOWN_INSIDE_INLINE(float param_1, float param_2, float param_3, float param_4)
{
	if (-param_3 < param_1 && param_1 < param_3 && -param_4 < param_2 && param_2 < param_4)
		return 1;
	else
		return 0;
}

// FUNCTION: SADX 0x004d3e40
void FUN_004d3e40(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	struct NJS_POINT3 local_a0j;
	struct colliwk *local_94j;
	float local_90h;
	struct NJS_POINT3 local_8cl;
	float local_80;
	float local_7cz;
	struct NJS_POINT3 local_78;
	int local_6c;
	struct NJS_POINT3 local_68i;
	float local_5cr;
	struct NJS_POINT3 local_58p;
	struct NJS_POINT3 local_4cq;
	float local_40;
	struct NJS_POINT3 local_3cl;
	float local_30g;
	float local_2c;
	float local_28g;
	struct NJS_POINT3 local_24g;
	struct colliwk *local_14;
	float local_10;
	int local_ci;
	int local_8g;

	local_5cr = 0.0f;
	local_94j = param_1->cwp;
	local_14 = param_3->cwp;
	local_10 = param_2->a;
	local_80 = param_4->a;
	local_90h = param_2->b;
	local_2c = param_4->b;
	local_28g = param_2->c;
	local_30g = param_4->c;
	local_7cz = local_10 + local_80;
	local_40 = local_10 + local_30g;
	local_3cl.x = 0.0f;
	local_3cl.y = 0.0f;
	local_3cl.z = 0.0f;
	local_6c = 0;
	local_8g = 0;
	local_58p.x = 0.0f;
	local_58p.y = 0.0f;
	local_58p.z = 100.0f;
	FUN_004d52d0((char *)param_1, (char *)local_94j, &local_a0j);
	FUN_004d1f80(&local_a0j, param_2, &local_24g);
	FUN_004d1f80(&param_1->pos, param_2, &local_68i);
	FUN_004d0460(param_3, param_4, &local_8cl);
	local_10 = param_2->a;
	local_90h = param_2->b;
	local_28g = param_2->c;
	switch (FUN_004da550())
	{
	case 0:
		local_4cq.x = local_68i.z - local_8cl.z;
		local_4cq.y = local_68i.x - local_8cl.x;
		local_4cq.z = local_68i.y - local_8cl.y;
		local_4cq.y *= -1.0f;
		local_78.x = local_24g.z - local_8cl.z;
		local_78.y = local_24g.x - local_8cl.x;
		local_78.z = local_24g.y - local_8cl.y;
		local_78.y *= -1.0f;
		local_80 = param_4->c;
		local_2c = param_4->a;
		local_30g = param_4->b;
		local_ci = 1;
		break;
	case 1:
		local_4cq.x = local_68i.z - local_8cl.z;
		local_4cq.y = local_68i.x - local_8cl.x;
		local_4cq.z = local_68i.y - local_8cl.y;
		local_78.x = local_24g.z - local_8cl.z;
		local_78.y = local_24g.x - local_8cl.x;
		local_78.z = local_24g.y - local_8cl.y;
		local_80 = param_4->c;
		local_2c = param_4->a;
		local_30g = param_4->b;
		local_ci = -1;
		break;
	case 2:
		local_4cq.x = local_68i.x - local_8cl.x;
		local_4cq.y = local_68i.y - local_8cl.y;
		local_4cq.z = local_68i.z - local_8cl.z;
		local_4cq.y *= -1.0f;
		local_78.x = local_24g.x - local_8cl.x;
		local_78.y = local_24g.y - local_8cl.y;
		local_78.z = local_24g.z - local_8cl.z;
		local_78.y *= -1.0f;
		local_80 = param_4->a;
		local_2c = param_4->b;
		local_30g = param_4->c;
		local_ci = 1;
		break;
	case 3:
		local_4cq.x = local_68i.x - local_8cl.x;
		local_4cq.y = local_68i.y - local_8cl.y;
		local_4cq.z = local_68i.z - local_8cl.z;
		local_78.x = local_24g.x - local_8cl.x;
		local_78.y = local_24g.y - local_8cl.y;
		local_78.z = local_24g.z - local_8cl.z;
		local_80 = param_4->a;
		local_2c = param_4->b;
		local_30g = param_4->c;
		local_ci = -1;
		break;
	case 4:
		local_4cq.x = local_68i.y - local_8cl.y;
		local_4cq.y = local_68i.z - local_8cl.z;
		local_4cq.z = local_68i.x - local_8cl.x;
		local_4cq.y *= -1.0f;
		local_78.x = local_24g.y - local_8cl.y;
		local_78.y = local_24g.z - local_8cl.z;
		local_78.z = local_24g.x - local_8cl.x;
		local_78.y *= -1.0f;
		local_80 = param_4->b;
		local_2c = param_4->c;
		local_30g = param_4->a;
		local_ci = 1;
		break;
	case 5:
		local_4cq.x = local_68i.y - local_8cl.y;
		local_4cq.y = local_68i.z - local_8cl.z;
		local_4cq.z = local_68i.x - local_8cl.x;
		local_78.x = local_24g.y - local_8cl.y;
		local_78.y = local_24g.z - local_8cl.z;
		local_78.z = local_24g.x - local_8cl.x;
		local_80 = param_4->b;
		local_2c = param_4->c;
		local_30g = param_4->a;
		local_ci = -1;
	}
	if (local_4cq.y - local_90h < local_2c && ((local_4cq.y - local_90h) * 0.6f + (local_4cq.y + local_90h) * 0.4f > local_2c || (local_78.y - local_90h > local_2c - 0.1f && local_4cq.y < local_78.y)))
	{
		if (UNKNOWN_INSIDE_INLINE(local_4cq.x, local_4cq.z, local_28g + local_80, local_28g + local_30g) != 0)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_94j->flag |= 8;
			local_14->flag |= 2;
			if (CCL_CheckPushOut(local_94j, param_2, local_14, param_4) != 0)
			{
				if (local_94j->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag |= 0x20;
				}
				param_3->flag |= 0x10;
				local_3cl.y = local_90h + local_2c - 0.001f - local_4cq.y;
				local_6c = 1;
			}
			CCL_SetRideFlag(param_1, param_2, param_3, param_4);
		}
	}
	else if (local_4cq.y + local_90h > -local_2c && -local_2c + 2.0f > local_4cq.y + local_90h)
	{
		if (UNKNOWN_INSIDE_INLINE(local_4cq.x, local_4cq.z, local_10 + local_80, local_10 + local_30g) != 0)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_94j->flag |= 2;
			local_14->flag |= 8;
			if (CCL_CheckPushOut(local_94j, param_2, local_14, param_4) != 0)
			{
				if (local_94j->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag |= 0x10;
				}
				param_3->flag |= 0x20;
				local_3cl.y = -local_90h - local_2c - local_4cq.y;
				local_6c = 1;
			}
		}
	}
	else if (local_4cq.y + local_90h > -local_2c && local_4cq.y - local_90h < local_2c)
	{
		int local_c0;
		float local_bch;
		float local_b8;
		float local_b4;
		float local_b0;
		struct NJS_POINT3 local_ac;

		local_bch = local_10 + local_80;
		local_b4 = local_10 + local_30g;
		local_ac.x = local_4cq.x - local_78.x;
		local_ac.y = local_4cq.y - local_78.y;
		local_ac.z = local_4cq.z - local_78.z;
		if (UNKNOWN_INSIDE_INLINE(local_78.x, local_78.z, local_bch, local_b4) != 0)
		{
			if (UNKNOWN_INSIDE_INLINE(local_4cq.x, local_4cq.z, local_bch, local_b4) != 0)
			{
				CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
				CCL_CheckDamage(param_1, param_2, param_3, param_4);
				local_94j->flag |= 4;
				local_14->flag |= 4;
				local_8g = 1;
				local_6c = 1;
				local_c0 = FUN_004d5160(&local_78, local_bch, local_b4);
				switch (local_c0)
				{
				case 0:
					local_3cl.x = -local_bch + 0.001f - local_4cq.x;
					if ((param_4->attr & 0x10000) != 0)
					{
						local_3cl.y = local_78.y - local_4cq.y;
						local_3cl.z = local_78.z - local_4cq.z;
					}
					local_58p.x = -1.0f;
					local_58p.y = 0.0f;
					local_58p.z = 0.0f;
					break;
				case 1:
					local_3cl.x = local_bch - 0.001f - local_4cq.x;
					if ((param_4->attr & 0x10000) != 0)
					{
						local_3cl.y = local_78.y - local_4cq.y;
						local_3cl.z = local_78.z - local_4cq.z;
					}
					local_58p.x = 1.0f;
					local_58p.y = 0.0f;
					local_58p.z = 0.0f;
					break;
				case 2:
					local_3cl.z = -local_b4 + 0.001f - local_4cq.z;
					if ((param_4->attr & 0x10000) != 0)
					{
						local_3cl.y = local_78.y - local_4cq.y;
						local_3cl.x = local_78.x - local_4cq.x;
					}
					local_58p.x = 0.0f;
					local_58p.y = 0.0f;
					local_58p.z = -1.0f;
					break;
				case 3:
					local_3cl.z = local_b4 - 0.001f - local_4cq.z;
					if ((param_4->attr & 0x10000) != 0)
					{
						local_3cl.y = local_78.y - local_4cq.y;
						local_3cl.x = local_78.x - local_4cq.x;
					}
					local_58p.x = 0.0f;
					local_58p.y = 0.0f;
					local_58p.z = 1.0f;
				}
			}
		}
		else
		{
			if (local_ac.x >= 0.0f)
			{
				local_b0 = -(local_10 + local_80);
				if (local_78.x <= local_b0 && local_b0 <= local_4cq.x)
				{
					local_b8 = local_ac.z / local_ac.x * (local_b0 - local_78.x) + local_78.z;
					if (-local_b4 <= local_b8 && local_b8 <= local_b4)
					{
						local_3cl.x = local_b0 + 0.001f - local_4cq.x;
						if ((param_4->attr & 0x10000) != 0)
						{
							local_3cl.y = local_ac.y / local_ac.x * (local_b0 - local_78.x) + local_78.y - local_4cq.y;
							local_3cl.z = local_b8 - local_4cq.z;
						}
						CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
						CCL_CheckDamage(param_1, param_2, param_3, param_4);
						local_94j->flag |= 4;
						local_14->flag |= 4;
						local_8g = 1;
						local_6c = 1;
						local_58p.x = -1.0f;
						local_58p.y = 0.0f;
						local_58p.z = 0.0f;
					}
				}
			}
			else
			{
				local_b0 = local_10 + local_80;
				if (local_78.x >= local_b0 && local_b0 >= local_4cq.x)
				{
					local_b8 = local_ac.z / local_ac.x * (local_b0 - local_78.x) + local_78.z;
					if (-local_b4 <= local_b8 && local_b8 <= local_b4)
					{
						local_3cl.x = local_b0 - 0.001f - local_4cq.x;
						if ((param_4->attr & 0x10000) != 0)
						{
							local_3cl.y = local_ac.y / local_ac.x * (local_b0 - local_78.x) + local_78.y - local_4cq.y;
							local_3cl.z = local_b8 - local_4cq.z;
						}
						CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
						CCL_CheckDamage(param_1, param_2, param_3, param_4);
						local_94j->flag |= 4;
						local_14->flag |= 4;
						local_8g = 1;
						local_6c = 1;
						local_58p.x = 1.0f;
						local_58p.y = 0.0f;
						local_58p.z = 0.0f;
					}
				}
			}
			if (local_ac.z >= 0.0f)
			{
				local_b8 = -(local_10 + local_30g);
				if (local_78.z <= local_b8 && local_b8 <= local_4cq.z)
				{
					local_b0 = local_ac.x / local_ac.z * (local_b8 - local_78.z) + local_78.x;
					if (-local_bch <= local_b0 && local_b0 <= local_bch)
					{
						local_3cl.z = local_b8 + 0.001f - local_4cq.z;
						if ((param_4->attr & 0x10000) != 0)
						{
							local_3cl.y = local_ac.y / local_ac.z * (local_b8 - local_78.z) + local_78.y - local_4cq.y;
							local_3cl.x = local_b0 - local_4cq.x;
						}
						CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
						CCL_CheckDamage(param_1, param_2, param_3, param_4);
						local_94j->flag |= 4;
						local_14->flag |= 4;
						local_8g = 1;
						local_6c = 1;
						local_58p.x = 0.0f;
						local_58p.y = 0.0f;
						local_58p.z = -1.0f;
					}
				}
			}
			else
			{
				local_b8 = local_10 + local_30g;
				if (local_78.z >= local_b8 && local_b8 >= local_4cq.z)
				{
					local_b0 = local_ac.x / local_ac.z * (local_b8 - local_78.z) + local_78.x;
					if (-local_bch <= local_b0 && local_b0 <= local_bch)
					{
						local_3cl.z = local_b8 - 0.001f - local_4cq.z;
						if ((param_4->attr & 0x10000) != 0)
						{
							local_3cl.y = local_ac.y / local_ac.z * (local_b8 - local_78.z) + local_78.y - local_4cq.y;
							local_3cl.x = local_b0 - local_4cq.x;
						}
						CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
						CCL_CheckDamage(param_1, param_2, param_3, param_4);
						local_94j->flag |= 4;
						local_14->flag |= 4;
						local_8g = 1;
						local_6c = 1;
						local_58p.x = 0.0f;
						local_58p.y = 0.0f;
						local_58p.z = 1.0f;
					}
				}
			}
		}
	}
	if (local_6c != 0 && CCL_CheckPushOut(local_94j, param_2, local_14, param_4) != 0)
	{
		if (local_ci > 0)
		{
			local_3cl.y *= -1.0f;
		}
		switch (FUN_004da550())
		{
		case 0:
			param_1->pos.x += local_3cl.y;
			param_1->pos.y += local_3cl.z;
			param_1->pos.z += local_3cl.x;
			local_94j->normal.x = local_58p.y;
			local_94j->normal.y = local_58p.z;
			local_94j->normal.z = local_58p.x;
			break;
		case 1:
			param_1->pos.x += local_3cl.y;
			param_1->pos.y += local_3cl.z;
			param_1->pos.z += local_3cl.x;
			local_94j->normal.x = local_58p.y;
			local_94j->normal.y = local_58p.z;
			local_94j->normal.z = local_58p.x;
			break;
		case 2:
			param_1->pos.x += local_3cl.x;
			param_1->pos.y += local_3cl.y;
			param_1->pos.z += local_3cl.z;
			local_94j->normal.x = local_58p.x;
			local_94j->normal.y = local_58p.y;
			local_94j->normal.z = local_58p.z;
			break;
		case 3:
			param_1->pos.x += local_3cl.x;
			param_1->pos.y += local_3cl.y;
			param_1->pos.z += local_3cl.z;
			local_94j->normal.x = local_58p.x;
			local_94j->normal.y = local_58p.y;
			local_94j->normal.z = local_58p.z;
			break;
		case 4:
			param_1->pos.x += local_3cl.z;
			param_1->pos.y += local_3cl.x;
			param_1->pos.z += local_3cl.y;
			local_94j->normal.x = local_58p.z;
			local_94j->normal.y = local_58p.x;
			local_94j->normal.z = local_58p.y;
			break;
		case 5:
			param_1->pos.x += local_3cl.z;
			param_1->pos.y += local_3cl.x;
			param_1->pos.z += local_3cl.y;
			local_94j->normal.x = local_58p.z;
			local_94j->normal.y = local_58p.x;
			local_94j->normal.z = local_58p.y;
		}
		FUN_004d5330((char *)param_1, (int)local_94j, &param_1->pos);
	}
}

// FUNCTION: SADX 0x004d5160
int FUN_004d5160(struct NJS_POINT3 *param_1, float param_2, float param_3)
{
	if (param_2 > param_3)
	{
		if (-(param_1->x + param_2 - param_3) > param_1->z && param_1->x + param_2 - param_3 < param_1->z)
		{
			return 0;
		}
		else if (-(param_1->x - param_2 + param_3) < param_1->z && param_1->x - param_2 + param_3 > param_1->z)
		{
			return 1;
		}
		else if (param_1->z < 0.0f)
		{
			return 2;
		}
		else
		{
			return 3;
		}
	}
	else if (-(param_1->z + param_3 - param_2) > param_1->x && param_1->z + param_3 - param_2 < param_1->x)
	{
		return 2;
	}
	else if (-(param_1->z - param_3 + param_2) < param_1->x && param_1->z - param_3 + param_2 > param_1->x)
	{
		return 3;
	}
	else if (param_1->x < 0.0f)
	{
		return 0;
	}
	else
	{
		return 1;
	}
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

// FUNCTION: SADX 0x004d5370
float FUN_004d5370(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	struct colliwk *local_54;
	struct colliwk *local_50;
	float *local_4cg;
	struct NJS_POINT3 local_48;
	struct NJS_POINT3 local_3cl;
	float local_30g;
	struct NJS_POINT3 local_2c;
	float local_20g;
	struct NJS_POINT3 local_1cp;
	float local_ci;
	float local_8g;

	local_8g = param_2->a;
	local_20g = param_4->a;
	FUN_004d1730(param_1, param_2, &local_1cp);
	FUN_004d1730(param_3, param_4, &local_2c);
	local_ci = FUN_004d0ad0(&local_1cp, &local_2c);
	if ((local_8g + local_20g) * (local_8g + local_20g) > local_ci)
	{
		CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
		CCL_CheckDamage(param_1, param_2, param_3, param_4);
		local_3cl.x = local_1cp.x - local_2c.x;
		local_3cl.y = 0.0f;
		local_3cl.z = local_1cp.z - local_2c.z;
		local_48.x = local_8g + local_20g - njSqrt(local_ci);
		if (njScalor(&local_3cl) == 0.0f)
		{
			local_3cl.y = 0.0f;
			local_3cl.x = local_3cl.y;
			local_3cl.z = 0.1f;
		}
		else
		{
			___njUnitVector(&local_3cl);
		}
		local_4cg = &local_3cl.x;
		local_30g = *local_4cg * local_48.x;
		local_4cg++;
		local_48.y = *local_4cg * local_48.x;
		local_4cg++;
		local_48.z = *local_4cg * local_48.x;
		local_54 = param_1->cwp;
		local_50 = param_3->cwp;
		local_54->normal.x = local_3cl.x;
		local_54->normal.z = local_3cl.z;
		if (CCL_CheckPushOut(local_54, param_2, local_50, param_4) != 0)
		{
			param_1->pos.x += local_30g;
			param_1->pos.y += local_48.y;
			param_1->pos.z += local_48.z;
		}
		if (CCL_CheckPushOut(local_50, param_4, local_54, param_2) != 0)
		{
			param_3->pos.x -= local_30g;
			param_3->pos.y -= local_48.y;
			param_3->pos.z -= local_48.z;
		}
	}
	return local_ci;
}

// FUNCTION: SADX 0x004d55a0
float FUN_004d55a0(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	struct NJS_POINT3 local_68k;
	struct NJS_POINT3 local_5c;
	float local_50k;
	struct colliwk *local_4cq;
	struct NJS_POINT3 local_48;
	struct NJS_POINT3 local_3cm;
	struct NJS_POINT3 local_30g;
	float local_20r;
	float local_1cm;
	float local_18;
	float local_14;
	struct colliwk *local_10;
	float local_ci;
	float local_8g;

	local_4cq = param_1->cwp;
	local_10 = param_3->cwp;
	local_ci = param_2->a;
	local_3cm.x = param_2->a;
	local_3cm.z = param_4->a;
	local_18 = param_4->b;
	FUN_004d1730(param_1, param_2, &local_30g);
	CCL_CalcColliCenterSEX(param_3, param_4, &local_48);
	local_20r = (local_30g.x - local_48.x) * (local_30g.x - local_48.x) + (local_30g.z - local_48.z) * (local_30g.z - local_48.z);
	local_14 = local_30g.y + local_3cm.x;
	local_1cm = local_30g.y - local_3cm.x;
	local_8g = local_48.y + local_18;
	local_3cm.y = local_48.y - local_18;
	if ((local_ci + local_3cm.z) * (local_ci + local_3cm.z) > local_20r)
	{
		if (local_1cm < local_8g && local_8g * 0.8f + local_3cm.y * 0.2f < local_1cm)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			local_4cq->flag |= 8;
			local_10->flag |= 2;
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			if (CCL_CheckPushOut(local_4cq, param_2, local_10, param_4) != 0)
			{
				if (local_4cq->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag |= 0x20;
				}
				param_3->flag |= 0x10;
				param_1->pos.y = local_8g - local_1cm + param_1->pos.y;
			}
			CCL_SetRideFlag(param_1, param_2, param_3, param_4);
		}
		else if (local_3cm.y < local_14 && local_14 * 0.8f + local_1cm * 0.2f < local_3cm.y)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			local_4cq->flag |= 2;
			local_10->flag |= 8;
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			if (CCL_CheckPushOut(local_10, param_4, local_4cq, param_2) != 0)
			{
				if (local_4cq->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag |= 0x10;
				}
				param_3->flag |= 0x20;
				param_3->pos.y = local_14 - local_3cm.y + param_3->pos.y;
			}
		}
		else if (local_1cm < local_8g && local_14 > local_3cm.y)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_5c.x = local_30g.x - local_48.x;
			local_5c.y = 0.0f;
			local_5c.z = local_30g.z - local_48.z;
			local_68k.x = local_ci + local_3cm.z - njSqrt(local_20r);
			if (njScalor(&local_5c) == 0.0f)
			{
				local_5c.y = 0.0f;
				local_5c.x = local_5c.y;
				local_5c.z = 0.1f;
			}
			else
			{
				___njUnitVector(&local_5c);
			}
			local_68k.x *= 0.45f;
			local_50k = local_5c.x * local_68k.x;
			local_68k.y = local_5c.y * local_68k.x;
			local_68k.z = local_5c.z * local_68k.x;
			local_4cq->flag |= 4;
			local_10->flag |= 4;
			local_4cq->normal.x = local_5c.x;
			local_4cq->normal.z = local_5c.z;
			if (CCL_CheckPushOut(local_4cq, param_2, local_10, param_4) != 0)
			{
				param_1->pos.x += local_50k;
				param_1->pos.y += local_68k.y;
				param_1->pos.z += local_68k.z;
			}
			if (CCL_CheckPushOut(local_10, param_4, local_4cq, param_2) != 0)
			{
				param_3->pos.x -= local_5c.x;
				param_3->pos.y -= local_5c.y;
				param_3->pos.z -= local_5c.z;
			}
		}
	}
	return 0.0f;
}

// FUNCTION: SADX 0x004d5a50
float FUN_004d5a50(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	float local_d0j;
	struct NJS_POINT3 local_cc;
	float local_c0j;
	struct NJS_POINT3 local_bch;
	float local_b0;
	float local_ac;
	struct NJS_POINT3 local_a8i;
	struct NJS_POINT3 local_9cl;
	struct NJS_POINT3 local_90l;
	struct NJS_LINE local_84h;
	struct NJS_POINT3 local_6cl;
	struct NJS_POINT3 local_60;
	struct colliwk *local_54q;
	float local_50t;
	float local_4c;
	struct NJS_POINT3 local_48q;
	float local_3cg;
	struct NJS_POINT3 local_38p;
	float local_2ch;
	struct colliwk *local_28r;
	float local_24s;
	struct NJS_POINT3 local_20h;
	struct NJS_POINT3 local_14m;

	local_54q = param_1->cwp;
	local_28r = param_3->cwp;
	local_24s = param_2->a;
	local_4c = param_4->a;
	local_50t = param_2->b;
	local_2ch = param_4->b;
	FUN_004d1730(param_1, param_2, &local_48q);
	CCL_CalcColliVectorC(param_3, param_4, &local_38p);
	CCL_CalcColliCenterSEX(param_3, param_4, &local_60);
	local_20h.x = local_2ch * local_38p.x + local_60.x;
	local_20h.y = local_2ch * local_38p.y + local_60.y;
	local_20h.z = local_2ch * local_38p.z + local_60.z;
	local_14m.x = local_60.x - local_2ch * local_38p.x;
	local_14m.y = local_60.y - local_2ch * local_38p.y;
	local_14m.z = local_60.z - local_2ch * local_38p.z;
	local_84h.px = local_14m.x;
	local_84h.py = local_14m.y;
	local_84h.pz = local_14m.z;
	local_84h.vx = local_38p.x;
	local_84h.vy = local_38p.y;
	local_84h.vz = local_38p.z;
	local_3cg = njDistanceP2L(&local_48q, &local_84h, &local_9cl);
	local_90l.x = local_20h.x - local_9cl.x;
	local_90l.y = local_20h.y - local_9cl.y;
	local_90l.z = local_20h.z - local_9cl.z;
	local_6cl.x = local_14m.x - local_9cl.x;
	local_6cl.y = local_14m.y - local_9cl.y;
	local_6cl.z = local_14m.z - local_9cl.z;
	if (local_24s + local_4c > local_3cg)
	{
		if (njInnerProduct(&local_90l, &local_6cl) < 0.0f)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_28r->flag = local_28r->flag | 4;
			local_a8i.x = local_48q.x - local_9cl.x;
			local_a8i.y = local_48q.y - local_9cl.y;
			local_a8i.z = local_48q.z - local_9cl.z;
			local_ac = local_24s + local_4c - local_3cg - 0.1f;
			if (njScalor(&local_a8i) == 0.0f)
			{
				local_a8i.y = 0.0f;
				local_a8i.x = local_a8i.y;
				local_a8i.z = 0.1f;
			}
			else
			{
				___njUnitVector(&local_a8i);
			}
			local_a8i.x *= local_ac;
			local_a8i.y *= local_ac;
			local_a8i.z *= local_ac;
			if (CCL_CheckPushOut(local_54q, param_2, local_28r, param_4) != 0)
			{
				param_1->pos.x += local_a8i.x;
				param_1->pos.y += local_a8i.y;
				param_1->pos.z += local_a8i.z;
			}
			if (CCL_CheckPushOut(local_28r, param_4, local_54q, param_2) != 0)
			{
				param_3->pos.x -= local_a8i.x;
				param_3->pos.y -= local_a8i.y;
				param_3->pos.z -= local_a8i.z;
			}
		}
		else
		{
			if ((local_b0 = njScalor2(&local_90l.x)) < local_24s * local_24s)
			{
				CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
				CCL_CheckDamage(param_1, param_2, param_3, param_4);
				if (CCL_CheckPushOut(local_54q, param_2, local_28r, param_4) != 0)
				{
					local_bch.x = -local_90l.x;
					local_bch.y = -local_90l.y;
					local_bch.z = -local_90l.z;
					local_c0j = local_24s - njSqrt(local_b0) - 0.1f;
					if (njScalor(&local_bch) == 0.0f)
					{
						local_bch.y = 0.0f;
						local_bch.x = local_bch.y;
						local_bch.z = 0.1f;
					}
					else
					{
						___njUnitVector(&local_bch);
					}
					local_28r->flag = local_28r->flag | 2;
					local_bch.x *= local_c0j;
					local_bch.y *= local_c0j;
					local_bch.z *= local_c0j;
					param_1->pos.x += local_bch.x;
					param_1->pos.y += local_bch.y;
					param_1->pos.z += local_bch.z;
				}
			}
			else
			{
				if ((local_b0 = njScalor2(&local_6cl.x)) < local_24s * local_24s)
				{
					CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
					CCL_CheckDamage(param_1, param_2, param_3, param_4);
					if (CCL_CheckPushOut(local_54q, param_2, local_28r, param_4) != 0)
					{
						local_cc.x = -local_6cl.x;
						local_cc.y = -local_6cl.y;
						local_cc.z = -local_6cl.z;
						local_d0j = local_24s - njSqrt(local_b0) - 0.1f;
						if (njScalor(&local_cc) == 0.0f)
						{
							local_cc.y = 0.0f;
							local_cc.x = local_cc.y;
							local_cc.z = 0.1f;
						}
						else
						{
							___njUnitVector(&local_cc);
						}
						local_28r->flag = local_28r->flag | 8;
						local_cc.x *= local_d0j;
						local_cc.y *= local_d0j;
						local_cc.z *= local_d0j;
						param_1->pos.x += local_cc.x;
						param_1->pos.y += local_cc.y;
						param_1->pos.z += local_cc.z;
					}
				}
			}
		}
	}
	return local_3cg;
}

// FUNCTION: SADX 0x004d60d0
void FUN_004d60d0(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	int local_94n;
	struct NJS_POINT3 local_90k;
	struct NJS_POINT3 local_84;
	int local_78;
	struct NJS_POINT3 local_74;
	struct NJS_POINT3 local_68n;
	float local_5c;
	struct colliwk *local_58p;
	struct NJS_POINT3 local_54i;
	float local_48;
	float local_44;
	struct NJS_POINT3 local_40;
	float local_34m;
	float local_30g;
	struct NJS_POINT3 local_2c;
	float local_1cm;
	float local_18;
	float local_14;
	struct colliwk *local_10;
	float local_ci;
	float local_8g;

	local_58p = param_1->cwp;
	local_10 = param_3->cwp;
	local_ci = param_2->a;
	local_48 = param_4->a;
	local_18 = param_4->b;
	local_1cm = param_4->c;
	local_44 = local_ci + local_48;
	local_30g = local_ci + local_1cm;
	FUN_004d1730(param_1, param_2, &local_40);
	CCL_CalcColliCenterR(param_3, param_4, &local_68n);
	local_2c = param_1->pos;
	njSubVector(&local_2c, &local_40);
	local_14 = local_40.y + local_ci;
	local_34m = local_40.y - local_ci;
	local_8g = local_68n.y + local_18;
	local_5c = local_68n.y - local_18;
	local_74.x = local_40.x - local_68n.x;
	local_74.y = local_40.y - local_68n.y;
	local_74.z = local_40.z - local_68n.z;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	UNKNOWN_ROTATE_Y_MACRO(0, -(param_3->ang.y + param_4->angy));
	njCalcVector(0, &local_74, &local_54i);
	njPopMatrixEx();
	if (local_34m < local_8g && local_34m * 0.6f + local_14 * 0.4f > local_8g)
	{
		if (UNKNOWN_INSIDE_INLINE(local_54i.x, local_54i.z, local_ci + local_48, local_ci + local_1cm) != 0)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_58p->flag = local_58p->flag | 8;
			local_10->flag = local_10->flag | 2;
			if (CCL_CheckPushOut(local_58p, param_2, local_10, param_4) != 0)
			{
				if (local_58p->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag = param_1->flag | 0x20;
				}
				param_3->flag = param_3->flag | 0x10;
				param_1->pos.y = local_8g - 0.01f - local_34m + param_1->pos.y;
			}
			CCL_SetRideFlag(param_1, param_2, param_3, param_4);
		}
		return;
	}
	if (local_14 > local_5c && local_5c + 2.0f > local_14)
	{
		if (UNKNOWN_INSIDE_INLINE(local_54i.x, local_54i.z, local_44, local_30g) != 0)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_58p->flag = local_58p->flag | 2;
			local_10->flag = local_10->flag | 8;
			if (CCL_CheckPushOut(local_58p, param_2, local_10, param_4) != 0)
			{
				if (local_58p->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag = param_1->flag | 0x10;
				}
				param_3->flag = param_3->flag | 0x20;
				param_1->pos.y = local_5c + 0.01f - local_14 + param_1->pos.y;
			}
		}
		return;
	}
	if (local_14 > local_5c && local_8g > local_34m)
	{
		local_90k.x = 0.0f;
		local_90k.y = 0.0f;
		local_90k.z = 100.0f;
		local_78 = 0;
		local_84 = local_54i;
		if (UNKNOWN_INSIDE_INLINE(local_54i.x, local_54i.z, local_44, local_30g) != 0)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_58p->flag = local_58p->flag | 4;
			local_10->flag = local_10->flag | 4;
			local_78 = 1;
			local_94n = FUN_004d5160(&local_54i, local_44, local_30g);
			switch (local_94n)
			{
			case 0:
				local_84.x = -local_44 + 0.001f;
				local_84.y = local_54i.y;
				local_84.z = local_54i.z;
				local_90k.x = 1.0f;
				local_90k.y = 0.0f;
				local_90k.z = 0.0f;
				break;
			case 1:
				local_84.x = local_44 - 0.001f;
				local_84.y = local_54i.y;
				local_84.z = local_54i.z;
				local_90k.x = -1.0f;
				local_90k.y = 0.0f;
				local_90k.z = 0.0f;
				break;
			case 2:
				local_84.z = -local_30g + 0.001f;
				local_84.y = local_54i.y;
				local_84.x = local_54i.x;
				local_90k.x = 0.0f;
				local_90k.y = 0.0f;
				local_90k.z = 1.0f;
				break;
			case 3:
				local_84.z = local_30g - 0.001f;
				local_84.y = local_54i.y;
				local_84.x = local_54i.x;
				local_90k.x = 0.0f;
				local_90k.y = 0.0f;
				local_90k.z = -1.0f;
			}
		}
		if (local_78 != 0 && CCL_CheckPushOut(local_58p, param_2, local_10, param_4) != 0)
		{
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			UNKNOWN_ROTATE_Y_MACRO(0, param_3->ang.y + param_4->angy);
			njCalcVector(0, &local_84, &local_54i);
			njCalcVector(0, &local_90k, &local_58p->normal);
			njPopMatrixEx();
			param_1->pos.x = local_2c.x + local_54i.x + local_68n.x;
			param_1->pos.z = local_2c.z + local_54i.z + local_68n.z;
		}
	}
}

// FUNCTION: SADX 0x004d6810
float FUN_004d6810(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	float local_d0j;
	struct NJS_POINT3 local_cc;
	float local_c0j;
	struct NJS_POINT3 local_bch;
	float local_b0;
	float local_ac;
	struct NJS_POINT3 local_a8i;
	struct NJS_POINT3 local_9cl;
	struct NJS_POINT3 local_90l;
	struct NJS_LINE local_84h;
	struct NJS_POINT3 local_6cl;
	struct NJS_POINT3 local_60;
	struct colliwk *local_54q;
	float local_50t;
	float local_4c;
	struct NJS_POINT3 local_48q;
	float local_3cg;
	struct NJS_POINT3 local_38p;
	float local_2ch;
	struct colliwk *local_28r;
	float local_24s;
	struct NJS_POINT3 local_20h;
	struct NJS_POINT3 local_14m;

	local_54q = param_1->cwp;
	local_28r = param_3->cwp;
	local_24s = param_2->a;
	local_4c = param_4->a;
	local_50t = param_2->b;
	local_2ch = param_4->b;
	FUN_004d1730(param_1, param_2, &local_48q);
	CCL_CalcColliVectorC(param_3, param_4, &local_38p);
	CCL_CalcColliCenterSEX(param_3, param_4, &local_60);
	local_20h.x = local_2ch * local_38p.x + local_60.x;
	local_20h.y = local_2ch * local_38p.y + local_60.y;
	local_20h.z = local_2ch * local_38p.z + local_60.z;
	local_14m.x = local_60.x - local_2ch * local_38p.x;
	local_14m.y = local_60.y - local_2ch * local_38p.y;
	local_14m.z = local_60.z - local_2ch * local_38p.z;
	local_84h.px = local_14m.x;
	local_84h.py = local_14m.y;
	local_84h.pz = local_14m.z;
	local_84h.vx = local_38p.x;
	local_84h.vy = local_38p.y;
	local_84h.vz = local_38p.z;
	local_3cg = njDistanceP2L(&local_48q, &local_84h, &local_9cl);
	local_90l.x = local_20h.x - local_9cl.x;
	local_90l.y = local_20h.y - local_9cl.y;
	local_90l.z = local_20h.z - local_9cl.z;
	local_6cl.x = local_14m.x - local_9cl.x;
	local_6cl.y = local_14m.y - local_9cl.y;
	local_6cl.z = local_14m.z - local_9cl.z;
	if (local_24s + local_4c > local_3cg)
	{
		if (njInnerProduct(&local_90l, &local_6cl) < 0.0f)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_28r->flag = local_28r->flag | 4;
			local_a8i.x = local_48q.x - local_9cl.x;
			local_a8i.y = local_48q.y - local_9cl.y;
			local_a8i.z = local_48q.z - local_9cl.z;
			local_ac = local_24s + local_4c - local_3cg - 0.1f;
			if (njScalor(&local_a8i) == 0.0f)
			{
				local_a8i.y = 0.0f;
				local_a8i.x = local_a8i.y;
				local_a8i.z = 0.1f;
			}
			else
			{
				___njUnitVector(&local_a8i);
			}
			local_a8i.x *= local_ac;
			local_a8i.y *= local_ac;
			local_a8i.z *= local_ac;
			if (CCL_CheckPushOut(local_54q, param_2, local_28r, param_4) != 0)
			{
				param_1->pos.x += local_a8i.x;
				param_1->pos.y += local_a8i.y;
				param_1->pos.z += local_a8i.z;
			}
			if (CCL_CheckPushOut(local_28r, param_4, local_54q, param_2) != 0)
			{
				param_3->pos.x -= local_a8i.x;
				param_3->pos.y -= local_a8i.y;
				param_3->pos.z -= local_a8i.z;
			}
		}
		else
		{
			if ((local_b0 = (local_48q.x - local_20h.x) * (local_48q.x - local_20h.x) + (local_48q.y - local_20h.y) * (local_48q.y - local_20h.y) + (local_48q.z - local_20h.z) * (local_48q.z - local_20h.z)) < (local_24s + local_4c) * (local_24s + local_4c))
			{
				CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
				CCL_CheckDamage(param_1, param_2, param_3, param_4);
				if (CCL_CheckPushOut(local_54q, param_2, local_28r, param_4) != 0)
				{
					local_bch.x = local_48q.x - local_20h.x;
					local_bch.y = local_48q.y - local_20h.y;
					local_bch.z = local_48q.z - local_20h.z;
					local_c0j = local_24s + local_4c - njSqrt(local_b0) - 0.1f;
					if (njScalor(&local_bch) == 0.0f)
					{
						local_bch.y = 0.0f;
						local_bch.x = local_bch.y;
						local_bch.z = 0.1f;
					}
					else
					{
						___njUnitVector(&local_bch);
					}
					local_28r->flag = local_28r->flag | 2;
					local_bch.x *= local_c0j;
					local_bch.y *= local_c0j;
					local_bch.z *= local_c0j;
					param_1->pos.x += local_bch.x;
					param_1->pos.y += local_bch.y;
					param_1->pos.z += local_bch.z;
				}
			}
			else
			{
				if ((local_b0 = (local_48q.x - local_14m.x) * (local_48q.x - local_14m.x) + (local_48q.y - local_14m.y) * (local_48q.y - local_14m.y) + (local_48q.z - local_14m.z) * (local_48q.z - local_14m.z)) < (local_24s + local_4c) * (local_24s + local_4c))
				{
					CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
					CCL_CheckDamage(param_1, param_2, param_3, param_4);
					if (CCL_CheckPushOut(local_54q, param_2, local_28r, param_4) != 0)
					{
						local_cc.x = local_48q.x - local_14m.x;
						local_cc.y = local_48q.y - local_14m.y;
						local_cc.z = local_48q.z - local_14m.z;
						local_d0j = local_24s + local_4c - njSqrt(local_b0) - 0.1f;
						if (njScalor(&local_cc) == 0.0f)
						{
							local_cc.y = 0.0f;
							local_cc.x = local_cc.y;
							local_cc.z = 0.1f;
						}
						else
						{
							___njUnitVector(&local_cc);
						}
						local_28r->flag = local_28r->flag | 8;
						local_cc.x *= local_d0j;
						local_cc.y *= local_d0j;
						local_cc.z *= local_d0j;
						param_1->pos.x += local_cc.x;
						param_1->pos.y += local_cc.y;
						param_1->pos.z += local_cc.z;
					}
				}
			}
		}
	}
	return local_3cg;
}

// FUNCTION: SADX 0x004d6f00
float FUN_004d6f00(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	struct NJS_POINT3 local_68k;
	struct NJS_POINT3 local_5c;
	float local_50k;
	struct colliwk *local_4cq;
	struct NJS_POINT3 local_48;
	struct NJS_POINT3 local_3cm;
	struct NJS_POINT3 local_30g;
	float local_20r;
	float local_1cm;
	float local_18;
	float local_14;
	struct colliwk *local_10;
	float local_ci;
	float local_8g;

	local_4cq = param_1->cwp;
	local_10 = param_3->cwp;
	local_ci = param_2->a;
	local_3cm.x = param_2->b;
	local_3cm.z = param_4->a;
	local_18 = param_4->b;
	if (param_2->kind == 2)
	{
		njPushMatrixEx();
		njUnitMatrix(0);
		njTranslateEx(&param_1->pos);
		UNKNOWN_ROTATE_Y_MACRO(0, -param_1->ang.y + 0x4000);
		njCalcPoint(0, &param_2->center, &local_30g);
		njPopMatrixEx();
	}
	else
	{
		CCL_CalcColliCenterSEX(param_1, param_2, &local_30g);
	}
	CCL_CalcColliCenterSEX(param_3, param_4, &local_48);
	local_20r = (local_30g.x - local_48.x) * (local_30g.x - local_48.x) + (local_30g.z - local_48.z) * (local_30g.z - local_48.z);
	local_14 = local_30g.y + local_3cm.x;
	local_1cm = local_30g.y - local_3cm.x;
	local_8g = local_48.y + local_18;
	local_3cm.y = local_48.y - local_18;
	if ((local_ci + local_3cm.z) * (local_ci + local_3cm.z) > local_20r)
	{
		if (local_1cm < local_8g && local_8g * 0.7f + local_3cm.y * 0.3f < local_1cm)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			local_4cq->flag |= 8;
			local_10->flag |= 2;
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			if (CCL_CheckPushOut(local_4cq, param_2, local_10, param_4) != 0)
			{
				if (local_4cq->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag |= 0x20;
				}
				param_3->flag |= 0x10;
				param_1->pos.y = local_8g - 0.001f - local_1cm + param_1->pos.y;
			}
			CCL_SetRideFlag(param_1, param_2, param_3, param_4);
		}
		else if (local_3cm.y < local_14 && local_14 * 0.7f + local_1cm * 0.3f < local_3cm.y)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			local_4cq->flag |= 2;
			local_10->flag |= 8;
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			if (CCL_CheckPushOut(local_10, param_4, local_4cq, param_2) != 0)
			{
				if (local_4cq->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag |= 0x10;
				}
				param_3->flag |= 0x20;
				param_3->pos.y = local_14 + 0.001f - local_3cm.y + param_3->pos.y;
			}
		}
		else if (local_1cm < local_8g && local_14 > local_3cm.y)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_5c.x = local_30g.x - local_48.x;
			local_5c.y = 0.0f;
			local_5c.z = local_30g.z - local_48.z;
			local_68k.x = local_ci + local_3cm.z - njSqrt(local_20r);
			if (njScalor(&local_5c) == 0.0f)
			{
				local_5c.y = 0.0f;
				local_5c.x = local_5c.y;
				local_5c.z = 0.1f;
			}
			else
			{
				___njUnitVector(&local_5c);
			}
			local_68k.x *= 0.45f;
			local_50k = local_5c.x * local_68k.x;
			local_68k.y = local_5c.y * local_68k.x;
			local_68k.z = local_5c.z * local_68k.x;
			local_4cq->flag |= 4;
			local_10->flag |= 4;
			local_4cq->normal.x = local_5c.x;
			local_4cq->normal.z = local_5c.z;
			if (CCL_CheckPushOut(local_4cq, param_2, local_10, param_4) != 0)
			{
				param_1->pos.x += local_50k;
				param_1->pos.y += local_68k.y;
				param_1->pos.z += local_68k.z;
			}
			if (CCL_CheckPushOut(local_10, param_4, local_4cq, param_2) != 0)
			{
				param_3->pos.x -= local_5c.x;
				param_3->pos.y -= local_5c.y;
				param_3->pos.z -= local_5c.z;
			}
		}
	}
	return 0.0f;
}

// FUNCTION: SADX 0x004d7420
void FUN_004d7420(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	int local_8cl;
	struct NJS_POINT3 local_88;
	struct NJS_POINT3 local_7cz;
	int local_70;
	struct NJS_POINT3 local_6c;
	struct NJS_POINT3 local_60o;
	float local_54r;
	struct colliwk *local_50h;
	float local_4ci;
	struct NJS_POINT3 local_48y;
	float local_3cm;
	float local_38n;
	struct NJS_POINT3 local_34m;
	float local_24g;
	float local_20r;
	float local_1cm;
	float local_18;
	float local_14;
	struct colliwk *local_10;
	float local_ci;
	float local_8g;

	local_50h = param_1->cwp;
	local_10 = param_3->cwp;
	local_ci = param_2->a;
	local_3cm = param_4->a;
	local_4ci = param_2->b;
	local_18 = param_4->b;
	local_1cm = param_4->c;
	local_38n = local_ci + local_3cm;
	local_20r = local_ci + local_1cm;
	FUN_004d1730(param_1, param_2, &local_34m);
	CCL_CalcColliCenterR(param_3, param_4, &local_60o);
	local_14 = local_34m.y + local_4ci;
	local_24g = local_34m.y - local_4ci;
	local_8g = local_60o.y + local_18;
	local_54r = local_60o.y - local_18;
	local_6c.x = local_34m.x - local_60o.x;
	local_6c.y = local_34m.y - local_60o.y;
	local_6c.z = local_34m.z - local_60o.z;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	UNKNOWN_ROTATE_Y_MACRO(0, -(param_3->ang.y + param_4->angy));
	njCalcVector(0, &local_6c, &local_48y);
	njPopMatrixEx();
	if (local_24g < local_8g && local_24g * 0.6f + local_14 * 0.4f > local_8g)
	{
		if (UNKNOWN_INSIDE_INLINE(local_48y.x, local_48y.z, local_ci + local_3cm, local_ci + local_1cm) != 0)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_50h->flag = local_50h->flag | 8;
			local_10->flag = local_10->flag | 2;
			if (CCL_CheckPushOut(local_50h, param_2, local_10, param_4) != 0)
			{
				if (local_50h->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag = param_1->flag | 0x20;
				}
				param_3->flag = param_3->flag | 0x10;
				param_1->pos.y = local_8g - 0.01f - local_24g + param_1->pos.y;
			}
			CCL_SetRideFlag(param_1, param_2, param_3, param_4);
		}
		return;
	}
	if (local_14 > local_54r && local_54r + 2.0f > local_14)
	{
		if (UNKNOWN_INSIDE_INLINE(local_48y.x, local_48y.z, local_38n, local_20r) != 0)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_50h->flag = local_50h->flag | 2;
			local_10->flag = local_10->flag | 8;
			if (CCL_CheckPushOut(local_50h, param_2, local_10, param_4) != 0)
			{
				if (local_50h->id == 0 && FUN_004d9b00(param_1) != 0)
				{
					param_1->flag = param_1->flag | 0x10;
				}
				param_3->flag = param_3->flag | 0x20;
				param_1->pos.y = local_54r + 0.01f - local_14 + param_1->pos.y;
			}
		}
		return;
	}
	if (local_14 > local_54r && local_8g > local_24g)
	{
		local_88.x = 0.0f;
		local_88.y = 0.0f;
		local_88.z = 100.0f;
		local_70 = 0;
		local_7cz = local_48y;
		if (UNKNOWN_INSIDE_INLINE(local_48y.x, local_48y.z, local_38n, local_20r) != 0)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			local_50h->flag = local_50h->flag | 4;
			local_10->flag = local_10->flag | 4;
			local_70 = 1;
			local_8cl = FUN_004d5160(&local_48y, local_38n, local_20r);
			switch (local_8cl)
			{
			case 0:
				local_7cz.x = -local_38n + 0.001f;
				local_7cz.y = local_48y.y;
				local_7cz.z = local_48y.z;
				local_88.x = 1.0f;
				local_88.y = 0.0f;
				local_88.z = 0.0f;
				break;
			case 1:
				local_7cz.x = local_38n - 0.001f;
				local_7cz.y = local_48y.y;
				local_7cz.z = local_48y.z;
				local_88.x = -1.0f;
				local_88.y = 0.0f;
				local_88.z = 0.0f;
				break;
			case 2:
				local_7cz.z = -local_20r + 0.001f;
				local_7cz.y = local_48y.y;
				local_7cz.x = local_48y.x;
				local_88.x = 0.0f;
				local_88.y = 0.0f;
				local_88.z = 1.0f;
				break;
			case 3:
				local_7cz.z = local_20r - 0.001f;
				local_7cz.y = local_48y.y;
				local_7cz.x = local_48y.x;
				local_88.x = 0.0f;
				local_88.y = 0.0f;
				local_88.z = -1.0f;
			}
		}
		if (local_70 != 0 && CCL_CheckPushOut(local_50h, param_2, local_10, param_4) != 0)
		{
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			UNKNOWN_ROTATE_Y_MACRO(0, param_3->ang.y + param_4->angy);
			njCalcVector(0, &local_7cz, &local_48y);
			njCalcVector(0, &local_88, &local_50h->normal);
			njPopMatrixEx();
			param_1->pos.x = local_48y.x + local_60o.x;
			param_1->pos.z = local_48y.z + local_60o.z;
		}
	}
}

// FUNCTION: SADX 0x004d7b10
void FUN_004d7b10(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	struct NJS_POINT3 local_7c;
	float local_70;
	struct NJS_POINT3 local_6c;
	struct NJS_LINE local_60;
	struct NJS_POINT3 local_48g;
	struct NJS_POINT3 local_3ci;
	struct colliwk *local_30p;
	float local_2ch;
	struct NJS_POINT3 local_28r;
	struct NJS_POINT3 local_1cp;
	struct colliwk *local_ci;
	float local_8g;

	local_30p = param_1->cwp;
	local_ci = param_3->cwp;
	local_8g = param_2->a;
	local_2ch = param_4->a;
	if ((param_2->attr & 0x40000000) != 0)
	{
		local_1cp.x = param_2->center.x;
		local_1cp.y = param_2->center.y;
		local_1cp.z = param_2->center.z;
	}
	else
	{
		local_1cp.x = param_1->pos.x + 0.001f;
		local_1cp.y = param_1->pos.y;
		local_1cp.z = param_1->pos.z;
		param_2->attr |= 0x40000000;
	}
	local_28r.x = param_1->pos.x;
	local_28r.y = param_1->pos.y;
	local_28r.z = param_1->pos.z;
	FUN_004d1730(param_3, param_4, &local_3ci);
	local_60.px = local_28r.x;
	local_60.py = local_28r.y;
	local_60.pz = local_28r.z;
	local_60.vx = local_28r.x - local_1cp.x;
	local_60.vy = local_28r.y - local_1cp.y;
	local_60.vz = local_28r.z - local_1cp.z;
	local_70 = njDistanceP2L(&local_3ci, &local_60, &local_7c);
	local_6c.x = local_28r.x - local_7c.x;
	local_6c.y = local_28r.y - local_7c.y;
	local_6c.z = local_28r.z - local_7c.z;
	local_48g.x = local_1cp.x - local_7c.x;
	local_48g.y = local_1cp.y - local_7c.y;
	local_48g.z = local_1cp.z - local_7c.z;
	if (local_8g + local_2ch > local_70)
	{
		if (njInnerProduct(&local_6c, &local_48g) < 0.0f)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			return;
		}
		if (njSqrt((local_28r.x - local_3ci.x) * (local_28r.x - local_3ci.x) + (local_28r.y - local_3ci.y) * (local_28r.y - local_3ci.y) + (local_28r.z - local_3ci.z) * (local_28r.z - local_3ci.z)) < local_8g + local_2ch)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
			return;
		}
		if (njSqrt((local_1cp.x - local_3ci.x) * (local_1cp.x - local_3ci.x) + (local_1cp.y - local_3ci.y) * (local_1cp.y - local_3ci.y) + (local_1cp.z - local_3ci.z) * (local_1cp.z - local_3ci.z)) < local_8g + local_2ch)
		{
			CCL_ExchangeInfo(param_1, param_2, param_3, param_4);
			CCL_CheckDamage(param_1, param_2, param_3, param_4);
		}
	}
}

// FUNCTION: SADX 0x004d7dd0
void CCL_CalcColliPO(struct taskwk *twp1, struct taskwk *twp2)
{
	struct colliwk *local_1c;
	struct CCL_INFO *local_18;
	struct CCL_INFO *local_14;
	struct CCL_INFO *local_10;
	struct CCL_INFO *local_ci;
	struct colliwk *local_8g;

	local_1c = twp1->cwp;
	local_8g = twp2->cwp;
	if (FUN_004d0a20(twp1, twp2) == 0)
	{
		return;
	}
	local_10 = local_1c->info + local_1c->nbInfo;
	if (local_1c->nbInfo > 0)
	{
		local_18 = local_1c->info;
		local_14 = local_8g->info + local_8g->nbInfo;
		for (local_ci = local_8g->info; local_ci < local_14; local_ci++)
		{
			if (FUN_004d0ca0((int)twp1, (int)local_18, (int)twp2, (int)local_ci) != 0)
			{
				continue;
			}
			if ((local_18->attr & 0x10) != 0)
			{
				continue;
			}
			if ((local_ci->attr & 0x10) != 0)
			{
				continue;
			}
			FUN_004d7f60(twp1, local_18, twp2, local_ci);
		}
		for (local_18 = local_1c->info + 1; local_18 < local_10; local_18++)
		{
			local_14 = local_8g->info + local_8g->nbInfo;
			for (local_ci = local_8g->info; local_ci < local_14; local_ci++)
			{
				if (FUN_004d0ca0((int)twp1, (int)local_18, (int)twp2, (int)local_ci) != 0)
				{
					continue;
				}
				if ((local_18->attr & 0x10) != 0)
				{
					continue;
				}
				if ((local_ci->attr & 0x10) != 0)
				{
					continue;
				}
				CCL_SelectColliFunctionPONormal(twp1, local_18, twp2, local_ci);
			}
		}
	}
}

// FUNCTION: SADX 0x004d7f60
void FUN_004d7f60(struct taskwk *param_1, struct CCL_INFO *param_2, struct taskwk *param_3, struct CCL_INFO *param_4)
{
	switch (param_4->form)
	{
	case 0:
	case 7:
		FUN_004d5370(param_1, param_2, param_3, param_4);
		return;
	case 1:
		FUN_004d1990(param_1, param_2, param_3, param_4);
		return;
	case 3:
		FUN_004d20d0(param_1, param_2, param_3, param_4);
		return;
	case 2:
		CCL_ColliPlayer2Cylinder2(param_1, param_2, param_3, param_4);
		return;
	case 4:
		CCL_ColliPlayer2Rectangle2(param_1, param_2, param_3, param_4);
		return;
	case 6:
		FUN_004d6810(param_1, param_2, param_3, param_4);
	}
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

// FUNCTION: SADX 0x004d8210
void CCL_CalcColliPW(struct taskwk *twp1, struct taskwk *twp2)
{
	struct colliwk *local_1c;
	struct CCL_INFO *local_18;
	struct CCL_INFO *local_14;
	struct CCL_INFO *local_10;
	struct CCL_INFO *local_ci;
	struct colliwk *local_8g;

	local_1c = twp1->cwp;
	local_8g = twp2->cwp;
	if (FUN_004d0a20(twp1, twp2) == 0)
	{
		return;
	}
	local_10 = local_1c->info + local_1c->nbInfo;
	if (local_1c->nbInfo > 0)
	{
		local_18 = local_1c->info;
		local_14 = local_8g->info + local_8g->nbInfo;
		for (local_ci = local_8g->info; local_ci < local_14; local_ci++)
		{
			if (FUN_004d0ca0((int)twp1, (int)local_18, (int)twp2, (int)local_ci) != 0)
			{
				continue;
			}
			if ((local_18->attr & 0x10) != 0)
			{
				continue;
			}
			if ((local_ci->attr & 0x10) != 0)
			{
				continue;
			}
			switch (local_ci->form)
			{
			case 9:
				CCL_ColliPlayer2PlaneWall(twp1, local_18, twp2, local_ci);
				break;
			case 0xa:
				CCL_ColliPlayer2CircleWall(twp1, local_18, twp2, local_ci);
			}
		}
	}
}

// FUNCTION: SADX 0x004d8330
float CCL_ColliPlayer2PlaneWall(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
	struct NJS_POINT3 local_78;
	struct colliwk *local_6c;
	struct NJS_POINT3 local_68i;
	float local_5cr;
	long local_58p;
	float local_54i;
	float local_50k;
	float local_4cq;
	float local_48;
	struct NJS_POINT3 local_44;
	struct NJS_POINT3 local_38n;
	float local_2c;
	float local_28g;
	float local_24g;
	float local_20r;
	struct colliwk *local_1cm;
	float local_18;
	struct Angle3 local_14;

	local_6c = twp1->cwp;
	local_1cm = twp2->cwp;
	local_18 = info1->a;
	local_48 = info2->a;
	local_5cr = info1->b;
	local_24g = info2->b;
	local_20r = info1->c;
	local_28g = info2->c;
	GetPlayerPosition(local_6c->mytask->twp->counter.b[0], 1, &local_44, 0);
	local_54i = twp1->pos.x - local_44.x;
	local_50k = twp1->pos.y - local_44.y;
	local_4cq = twp1->pos.z - local_44.z;
	if ((info2->attr & 0x20) != 0 || (info2->attr & 0x8000) != 0)
	{
		local_14.y = info2->angy;
	}
	else
	{
		local_14.y = twp2->ang.y + info2->angy;
	}
	local_2c = njSqrt(local_54i * local_54i + local_50k * local_50k + local_4cq * local_4cq);
	if (local_2c > 0.0f)
	{
		local_54i /= local_2c;
		local_50k /= local_2c;
		local_4cq /= local_2c;
		local_54i *= 2.5f;
		local_50k *= 2.5f;
		local_4cq *= 2.5f;
	}
	else
	{
		local_2c = 0.01f;
		local_54i = 0.0f;
		local_50k = 0.0f;
		local_4cq = 0.0f;
	}
	local_58p = (long)(float)ceil(local_2c / 2.5);
	local_38n.x = local_44.x;
	local_38n.y = local_44.y + local_5cr;
	local_38n.z = local_44.z;
	CCL_CalcColliCenterR(twp2, info2, &local_68i);
	while (local_58p >= 0)
	{
		local_58p--;
		if (local_58p > 0)
		{
			local_38n.x += local_54i;
			local_38n.y += local_50k;
			local_38n.z += local_4cq;
		}
		else
		{
			local_38n.x = twp1->pos.x;
			local_38n.y = twp1->pos.y + local_5cr;
			local_38n.z = twp1->pos.z;
		}
		ConvertPositionGlobalToLocal(&local_38n, &local_68i, -local_14.y, &local_78);
		if (local_78.y + local_5cr > -local_24g && local_78.y - local_5cr < local_24g && local_78.x + local_18 > -local_48 && local_78.x - local_18 < local_48)
		{
			if (local_78.z - local_18 < 50.0f && local_78.z - local_18 >= 0.0f)
			{
				local_78.z = (local_18 + 50.0f - local_78.z) * 0.06f + local_78.z;
				ConvertPositionLocalToGlobal(&local_38n, &local_68i, -local_14.y, &local_78);
				local_78.y -= local_5cr;
				twp1->pos.x = local_78.x;
				twp1->pos.z = local_78.z;
				return local_2c;
			}
			else if (local_78.z - local_18 < 0.0f && local_78.z > -0.2f)
			{
				local_78.z = local_18 + 0.1f;
				ConvertPositionLocalToGlobal(&local_38n, &local_68i, -local_14.y, &local_78);
				local_78.y -= local_5cr;
				twp1->pos.x = local_78.x;
				twp1->pos.z = local_78.z;
				SetPlayerPosition(local_6c->mytask->twp->counter.b[0], 0, &twp1->pos, 0);
				return 0.0f;
			}
		}
	}
	return local_2c;
}

// FUNCTION: SADX 0x004d86d0
void CCL_ColliPlayer2CircleWall(struct taskwk *twp1, struct CCL_INFO *info1, struct taskwk *twp2, struct CCL_INFO *info2)
{
	float local_50;
	struct NJS_POINT3 local_4cg;
	struct colliwk *local_40;
	struct NJS_POINT3 local_3cl;
	float local_30g;
	float local_2c;
	struct NJS_POINT3 local_28g;
	float local_18;
	float local_14;
	float local_10;
	struct colliwk *local_ci;
	float local_8g;

	local_40 = twp1->cwp;
	local_ci = twp2->cwp;
	local_8g = info1->a;
	local_2c = info2->a;
	local_30g = info1->b;
	local_14 = info2->b;
	local_10 = info1->c;
	local_18 = info2->c;
	local_28g = twp1->pos;
	CCL_CalcColliCenterR(twp2, info2, &local_3cl);
	local_28g.x = twp1->pos.x;
	local_28g.y = twp1->pos.y + local_30g;
	local_28g.z = twp1->pos.z;
	local_4cg.x = local_28g.x - local_3cl.x;
	local_4cg.y = 0.0f;
	local_4cg.z = local_28g.z - local_3cl.z;
	local_50 = njScalor(&local_4cg);
	local_50 += info1->a;
	local_50 -= info2->a;
	if (local_50 > 0.0f)
	{
		if (njScalor(&local_4cg) == 0.0f)
		{
			local_4cg.y = 0.0f;
			local_4cg.x = local_4cg.y;
			local_4cg.z = 0.1f;
		}
		else
		{
			___njUnitVector(&local_4cg);
		}
		local_50 = -local_50 - 0.1f;
		local_4cg.x = local_4cg.x * local_50 * 0.7f;
		local_4cg.z = local_4cg.z * local_50 * 0.7f;
		twp1->pos.x += local_4cg.x;
		twp1->pos.z += local_4cg.z;
	}
}

// FUNCTION: SADX 0x004d8860
void CCL_BCheckColli()
{
	struct colliwk **local_14;
	struct colliwk **local_10;
	struct taskwk **local_ci;
	struct taskwk **local_8g;

	local_10 = &enemy_colli_list2[DAT_05b9e4c4 + 0x80];
	for (local_14 = &enemy_colli_list2[0x80]; local_14 < local_10; local_14++)
	{
		local_8g = &DAT_05ba0bb0[DAT_05ba248c];
		for (local_ci = DAT_05ba0bb0; local_ci < local_8g; local_ci++)
		{
			CCL_CalcColli((struct taskwk *)*local_14, *local_ci);
		}
		local_8g = &enemy_entry_list[enemy_entry_num];
		for (local_ci = enemy_entry_list; local_ci < local_8g; local_ci++)
		{
			CCL_CalcColli((struct taskwk *)*local_14, *local_ci);
		}
		local_8g = &enemy2_entry_list[enemy2_entry_num];
		for (local_ci = enemy2_entry_list; local_ci < local_8g; local_ci++)
		{
			CCL_CalcColli((struct taskwk *)*local_14, *local_ci);
		}
		local_8g = &DAT_05b9ecd8[DAT_05b9f320];
		for (local_ci = DAT_05b9ecd8; local_ci < local_8g; local_ci++)
		{
			CCL_CalcColli((struct taskwk *)*local_14, *local_ci);
		}
		local_8g = &DAT_05ba2490[object2_entry_num];
		for (local_ci = DAT_05ba2490; local_ci < local_8g; local_ci++)
		{
			CCL_CalcColli((struct taskwk *)*local_14, *local_ci);
		}
		local_8g = &DAT_05ba2eb0[DAT_05ba2488];
		for (local_ci = DAT_05ba2eb0; local_ci < local_8g; local_ci++)
		{
			CCL_CalcColli((struct taskwk *)*local_14, *local_ci);
		}
		local_8g = &DAT_05ba30b0[item2_entry_num];
		for (local_ci = DAT_05ba30b0; local_ci < local_8g; local_ci++)
		{
			CCL_CalcColli((struct taskwk *)*local_14, *local_ci);
		}
		local_8g = &DAT_05b9f2e0[chao_entry_num];
		for (local_ci = DAT_05b9f2e0; local_ci < local_8g; local_ci++)
		{
			CCL_CalcColli((struct taskwk *)*local_14, *local_ci);
		}
	}
}

// FUNCTION: SADX 0x004d8ab0
void CCL_CCheckColli()
{
	struct taskwk **local_14;
	struct taskwk **local_10;
	struct taskwk **local_ci;
	struct taskwk **local_8g;

	local_8g = &DAT_05b9f2e0[chao_entry_num - 1];
	for (local_14 = DAT_05b9f2e0; local_14 < local_8g; local_14 = local_14 + 1)
	{
		local_ci = &DAT_05b9f2e0[chao_entry_num];
		for (local_10 = local_14 + 1; local_10 < local_ci; local_10 = local_10 + 1)
		{
			CCL_CalcColli(*local_14, *local_10);
		}
	}
	local_8g = &DAT_05b9f2e0[chao_entry_num];
	for (local_14 = DAT_05b9f2e0; local_14 < local_8g; local_14 = local_14 + 1)
	{
		local_ci = &enemy_entry_list[enemy_entry_num];
		for (local_10 = enemy_entry_list; local_10 < local_ci; local_10 = local_10 + 1)
		{
			CCL_CalcColli(*local_14, *local_10);
		}
		local_ci = &enemy2_entry_list[enemy2_entry_num];
		for (local_10 = enemy2_entry_list; local_10 < local_ci; local_10 = local_10 + 1)
		{
			CCL_CalcColli(*local_14, *local_10);
		}
		local_ci = &DAT_05b9ecd8[DAT_05b9f320];
		for (local_10 = DAT_05b9ecd8; local_10 < local_ci; local_10 = local_10 + 1)
		{
			CCL_CalcColli(*local_14, *local_10);
		}
		local_ci = &DAT_05ba2490[object2_entry_num];
		for (local_10 = DAT_05ba2490; local_10 < local_ci; local_10 = local_10 + 1)
		{
			CCL_CalcColli(*local_14, *local_10);
		}
		local_ci = &DAT_05ba2eb0[DAT_05ba2488];
		for (local_10 = DAT_05ba2eb0; local_10 < local_ci; local_10 = local_10 + 1)
		{
			CCL_CalcColli(*local_14, *local_10);
		}
		local_ci = &DAT_05ba30b0[item2_entry_num];
		for (local_10 = DAT_05ba30b0; local_10 < local_ci; local_10 = local_10 + 1)
		{
			CCL_CalcColli(*local_14, *local_10);
		}
		local_ci = &DAT_05b9e0c0[DAT_05b9f2dc];
		for (local_10 = DAT_05b9e0c0; local_10 < local_ci; local_10 = local_10 + 1)
		{
		}
	}
}

// FUNCTION: SADX 0x004d8d20
void CCL_E2CheckColli()
{
	struct taskwk **local_14;
	struct taskwk **local_10;
	struct taskwk **local_ci;
	struct taskwk **local_8g;

	local_14 = (struct taskwk **)((char *)around_enemy_list_p1 + enemy2_entry_num * 4 + 0x1484);
	for (local_ci = enemy2_entry_list; local_ci < local_14; local_ci++)
	{
		local_8g = &enemy2_entry_list[enemy2_entry_num];
		for (local_10 = local_ci + 1; local_10 < local_8g; local_10++)
		{
			CCL_CalcColli(*local_ci, *local_10);
		}
	}
	local_14 = &enemy2_entry_list[enemy2_entry_num];
	for (local_ci = enemy2_entry_list; local_ci < local_14; local_ci++)
	{
		local_8g = &DAT_05b9ecd8[DAT_05b9f320];
		for (local_10 = DAT_05b9ecd8; local_10 < local_8g; local_10++)
		{
			CCL_CalcColli(*local_ci, *local_10);
		}
		local_8g = &DAT_05ba2490[object2_entry_num];
		for (local_10 = DAT_05ba2490; local_10 < local_8g; local_10++)
		{
			CCL_CalcColli(*local_ci, *local_10);
		}
		local_8g = &DAT_05b9e0c0[DAT_05b9f2dc];
		for (local_10 = DAT_05b9e0c0; local_10 < local_8g; local_10++)
		{
		}
	}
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

// FUNCTION: SADX 0x004d8f80
void CCL_CalcRange(struct taskwk *twp)
{
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	float local_14;
	struct CCL_INFO *local_10;
	struct colliwk *local_ci;
	struct CCL_INFO *local_8g;

	local_14 = 0.0f;
	local_ci = twp->cwp;
	if (local_ci == 0)
	{
		return;
	}
	local_8g = local_ci->info + local_ci->nbInfo;
	for (local_10 = local_ci->info; local_10 < local_8g; local_10++)
	{
		local_18 = local_10->a;
		local_1c = local_10->b;
		local_24 = local_10->c;
		local_20 = njScalor(&local_10->center);
		switch (local_10->form)
		{
		case 0:
			local_20 += local_18;
			break;
		case 6:
			local_20 = local_18 + local_1c + local_20;
			break;
		case 1:
		case 2:
			local_20 = njSqrt(local_18 * local_18 + local_1c * local_1c) + local_20;
			break;
		default:
			local_20 = njSqrt(local_18 * local_18 + local_1c * local_1c + local_24 * local_24) + local_20;
		}
		if (local_20 > local_14)
		{
			local_14 = local_20;
		}
	}
	local_ci->colli_range = local_14 * 1.01f;
	if (local_14 < 0.1f)
	{
		local_ci->colli_range = 25.0f;
	}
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

// FUNCTION: SADX 0x004d9130
signed char _GetColliFaceNormalPO(struct taskwk *twp1, struct NJS_POINT3 *v)
{
	float local_68o;
	float local_64j;
	struct NJS_POINT3 local_60r;
	int local_54;
	float local_50;
	struct CCL_INFO *local_4ch;
	struct NJS_POINT3 local_48w;
	float local_3c;
	int local_38o;
	struct NJS_POINT3 local_34q;
	float local_24;
	struct taskwk *local_20;
	short local_1c;
	struct colliwk *local_18;
	struct CCL_INFO *local_14;
	float local_10;
	struct colliwk *local_ci;
	float local_8g;

	local_18 = twp1->cwp;
	local_ci = local_18->hit_cwp;
	local_1c = local_18->hit_num;
	local_4ch = local_18->info;
	if (local_ci == 0)
	{
		return 0;
	}
	else if (local_1c > local_ci->nbInfo)
	{
		return 0;
	}
	local_14 = local_ci->info + local_1c;
	if (local_4ch == 0 || local_14 == 0)
	{
		return 0;
	}
	local_10 = local_4ch->a;
	local_50 = local_14->a;
	local_24 = local_14->c;
	local_20 = local_ci->mytask->twp;
	CCL_CalcColliCenterSEX(twp1, local_4ch, &local_48w);
	switch (local_14->form)
	{
	case 0:
	case 7:
		CCL_CalcColliCenterSEX(local_20, local_14, &local_60r);
		v->x = local_48w.x - local_60r.x;
		v->y = local_48w.y - local_60r.y;
		v->z = local_48w.z - local_60r.z;
		if (v->x * v->x + v->y * v->y + v->z * v->z != 0.0f)
		{
			___njUnitVector(v);
		}
		else
		{
			v->x = 0.0f;
			v->y = 0.0f;
			v->z = 1.0f;
		}
		break;
	case 1:
		CCL_CalcColliCenterSEX(local_20, local_14, &local_60r);
		v->x = local_48w.x - local_60r.x;
		v->y = 0.0f;
		v->z = local_48w.z - local_60r.z;
		if (v->x * v->x + v->y * v->y + v->z * v->z != 0.0f)
		{
			___njUnitVector(v);
		}
		else
		{
			v->x = 0.0f;
			v->y = 0.0f;
			v->z = 1.0f;
		}
		break;
	case 2:
		CCL_CalcColliCenterS(local_20, local_14, &local_60r);
		v->x = local_48w.x - local_60r.x;
		v->y = 0.0f;
		v->z = local_48w.z - local_60r.z;
		if (v->x * v->x + v->y * v->y + v->z * v->z != 0.0f)
		{
			___njUnitVector(v);
		}
		else
		{
			v->x = 0.0f;
			v->y = 0.0f;
			v->z = 1.0f;
		}
		break;
	case 6:
		CCL_CalcColliCenterS(local_20, local_14, &local_60r);
		v->x = local_48w.x - local_60r.x;
		v->y = 0.0f;
		v->z = local_48w.z - local_60r.z;
		if (v->x * v->x + v->y * v->y + v->z * v->z != 0.0f)
		{
			___njUnitVector(v);
		}
		else
		{
			v->x = 0.0f;
			v->y = 0.0f;
			v->z = 1.0f;
		}
		break;
	case 3:
		local_48w.x = twp1->pos.x;
		local_48w.y = twp1->pos.y;
		local_48w.z = twp1->pos.z;
		CCL_CalcColliCenterR(local_20, local_14, &local_60r);
		if ((local_14->attr & 0x20) != 0 || (local_14->attr & 0x8000) != 0)
		{
			local_54 = -local_14->angy;
		}
		else
		{
			local_54 = -(local_20->ang.y + local_14->angy);
		}
		ConvertPositionGlobalToLocal(&local_48w, &local_60r, local_54, &local_34q);
		local_64j = (local_50 + local_10) * local_34q.z;
		local_68o = (local_24 + local_10) * local_34q.x;
		local_8g = local_64j - local_68o;
		local_3c = local_64j + local_68o;
		if (local_8g > 0.0f)
		{
			if (local_3c > 0.0f)
			{
				local_38o = 0;
			}
			else
			{
				local_38o = 0xc000;
			}
		}
		else if (local_3c > 0.0f)
		{
			local_38o = 0x4000;
		}
		else
		{
			local_38o = 0x8000;
		}
		local_34q.x = 0.0f;
		local_34q.y = 0.0f;
		local_34q.z = 1.0f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		UNKNOWN_ROTATE_Y_MACRO(0, local_38o - local_54);
		njCalcVector(0, &local_34q, v);
		njPopMatrix(1);
		break;
	case 4:
		CCL_CalcColliCenterSEX(local_20, local_14, &local_60r);
		v->x = local_48w.x - local_60r.x;
		v->y = 0.0f;
		v->z = local_48w.z - local_60r.z;
		if (v->x * v->x + v->y * v->y + v->z * v->z != 0.0f)
		{
			___njUnitVector(v);
		}
		else
		{
			v->x = 0.0f;
			v->y = 0.0f;
			v->z = 1.0f;
		}
		break;
	default:
		return 0;
	}
	return 1;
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

// FUNCTION: SADX 0x004d9710
struct c_colli_hit_info *CCL_IsHitPlayerEx(struct taskwk *twp)
{
	struct c_colli_hit_info *local_10;
	struct NJS_POINT3 *local_ci;
	int local_8g;

	local_8g = FUN_004d97c0(twp, (void *)CCL_IsHitPlayerEx);
	if (twp == 0)
	{
		return 0;
	}
	if (twp->cwp != 0)
	{
		local_10 = &twp->cwp->hit_info[local_8g];
		for (local_ci = &twp->cwp->normal; local_10 < (struct c_colli_hit_info *)local_ci; local_10++, local_8g++)
		{
			if (local_10->hit_num == -1)
			{
				break;
			}
			if (FUN_004da3f0((char *)local_10->hit_twp) == 0)
			{
				FUN_004d9850(local_8g);
				return local_10;
			}
		}
	}
	return 0;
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

// FUNCTION: SADX 0x004d9890
struct c_colli_hit_info *CCL_IsHitBulletEx(struct taskwk *twp)
{
	struct c_colli_hit_info *local_10;
	struct NJS_POINT3 *local_ci;
	int local_8g;

	local_8g = FUN_004d97c0(twp, (void *)CCL_IsHitBulletEx);
	if (twp == 0)
	{
		return 0;
	}
	if (twp->cwp != 0)
	{
		local_10 = &twp->cwp->hit_info[local_8g];
		for (local_ci = &twp->cwp->normal; local_10 < (struct c_colli_hit_info *)local_ci; local_10++, local_8g++)
		{
			if (local_10->hit_num == -1)
			{
				break;
			}
			if (FUN_004da3f0((char *)local_10->hit_twp) == 1)
			{
				FUN_004d9850(local_8g);
				return local_10;
			}
		}
	}
	return 0;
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
int FUN_004d9a20(struct taskwk *param_1)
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
int FUN_004d9a50(struct taskwk *param_1)
{
	return (int)0;
}

// FUNCTION: SADX 0x004d9b00
int FUN_004d9b00(struct taskwk *param_1)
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

// FUNCTION: SADX 0x004d9b30
int FUN_004d9b30(struct taskwk *param_1)
{
	int local_14;
	struct c_colli_hit_info *local_10;
	struct NJS_POINT3 *local_ci;
	int local_8g;

	local_8g = FUN_004d97c0(param_1, (void *)FUN_004d9b30);
	if (param_1 == 0)
	{
		return 0;
	}
	if (param_1->cwp != 0)
	{
		local_10 = &param_1->cwp->hit_info[local_8g];
		for (local_ci = &param_1->cwp->normal; local_10 < (struct c_colli_hit_info *)local_ci; local_10++, local_8g++)
		{
			if (local_10->hit_num == -1)
			{
				break;
			}
			local_14 = FUN_004da3f0((char *)local_10->hit_twp);
			if (local_14 == 4 || local_14 == 5)
			{
				FUN_004d9850(local_8g);
				return (int)local_10;
			}
		}
	}
	return 0;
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

// FUNCTION: SADX 0x004d9e80
struct c_colli_hit_info *CCL_IsHitPlayerWithNumEx(struct taskwk *twp, long info_num)
{
	struct c_colli_hit_info *local_10;
	struct NJS_POINT3 *local_ci;
	int local_8g;

	local_8g = FUN_004d97c0(twp, (void *)CCL_IsHitPlayerWithNumEx);
	if (twp == 0)
	{
		return 0;
	}
	if (twp->cwp != 0)
	{
		local_10 = &twp->cwp->hit_info[local_8g];
		for (local_ci = &twp->cwp->normal; local_10 < (struct c_colli_hit_info *)local_ci; local_10++, local_8g++)
		{
			if (local_10->hit_num == -1)
			{
				break;
			}
			if (local_10->my_num == info_num && FUN_004da3f0((char *)local_10->hit_twp) == 0)
			{
				FUN_004d9850(local_8g);
				return local_10;
			}
		}
	}
	return 0;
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

// FUNCTION: SADX 0x004da260
struct taskwk *CCL_GetNearestKindDir(struct taskwk *twp, long dir_ang, long range_ang, short kind)
{
	float local_34l;
	float local_30j;
	long local_2cg;
	float local_28;
	float *local_24;
	void *local_20;
	int local_1c;
	float *local_18;
	struct colliwk *local_14;
	float *local_10;
	struct NJS_POINT3 *local_ci;
	float local_8g;

	local_14 = twp->cwp;
	local_ci = &local_14->normal;
	local_8g = 1000000.0f;
	local_1c = 0;
	local_18 = &twp->pos.x;
	for (local_10 = (float *)local_14->hit_info; local_10 < (float *)local_ci; local_10 += 2)
	{
		if (*(int *)((char *)local_10 + 4) == 0)
		{
			break;
		}
		local_20 = (void *)*(int *)((char *)local_10 + 4);
		if (*(unsigned char *)((char *)*(int *)((char *)*(int *)((char *)local_20 + 0x38) + 0xc) + *(signed char *)((char *)local_10 + 1) * 0x30) != kind)
		{
			continue;
		}
		local_24 = (float *)((char *)local_20 + 0x20);
		local_34l = *local_24 - *local_18;
		local_30j = local_24[2] - local_18[2];
		local_2cg = (long)(atan2((double)local_34l, (double)local_30j) * 65536.0 / 6.283184);
		if (range_ang < DiffAngle(dir_ang, local_2cg))
		{
			continue;
		}
		local_28 = njSqrt((*local_18 - *local_24) * (*local_18 - *local_24) + (local_18[1] - local_24[1]) * (local_18[1] - local_24[1]) + (local_18[2] - local_24[2]) * (local_18[2] - local_24[2]));
		if (local_28 < local_8g)
		{
			local_8g = local_28;
			local_1c = *(int *)((char *)local_10 + 4);
		}
	}
	return (struct taskwk *)local_1c;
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

// FUNCTION: SADX 0x004da580
long EntryColliList(struct taskwk *twp)
{
	struct colliwk *local_8;

	local_8 = twp->cwp;
	if (local_8 == 0)
	{
		return 0;
	}
	if (local_8->mytask->exec == (void (*)( task *))DestroyTask)
	{
		return 0;
	}
	switch ((ssStageNumber << 8 | ssActNumber) >> 8 & 0xff)
	{
	case 0x27:
	case 0x28:
	case 0x29:
	case 0x2a:
		IsChaoGarden = 1;
		break;
	default:
		IsChaoGarden = 0;
	}
	if (local_8->id != 0 || IsChaoGarden == 0)
	{
		CCL_ClearInfo(twp);
	}
	switch (local_8->id)
	{
	case 0:
		if (DAT_05ba248c < 0x10)
		{
			DAT_05ba0bb0[DAT_05ba248c] = twp;
			DAT_05ba248c++;
			return 1;
		}
		break;
	case 1:
		if (DAT_05b9e4c4 < 0x80)
		{
			enemy_colli_list2[DAT_05b9e4c4 + 0x80] = (struct colliwk *)twp;
			DAT_05b9e4c4++;
			return 1;
		}
		break;
	case 2:
		if (enemy_entry_num < 0x80)
		{
			enemy_entry_list[enemy_entry_num] = twp;
			enemy_colli_list[enemy_entry_num] = local_8;
			enemy_entry_num++;
			return 1;
		}
		break;
	case 3:
		if (enemy2_entry_num < 0x80)
		{
			enemy2_entry_list[enemy2_entry_num] = twp;
			enemy_colli_list2[enemy2_entry_num] = local_8;
			enemy2_entry_num++;
			return 1;
		}
		break;
	case 4:
		if (DAT_05b9f320 < 0x100)
		{
			DAT_05b9ecd8[DAT_05b9f320] = twp;
			DAT_05b9f320++;
			return 1;
		}
		break;
	case 5:
		if (object2_entry_num < 0x80)
		{
			DAT_05ba2490[object2_entry_num] = twp;
			object2_entry_num++;
			return 1;
		}
		break;
	case 6:
		if (DAT_05ba2488 < 0x80)
		{
			DAT_05ba2eb0[DAT_05ba2488] = twp;
			DAT_05ba2488++;
			return 1;
		}
		break;
	case 7:
		if (item2_entry_num < 0x80)
		{
			DAT_05ba30b0[item2_entry_num] = twp;
			item2_entry_num++;
			return 1;
		}
		break;
	case 8:
		if (DAT_05b9f2dc < 0x100)
		{
			DAT_05b9e0c0[DAT_05b9f2dc] = twp;
			DAT_05b9f2dc++;
			return 1;
		}
		break;
	case 9:
		if (chao_entry_num < 0x10)
		{
			DAT_05b9f2e0[chao_entry_num] = twp;
			chao_entry_num++;
			return 1;
		}
	}
	return 0;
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
