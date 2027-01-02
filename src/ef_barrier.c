#include "decls.h"
#include <stdlib.h>
extern struct NJS_TEXLIST texlist_muteki[8];
extern struct NJS_MODEL DAT_05a7989c;
extern struct NJS_TEXLIST texlist_barrier_cup[2];
extern struct NJS_MODEL DAT_05a6401c;
extern struct NJS_TEXLIST texlist_muteki_sphere[1];
extern struct NJS_MODEL DAT_05a79e44;
extern int loop_count;
extern struct NJS_MODEL DAT_05a6005c;

// FUNCTION: SADX 0x005b4c50
void EffectThunderBarrier(struct task *tp)
{
	dsPlay_oneshot(6, 0, 0, 0);
	tp->dest = (void (*)(struct task *))FUN_005b5aa0;
	tp->exec = TBarrier;
	TBarrier(tp);
}

// FUNCTION: SADX 0x005b4c90
void TBarrier(struct task *tp)
{
	struct taskwk *local_14;
	struct task *local_10;
	struct taskwk *local_ci;
	struct taskwk *local_8g;

	local_ci = tp->twp;
	local_8g = playertwp[local_ci->counter.b[0]];
	if (local_8g == 0 || (GetPlayerWorkPointer(0)->item & 2) == 0)
	{
		FreeTask(tp);
		return;
	}
	EffBarrierPosSet(local_ci, local_8g);
	if ((float)(rand() / 32768.0) > 0.7f)
	{
		local_10 = CreateChildTask(2, ThunderB, tp);
		if (local_10 != 0)
		{
			local_14 = local_10->twp;
			local_14->ang.x = (long)((float)(rand() / 32768.0) * 65536.0);
			local_14->ang.y = (long)((float)(rand() / 32768.0) * 65536.0);
			local_14->value.f = 1.0f;
			local_10->disp = TBarrierDisp;
		}
	}
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x005b4db0
void EffBarrierPosSet(struct taskwk *twp, struct taskwk *ptwp)
{
	struct NJS_POINT3 u;

	u.z = 0.0f;
	u.y = u.z;
	u.x = u.y;
	twp->scl.x = ptwp->scl.x;
	twp->scl.y = GetPlayerWorkPointer(0)->p.height * 0.5f * 1.2f * twp->scl.x;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	njTranslateV(0, &ptwp->pos);
	if (ptwp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)ptwp->ang.z);
	}
	if (ptwp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)ptwp->ang.x);
	}
	FUN_0067d830(0, 0.0f, twp->scl.y, 0.0f);
	njCalcPoint(0, &u, &twp->pos);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005b4eb0
void ThunderB(struct task *tp)
{
	struct taskwk *local_cg;
	struct taskwk *local_8g;

	local_cg = tp->twp;
	local_8g = tp->ptp->twp;
	if (local_cg->btimer++ > 0xa)
	{
		if (local_cg->value.f <= 0.0f)
		{
			FreeTask(tp);
			return;
		}
		else
		{
			if (local_cg->value.f > 0.5f)
			{
				local_cg->value.f = 0.5f;
			}
			local_cg->value.f -= 0.025f;
		}
	}
	else
	{
		local_cg->counter.b[0] = (int)((float)(rand() / 32768.0) * 16.0f);
		local_cg->counter.b[1] = (int)((float)(rand() / 32768.0) * 3.0f);
	}
	local_cg->pos = local_8g->pos;
	local_cg->scl.x = local_8g->scl.y * 0.2f;
	TBarrierDisp(tp);
}

// FUNCTION: SADX 0x005b4fd0
void TBarrierDisp(struct task *tp)
{
	short local_3c;
	signed char local_35k;
	int local_34m;
	float local_30g;
	union NJS_COLOR local_2c[4];
	struct taskwk *local_18;
	struct NJS_POINT3COL pc;

	local_18 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	___njColorBlendingMode(0, 0xa);
	___njColorBlendingMode(1, 0xa);
	njPushMatrix(0);
	local_30g = local_18->value.f - 1.0f;
	SetMaterial(0.0f, local_30g, local_30g, local_30g);
	local_34m = local_18->counter.b[1];
	___njSetTexture(&texlist_tbarrier_cup[local_34m]);
	njTranslateV(0, &local_18->pos);
	if (local_18->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_18->ang.y);
	}
	if (local_18->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_18->ang.x);
	}
	FUN_0067d2d0(0, local_18->scl.x, local_18->scl.x, local_18->scl.x);
	ef_barrier_DrawModel(&DAT_05a6005c);
	ResetMaterial();
	pc.p = tp4;
	pc.col = tc4;
	pc.tex = local_2c;
	pc.num = 4;
	if ((local_18->counter.b[0] & 1) != 0)
	{
		local_3c = 0x80;
	}
	else
	{
		local_3c = 0;
	}
	local_2c[0].tex.u = local_3c;
	local_2c[0].tex.v = 0;
	local_2c[1].tex.u = local_3c + 0x7f;
	local_2c[1].tex.v = 0;
	local_2c[2].tex.u = local_3c;
	local_2c[2].tex.v = 0xff;
	local_2c[3].tex.u = local_3c + 0x7f;
	local_2c[3].tex.v = 0xff;
	local_35k = (unsigned char)(local_18->value.f * 255.0f);
	tc4[0].argb.r = local_35k;
	tc4[0].argb.g = tc4[0].argb.r;
	tc4[0].argb.b = tc4[0].argb.g;
	tc4[1].argb.r = local_35k;
	tc4[1].argb.g = tc4[1].argb.r;
	tc4[1].argb.b = tc4[1].argb.g;
	tc4[2].argb.r = local_35k;
	tc4[2].argb.g = tc4[2].argb.r;
	tc4[2].argb.b = tc4[2].argb.g;
	tc4[3].argb.r = local_35k;
	tc4[3].argb.g = tc4[3].argb.r;
	tc4[3].argb.b = tc4[3].argb.g;
	local_34m = local_18->counter.b[0] / 2;
	___njSetTexture(&texlist_tbarrier[local_34m]);
	___njSetTextureNum(0);
	late_DrawTriangle3D(&pc, 4, 0x80000062, 4);
	njPopMatrix(1);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x005b5280
void ef_barrier_DrawModel(struct NJS_MODEL *mdl)
{
	int local_14;
	int local_10;
	int local_ci;
	float local_8g;

	local_ci = ssStageNumber << 8 | ssActNumber;
	local_10 = (unsigned char)(local_ci >> 8);
	local_14 = (unsigned char)local_ci;
	local_8g = 20048.0f;
	switch (local_10)
	{
		break;
	case 3:
		if (local_14 == 2)
		{
			local_8g = 0.0f;
		}
	}
	late_z_ofs___ = local_8g;
	late_DrawModel(mdl, 4);
	late_z_ofs___ = 0.0f;
}

// FUNCTION: SADX 0x005b5300
void EffectBarrier(struct task *tp)
{
	dsPlay_oneshot(6, 0, 0, 0);
	tp->dest = (void (*)(struct task *))FUN_005b5aa0;
	tp->exec = NBarrier;
	NBarrier(tp);
}

// FUNCTION: SADX 0x005b5340
void NBarrier(struct task *tp)
{
	struct taskwk *local_14;
	struct task *local_10;
	struct taskwk *local_ci;
	struct taskwk *local_8g;

	local_ci = tp->twp;
	local_8g = playertwp[local_ci->counter.b[0]];
	if (local_8g == 0 || (GetPlayerWorkPointer(0)->item & 1) == 0)
	{
		FreeTask(tp);
		return;
	}
	EffBarrierPosSet(local_ci, local_8g);
	local_10 = CreateChildTask(2, NormalB, tp);
	if (local_10 != 0)
	{
		local_14 = local_10->twp;
		local_14->ang.x = (long)((float)(rand() / 32768.0) * 65536.0);
		local_14->ang.y = (long)((float)(rand() / 32768.0) * 65536.0);
		local_10->disp = NBarrierDisp;
	}
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x005b5430
void NormalB(struct task *tp)
{
	struct taskwk *local_cg;
	struct taskwk *local_8g;

	local_cg = tp->twp;
	local_8g = tp->ptp->twp;
	if (local_cg->btimer >= 0x1e)
	{
		FreeTask(tp);
	}
	else
	{
		local_cg->pos = local_8g->pos;
		local_cg->scl.x = local_8g->scl.y * 0.2f;
		NBarrierDisp(tp);
		local_cg->btimer++;
	}
}

// FUNCTION: SADX 0x005b54c0
void NBarrierDisp(struct task *tp)
{
	int local_cg;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	njPushMatrix(0);
	local_cg = local_8g->btimer >> 1;
	___njSetTexture(&texlist_barrier_cup[local_cg]);
	njTranslateV(0, &local_8g->pos);
	if (local_8g->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8g->ang.y);
	}
	if (local_8g->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_8g->ang.x);
	}
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	FUN_0067d2d0(0, local_8g->scl.x, local_8g->scl.x, local_8g->scl.x);
	ef_barrier_DrawModel(&DAT_05a6401c);
	njPopMatrix(1);
	ResetMaterial();
}

// FUNCTION: SADX 0x005b55c0
void EffectMuteki(struct task *tp)
{
	tp->dest = (void (*)(struct task *))FUN_005b5aa0;
	tp->exec = MutekiDisp;
	tp->exec = Muteki;
	Muteki(tp);
}

// FUNCTION: SADX 0x005b55f0
void MutekiDisp(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	njPushMatrix(0);
	___njSetTexture(&texlist_muteki_sphere[0]);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8->ang.y);
	}
	if (local_8->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_8->ang.x);
	}
	FUN_0067d2d0(0, local_8->scl.x, local_8->scl.x, local_8->scl.x);
	ef_barrier_DrawModel(&DAT_05a79e44);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005b56b0
void Muteki(struct task *tp)
{
	struct taskwk *local_1c;
	struct task *local_18;
	struct taskwk *local_14;
	struct playerwk *local_10;
	struct taskwk *local_ci;
	int local_8g;

	local_14 = tp->twp;
	local_ci = playertwp[local_14->counter.b[0]];
	local_10 = GetPlayerWorkPointer(0);
	if (local_ci == 0 || local_14->timer.l++ > 0x4ec)
	{
		local_10->item &= ~0x8000;
		FreeTask(tp);
		return;
	}
	else
	{
		local_10->item |= 0x8000;
	}
	EffBarrierPosSet(local_14, local_ci);
	for (local_8g = 3; local_8g > 0; local_8g--)
	{
		if ((float)(rand() / 32768.0) > 0.7f)
		{
			local_18 = CreateChildTask(2, CMuteki, tp);
			if (local_18 != 0)
			{
				local_1c = local_18->twp;
				local_1c->ang.x = (long)((float)(rand() / 32768.0) * 65536.0);
				local_1c->ang.y = (long)((float)(rand() / 32768.0) * 65536.0);
				local_18->disp = CMutekiDisp;
			}
		}
	}
	MutekiDisp(tp);
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x005b5830
void CMuteki(struct task *tp)
{
	struct taskwk *local_cg;
	struct taskwk *local_8g;
	local_cg = tp->twp;
	local_8g = tp->ptp->twp;
	if (local_cg->btimer >= 0x20)
	{
		FreeTask(tp);
		return;
	}
	local_cg->pos = local_8g->pos;
	local_cg->scl.x = local_8g->scl.y * 0.2f;
	CMutekiDisp(tp);
	local_cg->btimer++;
}

// FUNCTION: SADX 0x005b58c0
void CMutekiDisp(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	{
		int local_c;

		njPushMatrix(0);
		local_c = (local_8->btimer >> 1) & 7;
		___njSetTexture(&texlist_muteki[local_c]);
		njTranslateV(0, &local_8->pos);
		if (local_8->ang.y != 0)
		{
			njRotateY(0, (Uint16)local_8->ang.y);
		}
		if (local_8->ang.x != 0)
		{
			njRotateX(0, (Uint16)local_8->ang.x);
		}
		FUN_0067d2d0(0, local_8->scl.x, local_8->scl.x, local_8->scl.x);
		ef_barrier_DrawModel(&DAT_05a7989c);
		njPopMatrix(1);
	}
}
