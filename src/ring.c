#include "decls.h"
#include <math.h>
#include <stdlib.h>

// GLOBAL: SADX 0x05edbcd4
static struct NJS_SPRITE sprite_ring;

// GLOBAL: SADX 0x02639cd8
static struct CCL_INFO ring_colli_info[1];
void RingNumRunning(float xpos, float ypos, float zpos, int num);
extern struct NJS_TEXLIST texlist_ring;
extern struct NJS_TEXANIM anim_ring[1];
extern int loop_count;
extern float late_z_ofs___;
extern int late_suimen_draw_flag;
extern struct NJS_MODEL model_obj_ring_ring[];
extern int colli_timer;

// FUNCTION: SADX 0x005a6b00
void InitRing()
{
	colli_timer = 0;
}

// FUNCTION: SADX 0x005a6b10
void Ring(struct task *tp)
{
	float local_2cg;
	float local_28;
	float local_24;
	float local_20;
	struct task *local_1c;
	float local_18;
	struct taskwk *local_14;
	struct taskwk *local_10;
	struct task *local_ci;
	struct task *local_8g;

	local_10 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		local_10->timer.b[1] = 1;
		return;
	}
	switch (local_10->mode)
	{
	case 0:
		local_10->mode = 4;
		return;
	case 4:
		local_10->mode = 5;
		return;
	case 5:
		CCL_Init(tp, ring_colli_info, 1, 7);
		if (local_10->scl.x == -1.0f)
		{
			local_10->smode = (signed char)colli_timer;
			colli_timer++;
			if (colli_timer > 8)
			{
				colli_timer = 0;
			}
		}
		else
		{
			local_10->smode = -1;
		}
		if (local_10->scl.x != -7777777.0f)
		{
			local_10->scl.y = GetShadowPos(local_10->pos.x, local_10->pos.y, local_10->pos.z, &local_10->ang);
		}
		else
		{
			local_10->scl.y = -1000000.0f;
		}
		local_10->mode = 1;
		local_10->counter.f = 0.0f;
		local_10->scl.x = -2.0f;
		local_10->scl.z = -4.0f;
		local_10->id = 0xb;
		tp->dest = (void (*)( task *))FUN_005b5aa0;
		tp->disp = RingDraw;
		FUN_005a7e10((struct NJS_TEXLIST *)local_10, (int)&sprite_ring);
		return;
	case 1:
		if (CheckEditMode() == 0 && (local_10->cwp->flag & 1) != 0)
		{
			local_10->mode = 2;
			if ((GetPlayerWorkPointer(0)->item & 0x4000) == 0)
			{
				local_8g = GetPlayerTaskPointer(0);
				local_ci = GetPlayerTaskPointer(1);
				if (local_10->cwp->hit_cwp->mytask == local_8g || (local_10->cwp->hit_cwp->mytask == local_ci && local_ci->twp->counter.b[1] == 2 && local_ci->twp->counter.b[0] == 1))
				{
					AddNumRing(1);
					dsPlay_oneshot(7, 0, 0, 0);
				}
				if (GetPlayerNumber() == 6 && local_10->cwp->hit_cwp->mytask->twp->counter.l != 0 && local_8g->twp != 0 && local_10->cwp->hit_cwp->mytask->twp->counter.l == (int)local_8g->twp)
				{
					AddNumRing(1);
					dsPlay_oneshot(7, 0, 0, 0);
				}
				if (GetPlayerTaskPointer(0)->twp->counter.b[1] == 7 && CCL_IsHitBullet(local_10) != 0)
				{
					AddNumRing(1);
					dsPlay_oneshot(7, 0, 0, 0);
				}
			}
			tp->disp = RingDoneDisplayer;
		}
		if (CheckEditMode() == 0 && PlayerVacumedRing(local_10) == 0)
		{
			EntryColliList(local_10);
			local_10->ang.y += 0x16c;
		}
		if (local_10->smode >= 0)
		{
			local_10->smode--;
			if (local_10->smode == -1)
			{
				local_10->smode = 8;
				local_18 = camera_twp->pos.x - local_10->pos.x;
				local_24 = camera_twp->pos.y - local_10->pos.y;
				local_2cg = camera_twp->pos.z - local_10->pos.z;
				if ((float)(local_2cg * local_2cg + (local_24 * local_24 + local_18 * local_18)) < 160000.0f)
				{
					local_28 = GetShadowPos(local_10->pos.x, local_10->pos.y, local_10->pos.z, &local_10->ang);
					local_20 = local_28 - local_10->scl.y;
					if (fabsf((double)local_20) < 8.0f)
					{
						local_10->scl.y = local_28;
						local_10->pos.y += local_20;
					}
					else
					{
						local_10->mode = 3;
						local_1c = CreateElementalTask(0xa, 2, Tobitiri);
						if (local_1c != 0)
						{
							local_14 = local_1c->twp;
							local_14->pos = local_10->pos;
							local_14->pos.y -= 10.0f;
							local_14->ang.y = (long)((float)(rand() / 32768.0) * 360.0 * 65536.0 / 360.0);
						}
					}
				}
			}
		}
		RingDraw(tp);
		return;
	case 2:
		RingDone(local_10);
		return;
	case 3:
		if (tp->ocp != 0)
		{
			DeadOut(tp);
			return;
		}
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x005a7030
void RingDraw(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	if (dsCheckViewV(&local_8->pos, 20.0f) == 0)
	{
		return;
	}
	if (local_8->btimer < 0x32)
	{
		if (local_8->scl.y != -1000000.0f)
		{
			StaticShadow(local_8, local_8->scl.y);
		}
	}
	SaveConstantAttr();
	OffConstantAttr(0, 0x80000);
	SetRegularTexture();
	njPushMatrix(0);
	FUN_0067d830(0, local_8->pos.x, local_8->pos.y, local_8->pos.z);
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8->ang.y);
	}
	if (late_suimen_draw_flag != 0)
	{
		late_z_ofs___ = 32.0f;
		late_DrawModel(model_obj_ring_ring, 1);
		late_z_ofs___ = 0.0f;
	}
	else
	{
		___dsDrawModel(model_obj_ring_ring);
	}
	njPopMatrix(1);
	LoadConstantAttr();
}

// FUNCTION: SADX 0x005a7160
void RingDoneDisplayer(struct task *tp)
{
	RingDone(tp->twp);
}

// FUNCTION: SADX 0x005a7180
void RingDone(struct taskwk *twp)
{
	float local_24;
	float local_20;
	int local_1c;
	float local_18;
	long texnum[3];

	if (ChkPause() == 0)
	{
		twp->counter.f += 0.8f;
		twp->scl.x += 0.8f;
		twp->scl.z += 0.8f;
	}
	if (loop_count != 0)
	{
		return;
	}
	ResetMaterial();
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	___njSetTexture(&texlist_ring);
	texnum[0] = (long)twp->counter.f;
	texnum[1] = (long)twp->scl.x;
	texnum[2] = (long)twp->scl.z;
	for (local_1c = 0; local_1c < 3; local_1c++)
	{
		if (texnum[local_1c] < 7.0f && texnum[local_1c] >= 0)
		{
			local_20 = texnum[local_1c] * 0.05f;
			local_24 = texnum[local_1c] * 0.5f * 0.1f;
			local_18 = fabs(local_24);
			njPushMatrix(0);
			FUN_0067d830(0, twp->pos.x - local_1c * 2.0f, twp->pos.y - local_20 * 3.0f, twp->pos.z - local_1c * 2.0f);
			if (camera_twp->ang.y != 0)
			{
				njRotateY(0, (unsigned short)camera_twp->ang.y);
			}
			if (camera_twp->ang.x != 0)
			{
				njRotateX(0, (unsigned short)camera_twp->ang.x);
			}
			FUN_0067d2d0(0, local_18, local_18, local_18);
			___njDrawSprite3D(&sprite_ring, texnum[local_1c], 0x29);
			njPopMatrix(1);
		}
	}
	if (texnum[2] > 7.0f)
	{
		twp->mode = 3;
	}
}

// FUNCTION: SADX 0x005a73c0
void DamegeRingScatter(unsigned char pno)
{
	int local_18;
	struct task *local_14;
	int local_10;
	float local_ci;
	struct taskwk *local_8g;

	local_18 = 0;
	local_10 = 0;
	local_ci = (float)(rand() / 32768.0) * 360.0;
	local_18 = GetNumRing();
	if (pno == 0)
	{
		if (local_18 > 0x14)
		{
			local_18 = 0x14;
		}
		else if (local_18 == 0)
		{
			KillHimP(0);
			if (GetPlayerNumber() == 6)
			{
				dsPlay_oneshot(0x597, 0, 0, 0);
			}
			else
			{
				dsPlay_oneshot(0x17, 0, 0, 0);
			}
			return;
		}
		ResetNumRing();
		for (local_10 = 0; local_10 < local_18; local_10++)
		{
			local_14 = CreateElementalTask(0xa, 2, Tobitiri);
			if (local_14 != 0)
			{
				local_8g = local_14->twp;
				if (playertwp[0] != 0)
				{
					local_8g->pos = playertwp[0]->pos;
				}
				else
				{
					local_8g->pos.z = 0.0f;
					local_8g->pos.x = 0.0f;
				}
				local_8g->ang.y = (long)((local_10 * 0x168 / local_18 + local_ci) * 65536.0 / 360.0);
			}
		}
		dsPlay_oneshot(0, 0, 0, 0);
	}
}

// FUNCTION: SADX 0x005a7530
void Tobitiri(struct task *tp)
{
	struct NJS_POINT3 local_80;
	struct NJS_POINT3 local_74;
	struct NJS_POINT3 local_68n;
	struct NJS_POINT3 local_5c;
	struct NJS_POINT3 local_50k;
	struct NJS_POINT3 local_44;
	struct NJS_POINT3 local_38n;
	struct NJS_POINT3 local_2c;
	float local_1cm;
	struct anywk *local_18;
	struct taskwk *local_14;
	int local_10;
	float local_ci;
	float local_8g;

	local_8g = 0.0f;
	local_1cm = 0.0f;
	local_10 = 0;
	local_14 = tp->twp;
	local_18 = tp->awp;
	switch (local_14->mode)
	{
	case 0:
		local_18->work.f[0] = local_14->pos.y - 100.0f;
		local_18->work.f[1] = colli_timer;
		colli_timer++;
		if (colli_timer > 8)
		{
			colli_timer = 0;
		}
		CCL_Init(tp, ring_colli_info, 1, 7);
		tp->dest = (void (*)( task *))FUN_005b5aa0;
		local_14->mode = 1;
		local_14->pos.y += 10.0f;
		local_14->scl.x = 0.3f;
		local_14->scl.z = 0.3f;
		local_14->scl.y = 4.6f;
		local_14->value.f = 1.0f;
		local_14->counter.f = (int)((float)(rand() / 32768.0) * 360.0 * 65536.0 / 360.0);
		local_14->wtimer = 0;
		local_14->smode = 0;
		local_14->timer.f = 1.0f;
		local_14->id = 0xb;
		return;
	case 1:
		if ((local_14->cwp->flag & 1) != 0)
		{
			local_14->cwp->flag &= ~1;
			local_14->counter.f = 0.0f;
			local_14->scl.x = -2.0f;
			local_14->scl.z = -4.0f;
			FUN_005a7e10((struct NJS_TEXLIST *)local_14, (int)&sprite_ring);
			local_14->pos.y += 3.44f;
			local_14->mode = 4;
			if ((GetPlayerWorkPointer(0)->item & 0x4000) == 0 && local_14->cwp->hit_cwp->mytask == GetPlayerTaskPointer(0))
			{
				AddNumRing(1);
				dsPlay_oneshot(7, 0, 0, 0);
			}
			return;
			tp->disp = RingDoneDisplayer;
		}
		local_18->work.f[1] -= 1.0f;
		if (local_18->work.f[1] < 0.0f)
		{
			local_18->work.f[1] = 8.0f;
			local_18->work.f[0] = GetShadowPos(local_14->pos.x, local_14->pos.y + 6.88f, local_14->pos.z, &local_14->ang);
			if (local_18->work.f[0] == -1000000.0f)
			{
				local_18->work.f[0] = local_14->pos.y - 100.0f;
			}
		}
		local_14->wtimer++;
		local_14->scl.x = njSin(local_14->ang.y) * 0.3f;
		local_14->scl.z = njCos(local_14->ang.y) * 0.3f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if (local_14->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_14->ang.z);
		}
		if (local_14->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_14->ang.x);
		}
		if (local_14->value.f >= 0.2f)
		{
			local_14->pos.x = local_14->scl.x * local_14->value.f + local_14->pos.x;
			local_14->pos.z = local_14->scl.z * local_14->value.f + local_14->pos.z;
		}
		else
		{
			local_14->timer.f += 0.08f;
			if (local_14->timer.f < 2.4f)
			{
				local_14->pos.x = 0.3f / local_14->timer.f * local_14->scl.x + local_14->pos.x;
				local_14->pos.z = 0.3f / local_14->timer.f * local_14->scl.z + local_14->pos.z;
			}
			else if (local_14->timer.f >= 13.0f)
			{
				local_2c.x = 0.0f;
				local_2c.y = 6.88f;
				local_2c.z = 0.0f;
				njCalcVector(0, &local_2c, &local_38n);
				local_8g = local_38n.x;
				local_1cm = local_38n.z;
			}
			local_14->mode = 2;
			local_14->value.f = local_18->work.f[0];
			local_14->scl.x = local_8g;
			local_14->scl.z = local_1cm;
			njPopMatrix(1);
			return;
		}
		if (local_14->scl.y >= 0.0f)
		{
			local_14->pos.y = (local_14->scl.y - local_14->wtimer / 3.0f) / 3.0f + local_14->pos.y;
		}
		else
		{
			local_14->pos.y = local_18->work.f[0];
		}
		local_44.x = 0.0f;
		local_44.y = 3.44f;
		local_44.z = 0.0f;
		njCalcVector(0, &local_44, &local_50k);
		local_8g = local_50k.x;
		local_1cm = local_50k.z;
		if (local_18->work.f[0] >= local_14->pos.y)
		{
			local_14->value.f -= 0.04f;
			local_14->scl.y -= 0.28f;
			local_14->wtimer = 0;
		}
		local_5c.x = 0.0f;
		local_5c.y = 1.0f;
		local_5c.z = 0.0f;
		njCalcVector(0, &local_5c, &local_68n);
		if (local_68n.y < 0.7f)
		{
			local_74.x = local_14->scl.x;
			local_74.y = 1.0f;
			local_74.z = local_14->scl.z;
			njCalcPoint(0, &local_74, &local_80);
			local_14->ang.y = (long)(atan2((double)local_80.x, (double)local_80.z) * 65536.0 / 6.283184);
		}
		njPopMatrix(1);
		local_14->smode++;
		if (local_14->smode > 0x2e)
		{
			local_14->smode = 0x2f;
			local_ci = local_14->pos.y;
			local_14->pos.y += 3.44f;
			EntryColliList(local_14);
			local_14->pos.y = local_ci;
		}
		RingDrawShadow(tp, local_18->work.f[0], local_8g, local_1cm);
		tp->disp = dispTobitiri0;
		return;
	case 2:
		if ((local_14->cwp->flag & 1) != 0)
		{
			local_14->cwp->flag &= ~1;
			local_14->mode = 4;
			local_14->counter.f = 0.0f;
			local_14->scl.x = -2.0f;
			local_14->scl.z = -4.0f;
			FUN_005a7e10((struct NJS_TEXLIST *)local_14, (int)&sprite_ring);
			local_14->pos.y += 3.44f;
			if ((GetPlayerWorkPointer(0)->item & 0x4000) == 0)
			{
				AddNumRing(1);
				dsPlay_oneshot(7, 0, 0, 0);
			}
			tp->disp = RingDoneDisplayer;
			return;
		}
		local_ci = local_14->pos.y;
		local_8g = local_14->pos.x;
		local_1cm = local_14->pos.z;
		local_14->pos.y += 3.44f;
		local_14->pos.x += local_14->scl.x;
		local_14->pos.z += local_14->scl.z;
		EntryColliList(local_14);
		local_14->pos.y = local_ci;
		local_14->pos.x = local_8g;
		local_14->pos.z = local_1cm;
		local_14->wtimer++;
		if ((GetGlobalTime() & 2) != 0)
		{
			RingDrawShadow(tp, (local_14->value.f), (local_14->scl.x), (local_14->scl.z));
		}
		if (local_14->wtimer >= 0x64)
		{
			local_14->mode = 3;
		}
		tp->disp = dispTobitiri1;
		return;
	case 4:
		RingDone(local_14);
		return;
	case 3:
		DestroyTask(tp);
	}
}

// FUNCTION: SADX 0x005a7d60
void dispTobitiri0(struct task *tp)
{
	struct NJS_POINT3 v;
	struct anywk *local_18;
	local_18 = tp->awp;
	v.x = 0.0;
	v.y = 3.44;
	v.z = 0.0;
	njCalcVector(0, &v, &v);
	RingDrawShadow(tp, *(float *)local_18, v.x, v.z);
}

// FUNCTION: SADX 0x005a7dd0
void dispTobitiri1(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	RingDrawShadow(tp, (local_8->value.f), (local_8->scl.x), (local_8->scl.z));
}

// FUNCTION: SADX 0x005a7e10
void FUN_005a7e10(struct NJS_TEXLIST *param_1, int param_2)
{
	*(struct NJS_TEXLIST **)((char *)param_2 + 0x18) = &texlist_ring;
	*(struct NJS_TEXANIM **)((char *)param_2 + 0x1c) = (struct NJS_TEXANIM *)&anim_ring;
	*(float *)((char *)param_2 + 0xc) = 1.0f;
	*(float *)((char *)param_2 + 0x10) = 1.0f;
	*(float *)((char *)param_2 + 8) = 0.0f;
	*(float *)((char *)param_2 + 4) = 0.0f;
	*(float *)param_2 = 0.0f;
}

// FUNCTION: SADX 0x005a7e50
void RingDrawShadow(struct task *tp, float tempy, float pushx, float pushz)
{
	struct taskwk *local_cg;
	float local_8g;

	local_cg = tp->twp;
	local_8g = 1.0f;
	local_8g /= 1.0f + fabs(local_cg->pos.y - tempy) * 0.03f;
	SetRegularTexture();
	njPushMatrix(0);
	FUN_0067d830(0, local_cg->pos.x, tempy + 0.4f, local_cg->pos.z);
	if (local_cg->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_cg->ang.z);
	}
	if (local_cg->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_cg->ang.x);
	}
	FUN_0067d2d0(0, local_8g, local_8g, local_8g);
	late_DrawShadowObject(object_shadow, local_8g);
	njPopMatrix(1);
	SaveConstantAttr();
	OffConstantAttr(0, 0x80000);
	if (ChkPause() == 0)
	{
		local_cg->counter.f += 5.0f;
	}
	njPushMatrix(0);
	FUN_0067d830(0, local_cg->pos.x, local_cg->pos.y + 3.44f, local_cg->pos.z);
	UNKNOWN_ROTATE_Y_MACRO(0, (int)(local_cg->counter.f * 65536.0 / 360.0));
	___dsDrawModel(model_obj_ring_ring);
	njPopMatrix(1);
	LoadConstantAttr();
}

// FUNCTION: SADX 0x005a8020
long PlayerVacumedRing(struct taskwk *twp)
{
	struct NJS_POINT3 local_34l;
	float local_28;
	struct NJS_POINT3 local_24;
	struct playerwk *local_14;
	float local_10;
	struct taskwk *local_ci;
	struct task *local_8g;

	local_10 = 0.0f;
	local_8g = GetPlayerTaskPointer(0);
	if (local_8g != 0)
	{
		local_ci = local_8g->twp;
	}
	else
	{
		return 0;
	}
	local_14 = GetPlayerWorkPointer(0);
	if (local_14 == 0)
	{
		return 0;
	}
	if ((local_14->item & 2) == 0)
	{
		return 0;
	}
	local_10 = njSqrt((twp->pos.x - local_ci->pos.x) * (twp->pos.x - local_ci->pos.x) + (twp->pos.y - local_ci->pos.y) * (twp->pos.y - local_ci->pos.y) + (twp->pos.z - local_ci->pos.z) * (twp->pos.z - local_ci->pos.z));
	if (local_10 < 50.0f || twp->wtimer >= 1)
	{
		local_24.y = 7.0f;
		local_24.x = 0.0f;
		local_24.z = 0.0f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if (local_ci->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_ci->ang.z);
		}
		if (local_ci->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_ci->ang.x);
		}
		if (local_ci->ang.y != 0)
		{
			njRotateY(0, (unsigned short)local_ci->ang.y);
		}
		njCalcPoint(0, &local_24, &local_24);
		njPopMatrix(1);
		local_24.x += local_ci->pos.x;
		local_24.y += local_ci->pos.y;
		local_24.z += local_ci->pos.z;
		if (local_10 > 50.0f)
		{
			local_10 = 50.0f;
		}
		local_28 = local_10 * 1.3f / 50.0f;
		if (local_28 > 5.0f)
		{
			local_28 = 5.0f;
		}
		else if (local_28 < 0.85f)
		{
			local_28 = 0.85f;
		}
		local_14 = GetPlayerWorkPointer(0);
		if (local_14 != 0)
		{
			local_34l.x = local_14->spd.x;
			local_34l.y = local_14->spd.y;
			local_34l.z = local_14->spd.z;
			local_28 = (1.0f + njScalor(&local_34l) * 0.5f) * local_28;
		}
		CalcAdvanceAsPossible(&twp->pos, &local_24, local_28, &twp->pos);
		twp->wtimer++;
	}
	twp->counter.f += 3.0f;
	EntryColliList(twp);
	return 1;
}

// FUNCTION: SADX 0x005a82d0
void RingNumRunning(float xpos, float ypos, float zpos, int num)
{
	struct task *local_14;
	int local_10;
	float local_ci;
	struct taskwk *local_8g;

	local_ci = (float)(rand() / 32768.0) * 360.0;
	for (local_10 = 0; local_10 < num; local_10++)
	{
		local_14 = CreateElementalTask(0xa, 2, Tobitiri);
		if (local_14 != 0)
		{
			local_8g = local_14->twp;
			local_8g->pos.x = xpos;
			local_8g->pos.y = ypos;
			local_8g->pos.z = zpos;
			local_8g->ang.y = (long)((local_10 * 0x168 / num + local_ci) * 65536.0 / 360.0);
		}
	}
}
