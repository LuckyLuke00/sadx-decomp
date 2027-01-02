#include "decls.h"
#include <stdlib.h>

// GLOBAL: SADX 0x0263d6c0
static struct CCL_INFO colli_info[1];

// GLOBAL: SADX 0x0263d520
static struct NJS_TEXLIST texlist[20];

// GLOBAL: SADX 0x0263d388
static struct NJS_TEXANIM texanim[1];
extern struct MIZUIKIINFO mizuikiinfos[15];
void EffectExecuteRibbon(struct task *tp);
void EffectDrawRibbon(struct task *tp);
void EffectDestructRibbon(struct task *tp);
struct _AWAINFO;
void EffectDashEnd(struct task *tp);
extern struct taskwk *camera_twp;
extern struct NJS_SPRITE sprite_hitodama[];
extern int loop_count;
extern float late_z_ofs___;
extern "C" double asin(double param_1);
extern "C" double atan2(double v, double u);
void FUN_005b5aa0(...);
extern struct obj **___SONIC_OBJECTS;
extern NJS_MATRIX DAT_05edbe08;
long ObjectDashInit(struct taskwk *twp);
void FUN_005ae5e0(struct taskwk *param_1, void *param_2);

// FUNCTION: SADX 0x005ae4f0
void FUN_005ae4f0(struct task *param_1)
{
	struct taskwk *local_cg;
	unsigned int local_8g;

	local_cg = param_1->twp;
	param_1->disp = AwaDraw;
	param_1->exec = AwaExec;
	param_1->dest = AwaEnd;
	local_cg->value.l = 0;
	local_cg->smode = 0;
	local_cg->wtimer = 0;
	if (FUN_004c39c0(param_1))
	{
		return;
	}
	local_cg->btimer = 0;
	local_cg->counter.l = 0;
	for (local_8g = 0; local_8g < 0xf; local_8g += 3)
	{
		if (GetPlayerCharacterName(0) == mizuikiinfos[local_8g].name)
		{
			local_cg->counter.l = (long)&mizuikiinfos[local_8g];
			return;
		}
	}
}

// FUNCTION: SADX 0x005ae5b0
void AwaEnd(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	while (local_8->value.ptr != 0)
	{
		FUN_005ae5e0(local_8, local_8->value.ptr);
	}
}

// FUNCTION: SADX 0x005ae5e0
void FUN_005ae5e0(struct taskwk *param_1, void *param_2)
{
	struct taskwk *local_cg;
	struct taskwk *local_8g;
	local_cg = *(struct taskwk **)((char *)param_2 + 0x2c);
	local_8g = *(struct taskwk **)((char *)param_2 + 0x30);
	if (local_cg != NULL)
	{
		*(struct taskwk **)((char *)local_cg + 0x30) = local_8g;
	}
	else
	{
		param_1->value.ptr = local_8g;
	}
	if (local_8g != NULL)
	{
		*(struct taskwk **)((char *)local_8g + 0x2c) = local_cg;
	}
	Free(param_2);
}

struct FUN_005aef70_0
{
	int field_0x0;
	struct NJS_POINT3 field_0x4;
	float field_0x10;
	float field_0x14;
	int field_0x18;
	float field_0x1c;
	float field_0x20;
	float field_0x24;
	float field_0x28;
	float field_0x2c;
	float field_0x30;
	float field_0x34;
	float field_0x38;
	float field_0x3c;
	float field_0x40;
	float field_0x44;
};

// FUNCTION: SADX 0x005ae640
void AwaExec(struct task *tp)
{
	float local_68k;
	float local_64v;
	float local_60m;
	void *local_5c;
	struct NJS_POINT3 local_58p;
	float local_4cq;
	void *local_48;
	struct NJS_POINT3 local_44;
	float local_38n;
	struct NJS_POINT3 local_34m;
	float local_28g;
	struct NJS_POINT3 local_24g;
	float local_14;
	float local_10;
	float local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (FUN_004c39c0(tp) != 0)
	{
		njPrintC(0x120015, "player");
		return;
	}
	if (playertwp[(char)local_8g->scl.z] == 0 || local_8g->btimer * 0x48 + local_8g->counter.l == 0)
	{
		FreeTask(tp);
		return;
	}
	if (playertwp[(char)local_8g->scl.z]->smode == 0x27)
	{
		if (local_8g->smode != 0)
		{
			local_8g->btimer = 1;
		}
		else
		{
			local_8g->btimer = 2;
		}
	}
	else
	{
		local_8g->btimer = 0;
	}
	if (local_8g->smode != 0)
	{
		if (local_8g->btimer != 0 || (float)(rand() / 32768.0) < ((struct FUN_005aef70_0 *)local_8g->counter.l)[local_8g->btimer].field_0x34)
		{
			PlaceAwa(local_8g);
		}
		if (local_8g->wtimer-- <= 0)
		{
			local_8g->smode = 0;
		}
	}
	else
	{
		if (local_8g->btimer != 0 && (float)(rand() / 32768.0) < ((struct FUN_005aef70_0 *)local_8g->counter.l)[local_8g->btimer].field_0x34)
		{
			PlaceAwa(local_8g);
		}
		if (GetPlayerWorkPointer((char)local_8g->scl.z)->mj.nframe <= 1.0f)
		{
			local_8g->smode = 1;
			local_8g->wtimer = 0x28;
		}
	}
	AwaDraw(tp);
	if (loop_count != 0)
	{
		return;
	}
	GetKuti(local_8g, &local_34m, &local_58p, &local_44);
	{
		float *local_74;
		float *local_70;
		float *local_6c;

		local_74 = &local_24g.x;
		local_6c = &local_44.x;
		local_70 = &local_34m.x;
		*local_74 = *local_6c - *local_70;
		local_74++;
		local_70++;
		local_6c++;
		*local_74 = *local_6c - *local_70;
		local_74++;
		local_70++;
		local_6c++;
		*local_74 = *local_6c - *local_70;
	}
	{
		float *local_78;

		local_78 = &local_24g.x;
		*local_78 *= 2.0f;
		local_78++;
		*local_78 *= 2.0f;
		local_78++;
		*local_78 *= 2.0f;
	}
	local_14 = njScalor(&local_24g);
	{
		float *local_80;
		float *local_7cg;

		local_80 = &local_24g.x;
		local_7cg = &local_34m.x;
		*local_80 += *local_7cg;
		local_7cg++;
		local_80++;
		*local_80 += *local_7cg;
		local_7cg++;
		local_80++;
		*local_80 += *local_7cg;
	}
	local_28g = local_24g.x;
	local_60m = local_24g.y;
	local_4cq = local_24g.z;
	local_68k = ((struct FUN_005aef70_0 *)local_8g->counter.l)[local_8g->btimer].field_0x28;
	local_64v = ((struct FUN_005aef70_0 *)local_8g->counter.l)[local_8g->btimer].field_0x2c;
	local_38n = ((struct FUN_005aef70_0 *)local_8g->counter.l)[local_8g->btimer].field_0x3c;
	local_10 = ((struct FUN_005aef70_0 *)local_8g->counter.l)[local_8g->btimer].field_0x40;
	local_ci = ((struct FUN_005aef70_0 *)local_8g->counter.l)[local_8g->btimer].field_0x44;
	local_5c = (void *)local_8g->value.l;
	while (local_5c != 0)
	{
		local_48 = (void *)*(int *)((char *)local_5c + 0x30);
		{
			float *local_a0;
			float local_9ch;
			float local_98;
			float *local_94;
			float local_90;
			float local_8c;
			float local_88q;
			float local_84l;

			local_a0 = (float *)((char *)local_5c + 4);
			local_9ch = *local_a0;
			local_a0++;
			local_8c = *local_a0;
			local_a0++;
			local_90 = *local_a0;
			local_94 = (float *)((char *)local_5c + 0x10);
			local_98 = *local_94;
			local_94++;
			local_88q = *local_94;
			local_94++;
			local_84l = *local_94;
			local_9ch += local_98;
			local_8c += local_88q;
			local_90 += local_84l;
			local_88q += local_64v;
			local_98 *= local_68k;
			local_88q *= local_68k;
			local_84l *= local_68k;
			*local_94 = local_84l;
			local_94--;
			*local_94 = local_88q;
			local_94--;
			*local_94 = local_98;
			*local_a0 = local_90;
			local_a0--;
			*local_a0 = local_8c;
			local_a0--;
			*local_a0 = local_9ch;
		}
		{
			float local_c0;
			float local_bch;
			float local_b8;
			float *local_b4;
			float local_b0;
			float local_ac;
			float local_a8;
			float local_a4;

			local_b0 = *(float *)((char *)local_5c + 0x24);
			local_b4 = (float *)((char *)local_5c + 4);
			local_a8 = -local_28g + *local_b4;
			local_b4++;
			local_c0 = -local_60m + *local_b4;
			local_b4++;
			local_bch = -local_4cq + *local_b4;
			local_ac = local_a8 * local_a8 + local_c0 * local_c0 + local_bch * local_bch;
			local_b8 = local_14 + local_b0;
			local_a4 = local_b8 * local_b8;
			if (local_ac < local_a4 && local_ac > 0.01f)
			{
				local_ac = (local_b8 + 0.1f) / njSqrt(local_ac);
				local_a8 *= local_ac;
				local_c0 *= local_ac;
				local_bch *= local_ac;
				local_b4 = (float *)((char *)local_5c + 4);
				*local_b4 = local_a8 + local_28g;
				local_b4++;
				if (local_c0 >= 0.0f)
				{
					*local_b4 = local_c0 + local_60m;
					local_b4++;
					*local_b4 = local_bch + local_4cq;
				}
				else
				{
					local_b4++;
					*local_b4 = local_4cq + local_bch;
				}
			}
		}
		{
			float local_d4;
			float local_d0;
			float local_ccg;
			float local_c8h;
			float local_c4l;

			local_ccg = *(float *)local_5c;
			local_c4l = *(float *)((char *)local_5c + 8);
			local_c8h = *(float *)((char *)local_5c + 0x28);
			local_d0 = *(float *)((char *)local_5c + 0x24) + local_38n;
			if (local_d0 > local_c8h)
			{
				local_d0 = local_c8h;
			}
			local_d4 = local_ccg - (local_c4l + local_d0);
			if (local_ccg <= local_c4l)
			{
				FUN_005ae5e0(local_8g, local_5c);
			}
			else
			{
				if (local_d4 < 0.0f)
				{
					local_d0 += local_d4;
				}
				*(float *)((char *)local_5c + 0x24) = local_d0;
			}
		}
		if ((float)(rand() / 32768.0) < local_10)
		{
			{
				float *local_d8;

				local_d8 = (float *)((char *)local_5c + 0x10);
				*local_d8 = ((float)(rand() / 32768.0) - 0.5f) * local_ci + *local_d8;
				local_d8++;
				local_d8++;
				*local_d8 = ((float)(rand() / 32768.0) - 0.5f) * local_ci + *local_d8;
			}
		}
		*(short *)((char *)local_5c + 0x1c) += *(short *)((char *)local_5c + 0x1e);
		local_5c = local_48;
	}
	local_8g->wtimer++;
}

// FUNCTION: SADX 0x005aef70
void GetKuti(struct taskwk *twp, struct NJS_POINT3 *posk, struct NJS_POINT3 *veck, struct NJS_POINT3 *poskr)
{
	float *local_10;
	float *local_ci;
	struct playerwk *local_8g;

	local_8g = GetPlayerWorkPointer((char)twp->scl.z);
	switch (((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x18)
	{
	case 0:
		*veck = local_8g->user0_vec;
		local_ci = &veck->x;
		*local_ci *= ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x14;
		local_ci++;
		*local_ci *= ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x14;
		local_ci++;
		*local_ci *= ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x14;
		posk->x = ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x4.x + ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x10 * local_8g->user0_vec.x + local_8g->user0_pos.x;
		posk->y = ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x4.y + ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x10 * local_8g->user0_vec.y + local_8g->user0_pos.y;
		posk->z = ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x4.z + ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x10 * local_8g->user0_vec.z + local_8g->user0_pos.z;
		if (poskr != 0)
		{
			*poskr = local_8g->user0_pos;
		}
		break;
	case 1:
		*veck = local_8g->user1_vec;
		local_10 = &veck->x;
		*local_10 *= ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x14;
		local_10++;
		*local_10 *= ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x14;
		local_10++;
		*local_10 *= ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x14;
		posk->x = ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x4.x + ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x10 * local_8g->user1_vec.x + local_8g->user1_pos.x;
		posk->y = ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x4.y + ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x10 * local_8g->user1_vec.y + local_8g->user1_pos.y;
		posk->z = ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x4.z + ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x10 * local_8g->user1_vec.z + local_8g->user1_pos.z;
		if (poskr != 0)
		{
			*poskr = local_8g->user1_pos;
		}
		break;
	default:
		*posk = ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x4;
		posk->x += ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x10;
		posk->y += local_8g->p.eyes_height;
		veck->x = ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x14;
		veck->y = 0.0f;
		veck->z = 0.0f;
		if (poskr != 0)
		{
			poskr->x = 0.0f;
			poskr->y = posk->y;
			poskr->z = 0.0f;
		}
	}
	CalcPosVec((char)twp->scl.z, posk, veck, poskr);
}

// FUNCTION: SADX 0x005af370
void CalcPosVec(int pnum, struct NJS_POINT3 *pos, struct NJS_POINT3 *vec, struct NJS_POINT3 *posr)
{
	struct taskwk *local_cg;
	int local_8g;

	local_cg = playertwp[pnum];
	local_8g = *(int *)(*(int *)((char *)local_cg + 0x38) + 0xc);
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	njTranslateV(0, (NJS_VECTOR *)((char *)local_8g + 8));
	if (local_cg->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_cg->ang.z);
	}
	if (local_cg->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_cg->ang.x);
	}
	if (0x8000 - local_cg->ang.y != 0)
	{
		njRotateY(0, (unsigned short)(0x8000 - local_cg->ang.y));
	}
	njCalcPoint(0, pos, pos);
	njCalcVector(0, vec, vec);
	if (posr != 0)
	{
		njCalcPoint(0, posr, posr);
	}
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005af460
struct _AWAINFO *PlaceAwa(struct taskwk *twp)
{
	float local_30i;
	struct NJS_POINT3 local_2cg;
	struct playerwk *local_20;
	struct NJS_POINT3 local_1c;
	struct taskwk *local_ci;
	void *local_8g;

	local_ci = playertwp[(char)twp->scl.z];
	local_20 = GetPlayerWorkPointer((char)twp->scl.z);
	local_8g = 0;
	if ((local_20->shadow._Attr_top & 2) == 0)
	{
		return 0;
	}
	GetKuti(twp, &local_1c, &local_2cg, 0);
	if (local_1c.y < local_20->shadow.y_top && local_1c.y + 500.0f > local_20->shadow.y_top)
	{
		local_8g = FUN_005af750(twp);
		if (local_8g != 0)
		{
			local_30i = ((((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x1c) - (((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x20)) * (float)(rand() / 32768.0) + ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x20;

			local_2cg.x = ((float)(rand() / 32768.0) - 0.5f) * 2.0f * ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x30 + local_2cg.x;
			local_2cg.y = ((float)(rand() / 32768.0) - 0.5f) * 2.0f * ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x30 + local_2cg.y;
			local_2cg.z = ((float)(rand() / 32768.0) - 0.5f) * 2.0f * ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x30 + local_2cg.z;
			*(struct NJS_POINT3 *)((char *)local_8g + 4) = local_1c;
			*(struct NJS_POINT3 *)((char *)local_8g + 0x10) = local_2cg;
			*(short *)((char *)local_8g + 0x1c) = (short)((float)(rand() / 32768.0) * 360.0 * 3.0f * 65536.0 / 360.0);
			*(short *)((char *)local_8g + 0x1e) = (short)(((float)(rand() / 32768.0) - 0.5f) * ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x38 * 65536.0 / 360.0);
			*(float *)local_8g = local_20->shadow.y_top;
			*(float *)((char *)local_8g + 0x20) = 1.0f - (float)(rand() / 32768.0) * ((struct FUN_005aef70_0 *)twp->counter.l)[twp->btimer].field_0x24;
			*(float *)((char *)local_8g + 0x24) = local_30i * 0.1f;
			*(float *)((char *)local_8g + 0x28) = local_30i;
		}
	}
	return (struct _AWAINFO *)local_8g;
}

// FUNCTION: SADX 0x005af750
void *FUN_005af750(void *param_1)
{
	void *local_8;

	local_8 = MAlloc(0x34);
	if (local_8 != 0)
	{
		*(int *)((char *)local_8 + 0x2c) = 0;
		*(void **)((char *)local_8 + 0x30) = *(void **)((char *)param_1 + 0x10);
		if (*(void **)((char *)param_1 + 0x10) != 0)
		{
			*(void **)((char *)*(void **)((char *)param_1 + 0x10) + 0x2c) = local_8;
		}
		*(void **)((char *)param_1 + 0x10) = local_8;
	}
	return local_8;
}

// FUNCTION: SADX 0x005af7b0
void AwaDraw(struct task *tp)
{
	void *local_30i;
	struct taskwk *local_2cg;
	struct NJS_SPRITE sprite;

	local_2cg = tp->twp;
	if (loop_count > 0)
	{
		return;
	}
	sprite.tlist = &texlist_eff_regular;
	sprite.tanim = texanim;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	local_30i = (void *)local_2cg->value.l;
	while (local_30i != 0)
	{
		sprite.ang = *(short *)((char *)local_30i + 0x1c);
		sprite.p = *(struct NJS_POINT3 *)((char *)local_30i + 4);
		sprite.sx = *(float *)((char *)local_30i + 0x24);
		sprite.sy = *(float *)((char *)local_30i + 0x24) * *(float *)((char *)local_30i + 0x20);
		saDrawSprite3D(&sprite, 0, 0x31);
		local_30i = (void *)*(int *)((char *)local_30i + 0x30);
	}
}

// FUNCTION: SADX 0x005af870
void EffectSpin(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	EffectSpinInit(local_8);
	tp->exec = EffectSpinExecute;
	tp->disp = EffectSpinDisplay;
	EffectSpinDisplay(tp);
}

// FUNCTION: SADX 0x005af8b0
void EffectSpinDS(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	EffectSpinDSInit(local_8);
	tp->exec = EffectSpinDSExecute;
	tp->disp = EffectSpinDSDisplay;
	EffectSpinDSDisplay(tp);
}

// FUNCTION: SADX 0x005af8f0
void EffectStartHoming(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	EffectStartHomingInit(local_8);
	tp->exec = EffectStartHomingExecute;
	tp->disp = EffectStartHomingDisplay;
	EffectStartHomingDisplay(tp);
}

// FUNCTION: SADX 0x005af930
void EffectSpinInit(struct taskwk *twp)
{
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	struct taskwk *local_8g;

	local_8g = playertwp[twp->counter.b[0]];
	if (local_8g != 0)
	{
		local_24.z = 0.0f;
		local_24.x = local_24.z;
		local_24.y = 5.0f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if (local_8g->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_8g->ang.z);
		}
		if (local_8g->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_8g->ang.x);
		}
		if (-local_8g->ang.y != 0)
		{
			njRotateY(0, (unsigned short)-local_8g->ang.y);
		}
		njCalcVector(0, &local_24, &twp->pos);
		local_24.z = 0.0f;
		local_24.x = local_24.z;
		local_24.y = (float)(rand() / 32768.0) + 0.2f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		UNKNOWN_ROTATE_Z_MACRO(0, (int)((float)(rand() / 32768.0) * 65536.0));
		UNKNOWN_ROTATE_X_MACRO(0, (int)((float)(rand() / 32768.0) * 65536.0));
		UNKNOWN_ROTATE_Y_MACRO(0, (int)((float)(rand() / 32768.0) * 65536.0));
		njCalcVector(0, &local_24, &local_18);
		njPopMatrix(2);
		njAddVector(&twp->pos, &local_18);
	}
	if ((float)(rand() / 32768.0) > 0.5f)
	{
		twp->value.l = (long)texlist_spinball0;
		return;
	}
	twp->value.l = (long)texlist_spinball1;
}

// FUNCTION: SADX 0x005afba0
void EffectSpinDSInit(struct taskwk *twp)
{
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	struct taskwk *local_8g;

	local_8g = playertwp[twp->counter.b[0]];
	if (local_8g != 0)
	{
		local_24.z = 0.0f;
		local_24.x = local_24.z;
		local_24.y = 5.0f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if (local_8g->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_8g->ang.z);
		}
		if (local_8g->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_8g->ang.x);
		}
		if (-local_8g->ang.y != 0)
		{
			njRotateY(0, (unsigned short)-local_8g->ang.y);
		}
		njCalcVector(0, &local_24, &twp->pos);
		local_24.z = 0.0f;
		local_24.x = local_24.z;
		local_24.y = 1.0f + 2.0f * (float)(rand() / 32768.0);
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		UNKNOWN_ROTATE_Z_MACRO(0, (int)((float)(rand() / 32768.0) * 65536.0));
		UNKNOWN_ROTATE_X_MACRO(0, (int)((float)(rand() / 32768.0) * 65536.0));
		if (local_8g->ang.y != 0)
		{
			njRotateY(0, (unsigned short)local_8g->ang.y);
		}
		njCalcVector(0, &local_24, &local_18);
		njPopMatrix(2);
		njAddVector(&twp->pos, &local_18);
		twp->scl = local_8g->pos;
	}
	if ((float)(rand() / 32768.0) > 0.5f)
	{
		twp->value.l = (long)texlist_spinball0;
		return;
	}
	twp->value.l = (long)texlist_spinball1;
}

// FUNCTION: SADX 0x005afdf0
void EffectStartHomingInit(struct taskwk *twp)
{
	struct NJS_POINT3 u;
	struct taskwk *local_8g;

	local_8g = playertwp[twp->counter.b[0]];
	if (local_8g != 0)
	{
		u.z = 0.0f;
		u.x = u.z;
		u.y = 5.0f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if (local_8g->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_8g->ang.z);
		}
		if (local_8g->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_8g->ang.x);
		}
		if (-local_8g->ang.y != 0)
		{
			njRotateY(0, (unsigned short)-local_8g->ang.y);
		}
		njCalcVector(0, &u, &twp->pos);
		njAddVector(&twp->pos, &local_8g->pos);
		njPopMatrix(1);
	}
	if ((float)(rand() / 32768.0) > 0.5f)
	{
		twp->value.l = (long)texlist_spinball0;
	}
	else
	{
		twp->value.l = (long)texlist_spinball1;
	}
	twp->scl.x = 3.0f;
}

// FUNCTION: SADX 0x005aff20
void EffectSpinDisplay(struct task *tp)
{
	struct obj *local_30i;
	struct taskwk *local_2cg;
	struct taskwk *local_28;
	struct NJS_ARGB argb;
	struct NJS_POINT3 v;

	local_2cg = tp->twp;
	local_28 = playertwp[local_2cg->counter.b[0]];
	if (local_28 == 0)
	{
		return;
	}
	SaveConstantAttr();
	OnConstantAttr(0, (unsigned long)&vertex_al_hrp_reg_l[0x70]);
	argb.b = 0.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	argb.a = local_2cg->wtimer * -1.0f / 5.0f;
	___njSetConstantMaterial(&argb);
	___njSetTexture((struct NJS_TEXLIST *)local_2cg->value.l);
	njPushMatrix(0);
	FUN_0067d830(0, local_2cg->pos.x + local_28->pos.x, local_2cg->pos.y + local_28->pos.y, local_2cg->pos.z + local_28->pos.z);
	if (local_28->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_28->ang.z);
	}
	if (local_28->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_28->ang.x);
	}
	if (-local_28->ang.y != 0)
	{
		njRotateY(0, (unsigned short)-local_28->ang.y);
	}
	v.x = 0.0f;
	v.y = -1.0f;
	v.z = 0.0f;
	njTranslateV(0, &v);
	UNKNOWN_ROTATE_Z_MACRO(0, 0xe000);
	v.x = 0.7f;
	v.y = 1.1f;
	v.z = 0.8f;
	njScaleV(0, &v);
	late_z_ofs___ = 1000.0f;
	local_30i = ___SONIC_OBJECTS[0x38];
	late_DrawObject(local_30i, 4);
	late_z_ofs___ = 0.0f;
	njPopMatrix(1);
	ResetMaterial();
	LoadConstantAttr();
}

// FUNCTION: SADX 0x005b0120
void EffectSpinExecute(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (local_8->wtimer++ >= 5)
	{
		FreeTask(tp);
		tp->disp = 0;
		return;
	}
	EffectSpinDisplay(tp);
}

// FUNCTION: SADX 0x005b0180
void EffectSpinDSDisplay(struct task *tp)
{
	struct obj *local_20;
	struct taskwk *local_1c;
	struct NJS_ARGB argb;

	local_1c = tp->twp;
	SaveConstantAttr();
	OnConstantAttr(0, (unsigned long)&vertex_al_hrp_reg_l[0x70]);
	argb.b = 0.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	argb.a = local_1c->wtimer * -1.0f / 5.0f;
	___njSetConstantMaterial(&argb);
	___njSetTexture((struct NJS_TEXLIST *)local_1c->value.l);
	njPushMatrix(0);
	FUN_0067d830(0, local_1c->pos.x + local_1c->scl.x, local_1c->pos.y + local_1c->scl.y, local_1c->pos.z + local_1c->scl.z);
	if (local_1c->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_1c->ang.z);
	}
	if (local_1c->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_1c->ang.x);
	}
	if (-local_1c->ang.y != 0)
	{
		njRotateY(0, (unsigned short)-local_1c->ang.y);
	}
	late_z_ofs___ = 1000.0f;
	local_20 = ___SONIC_OBJECTS[0x38];
	late_DrawObject(local_20, 4);
	late_z_ofs___ = 0.0f;
	njPopMatrix(1);
	ResetMaterial();
	LoadConstantAttr();
}

// FUNCTION: SADX 0x005b0300
void EffectSpinDSExecute(struct task *tp)
{
	struct taskwk *local_cg;
	struct taskwk *local_8g;

	local_cg = tp->twp;
	local_8g = playertwp[local_cg->counter.b[0]];
	if (local_cg->wtimer++ >= 5 || local_8g == 0)
	{
		FreeTask(tp);
		tp->disp = 0;
		return;
	}
	EffectSpinDSDisplay(tp);
	local_cg->scl = local_8g->pos;
	local_cg->ang = local_8g->ang;
}

// FUNCTION: SADX 0x005b03b0
void EffectStartHomingDisplay(struct task *tp)
{
	struct obj *local_24;
	struct taskwk *local_20;
	struct taskwk *local_1c;
	struct NJS_ARGB argb;

	local_20 = tp->twp;
	local_1c = playertwp[local_20->counter.b[0]];
	SaveConstantAttr();
	OnConstantAttr(0, (unsigned long)&vertex_al_hrp_reg_l[0x70]);
	argb.b = 0.0f;
	argb.g = argb.b;
	argb.r = argb.g;
	argb.a = local_20->wtimer * -1.0f / 10.0f;
	___njSetConstantMaterial(&argb);
	___njSetTexture((struct NJS_TEXLIST *)local_20->value.l);
	njPushMatrix(0);
	FUN_0067d830(0, local_20->pos.x, local_20->pos.y, local_20->pos.z);
	FUN_0067d2d0(0, local_20->scl.x, local_20->scl.x, local_20->scl.x);
	late_z_ofs___ = 1000.0f;
	local_24 = ___SONIC_OBJECTS[0x38];
	late_DrawObject(local_24, 4);
	late_z_ofs___ = 0.0f;
	njPopMatrix(1);
	ResetMaterial();
	LoadConstantAttr();
}

// FUNCTION: SADX 0x005b04f0
void EffectStartHomingExecute(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (local_8->wtimer++ >= 0xa)
	{
		FreeTask(tp);
		tp->disp = 0;
		return;
	}
	EffectStartHomingDisplay(tp);
	local_8->scl.x -= 0.4f;
}

// FUNCTION: SADX 0x005b0560
void EffectDash(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (ObjectDashInit(local_8) == 1)
	{
		tp->exec = EffectDashExecute;
		tp->disp = EffectDashDisplay;
		tp->dest = EffectDashEnd;
	}
	else
	{
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x005b05b0
long ObjectDashInit(struct taskwk *twp)
{
	void *local_2cg;
	void *local_28;
	struct CCL_INFO *local_24;
	float *local_20;
	unsigned int local_1c;
	float *local_18;
	void *local_14;
	long local_10;
	struct taskwk *local_ci;
	struct obj *local_8g;

	local_8g = ___SONIC_OBJECTS[0x39];
	local_10 = local_8g->model->nbPoint;
	local_14 = MAlloc(0x34);
	if (local_14 != 0)
	{
		*(struct obj *)((char *)local_14) = *local_8g;
		twp->value.l = (long)local_14;
	}
	else
	{
		return 0;
	}
	local_28 = MAlloc(0x2c);
	*(int *)((char *)local_14 + 4) = (int)local_28;
	if (local_28 != 0)
	{
		*(struct NJS_MODEL *)(*(int *)((char *)local_14 + 4)) = *local_8g->model;
	}
	else
	{
		Free(local_14);
		return 0;
	}
	local_2cg = MAlloc(local_10 * 0xc);
	*(int *)*(int *)((char *)local_14 + 4) = (int)local_2cg;
	if (local_2cg != 0)
	{
		local_20 = (float *)*(int *)*(int *)((char *)local_14 + 4);
		local_18 = &local_8g->model->points->x;
		for (local_1c = 0; local_1c < local_10; local_1c++)
		{
			*local_20 = *local_18;
			local_20[1] = local_18[1];
			local_20[2] = local_18[2];
			local_20 += 3;
			local_18 += 3;
		}
	}
	else
	{
		Free((void *)*(int *)((char *)local_14 + 4));
		Free(local_14);
		return 0;
	}
	local_ci = playertwp[twp->counter.b[0]];
	if (local_ci != 0)
	{
		local_24 = local_ci->cwp->info;
		twp->pos = local_24->center;
	}
	return 1;
}

// FUNCTION: SADX 0x005b0740
void EffectDashDisplay(struct task *tp)
{
	struct obj *local_10;
	struct taskwk *local_ci;
	struct obj *local_8g;

	local_ci = tp->twp;
	local_8g = (struct obj *)local_ci->value.l;
	if ((local_ci->flag & 8) != 0)
	{
		___njSetTexture(&texlist[local_ci->wtimer + 0x13]);
	}
	else if (local_ci->wtimer > 0)
	{
		___njSetTexture((struct NJS_TEXLIST *)&texlist_spinball1[local_ci->wtimer].nbTexture);
	}
	else
	{
		___njSetTexture(texlist);
	}
	njPushMatrix(0);
	njTranslateV(0, &local_ci->pos);
	if (local_ci->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_ci->ang.y);
	}
	if (local_ci->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_ci->ang.z);
	}
	njScaleV(0, &local_ci->scl);
	late_z_ofs___ = 1000.0f;
	if (local_ci->wtimer == 1)
	{
		local_10 = ___SONIC_OBJECTS[0x39];
		late_DrawObject(local_10, 4);
	}
	else
	{
		late_DrawObject(local_8g, 4);
	}
	late_z_ofs___ = 0.0f;
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005b0870
void EffectDashExecute(struct task *tp)
{
	long local_68o;
	struct obj *local_64j;
	struct NJS_POINT3 local_60r;
	int local_54;
	unsigned int local_50;
	struct NJS_POINT3 local_4cq;
	struct Angle3 local_40;
	struct taskwk *local_34m;
	void *local_30g;
	struct NJS_POINT3 local_2c;
	struct NJS_POINT3 local_20r;
	struct taskwk *local_10;
	struct taskwk *local_ci;
	void *local_8g;

	local_ci = tp->twp;
	local_8g = (void *)local_ci->value.l;
	if (local_ci->wtimer++ >= 0x14)
	{
		FreeTask(tp);
		tp->disp = 0;
		return;
	}
	else if ((local_ci->flag & 8) != 0 && local_ci->wtimer >= 0x13)
	{
		FreeTask(tp);
		return;
	}
	else if (local_ci->wtimer == 1)
	{
		local_10 = playertwp[local_ci->counter.b[0]];
		if (local_10 != 0)
		{
			local_2c.z = 0.0f;
			local_2c.x = local_2c.z;
			local_2c.y = GetPlayerWorkPointer(local_ci->counter.b[0])->p.center_height;
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			if (local_10->ang.z != 0)
			{
				njRotateZ(0, (unsigned short)local_10->ang.z);
			}
			if (local_10->ang.x != 0)
			{
				njRotateX(0, (unsigned short)local_10->ang.x);
			}
			if (-local_10->ang.y != 0)
			{
				njRotateY(0, (unsigned short)-local_10->ang.y);
			}
			njCalcVector(0, &local_2c, &local_20r);
			njPopMatrix(1);
			njAddVector(&local_20r, &local_10->pos);
			local_2c = local_ci->pos;
			local_ci->pos = local_20r;
			njSubVector(&local_2c, &local_20r);
			FUN_005b0d80(&local_2c, (int *)&local_ci->ang.x);
			local_ci->scl.x = njScalor(&local_2c) / 8.0f;
			if (local_ci->scl.x >= 5.0f)
			{
				FreeTask(tp);
				return;
			}
			local_ci->scl.y = 1.0f;
			local_ci->scl.z = 1.0f;
			local_30g = (void *)playermwp[local_ci->counter.b[0]]->work.l;
			if (((*(signed char *)((char *)local_30g + 0x7c) & 4) != 0 && (*(signed char *)((char *)local_30g + 0x7c) & 2) == 0) || (*(signed char *)((char *)local_30g + 0x7c) & 4) == 0)
			{
				local_ci->flag |= 8;
			}
		}
	}
	else if (local_ci->wtimer == 2)
	{
		local_34m = playertwp[local_ci->counter.b[0]];
		if (local_34m != 0)
		{
			local_64j = ___SONIC_OBJECTS[0x39];
			local_54 = *(int *)*(int *)((char *)local_8g + 4);
			local_68o = local_64j->model->nbPoint;
			local_60r.z = 0.0f;
			local_60r.x = local_60r.z;
			local_60r.y = GetPlayerWorkPointer(local_ci->counter.b[0])->p.center_height;
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			if (local_34m->ang.z != 0)
			{
				njRotateZ(0, (unsigned short)local_34m->ang.z);
			}
			if (local_34m->ang.x != 0)
			{
				njRotateX(0, (unsigned short)local_34m->ang.x);
			}
			if (-local_34m->ang.y != 0)
			{
				njRotateY(0, (unsigned short)-local_34m->ang.y);
			}
			njCalcVector(0, &local_60r, &local_4cq);
			njPopMatrix(1);
			njAddVector(&local_4cq, &local_34m->pos);
			local_60r = local_ci->pos;
			njSubVector(&local_60r, &local_4cq);
			if (njScalor(&local_60r) != 0.0f)
			{
				FUN_005b0d80(&local_60r, (int *)&local_40.x);
				njUnitMatrix(&DAT_05edbe08);
				if (local_40.y != 0)
				{
					njRotateY(&DAT_05edbe08, (unsigned short)local_40.y);
				}
				if (local_40.z != 0)
				{
					njRotateZ(&DAT_05edbe08, (unsigned short)local_40.z);
				}
				njScaleV(&DAT_05edbe08, &local_ci->scl);
				if (local_ci->ang.y == 0 && local_ci->ang.z == 0)
				{
					njPushMatrix(&DAT_05edbe08);
				}
				else
				{
					njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
					if (local_ci->ang.y != 0)
					{
						njRotateY(0, (unsigned short)local_ci->ang.y);
					}
					if (local_ci->ang.z != 0)
					{
						njRotateZ(0, (unsigned short)local_ci->ang.z);
					}
					njScaleV(0, &local_ci->scl);
					njInvertMatrix(0);
					njMultiMatrix(0, &DAT_05edbe08);
				}
				local_54 += 0xc;
				for (local_50 = 0; local_50 < local_68o; local_50 += 2)
				{
					local_60r = *(struct NJS_POINT3 *)(local_54);
					njCalcPoint(0, &local_60r, (struct NJS_POINT3 *)local_54);
					local_54 += 0x18;
				}
				njPopMatrix(1);
			}
		}
	}
	EffectDashDisplay(tp);
}

// FUNCTION: SADX 0x005b0d80
void FUN_005b0d80(struct NJS_POINT3 *param_1, int *param_2)
{
	float local_8;

	local_8 = njScalor(param_1);
	if (local_8 == 0.0f)
	{
		return;
	}
	param_2[1] = atan2(-param_1->z, param_1->x) * 65536.0 / 6.283184;
	param_2[2] = asin(param_1->y / local_8) * 65536.0 / 6.283184;
	*param_2 = 0;
}

// FUNCTION: SADX 0x005b0e20
void EffectDashEnd(struct task *tp)
{
	struct taskwk *local_cg;
	void *local_8g;

	local_cg = tp->twp;
	local_8g = (void *)local_cg->value.l;
	if (*(int *)*(int *)((char *)local_8g + 4) != 0)
	{
		Free((void *)*(int *)*(int *)((char *)local_8g + 4));
	}
	if (*(int *)((char *)local_8g + 4) != 0)
	{
		Free((void *)*(int *)((char *)local_8g + 4));
	}
	if (local_8g != 0)
	{
		Free(local_8g);
	}
}

// FUNCTION: SADX 0x005b0e90
void SonicChargeBodyDisplay(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_30i;
	int local_2cg;
	struct NJS_ACTION act;
	struct NJS_ARGB argb;
	float local_ci;
	float local_8g;

	if (loop_count != 0)
	{
		return;
	}
	act.object = ___SONIC_OBJECTS[0x36];
	local_2cg = pwp->mj.reqaction;
	if (pwp->mj.mtnmode == 2)
	{
		local_2cg = pwp->mj.action;
	}
	if (pwp->mj.mtnmode != 2)
	{
		act.motion = pwp->mj.plactptr[local_2cg].actptr->motion;
	}
	else
	{
		act.motion = pwp->mj.actwkptr->motion;
	}
	local_ci = GameTimer & 0x7f;
	if (local_ci >= 64.0f)
	{
		local_ci = 128.0f - local_ci;
	}
	local_ci /= 64.0f;
	njPushMatrixEx();
	njControl3D(0x1c);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	argb.r = 0.0f;
	argb.g = 0.2f - local_ci * 0.1f;
	argb.b = 0.7f - local_ci * 0.1f;
	argb.a = 0.8f;
	___njSetConstantMaterial(&argb);
	late_ActionMesh(&act, pwp->mj.nframe, 0);
	local_30i = 1.05f;
	local_8g = local_30i;
	local_ci = local_8g;
	FUN_0067d2d0(0, local_ci, local_8g, local_30i);
	late_ActionMesh(&act, pwp->mj.nframe, 0);
	local_30i = 1.05f;
	local_8g = local_30i;
	local_ci = local_8g;
	FUN_0067d2d0(0, local_ci, local_8g, local_30i);
	late_ActionMesh(&act, pwp->mj.nframe, 0);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	njPopMatrixEx();
}

// FUNCTION: SADX 0x005b10a0
void EffectRibbon(struct task *tp)
{
	struct NJS_POINT3 local_30i;
	union NJS_COLOR *local_20;
	struct NJS_POINT3 *local_1c;
	union NJS_COLOR *local_18;
	struct NJS_POINT3 *local_14;
	struct NJS_POINT3COL *local_10;
	long local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if ((tp->mwp = (struct motionwk *)MAlloc(0x10)) != 0)
	{
		local_10 = (struct NJS_POINT3COL *)tp->mwp;
		local_ci = local_8g->counter.l;
		local_1c = (struct NJS_POINT3 *)MAlloc(local_ci * 0xc);
		if (local_1c == 0)
		{
			FreeTask(tp);
			return;
		}
		local_20 = (union NJS_COLOR *)MAlloc(local_ci * 4);
		if (local_20 == 0)
		{
			Free(local_1c);
			FreeTask(tp);
			return;
		}
		local_18 = (union NJS_COLOR *)MAlloc(local_ci * 4);
		if (local_18 == 0)
		{
			Free(local_20);
			Free(local_1c);
			FreeTask(tp);
			return;
		}
		local_10->p = local_1c;
		local_10->col = local_20;
		local_10->tex = local_18;
		local_10->num = 1;
		local_1c->x = local_8g->pos.x;
		local_1c->y = local_8g->pos.y;
		local_1c->z = local_8g->pos.z;
		local_20->color = local_8g->timer.l;
		local_18->tex.u = 0;
		local_18->tex.v = 0;
		local_14 = (struct NJS_POINT3 *)local_8g->value.l;
		local_8g->scl = *local_14;
		local_30i.x = local_8g->scl.x - local_8g->pos.x;
		local_30i.y = local_8g->scl.y - local_8g->pos.y;
		local_30i.z = local_8g->scl.z - local_8g->pos.z;
		local_8g->ang.x = (long)(atan2(local_30i.y, njSqrt(local_30i.x * local_30i.x + local_30i.z * local_30i.z)) * 65536.0 / 6.283184);
		local_8g->ang.y = (long)(atan2(local_30i.x, local_30i.z) * 65536.0 / 6.283184);
		EffectExtendRibbon(local_8g, local_10, 2);
		tp->exec = EffectExecuteRibbon;
		tp->disp = EffectDrawRibbon;
		tp->dest = EffectDestructRibbon;
		if (local_10->num < 3 || local_10->num >= local_8g->counter.l)
		{
			FreeTask(tp);
			tp->disp = 0;
			return;
		}
		EffectDrawRibbon(tp);
	}
	else
	{
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x005b1340
void EffectDrawRibbon(struct task *tp)
{
	struct taskwk *local_cg;
	struct motionwk *local_8g;

	local_cg = tp->twp;
	local_8g = tp->mwp;
	if ((unsigned int)*(int *)((char *)local_8g + 0xc) < 3)
	{
		return;
	}
	if (loop_count != 0)
	{
		return;
	}
	if (texlist_ribbon[tp->twp->btimer].textures->texaddr == 0)
	{
		return;
	}
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	___njSetTexture(&texlist_ribbon[tp->twp->btimer]);
	___njSetTextureNum(0);
	late_z_ofs___ = 1000.0f;
	late_DrawTriangle3D((struct NJS_POINT3COL *)local_8g, *(int *)((char *)local_8g + 0xc) - 2, 0x80000062, 4);
	late_z_ofs___ = 0.0f;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x005b1420
void EffectExtendRibbon(struct taskwk *twp, struct NJS_POINT3COL *ppc, long add)
{
	int local_4cg;
	struct NJS_POINT3 local_48z;
	unsigned long local_3cq;
	long local_38g;
	float local_34l;
	union NJS_COLOR *local_30j;
	float local_2cg;
	struct NJS_POINT3 *local_28;
	union NJS_COLOR *local_24;
	struct Angle3 local_20;
	struct NJS_POINT3 local_14;

	local_28 = ppc->p;
	local_30j = ppc->col;
	local_24 = ppc->tex;
	local_20.z = ppc->num;
	local_3cq = twp->counter.l;
	if (local_20.z == local_3cq)
	{
		return;
	}
	if ((local_20.z & 1) != 0)
	{
		local_34l = 0.4f;
	}
	else
	{
		local_34l = -0.4f;
	}
	for (local_20.x = 0; local_20.x < add; local_20.x++)
	{
		local_14.x = twp->scl.x - twp->pos.x;
		local_14.y = twp->scl.y - twp->pos.y;
		local_14.z = twp->scl.z - twp->pos.z;
		local_2cg = njScalor(&local_14) / (float)(add - local_20.x);
		if (local_2cg <= 0.05f)
		{
			return;
		}
		local_20.y = -((int)(asin((local_14.y / local_2cg)) * 65536.0 / 6.283184));
		local_38g = (long)(atan2(local_14.x, local_14.z) * 65536.0 / 6.283184);
		twp->ang.x = local_20.y;
		twp->ang.y = local_38g;
		twp->ang.z += 0x180;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if (twp->ang.y != 0)
		{
			njRotateY(0, (unsigned short)twp->ang.y);
		}
		if (twp->ang.x != 0)
		{
			njRotateX(0, (unsigned short)twp->ang.x);
		}
		if (twp->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)twp->ang.z);
		}
		local_14.x = 0.0f;
		local_14.y = 0.0f;
		local_14.z = local_2cg;
		njCalcPoint(0, &local_14, &local_48z);
		twp->pos.x += local_48z.x;
		twp->pos.y += local_48z.y;
		twp->pos.z += local_48z.z;
		local_14.x = local_34l;
		local_14.y = 0.0f;
		local_14.z = local_2cg;
		njCalcPoint(0, &local_14, &local_48z);
		local_48z.x += twp->pos.x;
		local_48z.y += twp->pos.y;
		local_48z.z += twp->pos.z;
		local_28[local_20.z].x = local_48z.x;
		local_28[local_20.z].y = local_48z.y;
		local_28[local_20.z].z = local_48z.z;
		local_34l = -local_34l;
		njPopMatrix(1);
		local_30j[local_20.z].color = twp->timer.l;
		if (local_20.z == 1)
		{
			local_24[local_20.z].tex.u = 0;
			local_24[local_20.z].tex.v = 0xff;
		}
		else if (local_20.z == local_3cq - 1)
		{
			local_24[local_20.z].tex.u = 0xff;
			local_24[local_20.z].tex.v = 0xff;
		}
		else if (local_20.z == local_3cq - 2)
		{
			local_24[local_20.z].tex.u = 0xff;
			local_24[local_20.z].tex.v = 0;
		}
		else
		{
			local_4cg = local_20.z % 4;
			if (local_4cg == 2)
			{
				local_24[local_20.z].tex.u = 0x70;
				local_24[local_20.z].tex.v = 0;
			}
			else if (local_4cg == 3)
			{
				local_24[local_20.z].tex.u = 0x70;
				local_24[local_20.z].tex.v = 0xff;
			}
			else if (local_4cg == 0)
			{
				local_24[local_20.z].tex.u = 0x90;
				local_24[local_20.z].tex.v = 0;
			}
			else
			{
				local_24[local_20.z].tex.u = 0x90;
				local_24[local_20.z].tex.v = 0xff;
			}
		}
		local_20.z++;
		ppc->num = local_20.z;
		if (local_20.z >= (int)local_3cq)
		{
			return;
		}
	}
}

// FUNCTION: SADX 0x005b1820
void EffectDestructRibbon(struct task *tp)
{
	struct motionwk *local_8 = tp->mwp;
	if (local_8->work.ptr)
	{
		Free(local_8->work.ptr);
		local_8->work.ptr = NULL;
	}
	if (*(int *)((char *)local_8 + 4))
	{
		Free(*(void **)((char *)local_8 + 4));
		*(void **)((char *)local_8 + 4) = NULL;
	}
	if (*(int *)((char *)local_8 + 8))
	{
		Free(*(void **)((char *)local_8 + 8));
		*(void **)((char *)local_8 + 4) = NULL;
	}
}

// FUNCTION: SADX 0x005b18a0
void EffectExecuteRibbon(struct task *tp)
{
	struct taskwk *local_14;
	void *local_10;
	struct motionwk *local_ci;
	int local_8g;

	local_14 = tp->twp;
	local_ci = tp->mwp;
	local_10 = (void *)local_14->value.l;
	local_14->scl = *(struct NJS_POINT3 *)((char *)local_10);
	local_8g = *(int *)((char *)local_ci + 0xc);
	EffectExtendRibbon(local_14, (struct NJS_POINT3COL *)local_ci, 1);
	EffectDrawRibbon(tp);
	if (*(int *)((char *)local_ci + 0xc) == local_8g || *(int *)((char *)local_ci + 0xc) >= local_14->counter.l)
	{
		tp->exec = EffectFadeRibbon;
	}
}

// FUNCTION: SADX 0x005b1930
void EffectFadeRibbon(struct task *tp)
{
	struct taskwk *local_18;
	int local_14;
	char *local_10;
	int local_ci;
	struct motionwk *local_8g;

	local_18 = tp->twp;
	local_8g = tp->mwp;
	local_10 = (char *)*(int *)((char *)local_8g + 4);
	EffectDrawRibbon(tp);
	local_14 = 0;
	for (local_ci = *(int *)((char *)local_8g + 0xc); local_ci > 0; local_ci--)
	{
		if ((unsigned char)local_10[3] > 8)
		{
			local_14 = 1;
			local_10[3] = (unsigned char)local_10[3] - 5;
		}
		local_10 += 4;
	}
	if (local_14 == 0)
	{
		FreeTask(tp);
		tp->disp = 0;
	}
}

// FUNCTION: SADX 0x005b19d0
void CreateEffectSpinRibbon(struct taskwk *twp, long count)
{
	struct taskwk *local_2cg;
	float local_28;
	float local_24;
	float local_20;
	float *local_1c;
	struct taskwk *local_18;
	struct task *local_14;
	struct playerwk *local_10;
	struct task *local_ci;
	int local_8g;

	local_10 = GetPlayerWorkPointer(twp->counter.b[0]);
	if (local_10 != 0 && (local_10->equipment & 1) != 0)
	{
		local_8g = 1;
	}
	else
	{
		local_8g = 0;
	}
	local_ci = CreateElementalTask(2, 2, EffectSpinRibbon);
	if (local_ci != 0)
	{
		local_18 = local_ci->twp;
		local_1c = &twp->cwp->info->center.x;
		local_ci->twp->counter.b[0] = twp->counter.b[0];
		local_18->scl = *(struct NJS_POINT3 *)local_1c;
		local_24 = (float)(rand() / 32768.0) * 15.0f + 25.0f;
		local_20 = (int)((float)(rand() / 32768.0) * 12288.0f) - 0x800;
		local_28 = (int)((float)(rand() / 32768.0) * 65536.0);
		local_18->pos.x = njSin((long)local_28) * local_24 * njCos((long)local_20) + *local_1c;
		local_18->pos.z = njCos((long)local_28) * local_24 * njCos((long)local_20) + local_1c[2];
		local_18->pos.y = njSin((long)local_20) * local_24 + local_1c[1];
		local_18->ang.y = 0x8000 - twp->ang.y;
		local_18->timer.l = count + 1;
		local_18->btimer = (signed char)local_8g;
	}
	else
	{
		return;
	}
	local_14 = CreateElementalTask(2, 3, EffectRibbon);
	if (local_14 != 0)
	{
		local_2cg = local_14->twp;
		local_2cg->value.l = (long)&local_ci->twp->pos;
		local_2cg->counter.l = count;
		local_2cg->timer.l = -1;
		local_2cg->pos = local_ci->twp->pos;
		local_2cg->btimer = (signed char)local_8g;
	}
	else
	{
		FreeTask(local_ci);
		return;
	}
	CCL_Init(local_ci, colli_info, 1, 1);
	local_ci->disp = EffectSpinRibbonDisplay;
}

// FUNCTION: SADX 0x005b1c50
void EffectSpinRibbonDisplay(struct task *tp)
{
	struct taskwk *local_cg;
	float local_8g;

	local_cg = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 10);
	njPushMatrix(0);
	njTranslateV(0, &local_cg->pos);
	local_8g = (float)local_cg->timer.l / 32.0;
	if (camera_twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)camera_twp->ang.y);
	}
	if (camera_twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)camera_twp->ang.x);
	}
	FUN_0067d2d0(0, local_8g, local_8g, local_8g);
	___njFogDisable();
	late_z_ofs___ = 1000.0f;
	late_DrawSprite3D(&sprite_hitodama[local_cg->btimer], 0, 0x20, 4);
	late_z_ofs___ = 0.0f;
	___njFogEnable();
	njPopMatrix(1);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x005b1d80
void EffectSpinRibbon(struct task *tp)
{
	long local_34l;
	float local_30j;
	struct taskwk *local_2cg;
	int local_28;
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (local_8g->timer.l-- > 0)
	{
		local_2cg = playertwp[local_8g->counter.b[0]];
		if (local_2cg != 0)
		{
			local_8g->scl = local_2cg->cwp->info->center;
		}
		local_24.x = local_8g->scl.x - local_8g->pos.x;
		local_24.y = local_8g->scl.y - local_8g->pos.y;
		local_24.z = local_8g->scl.z - local_8g->pos.z;
		local_30j = njScalor(&local_24);
		if (local_30j == 0.0f)
		{
			return;
		}
		local_28 = -((int)(asin((local_24.y / local_30j)) * 65536.0 / 6.283184));
		local_34l = (long)(atan2(local_24.x, local_24.z) * 65536.0 / 6.283184);
		local_8g->ang.x = AdjustAngle(local_8g->ang.x, local_28, 0x400);
		local_8g->ang.y = AdjustAngle(local_8g->ang.y, local_34l, 0x700);
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if (local_8g->ang.y != 0)
		{
			njRotateY(0, (unsigned short)local_8g->ang.y);
		}
		if (local_8g->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_8g->ang.x);
		}
		if (local_30j > 3.0f)
		{
			local_30j = 3.0f;
		}
		local_24.x = 0.0f;
		local_24.y = 0.0f;
		local_24.z = local_30j;
		njCalcPoint(0, &local_24, &local_18);
		local_8g->pos.x += local_18.x;
		local_8g->pos.y += local_18.y;
		local_8g->pos.z += local_18.z;
		njPopMatrix(1);
		EffectSpinRibbonDisplay(tp);
		EntryColliList(local_8g);
		return;
	}
	FreeTask(tp);
}

// FUNCTION: SADX 0x005b1fc0
void SetSonicIce(long pno)
{
	struct task *local_8;

	local_8 = CreateElementalTask(2, 3, SonicIce);
	if (local_8 != NULL)
	{
		local_8->twp->btimer = pno;
	}
}

// FUNCTION: SADX 0x005b1ff0
void SonicIce(struct task *tp)
{
	struct taskwk *local_cg;
	struct playerwk *local_8g;

	local_cg = tp->twp;
	local_8g = GetPlayerWorkPointer(local_cg->btimer);
	local_cg->wtimer = (short)local_8g->mj.reqaction;
	local_cg->scl.z = 1.0f;
	local_cg->scl.y = 1.0f;
	local_cg->scl.x = 1.0f;
	tp->disp = SonicIceDisplay;
	tp->exec = SonicIceExecute;
	tp->dest = (void (*)(struct task *))FUN_005b5aa0;
	local_cg->counter.l = *(int *)((char *)___SONIC_OBJECTS + 0x120);
	local_cg->value.ptr = &texlist_sonic_s_ice;
}

// FUNCTION: SADX 0x005b2080
void SonicIceDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	___njSetTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_8->ang.z);
	}
	if (local_8->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_8->ang.x);
	}
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8->ang.y);
	}
	njScaleV(0, (struct NJS_POINT3 *)((char *)local_8 + 0x2c));
	___dsDrawObject((struct obj *)((int)local_8->counter.l));
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005b2140
void SonicIceExecute(struct task *tp)
{
	struct taskwk *local_10;
	unsigned char local_9;
	struct playerwk *local_8g;

	local_10 = tp->twp;
	local_9 = local_10->btimer;
	local_8g = GetPlayerWorkPointer(local_9);
	if (local_8g->mj.reqaction != local_10->wtimer)
	{
		SetIcePieces(local_10);
		FreeTask(tp);
		return;
	}
	local_10->pos = playertwp[local_9]->cwp->info->center;
	SonicIceDisplay(tp);
}

// FUNCTION: SADX 0x005b21e0
void SetIcePieces(struct taskwk *twp)
{
	struct task *local_cg;
	int local_8g;

	for (local_8g = 0; local_8g < 0x10; local_8g++)
	{
		local_cg = CreateElementalTask(2, 6, SonicIcePiece);
		local_cg->twp->pos = twp->pos;
		local_cg->twp->ang.y = (long)((float)(rand() / 32768.0) * 65536.0);
		local_cg->twp->scl.y = (float)(rand() / 32768.0) * 2.0f;
		local_cg->twp->btimer = twp->btimer;
	}
}

// FUNCTION: SADX 0x005b22a0
void SonicIcePiece(struct task *tp)
{
	struct taskwk *local_10;
	struct playerwk *local_ci;
	float local_8g;

	local_10 = tp->twp;
	local_ci = GetPlayerWorkPointer(local_10->btimer);
	local_8g = (float)((float)(rand() / 32768.0));
	local_10->scl.x = local_8g + 0.5f;
	local_10->ang.x = (long)(local_8g * 65536.0);
	local_8g = (float)((float)(rand() / 32768.0));
	local_10->scl.z = local_8g + 0.5f;
	local_10->ang.z = (long)(local_8g * 65536.0);
	tp->disp = SonicIceDisplay;
	tp->exec = SonicIcePieceExecute;
	tp->dest = (void (*)( task *))FUN_005b5aa0;
	local_10->counter.l = (unsigned long)___SONIC_OBJECTS[0x49];
	local_10->value.l = (long)&texlist_sonic_s_ice;
}

// FUNCTION: SADX 0x005b2380
void SonicIcePieceExecute(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	local_8->pos.x = local_8->pos.x + njSin(local_8->ang.y) * 2.0f;
	local_8->pos.z = local_8->pos.z + njCos(local_8->ang.y) * 2.0f;
	local_8->pos.y = local_8->pos.y + local_8->scl.y;
	local_8->scl.y = local_8->scl.y - 0.1f;
	if (local_8->scl.y < -6.0f)
	{
		local_8->scl.y = -6.0f;
	}
	local_8->ang.x = local_8->ang.x + 0x100;
	SonicIceDisplay(tp);
}
