#include "decls.h"
#include <math.h>
#include <stdlib.h>

// GLOBAL: SADX 0x04c2e808
static struct CCL_INFO object_c_info[2];

extern struct obj DAT_05a7ecc0;
extern int loop_count;
extern int DAT_05a7d924;
extern int DAT_05a7f018;

// FUNCTION: SADX 0x008bc860
void ObjectIronBall(struct task *tp)
{
	struct obj *local_cg;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	local_8g->timer.l = (long)&DAT_05a7f018;
	if (FUN_004c39c0(tp) == 0)
	{
		local_cg = GetMobileLandObject();
		local_8g->counter.l = (unsigned long)local_cg;
		local_cg->evalflags = 0x10;
		local_cg->scl[0] = 1.0f;
		local_cg->scl[1] = 1.0f;
		local_cg->scl[2] = 1.0f;
		local_cg->ang[0] = local_8g->ang.x;
		local_cg->ang[1] = local_8g->ang.y;
		local_cg->ang[2] = local_8g->ang.z;
		local_cg->pos[0] = local_8g->pos.x;
		local_cg->pos[1] = local_8g->pos.y;
		local_cg->pos[2] = local_8g->pos.z;
		local_cg->model = (struct NJS_MODEL *)*(int *)((char *)local_8g->timer.l + 4);
		local_cg->child = (struct obj *)*(int *)((char *)local_8g->timer.l + 0x2c);
		local_cg->sibling = (struct obj *)*(int *)((char *)local_8g->timer.l + 0x30);
		RegisterCollisionEntry(0x40000001, tp, local_cg);
	}
	else
	{
		local_8g->counter.l = local_8g->timer.l;
	}
	ObjectIronBallCheckFlag(local_8g);
	CreateChildTask(2, ChildIronBall, tp);
	if ((local_8g->smode & 1) == 0)
	{
		CreateChildTask(2, ChildIronBall, tp);
		if (tp->ctp != 0 && tp->ctp->next != 0)
		{
			tp->ctp->twp->ang.y = tp->ctp->next->twp->ang.y + 0x8000;
		}
	}
	tp->dest = FUN_008bd160;
	tp->exec = ObjectIronBallRegular;
	tp->disp = ObjectIronBallDisplay;
}

// FUNCTION: SADX 0x008bc9f0
void ObjectIronBallCheckFlag(struct taskwk *twp)
{
	int local_8g;
	int local_cj;
	float local_10m;
	float local_14;
	twp->smode = 0;
	twp->timer.f = twp->pos.y;
	if (twp->scl.x > 50.0)
		twp->scl.x = 50.0f;
	if (twp->scl.x < -5.0)
		twp->scl.x = -5.0f;
	twp->ang.y &= 0xffff;
	if (twp->ang.y <= 0x7fff && twp->ang.y > 0x1000)
		twp->ang.y = 0x1000;
	if (twp->ang.y >= 0x8000 && twp->ang.y < 0xf000)
		twp->ang.y = 0xf000;
	local_8g = (int)twp->scl.z;
	local_cj = local_8g % 1000;
	local_10m = (float)local_cj;
	local_14 = fabs((double)local_10m);
	local_8g = (int)local_14;
	if (local_8g >= 100)
		twp->smode |= 4;
	local_8g %= 100;
	if (local_8g >= 10)
	{
		if (local_8g >= 90)
			twp->smode |= 0x10;
		else
			twp->smode |= 2;
	}
	local_8g %= 10;
	if (local_8g >= 1)
		twp->smode |= 1;
}

// FUNCTION: SADX 0x008bcb60
void ObjectIronBallDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
		return;
	SaveConstantAttr();
	OffConstantAttr(0, 0x80000);
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.z != 0)
		njRotateZ(0, (unsigned short)local_8->ang.z);
	if (local_8->ang.x != 0)
		njRotateX(0, (Uint16)local_8->ang.x);
	ds_DrawModelClip(*(struct NJS_MODEL **)((char *)local_8->counter.ptr + 4), 1.0f);
	njPopMatrix(1);
	LoadConstantAttr();
}

// FUNCTION: SADX 0x008bcc10
void ObjectIronBallRegular(struct task *tp)
{
	float local_18;
	float local_14;
	float local_10;
	void *local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	ObjectIronBallDisplay(tp);
	if (FUN_004c39c0(tp) == 0)
	{
		local_8g->pos.y = local_8g->scl.y * 0.5f + local_8g->timer.f + local_8g->scl.y * 0.5f * njSin(local_8g->wtimer);
		local_8g->wtimer += (unsigned short)(local_8g->scl.z / 1000.0f) * 0x200 + 0x100;
		local_ci = (void *)local_8g->counter.l;
		*(float *)((char *)local_ci + 8) = local_8g->pos.x;
		*(float *)((char *)local_ci + 0xc) = local_8g->pos.y;
		*(float *)((char *)local_ci + 0x10) = local_8g->pos.z;
		*(int *)((char *)local_ci + 0x14) = local_8g->ang.x;
		*(int *)((char *)local_ci + 0x18) = local_8g->ang.y;
		*(int *)((char *)local_ci + 0x1c) = local_8g->ang.z;
		if (CheckCollisionP(&local_8g->pos, *(float *)((char *)*(int *)((char *)local_ci + 4) + 0x24) + 20.0f) != 0)
		{
			local_8g->flag |= 0x100;
		}
		else
		{
			local_8g->flag &= ~0x100;
		}
	}
	else if (loop_count == 0)
	{
		local_10 = local_8g->scl.y * 0.5f + local_8g->timer.f + local_8g->scl.y * 0.5f * njSin(local_8g->wtimer);
		local_8g->wtimer += (unsigned short)(local_8g->scl.z / 1000.0f) * 0x200 + 0x100;
		njPrintC(0x110011, "-> ROTATION Y SPEED");
		njPrintC(0x110013, "-> ARM LENGTH");
		njPrintC(0x110014, "-> Y TRANS RANGE");
		njPrintC(0x110015, "-> 1000 Y TRANS SPEED");
		njPrintC(0x150016, "100 CHANE");
		njPrintC(0x160017, "10 SHADOW");
		njPrintC(0x170018, "1 IRONBALL");
		if ((local_8g->smode & 4) != 0)
		{
			njPrintC(0x220016, "OFF");
		}
		else
		{
			njPrintC(0x220016, "ON");
		}
		if ((local_8g->smode & 2) != 0)
		{
			njPrintC(0x220017, "OFF");
		}
		else if ((local_8g->smode & 0x10) != 0)
		{
			njPrintC(0x220017, "HEAVY");
		}
		else
		{
			njPrintC(0x220017, "LITE");
		}
		if ((local_8g->smode & 1) != 0)
		{
			njPrintC(0x220018, "ONE");
		}
		else
		{
			njPrintC(0x220018, "TWO");
		}
		ObjectIronBallCheckFlag(local_8g);
		if ((local_8g->smode & 1) == 0)
		{
			if (tp->ctp != 0 && tp->ctp->next == 0)
			{
				CreateChildTask(2, ChildIronBall, tp);
				tp->ctp->twp->ang.y = tp->ctp->next->twp->ang.y + 0x8000;
			}
		}
		else if (tp->ctp != 0 && tp->ctp->next != 0)
		{
			DestroyTask(tp->ctp->next);
		}
		local_14 = (local_8g->scl.x + 6.0f) * 0.4f + 0.6f;
		njPushMatrix(0);
		FUN_0067d830(0, local_8g->pos.x, local_8g->scl.y * 0.5f + local_8g->timer.f, local_8g->pos.z);
		FUN_0067d2d0(0, local_14, local_8g->scl.y * 0.05f, local_14);
		SetMaterial(0.1f, 0.4f, 1.0f, 0.2f);
		___dsDrawObject(object_cylinder01);
		njPopMatrix(1);
		local_18 = (local_8g->scl.x + 6.0f) * 0.4f + 0.6f;
		njPushMatrix(0);
		FUN_0067d830(0, local_8g->pos.x, local_10, local_8g->pos.z);
		FUN_0067d2d0(0, local_18, 0.1f, local_18);
		SetMaterial(0.1f, 1.0f, 0.4f, 0.8f);
		___dsDrawObject(object_cylinder01);
		njPopMatrix(1);
		ResetMaterial();
	}
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x008bd160
void FUN_008bd160(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (local_8->counter.ptr != 0)
	{
		WithdrawCollisionEntry(param_1, (struct obj *)local_8->counter.ptr);
		ReleaseMobileLandObject((struct obj *)local_8->counter.ptr);
	}
	FreeTaskC(param_1);
}

// FUNCTION: SADX 0x008bd1b0
void ChildIronBall(struct task *tp)
{
	float local_18;
	struct task *local_14;
	struct taskwk *local_10;
	int local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	local_8g->counter.l = (unsigned long)&DAT_05a7d924;
	if (FUN_004c39c0(tp) == 0)
	{
		CCL_Init(tp, object_c_info, 1, 4);
	}
	local_10 = tp->ptp->twp;
	local_18 = 6.0f;
	for (local_ci = 0; local_ci < local_10->scl.x + 7.0f; local_ci++)
	{
		local_14 = CreateChildTask(2, ChildIronRing, tp);
		if (local_14 != 0)
		{
			local_14->twp->scl.x = local_18;
			if ((local_ci & 1) != 0)
			{
				local_14->twp->scl.y = 1.0f;
			}
		}
		local_18 += 4.0f;
	}
	tp->dest = FUN_008be060;
	tp->exec = ChildIronBallRegular;
	tp->disp = ChildIronBallDisplayer;
}

// FUNCTION: SADX 0x008bd2a0
void ChildIronBallDisplayer(struct task *tp)
{
	struct NJS_POINT3 p;
	struct taskwk *local_c;
	struct taskwk *local_8gk;

	local_c = tp->twp;
	local_8gk = tp->ptp->twp;
	if (loop_count != 0)
	{
		return;
	}
	SaveConstantAttr();
	OffConstantAttr(0, 0x80000);
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_c->pos);
	if (local_8gk->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_8gk->ang.z);
	}
	if (local_8gk->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_8gk->ang.x);
	}
	UNKNOWN_ROTATE_Y_MACRO(0, local_c->ang.y + 0x2000);
	ds_DrawObjectClip((struct obj *)local_c->counter.l, 1.0f);
	njPopMatrix(1);
	LoadConstantAttr();
	if ((local_8gk->smode & 2) == 0)
	{
		p.x = local_c->pos.x;
		p.y = local_c->scl.z;
		p.z = local_c->pos.z;
		DrawShadow(&local_c->ang, &p, 1.2f);
	}
}

// FUNCTION: SADX 0x008bd3e0
void ChildIronBallRegular(struct task *tp)
{
	struct NJS_POINT3 u;
	struct taskwk *local_ci;
	struct taskwk *local_8g;

	local_ci = tp->twp;
	local_8g = tp->ptp->twp;
	u.y = 0.0f;
	u.x = u.y;
	u.z = (local_8g->scl.x + 6.0f) * 4.0f + 6.0f + 10.0f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (local_8g->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_8g->ang.z);
	}
	if (local_8g->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_8g->ang.x);
	}
	if (local_ci->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_ci->ang.y);
	}
	njCalcVector(0, &u, &local_ci->pos);
	njAddVector(&local_ci->pos, &local_8g->pos);
	njPopMatrix(1);
	if ((local_ci->smode & 2) == 0)
	{
		if ((local_ci->smode & 0x10) != 0)
		{
			local_ci->wtimer = 0x28;
		}
		else if ((local_ci->smode & 8) == 0)
		{
			local_ci->wtimer++;
		}
		if (local_ci->wtimer >= 0x28)
		{
			local_ci->scl.z = GetShadowPos(local_ci->pos.x, local_ci->pos.y, local_ci->pos.z, &local_ci->ang);
			if (local_ci->scl.z != -1000000.0f)
			{
				local_ci->smode |= 8;
			}
			local_ci->wtimer = 0;
		}
	}
	if (FUN_004c39c0(tp) != 0)
	{
		local_ci->scl.z = GetShadowPos(local_ci->pos.x, local_ci->pos.y, local_ci->pos.z, &local_ci->ang);
	}
	else
	{
		EntryColliList(local_ci);
		ObjectSetupInput(local_ci, 0);
		dsPlay_Dolby_time(0x2e3, (int)local_ci, 1, 0, 2, local_ci);
	}
	ChildIronBallDisplayer(tp);
	if ((local_8g->smode & 4) == 0)
	{
		LoopTaskC(tp);
	}
	local_ci->ang.y += local_8g->ang.y;
}

// FUNCTION: SADX 0x008bd640
void ChildIronRing(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	local_8->counter.ptr = &DAT_05a7ecc0;
	if (FUN_004c39c0(tp) == 0)
		CCL_Init(tp, &object_c_info[1], 1, 4);
	tp->dest = (void (__cdecl *)(struct task *))FUN_008be060;
	tp->exec = ChildIronRingRegular;
	tp->disp = ChildIronRingDisplayer;
}

// FUNCTION: SADX 0x008bd6a0
void ChildIronRingDisplayer(struct task *tp)
{
	struct taskwk *local_10;
	struct taskwk *local_ci;
	struct taskwk *local_8g;

	local_ci = tp->twp;
	local_8g = tp->ptp->twp;
	local_10 = tp->ptp->ptp->twp;
	if ((local_10->smode & 4) != 0)
	{
		return;
	}
	if (loop_count != 0)
	{
		return;
	}
	SaveConstantAttr();
	OffConstantAttr(0, 0x80000);
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_ci->pos);
	if (local_10->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_10->ang.z);
	}
	if (local_10->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_10->ang.x);
	}
	if (local_8g->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8g->ang.y);
	}
	if (local_ci->scl.y != 0.0f && 1)
	{
		njRotateZ(0, 0x4000);
	}
	ds_DrawModelClip((struct NJS_MODEL *)*(int *)((char *)local_ci->counter.l + 4), 1.0f);
	njPopMatrix(1);
	LoadConstantAttr();
}

// FUNCTION: SADX 0x008bd7d0
void ChildIronRingRegular(struct task *tp)
{
	struct NJS_POINT3 u;
	struct taskwk *local_10l;
	struct taskwk *local_ci;
	struct taskwk *local_8g;

	local_ci = tp->twp;
	local_8g = tp->ptp->twp;
	local_10l = tp->ptp->ptp->twp;
	u.y = 0.0f;
	u.x = u.y;
	u.z = local_ci->scl.x;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (local_10l->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_10l->ang.z);
	}
	if (local_10l->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_10l->ang.x);
	}
	if (local_8g->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8g->ang.y);
	}
	njCalcVector(0, &u, &local_ci->pos);
	njAddVector(&local_ci->pos, &local_10l->pos);
	njPopMatrix(1);
	if (FUN_004c39c0(tp) == 0)
	{
		EntryColliList(local_ci);
		ObjectSetupInput(local_ci, 0);
	}
	ChildIronRingDisplayer(tp);
}

// FUNCTION: SADX 0x008bd8f0
void ObjectIronBallJG(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	local_8->counter.l = (unsigned long)&DAT_05a7d924;
	if (FUN_004c39c0(tp) == 0)
	{
		CCL_Init(tp, object_c_info, 1, 4);
	}
	local_8->timer.f = local_8->pos.y;
	local_8->scl.x = fabs(local_8->scl.x);
	local_8->scl.y = fabs(local_8->scl.y);
	tp->dest = FUN_008be060;
	tp->exec = ObjectIronBallJGRegular;
	tp->disp = ObjectIronBallJGDisplayer;
	if (local_8->ang.z == 1)
	{
		local_8->smode = (signed char)colli_timer;
		colli_timer++;
		if (colli_timer > 8)
		{
			colli_timer = 0;
		}
	}
	else
	{
		local_8->smode = -1;
	}
	if ((ssStageNumber << 8 | ssActNumber) == 0x302)
	{
		createMirrorTask(tp);
	}
}

// FUNCTION: SADX 0x008bda10
void ObjectIronBallJGRegular(struct task *tp)
{
	float local_38g;
	float local_34l;
	float local_30j;
	float local_2cg;
	float local_28;
	float local_24;
	float local_20;
	struct Angle3 ang;
	float local_c;
	struct taskwk *local_8gk;

	local_8gk = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	local_8gk->scl.x = fabs(local_8gk->scl.x);
	local_8gk->scl.y = fabs(local_8gk->scl.y);
	switch (local_8gk->mode)
	{
	case 0:
		local_8gk->scl.z += local_8gk->scl.y;
		if (local_8gk->scl.z >= local_8gk->scl.x)
		{
			local_8gk->scl.z = local_8gk->scl.x;
			local_8gk->mode = 1;
			local_8gk->wtimer = 0;
		}
		break;
	case 1:
		if (local_8gk->wtimer++ > 0x1e)
		{
			local_8gk->mode = 2;
			local_8gk->wtimer = 0;
		}
		break;
	case 2:
		local_c = local_8gk->wtimer * 0.1f;
		if (local_c > 4.0f)
		{
			local_c = 4.0f;
		}
		local_8gk->scl.z -= local_c;
		if (local_8gk->scl.z <= 0.0f)
		{
			local_8gk->scl.z = 0.0f;
			local_8gk->mode = 3;
			local_8gk->wtimer = 0;
			FUN_008be280(&local_8gk->pos, 12.0f, 1.0f, 0x10);
			dsPlay_oneshot_Dolby(0x2e4, 0, 0, 0, 0x78, local_8gk);
		}
		else
		{
			local_8gk->wtimer++;
		}
		break;
	default:
		if (local_8gk->wtimer++ > 0x1e)
		{
			local_8gk->mode = 0;
			local_8gk->wtimer = 0;
		}
	}
	if (FUN_004c39c0(tp) == 0)
	{
		if (local_8gk->smode >= 0)
		{
			local_8gk->smode--;
			if (local_8gk->smode == -1)
			{
				local_8gk->smode = 8;
				local_20 = camera_twp->pos.x - local_8gk->pos.x;
				local_28 = camera_twp->pos.y - local_8gk->pos.y;
				local_30j = camera_twp->pos.z - local_8gk->pos.z;
				if ((float)(local_30j * local_30j + (local_28 * local_28 + local_20 * local_20)) < 160000.0f)
				{
					local_2cg = GetShadowPos(local_8gk->pos.x, local_8gk->pos.y + 10.0f, local_8gk->pos.z, &ang);
					local_24 = local_2cg - local_8gk->timer.f;
					if (fabsf((double)local_24) < 8.0f)
					{
						local_8gk->timer.f = local_2cg;
					}
					else
					{
						tp->exec = ObjectIronBallJG_Tobi;
						local_8gk->mode = 0;
					}
				}
			}
		}
		local_8gk->pos.y = local_8gk->scl.z + local_8gk->timer.f;
		EntryColliList(local_8gk);
		ObjectSetupInput(local_8gk, 0);
	}
	else if (loop_count == 0)
	{
		local_8gk->timer.f = local_8gk->pos.y;
		local_34l = local_8gk->scl.z + local_8gk->timer.f;
		njPrintC(0x110011, "-> ROTATION Y");
		njPrintC(0x110012, "=1:Ground Move");
		njPrintC(0x110013, "-> Y TRANS RANGE");
		njPrintC(0x110014, "-> Y TRANS SPEED");
		njPrintC(0x110016, "Be Sure To Land");
		local_38g = local_8gk->scl.x * 0.05f;
		njPushMatrix(0);
		FUN_0067d830(0, local_8gk->pos.x, local_8gk->scl.x * 0.5f + local_8gk->timer.f, local_8gk->pos.z);
		FUN_0067d2d0(0, 1.0f, local_38g, 1.0f);
		SetMaterial(0.1f, 0.4f, 1.0f, 0.2f);
		___dsDrawObject(object_cylinder01);
		njPopMatrix(1);
		njPushMatrix(0);
		FUN_0067d830(0, local_8gk->pos.x, local_34l, local_8gk->pos.z);
		SetMaterial(0.1f, 1.0f, 0.4f, 0.8f);
		___dsDrawObject(object_sphere01);
		njPopMatrix(1);
		ResetMaterial();
	}
	ObjectIronBallJGDisplayer(tp);
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x008bdf40
void ObjectIronBallJGDisplayer(struct task *tp)
{
	float local_1c;
	struct NJS_POINT3 p;
	struct taskwk *local_8gk;

	local_8gk = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	SaveConstantAttr();
	OffConstantAttr(0, 0x80000);
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_8gk->pos);
	if (local_8gk->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8gk->ang.y);
	}
	ds_DrawObjectClip((struct obj *)local_8gk->counter.l, 1.0f);
	njPopMatrix(1);
	LoadConstantAttr();
	p.x = local_8gk->pos.x;
	p.y = local_8gk->timer.f + 0.3f;
	p.z = local_8gk->pos.z;
	local_1c = 2.0f / (1.0f + fabs(local_8gk->pos.y - local_8gk->timer.f) * 0.03f);
	DrawShadow(&local_8gk->ang, &p, local_1c);
}

// FUNCTION: SADX 0x008be060
void FUN_008be060(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
}

// FUNCTION: SADX 0x008be080
void ObjectIronBallJG_Tobi(struct task *tp)
{
	struct taskwk *local_18;
	struct Angle3 ang;

	local_18 = tp->twp;
	switch (local_18->mode)
	{
	case 0:
		local_18->mode = 1;
		local_18->ang.x = (long)((float)(rand() / 32768.0) * 360.0 * 65536.0 / 360.0);
		local_18->scl.y = 2.4f;
		local_18->wtimer = 0x78;
		ObjectIronBallJGDisplayer(tp);
		break;
	case 1:
		local_18->smode--;
		if (local_18->smode == -1)
		{
			local_18->smode = 8;
			local_18->timer.f = GetShadowPos(local_18->pos.x, local_18->pos.y, local_18->pos.z, &ang);
		}
		local_18->ang.y += 0x444;
		local_18->wtimer--;
		if (local_18->wtimer <= 0)
		{
			local_18->mode = 4;
		}
		local_18->scl.x = 2.0f * njSin(local_18->ang.x);
		local_18->scl.z = 2.0f * njCos(local_18->ang.x);
		local_18->scl.y -= 0.12f;
		local_18->pos.x += local_18->scl.x;
		local_18->pos.y += local_18->scl.y;
		local_18->pos.z += local_18->scl.z;
		if (local_18->timer.f >= local_18->pos.y)
		{
			local_18->scl.y *= -0.8f;
		}
		ObjectIronBallJGDisplayer(tp);
		break;
	case 4:
		DeadOut(tp);
	}
}

// FUNCTION: SADX 0x008be280
void FUN_008be280(struct NJS_POINT3 *param_1, float param_2, float param_3, int param_4)
{
	unsigned char local_41;
	struct NJS_POINT3 local_40m;
	struct NJS_POINT3 local_34l;
	struct NJS_POINT3 local_28;
	struct NJS_POINT3 local_1c;
	int local_ci;
	int local_8g;

	local_28.x = 0.0f;
	local_28.y = 0.25f;
	local_28.z = 2.0f;
	local_1c.x = 0.0f;
	local_1c.y = 0.0f;
	local_1c.z = 0.0f;
	local_ci = 0x10000 / (unsigned char)param_4;
	local_8g = 0;
	local_1c.z = param_2;
	njPushMatrix(0);
	njUnitMatrix(0);
	local_28.y *= param_3;
	local_28.z *= param_3;
	for (local_41 = 0; local_41 < (unsigned char)param_4; local_41++)
	{
		if (local_8g != 0)
		{
			njRotateY(0, (unsigned short)local_8g);
		}
		njCalcPoint(0, &local_1c, &local_40m);
		njCalcVector(0, &local_28, &local_34l);
		local_40m.x += param_1->x;
		local_40m.y += param_1->y;
		local_40m.z += param_1->z;
		CreateSmoke(&local_40m, &local_34l, param_3);
		local_8g += local_ci;
	}
	njPopMatrix(1);
}
