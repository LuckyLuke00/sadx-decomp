#include "decls.h"
#include <math.h>
extern struct NJS_SPRITE sprite_panjet;
extern float MtxBuff[4][16];
extern struct NJS_POINT3 PosTemp0;
extern struct NJS_POINT3 PosTemp1;
extern struct NJS_POINT3 VecTemp1;
extern void SetInputP(unsigned char pno, signed char mode);
extern void CharColliOn(struct taskwk *twp);
void GetRocketBarOfs(struct taskwk *twp, struct NJS_ACTION *anm, float fnum, struct NJS_POINT3 *vec_ans);
void GetAngleYZV(const struct NJS_POINT3 *vec, long *ang_y, long *ang_z);
extern struct NJS_POINT3 VecTemp0;
extern struct NJS_MODEL *DAT_05a86a68;
extern struct NJS_MODEL DAT_05a86ed4;
extern "C" int rand(void);
extern void ObjectRocketH_Fade(struct task *tp);
void FUN_005b8590(struct taskwk *param_1, struct motionwk *param_2);
void DrawRocket(struct task *tp);
void DstrRocket(struct task *tp);
extern const struct CCL_INFO rocket_colli_info[1];
extern struct taskwk *RocketTaskWorkBuff[];
extern int DAT_05a8abb0;
extern int DAT_05a8b074;

// FUNCTION: SADX 0x005b7530
void ObjectRocketBaseH(struct task *tp)
{
	void (*local_cg)( task *);
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (FUN_004c39c0(tp) != 0)
	{
		njPrintC(0x110013, "Target Position");
	}
	if (CheckRangeOut(tp) != 0)
	{
		local_8g->btimer |= 8;
		return;
	}
	switch (local_8g->mode)
	{
	case 0:
		InitRocketBase_H(tp);
		FUN_005b7e90(tp);
		break;
	case 1:
		if ((local_8g->btimer & 4) != 0)
		{
			FUN_005b7e90(tp);
		}
		break;
	case 2:
		if ((local_8g->value.f += 0.05f) >= (unsigned int)*(int *)((char *)*(int *)((char *)local_8g->counter.l + 4) + 4) - 1.0f)
		{
			FUN_005b82c0((int)tp);
		}
		break;
	case 3:
		if ((local_8g->btimer & 4) != 0)
		{
			FUN_005b8300((int)tp);
		}
		break;
	case 4:
		if ((local_8g->value.f -= 0.05f) < 0.0f)
		{
			FUN_005b7e90(tp);
		}
	}
	FUN_005b76c0(local_8g, (struct obj *)local_8g->timer.l);
	local_cg = tp->disp;
	local_cg(tp);
}

// FUNCTION: SADX 0x005b76c0
void FUN_005b76c0(struct taskwk *param_1, struct obj *param_2)
{
	if ((param_1->btimer & 2) != 0)
	{
		return;
	}
	if (CheckCollisionP(&param_1->pos, param_2->model->r + 20.0) != 0)
	{
		param_1->flag = param_1->flag | 0x100;
	}
	else
	{
		param_1->flag = param_1->flag & ~0x100;
	}
}

// FUNCTION: SADX 0x005b7730
void ObjectRocketBaseHS(struct task *tp)
{
	void (*local_cg)( task *);
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (FUN_004c39c0(tp) != 0)
	{
		njPrintC(0x110010, "<- ID Number");
		njPrintC(0x110013, "Target Position");
	}
	if (CheckRangeOut(tp) != 0)
	{
		local_8g->btimer |= 8;
		return;
	}
	switch (local_8g->mode)
	{
	case 0:
		InitRocketBase_H(tp);
		break;
	case 1:
		if (GetSwitchOnOff((unsigned char)local_8g->smode) != 0)
		{
			FUN_005b7e90(tp);
		}
		break;
	case 2:
		if ((local_8g->value.f += 0.05f) >= (unsigned int)*(int *)((char *)*(int *)((char *)local_8g->counter.l + 4) + 4) - 1.0f)
		{
			FUN_005b82c0((int)tp);
		}
		break;
	case 3:
		if ((local_8g->btimer & 4) != 0)
		{
			FUN_005b8300((int)tp);
		}
		break;
	case 4:
		if ((local_8g->value.f -= 0.05f) < 0.0f)
		{
			SetSwitchOnOff((unsigned char)local_8g->smode, 0);
			FUN_005b8350((int)tp);
		}
	}
	FUN_005b76c0(local_8g, (struct obj *)local_8g->timer.l);
	local_cg = tp->disp;
	local_cg(tp);
}

// FUNCTION: SADX 0x005b78e0
void ObjectRocketBaseV(struct task *tp)
{
	void (*local_cg)( task *);
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (FUN_004c39c0(tp) != 0)
	{
		njPrintC(0x110013, "Target Position");
	}
	if (CheckRangeOut(tp) != 0)
	{
		local_8g->btimer |= 8;
		return;
	}
	switch (local_8g->mode)
	{
	case 0:
		InitRocketBase_V(tp);
		FUN_005b80a0(tp);
		break;
	case 1:
		if ((local_8g->btimer & 4) != 0)
		{
			FUN_005b80a0(tp);
		}
		break;
	case 2:
		if ((local_8g->value.f += 0.05f) >= (unsigned int)*(int *)((char *)*(int *)((char *)local_8g->counter.l + 4) + 4) - 1.0f)
		{
			FUN_005b82c0((int)tp);
		}
		break;
	case 3:
		if ((local_8g->btimer & 4) != 0)
		{
			FUN_005b8300((int)tp);
		}
		break;
	case 4:
		if ((local_8g->value.f -= 0.05f) < 0.0f)
		{
			FUN_005b80a0(tp);
		}
	}
	FUN_005b76c0(local_8g, (struct obj *)local_8g->timer.l);
	local_cg = tp->disp;
	local_cg(tp);
}

// FUNCTION: SADX 0x005b7a70
void ObjectRocketBaseVS(struct task *tp)
{
	void (*local_cg)( task *);
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (FUN_004c39c0(tp) != 0)
	{
		njPrintC(0x110010, "<- ID Number");
		njPrintC(0x110013, "Target Position");
	}
	if (CheckRangeOut(tp) != 0)
	{
		local_8g->btimer |= 8;
		return;
	}
	switch (local_8g->mode)
	{
	case 0:
		InitRocketBase_V(tp);
		break;
	case 1:
		if (GetSwitchOnOff((unsigned char)local_8g->smode) != 0)
		{
			FUN_005b80a0(tp);
		}
		break;
	case 2:
		if ((local_8g->value.f += 0.05f) >= (unsigned int)*(int *)((char *)*(int *)((char *)local_8g->counter.l + 4) + 4) - 1.0f)
		{
			FUN_005b82c0((int)tp);
		}
		break;
	case 3:
		if ((local_8g->btimer & 4) != 0)
		{
			FUN_005b8300((int)tp);
		}
		break;
	case 4:
		if ((local_8g->value.f -= 0.05f) < 0.0f)
		{
			SetSwitchOnOff((unsigned char)local_8g->smode, 0);
			FUN_005b8350((int)tp);
		}
	}
	FUN_005b76c0(local_8g, (struct obj *)local_8g->timer.l);
	local_cg = tp->disp;
	local_cg(tp);
}

// FUNCTION: SADX 0x005b7c20
void ClrRocketTaskWorkBuff()
{
	struct taskwk **local_cg;
	int local_8g;
	local_cg = RocketTaskWorkBuff;
	for (local_8g = 0; local_8g < 10; local_8g++)
	{
		*local_cg = 0;
		local_cg++;
	}
}

// FUNCTION: SADX 0x005b7c60
void InitRocketBase_H(struct task *tp)
{
	struct taskwk *local_8g;
	struct anywk *local_10g;
	struct obj *local_cg;

	local_8g = tp->twp;
	local_10g = tp->awp;
	local_8g->counter.ptr = &DAT_05a86ed4;
	tp->disp = DrawRocketBase;
	tp->dest = DstrRocketBase;
	local_8g->mode = 1;
	local_8g->smode = local_8g->ang.x & 0xf;
	local_8g->ang.x = 0;
	VecTemp0.x = local_8g->scl.x - local_8g->pos.x;
	VecTemp0.y = local_8g->scl.y - local_8g->pos.y;
	VecTemp0.z = local_8g->scl.z - local_8g->pos.z;
	GetAngleYZV((const struct NJS_POINT3 *)&VecTemp0.x, &local_8g->ang.y, (long *)&local_10g->work.ul[1]);
	local_10g->work.f[0] = VecTemp0.x * VecTemp0.x + VecTemp0.z * VecTemp0.z;
	local_cg = EntryMobileLandCollsion(tp, DAT_05a86a68);
	if (local_cg != 0)
	{
		local_8g->timer.l = (long)local_cg;
		SetMobileLandCollsionData(local_8g, local_cg);
	}
}

// FUNCTION: SADX 0x005b7d60
void GetAngleYZV(const struct NJS_POINT3 *vec, long *ang_y, long *ang_z)
{
	*ang_y = -(long)(atan2((double)vec->z, (double)vec->x) * 65536.0 / 6.283184);
	*ang_z = (long)(atan2((double)vec->y, (double)njSqrt(vec->z * vec->z + vec->x * vec->x)) * 65536.0 / 6.283184);
}

// FUNCTION: SADX 0x005b7e00
void InitRocketBase_V(struct task *tp)
{
	struct taskwk *local_8g;
	struct obj *local_cg;

	local_8g = tp->twp;
	local_8g->counter.ptr = &DAT_05a86ed4;
	tp->disp = DrawRocketBase;
	tp->dest = DstrRocketBase;
	local_8g->mode = 1;
	local_8g->smode = local_8g->ang.x & 0xf;
	local_8g->ang.x = 0;
	local_cg = EntryMobileLandCollsion(tp, DAT_05a86a68);
	if (local_cg != 0)
	{
		local_8g->timer.l = (long)local_cg;
		SetMobileLandCollsionData(local_8g, local_cg);
	}
}

// FUNCTION: SADX 0x005b7e90
void FUN_005b7e90(struct task *param_1)
{
	struct motionwk *local_1c;
	float local_18;
	struct taskwk *local_14;
	struct anywk *local_10;
	struct taskwk *local_ci;
	struct task *local_8g;

	local_ci = param_1->twp;
	local_10 = param_1->awp;
	local_ci->mode = 2;
	local_ci->value.f = 0.0f;
	local_ci->btimer &= ~4;
	if (FUN_004c39c0(param_1) == 0)
	{
		local_8g = CreateElementalTask(0xf, 3, ObjectRocket_Wait);
		if (local_8g != 0)
		{
			local_14 = local_8g->twp;
			local_1c = local_8g->mwp;
			local_ci->mode = 2;
			local_8g->ptp = param_1;
			local_14->counter.l = (unsigned long)&DAT_05a8abb0;
			local_14->pos.x = local_ci->pos.x;
			local_14->pos.y = local_ci->pos.y;
			local_14->pos.z = local_ci->pos.z;
			local_14->scl.x = local_ci->scl.x;
			local_14->scl.y = local_ci->scl.y;
			local_14->scl.z = local_ci->scl.z;
			local_14->ang.y = local_ci->ang.y;
			local_14->ang.z = local_10->work.ul[1];
			local_1c->work.l = (long)local_ci;
			local_1c->weight = (unsigned int)*(int *)((char *)*(int *)((char *)local_ci->counter.l + 4) + 4) / 0.05f;
			local_1c->rad = local_10->work.f[0];
			GetRocketBarOfs(local_14, (struct NJS_ACTION *)local_14->counter.l, local_14->timer.f, &VecTemp0);
			local_18 = 8.0f - VecTemp0.y;
			local_1c->spd.y = local_18 / local_1c->weight;
			FUN_005b8040(local_14);
			dsPlay_oneshot_v(0x2e8, 0, 0, 0, local_ci->pos.x, local_ci->pos.y, local_ci->pos.z);
		}
	}
}

// FUNCTION: SADX 0x005b8040
int FUN_005b8040(struct taskwk *param_1)
{
	struct taskwk **local_cg;
	int local_8g;

	local_cg = RocketTaskWorkBuff;
	for (local_8g = 0; local_8g < 10; local_8g++)
	{
		if (*local_cg == 0)
		{
			*local_cg = param_1;
			param_1->smode = local_8g;
			return 1;
		}
		local_cg++;
	}
	return 0;
}

// FUNCTION: SADX 0x005b80a0
void FUN_005b80a0(struct task *param_1)
{
	struct motionwk *local_18;
	float local_14;
	struct taskwk *local_10;
	struct taskwk *local_ci;
	struct task *local_8g;

	local_ci = param_1->twp;
	local_ci->mode = 2;
	local_ci->value.f = 0.0f;
	local_ci->btimer &= ~4;
	if (FUN_004c39c0(param_1) == 0)
	{
		local_8g = CreateElementalTask(0xf, 3, ObjectRocket_Wait);
		if (local_8g != 0)
		{
			local_10 = local_8g->twp;
			local_18 = local_8g->mwp;
			local_ci->mode = 2;
			local_8g->ptp = param_1;
			local_10->btimer |= 0x10;
			local_10->counter.l = (unsigned long)&DAT_05a8b074;
			local_10->timer.f = 2.0f;
			VecTemp0.x = 4.0f;
			VecTemp0.y = 0.0f;
			VecTemp0.z = 0.0f;
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			if (local_ci->ang.y != 0)
			{
				njRotateY(0, (unsigned short)local_ci->ang.y);
			}
			njCalcVector(0, &VecTemp0, &VecTemp1);
			njPopMatrix(1);
			local_10->pos.x = local_ci->pos.x + VecTemp1.x;
			local_10->pos.y = local_ci->pos.y;
			local_10->pos.z = local_ci->pos.z + VecTemp1.z;
			local_10->scl.x = local_ci->scl.x;
			local_10->scl.y = local_ci->scl.y;
			local_10->scl.z = local_ci->scl.z;
			local_10->ang.y = local_ci->ang.y + 0x8000;
			local_10->ang.z = 0x4000;
			local_18->work.l = (long)local_ci;
			local_18->weight = (unsigned int)*(int *)((char *)*(int *)((char *)local_ci->counter.l + 4) + 4) / 0.05f;
			GetRocketBarOfs(local_10, (struct NJS_ACTION *)local_10->counter.l, local_10->timer.f, &VecTemp0);
			local_14 = 8.0f - VecTemp0.y;
			local_18->spd.y = local_14 / local_18->weight;
			dsPlay_oneshot_v(0x2e8, 0, 0, 0, local_ci->pos.x, local_ci->pos.y, local_ci->pos.z);
		}
	}
}

// FUNCTION: SADX 0x005b82c0
void FUN_005b82c0(int param_1)
{
	struct taskwk *local_8;

	local_8 = *(struct taskwk **)((char *)param_1 + 0x20);
	local_8->mode = 3;
	local_8->value.f = ((struct NJS_ACTION *)local_8->counter.ptr)->motion->nbFrame - 1.0;
}

// FUNCTION: SADX 0x005b8300
void FUN_005b8300(int param_1)
{
	struct taskwk *local_8;

	local_8 = *(struct taskwk **)((char *)param_1 + 0x20);
	local_8->mode = 4;
	local_8->value.f = ((struct NJS_ACTION *)local_8->counter.ptr)->motion->nbFrame - 1.0;
	local_8->btimer &= ~4;
}

// FUNCTION: SADX 0x005b8350
void FUN_005b8350(int param_1)
{
	int *local_8;

	local_8 = *(int **)((char *)param_1 + 0x20);
	*(char *)local_8 = 1;
	*(float *)(local_8 + 4) = 0.0f;
}

// FUNCTION: SADX 0x005b8370
void DrawRocketBase(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (dsCheckViewV(&local_8->pos, 30.0f) == 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8->ang.y);
	}
	FUN_004a88c0((struct NJS_ACTION *)local_8->counter.l, (local_8->value.f));
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005b8410
void DstrRocketBase(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	WithdrawCollisionEntry(tp, (struct obj *)local_8->timer.ptr);
	ReleaseMobileLandObject((struct obj *)local_8->timer.ptr);
}

// FUNCTION: SADX 0x005b8450
void ObjectRocket_Wait(struct task *tp)
{
	void (*local_18)( task *);
	struct taskwk *local_14;
	struct taskwk *local_10;
	struct motionwk *local_ci;
	struct task *local_8g;

	local_14 = tp->twp;
	local_ci = tp->mwp;
	local_8g = tp->ptp;
	local_10 = local_8g->twp;
	if ((int)local_10 != local_ci->work.l || (local_10->btimer & 8) != 0)
	{
		FreeTask(tp);
		return;
	}
	switch (local_14->mode)
	{
	case 0:
		FUN_005b8520(tp);
		break;
	case 1:
		FUN_005b8590(local_14, local_ci);
		break;
	case 2:
		if (ChkPlayerCanHold(tp, 0) != 0)
		{
			break;
		}
		ChkPlayerCanHold(tp, 1);
	}
	EntryColliList(local_14);
	local_18 = tp->disp;
	local_18(tp);
}

// FUNCTION: SADX 0x005b8520
void FUN_005b8520(struct task *param_1)
{
	struct taskwk *local_8g = param_1->twp;
	struct forcewk *local_cg = param_1->fwp;

	local_8g->mode = 1;
	param_1->disp = DrawRocket;
	param_1->dest = DstrRocket;
	local_cg->pos_spd.x = local_8g->pos.x;
	local_cg->pos_spd.y = local_8g->pos.y;
	local_cg->pos_spd.z = local_8g->pos.z;
	CCL_Init(param_1, (struct CCL_INFO *)&rocket_colli_info, 1, 4);
}

// FUNCTION: SADX 0x005b8590
void FUN_005b8590(struct taskwk *param_1, struct motionwk *param_2)
{
	float local_8;

	local_8 = param_2->weight - 1.0f;
	param_2->weight = local_8;
	if (local_8 > 0.0f)
	{
		param_1->pos.y += param_2->spd.y;
	}
	else
	{
		param_1->mode = 2;
		GetRocketBarOfs(param_1, (struct NJS_ACTION *)param_1->counter.ptr, param_1->timer.f, (struct NJS_POINT3 *)&VecTemp0.x);
		param_2->acc.x = param_1->pos.x + VecTemp0.x;
		param_2->acc.y = param_1->pos.y + VecTemp0.y;
		param_2->acc.z = param_1->pos.z + VecTemp0.z;
	}
}

// FUNCTION: SADX 0x005b8640
long ChkPlayerCanHold(struct task *tp, unsigned char pl_num)
{
	struct taskwk *local_38g;
	struct NJS_POINT3 local_34l;
	struct taskwk *local_28;
	float local_24;
	struct NJS_POINT3 local_20;
	struct motionwk *local_10;
	const float *local_ci;
	struct task *local_8g;

	local_38g = tp->twp;
	local_10 = tp->mwp;
	local_8g = GetPlayerTaskPointer(pl_num);
	if (local_8g == 0 || (local_38g->btimer & 8) != 0)
	{
		return 0;
	}
	local_28 = local_8g->twp;
	if ((local_28->flag & 3) == 0)
	{
		return 0;
	}
	local_ci = &CRT_PlayerHand[local_28->counter.b[1]].x;
	VecTemp0.x = *local_ci;
	VecTemp0.y = local_ci[1];
	VecTemp0.z = local_ci[2];
	PConvertVector_P2G(local_28, &VecTemp0);
	local_20.x = local_28->pos.x + VecTemp0.x;
	local_20.y = local_28->pos.y + VecTemp0.y;
	local_20.z = local_28->pos.z + VecTemp0.z;
	local_34l.x = local_20.x - local_10->acc.x;
	local_34l.y = local_20.y - local_10->acc.y;
	local_34l.z = local_20.z - local_10->acc.z;
	if (fabsf((double)local_34l.y) > 2.0f)
	{
		return 0;
	}
	local_24 = local_34l.x * local_34l.x + local_34l.y * local_34l.y + local_34l.z * local_34l.z;
	if (local_24 > 30.25f)
	{
		return 0;
	}
	local_38g->mode = 3;
	tp->exec = ObjectRocket_Move_Pl;
	local_38g->value.l = (long)local_8g;
	SetInputP(pl_num, 0x14);
	if ((local_38g->btimer & 0x10) == 0)
	{
		VecTemp0.x = 1.0f;
		VecTemp0.y = 0.0f;
		VecTemp0.z = 0.0f;
	}
	else
	{
		VecTemp0.x = 0.0f;
		VecTemp0.y = 1.0f;
		VecTemp0.z = 0.0f;
	}
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (local_38g->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_38g->ang.y);
	}
	if (local_38g->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_38g->ang.z);
	}
	njCalcVector(0, &VecTemp0, &VecTemp1);
	njPopMatrix(1);
	SetRotationByVectorP(local_28->counter.b[0], VecTemp1.x, VecTemp1.y, VecTemp1.z);
	local_24 = 8.0f;
	local_10->height = local_24 - 2.0f;
	local_10->spd.x = (local_10->acc.x - local_20.x) / local_24;
	local_10->spd.y = (local_20.y - local_10->acc.y) / local_24;
	local_10->spd.z = (local_10->acc.z - local_20.z) / local_24;
	return 1;
}

// FUNCTION: SADX 0x005b8900
void ObjectRocket_Move_Pl(struct task *tp)
{
	void (*local_8)(struct task *);
	Rocket_Move_Pl(tp);
	local_8 = tp->disp;
	local_8(tp);
}

// FUNCTION: SADX 0x005b8930
long Rocket_Move_Pl(struct task *tp)
{
	float local_18;
	struct taskwk *local_14;
	struct taskwk *local_10;
	struct motionwk *local_ci;
	const float *local_8g;

	local_14 = tp->twp;
	local_ci = tp->mwp;
	local_10 = (struct taskwk *)*(int *)((char *)local_14->value.l + 0x20);
	if ((local_ci->height -= 1.0f) > 0.0f)
	{
		local_10->pos.x += local_ci->spd.x;
		local_14->pos.y += local_ci->spd.y;
		local_10->pos.z += local_ci->spd.z;
		return 0;
	}
	else
	{
		tp->exec = ObjectRocket_Change;
		local_14->mode = 4;
		local_ci->weight = (unsigned int)*(int *)((char *)*(int *)((char *)local_14->counter.l + 4) + 4) - 1.0f;
		local_8g = &CRT_PlayerHand[local_10->counter.b[1]].x;
		VecTemp0.x = *local_8g;
		VecTemp0.y = local_8g[1];
		VecTemp0.z = local_8g[2];
		PConvertVector_P2G(local_10, &VecTemp0);
		local_18 = local_10->pos.y + VecTemp0.y;
		local_14->pos.y = local_18 - local_ci->acc.y + local_14->pos.y;
		local_ci->acc.y = local_18;
		SetPositionP(local_10->counter.b[0], local_ci->acc.x - VecTemp0.x, local_ci->acc.y - VecTemp0.y, local_ci->acc.z - VecTemp0.z);
		CharColliOff(local_10);
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x005b8ae0
void ObjectRocket_Change(struct task *tp)
{
	void (*local_8)(struct task *);
	Rocket_Open(tp);
	local_8 = tp->disp;
	local_8(tp);
}

// FUNCTION: SADX 0x005b8b10
long Rocket_Open(struct task *tp)
{
	struct taskwk *local_20;
	struct task *local_1c;
	struct anywk *local_18;
	struct taskwk *local_14;
	void *local_10;
	struct motionwk *local_ci;
	void *local_8g;

	local_14 = tp->twp;
	local_ci = tp->mwp;
	local_18 = tp->awp;
	local_8g = (void *)local_14->value.l;
	local_10 = (void *)*(int *)((char *)local_8g + 0x20);
	local_14->timer.f += 0.2f;
	if (local_14->timer.f < local_ci->weight)
	{
		GetRocketBarOfs(local_14, (struct NJS_ACTION *)local_14->counter.l, local_14->timer.f, &VecTemp0);
		local_14->pos.x = local_ci->acc.x - VecTemp0.x;
		local_14->pos.y = local_ci->acc.y - VecTemp0.y;
		local_14->pos.z = local_ci->acc.z - VecTemp0.z;
		return 0;
	}
	else
	{
		local_1c = tp->ptp;
		local_20 = local_1c->twp;
		local_14->mode = 5;
		tp->exec = ObjectRocket_Move;
		if ((local_14->btimer & 0x10) == 0)
		{
			SetInputP(*(unsigned char *)((char *)local_10 + 8), 0x15);
		}
		else
		{
			SetInputP(*(unsigned char *)((char *)local_10 + 8), 0x16);
		}
		if ((int)local_20 == local_ci->work.l)
		{
			local_20->btimer |= 4;
		}
		local_14->btimer |= 0x20;
		local_14->timer.f = local_ci->weight;
		local_14->wtimer = 0;
		local_ci->acc.x = 0.0f;
		local_18->work.ub[0] = 1;
		dsPlay_oneshot(0x2e9, 0, 0, 0);
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x005b8c90
void ObjectRocket_Move(struct task *tp)
{
	struct taskwk *local_8g;
	int local_cj;
	void (*local_10)(struct task *);

	local_8g = tp->twp;
	if ((local_8g->btimer & 8) != 0)
	{
		local_cj = *(int *)((char *)local_8g->value.ptr + 0x20);
		tp->exec = FUN_0049e8b0;
		local_8g->mode = 8;
		SetInputP(*(unsigned char *)(local_cj + 8), 0x18);
		CharColliOn((struct taskwk *)local_cj);
	}
	else
	{
		if ((local_8g->btimer & 0x10) == 0)
		{
			Rocket_Hold_H(tp);
		}
		else
		{
			Rocket_Hold_V(tp);
		}
		local_10 = tp->disp;
		local_10(tp);
		SetRocketSmoke(tp);
		Move_Rocket(tp);
	}
}

// FUNCTION: SADX 0x005b8d40
void Rocket_Hold_H(struct task *tp)
{
	struct forcewk *local_1c;
	struct taskwk *local_18;
	float local_14;
	float local_10;
	struct taskwk *local_ci;
	struct motionwk *local_8g;

	local_18 = tp->twp;
	local_8g = tp->mwp;
	local_1c = tp->fwp;
	local_ci = (struct taskwk *)*(int *)((char *)local_18->value.l + 0x20);
	local_18->wtimer++;
	if (local_18->wtimer == 0xa)
	{
		local_18->btimer |= 4;
	}
	local_10 = local_18->pos.x - local_1c->pos_spd.x;
	local_14 = local_18->pos.z - local_1c->pos_spd.z;
	if ((((action_button | jump_button) & per[0]->press) != 0 && (local_18->btimer & 4) != 0) || local_10 * local_10 + local_14 * local_14 > local_8g->rad)
	{
		tp->exec = ObjectRocketH_Fade;
		local_18->mode = 6;
		local_18->wtimer = 0;
		SetInputP(local_ci->counter.b[0], 0x18);
		CharColliOn(local_ci);
	}
}

// FUNCTION: SADX 0x005b8e40
void ObjectRocketH_Fade(struct task *tp)
{
	void (*local_cg)( task *);
	struct taskwk *local_8g;

	local_8g = tp->twp;
	local_8g->wtimer++;
	if (local_8g->wtimer == 0x3c)
	{
		tp->exec = FUN_0049e8b0;
		local_8g->mode = 7;
	}
	if (local_8g->wtimer > 0x1e && (local_8g->wtimer & 3) == 0)
	{
		return;
	}
	else
	{
		local_cg = tp->disp;
		local_cg(tp);
	}
	Move_Rocket(tp);
}

// FUNCTION: SADX 0x005b8ec0
void Rocket_Hold_V(struct task *tp)
{
	struct taskwk *local_cg;
	struct taskwk *local_8g;

	local_cg = tp->twp;
	local_8g = (struct taskwk *)*(int *)((char *)local_cg->value.l + 0x20);
	local_cg->wtimer++;
	if (local_cg->wtimer == 0xf)
	{
		local_cg->btimer |= 4;
		if (local_8g->counter.b[0] == 0)
		{
			externCameraParam.xDirPos = local_cg->scl.x;
			externCameraParam.yDirPos = local_cg->scl.y;
			externCameraParam.zDirPos = local_cg->scl.z;
			CameraSetEventCameraFunc(CameraEventPoint, 0, 2);
		}
	}
	if ((((action_button | jump_button) & per[0]->press) != 0 && (local_cg->btimer & 4) != 0) || local_cg->scl.y + 300.0f < local_cg->pos.y)
	{
		tp->exec = ObjectRocketV_Fade;
		local_cg->mode = 6;
		local_cg->wtimer = 0;
		SetInputP(local_8g->counter.b[0], 0x18);
		if ((GetPlayerNumber() != 0 || local_8g->pos.y < local_cg->scl.y) && local_8g->counter.b[0] == 0)
		{
			CameraReleaseEventCamera();
		}
		CharColliOn(local_8g);
	}
}

// FUNCTION: SADX 0x005b8ff0
void ObjectRocketV_Fade(struct task *tp)
{
	void (*local_cg)( task *);
	struct taskwk *local_8g;

	local_8g = tp->twp;
	local_8g->wtimer++;
	if (local_8g->wtimer == 0x1e)
	{
		tp->exec = ObjectRocketV_Dead;
		local_8g->mode = 7;
	}
	if ((local_8g->wtimer & 3) == 0)
	{
		return;
	}
	else
	{
		local_cg = tp->disp;
		local_cg(tp);
	}
	Move_Rocket(tp);
}

// FUNCTION: SADX 0x005b9060
void ObjectRocketV_Dead(struct task *tp)
{
	struct taskwk *local_10;
	void *local_ci;
	void *local_8g;

	local_10 = tp->twp;
	local_8g = (void *)local_10->value.l;
	local_ci = (void *)*(int *)((char *)local_8g + 0x20);
	if ((local_10->btimer & 0x10) != 0 && ((*(short *)((char *)local_ci + 4) & 3) != 0 || *(float *)((char *)local_ci + 0x24) < local_10->scl.y))
	{
		if (*(unsigned char *)((char *)local_ci + 8) == 0)
		{
			CameraReleaseEventCamera();
		}
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x005b90d0
void Move_Rocket(struct task *tp)
{
	const float *local_18;
	struct taskwk *local_14;
	void *local_10;
	struct taskwk *local_ci;
	struct motionwk *local_8g;

	local_ci = tp->twp;
	local_8g = tp->mwp;
	if (local_8g->acc.x < 12.0f)
	{
		local_8g->acc.x += 0.9f;
	}
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	VecTemp0.x = local_8g->acc.x;
	VecTemp0.y = 0.0f;
	VecTemp0.z = 0.0f;
	if (local_ci->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_ci->ang.y);
	}
	if (local_ci->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_ci->ang.z);
	}
	njCalcVector(0, &VecTemp0, &VecTemp1);
	local_ci->pos.x += VecTemp1.x;
	local_ci->pos.y += VecTemp1.y;
	local_ci->pos.z += VecTemp1.z;
	if (local_ci->mode == 5)
	{
		local_10 = (void *)local_ci->value.l;
		local_14 = (struct taskwk *)*(int *)((char *)local_10 + 0x20);
		if (local_14->smode != 0x18)
		{
			GetRocketBarOfs(local_ci, (struct NJS_ACTION *)local_ci->counter.l, local_ci->timer.f, &VecTemp0);
			VecTemp0.x += local_ci->pos.x;
			VecTemp0.y += local_ci->pos.y;
			VecTemp0.z += local_ci->pos.z;
			if ((local_ci->btimer & 0x10) == 0)
			{
				local_18 = &CRT_PlayerHoldH[local_14->counter.b[1]].x;
				VecTemp1.x = *local_18;
				VecTemp1.y = local_18[1];
				VecTemp1.z = local_18[2];
			}
			else
			{
				local_18 = &CRT_PlayerHoldV[local_14->counter.b[1]].x;
				VecTemp1.x = *local_18;
				VecTemp1.y = local_18[1];
				VecTemp1.z = local_18[2];
			}
			PConvertVector_P2G(local_14, &VecTemp1);
			local_14->pos.x = VecTemp0.x - VecTemp1.x;
			local_14->pos.y = VecTemp0.y - VecTemp1.y;
			local_14->pos.z = VecTemp0.z - VecTemp1.z;
		}
	}
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005b9310
void GetRocketBarOfs(struct taskwk *twp, struct NJS_ACTION *anm, float fnum, struct NJS_POINT3 *vec_ans)
{
	struct Angle3 *local_8;

	local_8 = (struct Angle3 *)&MtxBuff;
	VecTemp0.x = 0.0f;
	VecTemp0.y = 0.0f;
	VecTemp0.z = 0.0f;
	njPushMatrix(&_nj_unit_matrix_);
	if (twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)twp->ang.y);
	}
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	CalcMMMatrix(0, anm, fnum, 3, (float (*)[16])local_8);
	njCalcPoint((NJS_MATRIX (*))local_8, (struct NJS_POINT3 *)&VecTemp0.x, vec_ans);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005b93c0
void DrawRocket(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (dsCheckViewV(&local_8->pos, 30.0f) == 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	FUN_0067d830(0, local_8->pos.x, local_8->pos.y, local_8->pos.z);
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8->ang.y);
	}
	if (local_8->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_8->ang.z);
	}
	FUN_004a88c0((struct NJS_ACTION *)local_8->counter.l, (local_8->timer.f));
	njPopMatrix(1);
	DrawRocketJet(tp);
}

// FUNCTION: SADX 0x005b9490
void DstrRocket(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;
	tp->ptp = 0;
	RocketTaskWorkBuff[local_8->smode] = 0;
}

// FUNCTION: SADX 0x005b94c0
void DrawRocketJet(struct task *tp)
{
	struct taskwk *local_cg = tp->twp;
	struct anywk *local_10g = tp->awp;
	float local_8g;

	if (ChkPause() == 0)
	{
		local_8g = local_10g->work.f[1] + 1.0;
		if (local_8g >= 3.0)
			local_8g = 0.0f;
		local_10g->work.f[1] = local_8g;
	}
	else
	{
		local_8g = local_10g->work.f[1];
	}
	if (local_10g->work.ub[0] != 0 && loop_count == 0)
	{
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 10);
		njPushMatrix(0);
		njTranslateV(0, &local_cg->pos);
		if (local_cg->ang.y != 0)
			njRotateY(0, (Angle)(unsigned short)local_cg->ang.y);
		if (local_cg->ang.z != 0)
			njRotateZ(0, (Angle)(unsigned short)local_cg->ang.z);
		FUN_0067d830(0, -8.0f, 2.4f, -2.4f);
		___njDrawSprite3D(&sprite_panjet, (int)local_8g, 0x30);
		FUN_0067d830(0, 0.0f, 0.0f, 4.8f);
		___njDrawSprite3D(&sprite_panjet, (int)local_8g, 0x30);
		FUN_0067d830(0, 0.0f, -4.8f, 0.0f);
		___njDrawSprite3D(&sprite_panjet, (int)local_8g, 0x30);
		FUN_0067d830(0, 0.0f, 0.0f, -4.8f);
		___njDrawSprite3D(&sprite_panjet, (int)local_8g, 0x30);
		njPopMatrix(1);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
	}
}

// FUNCTION: SADX 0x005b96b0
void SetRocketSmoke(struct task *tp)
{
	struct taskwk *local_cg;
	struct motionwk *local_8g;
	struct anywk *local_10g;
	local_cg = tp->twp;
	local_8g = tp->mwp;
	local_10g = tp->awp;
	if (*(unsigned char *)local_10g != 0)
	{
		if (loop_count == 0)
		{
			njPushMatrix((NJS_MATRIX (*))_nj_unit_matrix_);
			if (local_cg->ang.y != 0)
			{
				njRotateY(0, (int)(unsigned short)local_cg->ang.y);
			}
			if (local_cg->ang.z != 0)
			{
				njRotateZ(0, (int)(unsigned short)local_cg->ang.z);
			}
			PosTemp0.x = -(local_8g->acc.x + 3.0);
			PosTemp0.y = 0.0f;
			PosTemp0.z = 0.0f;
			njCalcPoint(0, (NJS_POINT3 *)&PosTemp0.x, (NJS_POINT3 *)&PosTemp1.x);
			FUN_005a8990(&local_cg->pos.x, &PosTemp1.x, &PosTemp0.x);
			VecTemp0.x = local_8g->acc.x;
			VecTemp0.y = 0.0f;
			VecTemp0.z = 0.0f;
			njCalcVector(0, (NJS_VECTOR *)&VecTemp0.x, (NJS_VECTOR *)&VecTemp1.x);
			njPopMatrix(1);
			CreateRocketSmoke((NJS_POINT3 *)&PosTemp0.x, (NJS_POINT3 *)&VecTemp1.x, 0.8f);
		}
	}
}

// FUNCTION: SADX 0x005b97e0
void CreateRocketSmoke(struct NJS_POINT3 *pos, struct NJS_POINT3 *velo, float scl)
{
	struct sp_link *local_8gk;
	struct sp_task *local_ci;
	int local_10hk;
	float local_14k;
	int local_18go;
	float local_1co;

	local_8gk = particle_rocketsmoke.link;
	local_ci = SpCreateTask(local_8gk, EffectSmoke);
	if (local_ci != NULL)
	{
		local_ci->pos = *pos;
		local_ci->spd = *velo;
		local_ci->scl = scl * 0.15f;
		local_10hk = rand();
		local_14k = (float)(local_10hk / 32768.0);
		local_ci->frame = (float)(local_14k * 6.0);
		local_18go = rand();
		local_1co = (float)(local_18go / 32768.0);
		local_ci->ang = (int)((local_1co * 360.0) * 65536.0 / 360.0);
		local_ci->argb.a = 1.0;
		local_ci->argb.r = 1.0;
		local_ci->argb.g = 1.0;
		local_ci->argb.b = 1.0;
		local_ci->work[0].ptr = &default_rocketsmoke;
	}
}
