#include "decls.h"
#include <math.h>

extern int DAT_05a7c4c8;
extern int DAT_05a7c91c;
extern struct NJS_MODEL DAT_05a7ca14;
extern int DAT_05a7ce7c;
extern int DAT_05a7d480;
extern int DAT_05a7d6ac;

// FUNCTION: SADX 0x008be850
void ObjectSpring(struct task *tp)
{
	float local_14;
	unsigned char local_dg;
	struct taskwk *local_ci;
	struct task *local_8g;

	local_ci = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	switch (local_ci->mode)
	{
	case 0:
		tp->dest = (void (*)( task *))FUN_005b5aa0;
		tp->disp = DrawSpring;
		CCL_Init(tp, spr_colli_info, 1, 4);
		local_ci->cwp->flag |= 0x40;
		local_ci->scl.x = 180.0f;
		local_ci->scl.z = 0.0f;
		local_ci->value.f = 0.5f;
		local_ci->mode = 1;
		return;
	case 1:
		local_14 = njSin((long)(local_ci->scl.x * 65536.0 / 360.0)) * local_ci->value.f;
		local_ci->counter.f = -fabs(local_14);
		if (FUN_004c39c0(tp) != 0)
		{
			njPrintC(0x110014, "<- ADD YSPD");
		}
		if (CheckEditMode() == 0)
		{
			local_ci->scl.x += local_ci->scl.z;
			if (local_ci->scl.x >= 290.0f && local_ci->scl.z + 290.0f > local_ci->scl.x)
			{
				local_ci->scl.z = 18.0f;
			}
			local_ci->value.f = njCos((long)((local_ci->scl.x - 180.0f) * 0.1f * 65536.0 / 360.0)) * 0.6f;
			if (local_ci->value.f < 0.0f)
			{
				local_ci->scl.x = 180.0f;
				local_ci->scl.z = 0.0f;
			}
			local_ci->btimer++;
			if (local_ci->btimer > 0xa)
			{
				if ((local_ci->cwp->flag & 1) != 0)
				{
					local_ci->cwp->flag &= ~1;
					for (local_dg = 0; local_dg < 2; local_dg++)
					{
						local_8g = GetPlayerTaskPointer(local_dg);
						if (local_ci->cwp->hit_cwp->mytask == local_8g)
						{
							local_ci->counter.f = 0.1f;
							local_ci->smode = local_dg;
							local_ci->scl.z = 20.0f;
							local_ci->scl.x = 270.0f;
							local_ci->mode = 2;
							break;
						}
					}
				}
				if (local_ci->mode != 2)
				{
					EntryColliList(local_ci);
				}
			}
			if (local_ci->btimer > 0x32)
			{
				local_ci->btimer = 0x32;
			}
		}
		DrawSpring(tp);
		return;
	case 2:
		dsPlay_oneshot(9, 0, 0, 0);
		local_ci->btimer = 0;
		VacumePlayer(tp, 0);
		DrawSpring(tp);
		return;
	case 3:
		DeadOut(tp);
	}
}

// FUNCTION: SADX 0x008beb70
void VacumePlayer(struct task *tp, unsigned char flag)
{
	long local_74;
	long local_70;
	long local_6c;
	long local_68;
	long local_64;
	long local_60;
	long local_5cl;
	long local_58h;
	long local_54l;
	struct NJS_POINT3 local_50x;
	float local_44g;
	struct taskwk *local_40l;
	unsigned char local_39p;
	struct NJS_POINT3 local_38;
	struct NJS_POINT3 local_2cj;
	struct taskwk *local_20h;
	float local_1ch;
	float local_18l;
	struct NJS_POINT3 local_14m;

	local_40l = tp->twp;
	local_2cj.x = 0.0f;
	local_2cj.y = 5.0f;
	local_2cj.z = 0.0f;
	local_20h = playertwp[local_40l->smode];
	if (local_20h == 0)
	{
		return;
	}
	local_2cj.y = local_40l->scl.y + 5.0f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (local_40l->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_40l->ang.z);
	}
	if (local_40l->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_40l->ang.x);
	}
	if (local_40l->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_40l->ang.y);
	}
	njCalcPoint(0, &local_2cj, &local_14m);
	njPopMatrix(1);
	local_50x.x = local_40l->pos.x + local_14m.x;
	local_50x.y = local_40l->pos.y + local_14m.y;
	local_50x.z = local_40l->pos.z + local_14m.z;
	if (local_20h == 0)
	{
		return;
	}
	local_39p = local_40l->smode;
	local_18l = local_50x.x - local_20h->pos.x;
	local_38.x = local_50x.y - local_20h->pos.y;
	local_38.y = local_50x.z - local_20h->pos.z;
	local_44g = fabsf((double)local_38.x);
	local_38.z = njSqrt(local_18l * local_18l + local_38.y * local_38.y);
	GetPlayerRunningSpeed(local_39p, &local_1ch);
	if (local_1ch < 1.0f || local_40l->counter.f != 0.1f)
	{
		if (local_38.z < 14.0f && local_38.z >= 2.0f)
		{
			SetInputP(local_39p, 0xc);
			local_20h->pos.x = local_18l / local_38.z * 2.0f + local_20h->pos.x;
			local_20h->pos.z = local_38.y / local_38.z * 2.0f + local_20h->pos.z;
			SetInputP(local_39p, 0x18);
			if (flag == 0)
			{
				SetSpringVelocityP(local_39p, local_14m.x, local_14m.y, local_14m.z);
			}
			else
			{
				local_5cl = local_40l->ang.x;
				local_58h = local_40l->ang.y;
				local_54l = local_40l->ang.z;
				local_20h->pos.x = local_50x.x;
				local_20h->pos.y = local_14m.y * 0.8f + local_40l->pos.y;
				local_20h->pos.z = local_50x.z;
				if (local_40l->scl.x <= 0.0f)
				{
					local_40l->scl.x = 0.0f;
				}
				SetVelocityYAndRotationAndNoconTimeP(local_39p, local_40l->scl.y + 5.0f, &local_5cl, (long)local_40l->scl.x);
			}
			local_40l->mode = 1;
		}
		else
		{
			if (flag == 0)
			{
				SetSpringVelocityP(local_39p, local_14m.x, local_14m.y, local_14m.z);
			}
			else
			{
				local_68 = local_40l->ang.x;
				local_64 = local_40l->ang.y;
				local_60 = local_40l->ang.z;
				local_20h->pos.x = local_50x.x;
				local_20h->pos.y = local_14m.y * 0.8f + local_40l->pos.y;
				local_20h->pos.z = local_50x.z;
				if (local_40l->scl.x <= 0.0f)
				{
					local_40l->scl.x = 0.0f;
				}
				SetVelocityYAndRotationAndNoconTimeP(local_39p, local_40l->scl.y + 5.0f, &local_68, (long)local_40l->scl.x);
			}
			local_40l->mode = 1;
		}
	}
	else
	{
		SetInputP(local_39p, 0xc);
		local_20h->pos = local_50x;
		SetInputP(local_39p, 0x18);
		if (flag == 0)
		{
			SetSpringVelocityP(local_39p, local_14m.x, local_14m.y, local_14m.z);
		}
		else
		{
			local_74 = local_40l->ang.x;
			local_70 = local_40l->ang.y;
			local_6c = local_40l->ang.z;
			if (local_40l->scl.x <= 0.0f)
			{
				local_40l->scl.x = 0.0f;
			}
			SetVelocityYAndRotationAndNoconTimeP(local_39p, local_40l->scl.y + 5.0f, &local_74, (long)local_40l->scl.x);
		}
		local_40l->mode = 1;
	}
	local_40l->counter.f = 0.1f;
	VibShot(local_39p, 4);
}

// FUNCTION: SADX 0x008bf030
void DrawSpring(struct task *tp)
{
	float local_14;
	struct taskwk *local_10;
	int *local_ci;
	int *local_8g;

	local_10 = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	FUN_0067d830(0, local_10->pos.x, local_10->pos.y, local_10->pos.z);
	if (local_10->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_10->ang.z);
	}
	if (local_10->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_10->ang.x);
	}
	if (local_10->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_10->ang.y);
	}
	local_8g = &DAT_05a7d6ac;
	ds_DrawModelClip((struct NJS_MODEL *)local_8g, 1.0f);
	njPushMatrix(0);
	local_ci = &DAT_05a7d480;
	FUN_0067d830(0, *(float *)((char *)local_ci + 8), *(float *)((char *)local_ci + 0xc), *(float *)((char *)local_ci + 0x10));
	local_14 = local_10->counter.f + 1.0f;
	FUN_0067d2d0(0, 1.0f, local_14, 1.0f);
	ds_DrawModelClip((struct NJS_MODEL *)local_ci[1], local_14 > 1.0f ? local_14 : 1.0f);
	UNKNOWN_MATRIX_MACRO();
	local_ci = &DAT_05a7ce7c;
	FUN_0067d830(0, *(float *)((char *)local_ci + 8), *(float *)((char *)local_ci + 0xc), *(float *)((char *)local_ci + 0x10));
	FUN_0067d830(0, 0.0f, local_10->counter.f * 4.0f, 0.0f);
	ds_DrawModelClip((struct NJS_MODEL *)local_ci[1], 1.0f);
	njPopMatrix(1);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x008bf220
void ObjectSpringB(struct task *tp)
{
	float local_14;
	unsigned char local_dg;
	struct taskwk *local_ci;
	struct task *local_8g;

	local_ci = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	switch (local_ci->mode)
	{
	case 0:
		tp->dest = (void (*)( task *))FUN_005b5aa0;
		tp->disp = DrawSpringB;
		CCL_Init(tp, spr_colli_info_b, 1, 4);
		local_ci->cwp->flag |= 0x40;
		local_ci->timer.f = 180.0f;
		local_ci->scl.z = 0.0f;
		local_ci->value.f = 0.5f;
		local_ci->btimer = 0xa;
		local_ci->mode = 1;
		return;
	case 1:
		local_14 = njSin((long)(local_ci->timer.f * 65536.0 / 360.0)) * local_ci->value.f;
		local_ci->counter.f = -fabs(local_14);
		if (FUN_004c39c0(tp) != 0)
		{
			njPrintC(0x110013, "<- NO TIMER");
			njPrintC(0x110014, "<- ADD YSPD");
		}
		if (CheckEditMode() == 0)
		{
			local_ci->timer.f += local_ci->scl.z;
			if (local_ci->timer.f >= 290.0f && local_ci->scl.z + 290.0f > local_ci->timer.f)
			{
				local_ci->scl.z = 15.0f;
			}
			local_ci->value.f = njCos((long)((local_ci->timer.f - 180.0f) * 0.1f * 65536.0 / 360.0)) * 0.6f;
			if (local_ci->value.f < 0.0f)
			{
				local_ci->timer.f = 180.0f;
				local_ci->scl.z = 0.0f;
			}
			local_ci->btimer++;
			if (local_ci->btimer > 0xa)
			{
				if ((local_ci->cwp->flag & 1) != 0)
				{
					local_ci->cwp->flag &= ~1;
					for (local_dg = 0; local_dg < 2; local_dg++)
					{
						local_8g = GetPlayerTaskPointer(local_dg);
						if (local_8g != 0 && CCL_IsHitPlayer(local_ci) == local_8g->twp)
						{
							local_ci->counter.f = 0.1f;
							local_ci->smode = local_dg;
							local_ci->scl.z = 20.0f;
							local_ci->timer.f = 270.0f;
							local_ci->mode = 2;
							break;
						}
					}
				}
				if (local_ci->mode != 2)
				{
					EntryColliList(local_ci);
				}
			}
			if (local_ci->btimer > 0x32)
			{
				local_ci->btimer = 0x32;
			}
		}
		DrawSpringB(tp);
		return;
	case 2:
		local_ci->btimer = 5;
		VacumePlayer(tp, 1);
		DrawSpringB(tp);
		dsPlay_oneshot(9, 0, 0, 0);
		return;
	case 3:
		DeadOut(tp);
	}
}

// FUNCTION: SADX 0x008bf560
void DrawSpringB(struct task *tp)
{
	float local_10;
	struct taskwk *local_ci;
	int *local_8g;

	local_ci = tp->twp;
	SetRegularTexture();
	njPushMatrix(0);
	FUN_0067d830(0, local_ci->pos.x, local_ci->pos.y, local_ci->pos.z);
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
	___dsDrawModel(&DAT_05a7ca14);
	njPushMatrix(0);
	local_8g = &DAT_05a7c91c;
	FUN_0067d830(0, *(float *)((char *)local_8g + 8), *(float *)((char *)local_8g + 0xc), *(float *)((char *)local_8g + 0x10));
	njPushMatrix(0);
	local_8g = &DAT_05a7c4c8;
	FUN_0067d830(0, *(float *)((char *)local_8g + 8), *(float *)((char *)local_8g + 0xc), *(float *)((char *)local_8g + 0x10));
	FUN_0067d830(0, 0.0f, local_ci->counter.f * 4.0f, 0.0f);
	ds_DrawModelClip((struct NJS_MODEL *)local_8g[1], 1.0f);
	njPopMatrix(1);
	local_8g = &DAT_05a7c91c;
	local_10 = local_ci->counter.f + 1.0f;
	FUN_0067d2d0(0, 1.0f, local_10, 1.0f);
	ds_DrawModelClip((struct NJS_MODEL *)local_8g[1], local_10 > 1.0f ? local_10 : 1.0f);
	njPopMatrix(1);
	njPopMatrix(1);
}
