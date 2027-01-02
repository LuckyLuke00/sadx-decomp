#include "decls.h"
long CalcDashPosition(struct task *tp);
void DrawCmnDushRing(struct task *tp);
void FUN_005b5aa0(...);
float GetTargetDist(struct task *tp);
long CreateChkDashPlayer(struct task *tp, long pl_num, float dist);
extern int loop_count;
extern struct obj DAT_05a83f08;
extern struct NJS_POINT3 VecTemp0;
void FUN_005a8ae0(float *param_1, float *param_2, float *param_3);
void GetAngleXYV(const struct NJS_POINT3 *vec, long *ang_x, long *ang_y);

// FUNCTION: SADX 0x008bb230
void ObjectCmnDushRing(struct task *tp)
{
	struct taskwk *local_8g;
	float local_cj;
	void (*local_10)(struct task *);

	local_8g = tp->twp;
	if (FUN_004c39c0(tp) != 0)
		njPrintC(0x110013, "Target Position");
	if (CheckRangeOutWithR(tp, 2250000.0f) != 0)
		return;
	switch (local_8g->mode)
	{
	case 0:
		if (InitCmnDushRing(tp) == 0)
		{
			FreeTask(tp);
			return;
		}
		break;
	case 1:
		LoopTaskC(tp);
		break;
	}
	local_10 = tp->disp;
	local_10(tp);
	if (CheckEditMode() != 0)
	{
		local_cj = GetTargetDist(tp);
		VecTemp0.x = 0.0f;
		VecTemp0.y = 0.0f;
		VecTemp0.z = -local_cj;
		njPushMatrix((NJS_MATRIX (*))_nj_unit_matrix_);
		if (local_8g->ang.x != 0)
			njRotateX(0, (Uint16)local_8g->ang.x);
		if (local_8g->ang.y != 0)
			njRotateY(0, (Uint16)local_8g->ang.y);
		if (local_8g->ang.z != 0)
			njRotateZ(0, (unsigned short)local_8g->ang.z);
		njCalcVector(0, (NJS_VECTOR *)&VecTemp0.x, (NJS_VECTOR *)&VecTemp1.x);
		njPopMatrix(1);
		DispVectorXYV(&local_8g->pos, (struct NJS_POINT3 *)&VecTemp1.x);
	}
}

// FUNCTION: SADX 0x008bb3b0
long InitCmnDushRing(struct task *tp)
{
	struct taskwk *local_cg;
	float local_8g;
	local_cg = tp->twp;
	local_cg->mode = 1;
	local_cg->counter.ptr = &DAT_05a83f08;
	tp->disp = DrawCmnDushRing;
	tp->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
	local_8g = GetTargetDist(tp);
	if (CreateChkDashPlayer(tp, 0, local_8g) == 0)
	{
		return 0;
	}
	if (CreateChkDashPlayer(tp, 1, local_8g) == 0)
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x008bb440
float GetTargetDist(struct task *tp)
{
	struct taskwk *local_cg;
	float local_8g;
	local_cg = tp->twp;
	if (local_cg->scl.x == 0.0f && local_cg->scl.y == 0.0f && local_cg->scl.z == 0.0f)
	{
		return 400.0f;
	}
	else
	{
		FUN_005a8ae0(&local_cg->scl.x, &local_cg->pos.x, &VecTemp0.x);
		GetAngleXYV((const struct NJS_POINT3 *)&VecTemp0.x, &local_cg->ang.x, &local_cg->ang.y);
		local_8g = (float)njScalor((struct NJS_POINT3 *)&VecTemp0.x);
		if (local_8g > 1500.0f)
		{
			local_8g = 1500.0f;
		}
		return local_8g;
	}
}

// FUNCTION: SADX 0x008bb500
long CreateChkDashPlayer(struct task *tp, long pl_num, float dist)
{
	struct taskwk *local_10;
	struct taskwk *local_8g;
	struct task *local_cj;
	local_10 = tp->twp;
	local_cj = CreateChildTask(2, ChkDashPlayer, tp);
	if (local_cj == 0) {
		return 0;
	}
	local_8g = local_cj->twp;
	local_8g->pos = local_10->pos;
	local_8g->value.l = pl_num;
	local_8g->scl.x = dist;
	return 1;
}

// FUNCTION: SADX 0x008bb570
void ChkDashPlayer(struct task *tp)
{
	struct motionwk2 *local_18;
	struct playerwk *local_14;
	struct taskwk *local_10;
	long local_ci;
	long local_8g;

	local_10 = tp->twp;
	switch (local_10->mode)
	{
	case 0:
		local_ci = csnDistPlayer(&local_10->pos, 900.0f);
		switch (local_ci)
		{
		case 0:
			return;
		case 1:
			local_8g = 0;
			break;
		case 2:
			local_8g = 1;
			break;
		case 3:
			local_8g = local_10->value.l;
		}
		if (local_8g == local_10->value.l)
		{
			local_18 = playermwp[local_8g];
			local_14 = GetPlayerWorkPointer((unsigned char)local_8g);
			local_10->mode = 1;
			local_10->counter.l = (unsigned long)GetPlayerTaskPointer((unsigned char)local_8g);
			PClearSpeed(local_18, local_14);
			dsPlay_oneshot(0x303, 0, 0, 0);
			switch (GetPlayerNumber())
			{
			case 2:
				SetInputP((unsigned char)local_8g, 0x31);
				break;
			case 3:
				SetInputP((unsigned char)local_8g, 0xc);
			}
		}
		break;
	case 1:
		if (CalcDashPosition(tp) != 0)
		{
			local_10->mode = 0;
			SetInputP((unsigned char)local_10->value.b[0], 0x18);
			local_10->scl.y = 0.0f;
			local_10->timer.l = 0;
			switch (GetPlayerNumber())
			{
			case 2:
				SetInputP(0, 0x30);
			}
		}
	}
}

// FUNCTION: SADX 0x008bb700
long CalcDashPosition(struct task *tp)
{
	struct taskwk *local_2cg;
	void *local_28;
	long local_24;
	long local_20;
	float local_1c;
	struct NJS_POINT3 _last_pos;
	void *local_8g;

	local_2cg = tp->twp;
	local_8g = (void *)local_2cg->counter.l;
	local_28 = (void *)*(int *)((char *)local_8g + 0x20);
	local_20 = local_2cg->value.l;
	local_24 = local_2cg->timer.l;
	local_24 += 0x200;
	local_1c = -(njSin(local_24) * local_2cg->scl.x);
	local_2cg->timer.l = local_24;
	VecTemp0.x = 0.0f;
	VecTemp0.y = 0.0f;
	VecTemp0.z = local_1c;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (local_2cg->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_2cg->ang.x);
	}
	if (local_2cg->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_2cg->ang.y);
	}
	njCalcVector(0, &VecTemp0, &VecTemp1);
	njPopMatrix(1);
	if (local_1c - local_2cg->scl.y > -3.0f || (local_24 & 0xffff) > 0x4000)
	{
		return 1;
	}
	local_2cg->scl.y = local_1c;
	SetPositionP((unsigned char)local_20, local_2cg->pos.x + VecTemp1.x, local_2cg->pos.y + VecTemp1.y, local_2cg->pos.z + VecTemp1.z);
	GetPlayerPosition((unsigned char)local_20, 1, &_last_pos, 0);
	playermwp[local_20]->spd.x = *(float *)((char *)local_28 + 0x20) - _last_pos.x;
	playermwp[local_20]->spd.y = *(float *)((char *)local_28 + 0x24) - _last_pos.y;
	playermwp[local_20]->spd.z = *(float *)((char *)local_28 + 0x28) - _last_pos.z;
	return 0;
}

// FUNCTION: SADX 0x008bb8e0
void DrawCmnDushRing(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
		return;
	if (dsCheckViewV(&local_8->pos, 100.0f) == 0)
		return;
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.x != 0)
		njRotateX(0, (Uint16)local_8->ang.x);
	if (local_8->ang.y != 0)
		njRotateY(0, (Uint16)local_8->ang.y);
	if (local_8->ang.z != 0)
		njRotateZ(0, (unsigned short)local_8->ang.z);
	ds_DrawObjectClip(&DAT_05a83f08, 1.0f);
	njPopMatrix(1);
}
