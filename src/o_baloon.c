#include "decls.h"
#include "___now/___draw.h"
#include "unplaced/FUN_00500c70.h"
#include <stdlib.h>

extern struct NJS_MODEL DAT_05a84164;
extern struct NJS_MODEL DAT_05a84444;
extern struct NJS_MODEL DAT_05a8478c;
extern struct NJS_MODEL DAT_05a848bc;
static void Draw(struct task *tp);
static void Normal(struct taskwk *twp);
void Hold(struct taskwk *twp);
static void Normal(struct taskwk *twp);
void Hold(struct taskwk *twp);
void FUN_008bb1a0(void *param_1);
void BaloonScale(struct taskwk *twp);
void Hold(struct taskwk *twp);

// FUNCTION: SADX 0x008baad0
void ObjectBaloon(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
		return;
	switch (local_8->mode)
	{
		case 0:
			tp->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
			tp->disp = Draw;
			CCL_Init(tp, baloon_colli_info, 2, 4);
			FUN_008babc0(local_8);
			break;
		case 1:
			Normal(local_8);
			break;
		case 2:
			FUN_008bad70(local_8);
			break;
		case 3:
			Hold(local_8);
			break;
		case 4:
			FUN_005b5aa0(tp);
			DeadOut(tp);
		default:
			local_8->mode = 0;
			break;
	}
	Draw(tp);
}

// FUNCTION: SADX 0x008babc0
void FUN_008babc0(struct taskwk *param_1)
{
	float local_8;

	param_1->mode = 1;
	local_8 = (float)(rand() / 32768.0) * 100.0f;
	param_1->counter.l = (unsigned long)local_8;
	param_1->value.f = 0.0f;
	param_1->ang.z = 0;
	param_1->scl.x = 1.0f;
	param_1->scl.y = 1.0f;
	param_1->scl.z = 1.0f;
}

// FUNCTION: SADX 0x008bac40
static void Normal(struct taskwk *twp)
{
	struct taskwk *local_20;
	long local_1c;
	float local_18;
	float local_14;
	float local_10;
	float local_ci;
	struct task *local_8g;

	if (CheckEditMode() == 0)
	{
		FUN_008bb170((int)twp);
		FUN_008bb1a0(twp);
		BaloonScale(twp);
		twp->counter.l++;
		local_1c = GetPlayerCharacterName(0);
		if (local_1c == 5)
		{
			local_8g = GetPlayerTaskPointer(0);
			local_20 = local_8g->twp;
			local_10 = local_20->pos.x - twp->pos.x;
			local_ci = local_20->pos.y - (twp->pos.y + twp->value.f - 22.0f);
			local_18 = local_20->pos.z - twp->pos.z;
			local_10 *= local_10;
			local_ci *= local_ci;
			local_18 *= local_18;
			local_14 = njSqrt(local_10 + local_ci + local_18);
			if (local_14 < 8.0f)
			{
				twp->mode = 2;
				SetInputP(0, 0xc);
				twp->counter.f = -1.5f;
				SleepTimer();
				SetFinishAction();
			}
		}
		EntryColliList(twp);
	}
}

// FUNCTION: SADX 0x008bad70
void FUN_008bad70(struct taskwk *param_1)
{
	struct taskwk *local_10;
	float local_ci;
	struct task *local_8g;

	local_ci = 0.15f;
	param_1->value.f += param_1->counter.f;
	local_8g = GetPlayerTaskPointer(0);
	local_10 = local_8g->twp;
	local_10->pos = param_1->pos;
	local_10->pos.y = param_1->value.f + -24.0f + local_10->pos.y;
	param_1->counter.f += local_ci;
	if (param_1->counter.f > 0.0f)
	{
		param_1->mode = 3;
	}
}

// FUNCTION: SADX 0x008bae10
void Hold(struct taskwk *twp)
{
	struct task *local_8g;
	struct taskwk *local_cg;
	FUN_008bb1a0(twp);
	BaloonScale(twp);
	if (twp->value.f < 344.0)
	{
		twp->value.f = (njSin(twp->counter.l * 200) * 0.5 + 0.30000001192092896) * 0.5 + twp->value.f;
	}
	twp->counter.l = twp->counter.l + 1;
	local_8g = GetPlayerTaskPointer(0);
	local_cg = local_8g->twp;
	local_cg->pos = twp->pos;
	local_cg->pos.y = twp->value.f + -24.0 + local_cg->pos.y;
	if (EV_CheckCansel() != 0)
	{
		twp->mode = 4;
	}
}

// FUNCTION: SADX 0x008baee0
static void Draw(struct task *tp)
{
	struct taskwk *local_cg;
	float local_8g;

	local_cg = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	FUN_0067d830(0, local_cg->pos.x, local_cg->pos.y + local_cg->value.f, local_cg->pos.z);
	if (local_cg->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_cg->ang.z);
	}
	njScaleV(0, &local_cg->scl);
	local_8g = FUN_004a1e90(&local_cg->scl.x);
	ds_DrawModelClip(&DAT_05a848bc, local_8g);
	njPushMatrix(0);
	FUN_0067d830(0, 0.0f, 0.0f, 0.0f);
	UNKNOWN_ROTATE_Z_MACRO(0, local_cg->ang.z * -1);
	FUN_0067d2d0(0, 1.0f / local_cg->scl.x, 1.0f / local_cg->scl.y, 1.0f / local_cg->scl.z);
	local_8g = FUN_00500c70(1.0f / local_cg->scl.x, 1.0f / local_cg->scl.y, 1.0f / local_cg->scl.z) * local_8g;
	ds_DrawModelClip(&DAT_05a8478c, local_8g);
	njPushMatrix(0);
	FUN_0067d830(0, 0.0f, 0.0f, 0.0f);
	FUN_0067d2d0(0, 1.0f, 0.5f, 1.0f);
	___dsDrawModel(&DAT_05a84444);
	FUN_0067d2d0(0, 1.0f, 2.0f, 1.0f);
	local_8g *= 2.0f;
	njPushMatrix(0);
	FUN_0067d830(0, 0.0f, -9.0f, 0.0f);
	local_8g *= 9.0f;
	ds_DrawModelClip(&DAT_05a84164, local_8g);
	njPopMatrix(4);
	Shadow(local_cg, 4.8f - local_cg->value.f);
}

// FUNCTION: SADX 0x008bb170
void FUN_008bb170(int param_1)
{
	*(float *)(param_1 + 0x10) = njSin((*(int *)(param_1 + 8) + 0x320) << 8) * 4.0;
}

// FUNCTION: SADX 0x008bb1a0
void FUN_008bb1a0(void *param_1)
{
	*(int *)((char *)param_1 + 0x1c) = (int)(njCos((*(int *)((char *)param_1 + 8) + 0x7d0) * 0xc8) * 4096.0);
}

// FUNCTION: SADX 0x008bb1e0
void BaloonScale(struct taskwk *twp)
{
	twp->scl.x = 1.0f - njCos(twp->counter.l << 0xb) * 0.05000000074505806;
	twp->scl.y = 1.0f - njSin(twp->counter.l << 0xb) * 0.05000000074505806;
}
