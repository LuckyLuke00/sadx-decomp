#include "decls.h"
#include <string.h>
#include <math.h>

extern "C" double atan2(double v, double u);

// GLOBAL: SADX 0x060cea48
static struct taskwk *usobanetwp[20];

// GLOBAL: SADX 0x060cea98
static struct task *CaptureGomubane[2];

// GLOBAL: SADX 0x060ceaa0
static int nusobaneref;

// FUNCTION: SADX 0x007fc370
static long IsRangeIn(struct taskwk *twp, int pnum)
{
	struct NJS_POINT3 pos;
	float var1;
	float var2;
	float var3;
	float var4;
	float var5;

	if (playertwp[pnum] == NULL)
	{
		return 0;
	}
	var1 = twp->cwp->info[2].a + playertwp[pnum]->cwp->info->a;
	var2 = twp->cwp->info[2].b + playertwp[pnum]->cwp->info->a;
	njPushMatrix(&_nj_unit_matrix_);
	njTranslateV(NULL, &twp->pos);
	if (twp->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)twp->ang.y);
	}
	njCalcPoint(NULL, &twp->cwp->info[2].center, &pos);
	njPopMatrix(1);
	var3 = playertwp[pnum]->cwp->info->center.x - pos.x;
	var5 = playertwp[pnum]->cwp->info->center.z - pos.z;
	var4 = playertwp[pnum]->cwp->info->center.y - pos.y;
	var4 = fabsf(var4);
	if (var4 > var2)
	{
		return 0;
	}
	if (njSqrt(var3 * var3 + var5 * var5) <= var1)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x007fc4a0
static long CalcBaneTopPoint(struct NJS_POINT3 *posSonic, float sonicRad, struct NJS_POINT3 *sonicSpd, struct NJS_POINT3 *postop, float *pfGomuBiyo, float *pfGomuPos, struct taskwk *twp, long *sonicInAng)
{
	struct NJS_POINT3 local_14;
	struct NJS_POINT3 local_20;
	long var1 = 0;

	njPushMatrix(&_nj_unit_matrix_);
	FUN_0067d830(NULL, -4.12f, -8.4f, -0.0f);
	UNKNOWN_ROTATE_Y_MACRO(NULL, -twp->ang.y);
	FUN_0067d830(NULL, -twp->pos.x, -twp->pos.y, -twp->pos.z);
	njCalcVector(NULL, sonicSpd, &local_14);
	njCalcPoint(NULL, posSonic, &local_20);
	njPopMatrix(1);
	if (twp->wtimer > 1)
	{
		if (local_20.x <= sonicRad && local_20.x > local_14.x)
		{
			*pfGomuBiyo = local_20.x - sonicRad;
			*sonicInAng = atan2((double)local_14.z, (double)local_14.x) * 65536.0 / 6.283184;
			var1 = 1;
		}
		else if (local_20.x >= -sonicRad && local_20.x < local_14.x)
		{
			*pfGomuBiyo = local_20.x + sonicRad;
			*sonicInAng = atan2((double)local_14.z, (double)local_14.x) * 65536.0 / 6.283184;
			var1 = 1;
		}
	}
	else if (twp->timer.f < 0.0f)
	{
		if (local_20.x <= sonicRad)
		{
			*pfGomuBiyo = local_20.x - sonicRad;
			var1 = 1;
		}
	}
	else
	{
		if (local_20.x >= -sonicRad)
		{
			*pfGomuBiyo = local_20.x + sonicRad;
			var1 = 1;
		}
	}
	if (!var1)
	{
		return 0;
	}
	*pfGomuPos = local_20.z;
	return 1;
}

// FOLD: the game's link folded this copy into the one of o_finalegg_saku.c (0x008916b0).
static void SetGomuFlag(float x, float y, struct taskwk *twp)
{
	twp->counter.w[1] = 0;
	switch ((signed char)x % 3)
	{
	case 0:
		twp->counter.w[1] = 8;
		break;
	case 1:
		twp->counter.w[1] = 0x18;
		break;
	case 2:
		twp->counter.w[1] = 4;
		break;
	}
	switch ((signed char)y % 3)
	{
	case 0:
		twp->counter.w[1] |= 1;
		break;
	case 1:
		twp->counter.w[1] |= 2;
		break;
	}
}

// FUNCTION: SADX 0x007fc670
static void Object_beach_gomubane_End(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	int var2;

	nusobaneref--;
	for (var2 = 0; var2 < 20; var2++)
	{
		if (usobanetwp[var2] == var1)
		{
			usobanetwp[var2] = NULL;
		}
	}
	for (var2 = 0; var2 < 2; var2++)
	{
		if (CaptureGomubane[var2] == tp)
		{
			CaptureGomubane[var2] = NULL;
		}
	}
}

// FUNCTION: SADX 0x007fc6c0
static void Object_beach_gomubane_Draw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct NJS_POINT3 local_bc[15];

	if (loop_count != 0)
	{
		return;
	}
	if (CheckRangeOut(tp))
	{
		return;
	}
	SetObjectTexture();
	njPushMatrix(NULL);
	njTranslateV(NULL, &var1->pos);
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	ds_DrawModelClip(object_seaobj_gomubane_gomubane->model, 1.0f);
	{
		struct obj *var2 = object_seaobj_gomubane_gomubane->child;

		if (var1->timer.f == 0.0f && var1->value.f == 0.0f)
		{
			FUN_0067d830(NULL, 4.12f, 8.4f, 0.0f);
			ds_DrawModelClip(var2->model, 1.0f);
		}
		else
		{
			struct NJS_POINT3 *var7 = var2->model->points;
			float *var6 = &local_bc[0].x;
			float *var5 = &var2->sibling->model->points->x;
			float *var4 = &var2->model->points->x;
			float var8;
			float var9;
			int var10;

			var2->model->points = local_bc;
			var8 = -var1->timer.f * (1.0f / 4.95f);
			var9 = var1->value.f;
			for (var10 = 0; var10 < 15; var10++)
			{
				float var11 = *var4++;
				float var12 = *var4++;
				float var13 = *var4++;
				float var14 = *var5++;
				float var15 = *var5++;
				float var16 = *var5++;

				var14 = (var14 - var11) * var8 + var11;
				var15 = (var15 - var12) * var8 + var12;
				var16 = (var16 - var13) * var8 + var13;
				if (fabsf(var16) < 3.5f)
				{
					var16 += var9;
				}
				*var6++ = var14;
				*var6++ = var15;
				*var6++ = var16;
			}
			FUN_0067d830(NULL, 4.12f, 8.4f, 0.0f);
			___dsDrawModel(var2->model);
			var2->model->points = var7;
		}
	}
	njPopMatrix(1);
}

// DIFF: code: after the pull on the player the game loads zero before the stretch value and swaps the two.
// FUNCTION: SADX 0x007fcb80
static void Object_beach_gomubane_Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	signed char var2 = var1->smode;
	float local_54 = var1->timer.f;
	float local_40 = var1->value.f;
	short var3 = var1->wtimer;
	float var4 = var1->scl.z;
	struct taskwk *var5 = playertwp[var2];
	struct playerwk *var6 = GetPlayerWorkPointer(var2);
	int var7;

	if (CheckRangeOut(tp))
	{
		return;
	}
	if (FUN_004c39c0(tp))
	{
		SetGomuFlag(var1->scl.x, var1->scl.y, var1);
		var1->btimer = (unsigned char)var1->scl.z;
		var1->wtimer = 0;
		var1->timer.f = 0.0f;
		var1->value.f = 0.0f;
		njPrintC(0x120013, (var1->counter.w[1] & 8) ? ((var1->counter.w[1] & 0x10) ? "ReflectMode: BANE45" : "ReflectMode: BANE") : "ReflectMode: GOMU");
		njPrintC(0x120014, (var1->counter.w[1] & 2) ? "Stretchmode: HIMO" : "Stretchmode: GOMU");
		njPrintC(0x120015, "ID:");
		njPrintD(0x160015, var1->btimer, 2);
		Object_beach_gomubane_Draw(tp);
		return;
	}
	Object_beach_gomubane_Draw(tp);
	if (var3 > 1 || var2 == 1)
	{
		for (var7 = 0; var7 < 2; var7++)
		{
			if (IsRangeIn(var1, var7))
			{
				long local_50 = var1->counter.w[0];

				var2 = var7;
				var5 = playertwp[var2];
				var6 = GetPlayerWorkPointer(var2);
				if (CalcBaneTopPoint(&var5->pos, var6->p.rad * 0.9f, &playermwp[var2]->spd, NULL, &local_54, &local_40, var1, &local_50))
				{
					var3 = 0;
				}
				var1->counter.w[0] = local_50;
				break;
			}
		}
	}
	else
	{
		if (IsRangeIn(var1, var2))
		{
			long local_50 = var1->counter.w[0];

			if (CalcBaneTopPoint(&var5->pos, var6->p.rad * 0.9f, &playermwp[var2]->spd, NULL, &local_54, &local_40, var1, &local_50))
			{
				var3 = 0;
			}
			var1->counter.w[0] = local_50;
		}
	}
	if (var3 == 0 || local_54 > 0.1f || local_40 > 0.1f)
	{
		var1->cwp->info[2].center.x = object_beach_gomubane_info[2].center.x + local_54;
		var1->cwp->info[2].center.z = object_beach_gomubane_info[2].center.z + local_40;
	}
	{
		float var8 = var1->cwp->info[2].center.x;
		float var9 = var1->cwp->info[2].center.z;

		SET_COLLI_RANGE(var1->cwp, njSqrt(var8 * var8 + var9 * var9) + 36.5f + 2.5f);
	}
	EntryColliList(var1);
	if (var3 > 0 || (CaptureGomubane[var2] != NULL && CaptureGomubane[var2] != tp))
	{
		int var20;

		for (var20 = 0; var20 < 2; var20++)
		{
			if (CaptureGomubane[var20] == tp)
			{
				CaptureGomubane[var20] = NULL;
			}
		}
		if (fabsf(local_40) < 0.1f)
		{
			local_40 = 0.0f;
		}
		if (fabsf(var4) < 0.1f)
		{
			var4 = 0.0f;
		}
		if (local_40 == 0.0f && var4 == 0.0f && fabsf(local_54) < 0.1f)
		{
			local_54 = 0.0f;
		}
		else
		{
			local_40 *= 0.92f;
			var4 -= local_54 * 0.5f;
			var4 *= 0.95f;
			local_54 += var4;
		}
		var1->counter.w[1] &= 0xff3f;
	}
	else
	{
		if (fabsf(local_54) > 0.1f || fabsf(local_54) > 0.1f)
		{
			struct NJS_POINT3 local_14;
			struct NJS_POINT3 local_20;
			float var8;
			float var9;
			float var10;
			float var11;

			local_14.y = 8.4f;
			if (local_54 < 0.0f)
			{
				local_14.x = var6->p.rad * 0.9f + 4.12f;
			}
			else
			{
				local_14.x = 4.12f - var6->p.rad * 0.9f;
			}
			local_14.z = local_40 * 0.8f;
			var8 = 34.0f - local_40;
			var9 = -34.0f - local_40;
			var10 = njSqrt(var9 * var9 + local_54 * local_54) + njSqrt(var8 * var8 + local_54 * local_54) - 68.0f;
			if (var1->counter.w[1] & 2)
			{
				var11 = var10 * var10 * 0.02f;
			}
			else
			{
				var11 = var10 * 0.02f;
			}
			njPushMatrix(&_nj_unit_matrix_);
			njTranslateV(NULL, &var1->pos);
			if (var1->ang.y != 0)
			{
				njRotateY(NULL, (unsigned short)var1->ang.y);
			}
			njCalcPoint(NULL, &local_14, &local_14);
			njPopMatrix(1);
			local_20.x = local_14.x - var5->pos.x;
			local_20.z = local_14.z - var5->pos.z;
			local_20.y = 0.0f;
			var10 = var11 / njScalor(&local_20);
			CaptureGomubane[var2] = tp;
			local_20.x *= var10;
			local_20.y *= var10;
			local_20.z *= var10;
			SetPowerP(var2, local_20.x, local_20.y, local_20.z);
			if (var11 > var6->p.weight)
			{
				playermwp[var2]->acc.y += var6->p.weight;
			}
		}
		if (fabsf(local_54) > 0.8f && !(var1->counter.w[1] & 0x40)
			&& ((var1->scl.z < 0.0f && var1->timer.f <= local_54) || (var1->scl.z > 0.0f && var1->timer.f >= local_54)))
		{
			dsPlay_oneshot(0x2e, 0, 0, 0);
			VibShot(0, 0);
			var1->counter.w[1] |= 0x40;
		}
		if (fabsf(local_54) > 1.0f && !(var1->counter.w[1] & 0x80) && (var1->counter.w[1] & 8)
			&& ((var1->scl.z < 0.0f && var1->timer.f <= local_54) || (var1->scl.z > 0.0f && var1->timer.f >= local_54)))
		{
			struct NJS_POINT3 local_2c;

			local_2c = playermwp[var2]->spd;
			var4 = njScalor(&local_2c);
			if (var4 > 0.2f)
			{
				int var14;

				var4 = -var4 * 1.2f - 3.5f;

				if (var4 < -7.0f)
				{
					var4 = -7.0f;
				}
				if (var1->counter.w[1] & 0x10)
				{
					var1->counter.w[0] &= 0x6000;
					var14 = (short)var1->counter.w[0];
				}
				else
				{
					var14 = var1->counter.w[0];
				}
				if (var1->btimer != 0)
				{
					int var21;

					for (var21 = 0; var21 < 20; var21++)
					{
						if (usobanetwp[var21] != NULL && usobanetwp[var21]->btimer == var1->btimer + 1)
						{
							int var15;
							short var16;

							{
								float *var22 = &usobanetwp[var21]->pos.x;
								float *var23 = &var5->pos.x;

								local_2c.x = *var22++ - *var23++;
								local_2c.y = *var22++ - *var23++;
								local_2c.z = *var22 - *var23;
							}
							var15 = 0x8000 - (int)(atan2((double)local_2c.z, (double)local_2c.x) * 65536.0 / 6.283184) - var1->ang.y;
							var16 = var15 - var14;
							if (var16 < 0x3000 && var16 > -0x3000)
							{
								var14 = var15;
							}
							break;
						}
					}
				}
				local_2c.x = var4;
				local_2c.y = 0.0f;
				local_2c.z = 0.0f;
				njPushMatrix(&_nj_unit_matrix_);
				UNKNOWN_ROTATE_Y_MACRO(NULL, var1->ang.y + var14);
				njCalcVector(NULL, &local_2c, &local_2c);
				njPopMatrix(1);
				SetRotationP(var2, 0, 0x4000 - (int)(atan2((double)local_2c.z, (double)local_2c.x) * 65536.0 / 6.283184), 0);
				SetSpringVelocityP(var2, local_2c.x, local_2c.y, local_2c.z);
				var6->nocontimer = 0x1e;
				var1->counter.w[1] |= 0x80;
			}
		}
		var4 = local_54 - var1->timer.f;
	}
	var3++;
	if (var3 <= 0)
	{
		var3--;
	}
	var1->timer.f = local_54;
	var1->smode = var2;
	var1->wtimer = var3;
	var1->scl.z = var4;
	var1->value.f = local_40;
}

// FUNCTION: SADX 0x007fd520
static void Object_beach_gomubane_Init(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	int var2;

	if (!FUN_004c39c0(tp))
	{
		CCL_Init(tp, object_beach_gomubane_info, 3, 4);
		var1->cwp->info[2].attr |= 0x10;
	}
	tp->disp = Object_beach_gomubane_Draw;
	tp->exec = Object_beach_gomubane_Exec;
	tp->dest = Object_beach_gomubane_End;
	SetGomuFlag(var1->scl.x, var1->scl.y, var1);
	var1->btimer = (unsigned char)var1->scl.z;
	var1->wtimer = 2;
	var1->timer.f = 0.0f;
	var1->value.f = 0.0f;
	var1->scl.z = 0.0f;
	if (nusobaneref++ == 0)
	{
		memset(usobanetwp, 0, sizeof(usobanetwp));
	}
	if (var1->btimer != 0)
	{
		for (var2 = 0; var2 < 20; var2++)
		{
			if (usobanetwp[var2] == NULL)
			{
				usobanetwp[var2] = var1;
				break;
			}
		}
	}
}

// FUNCTION: SADX 0x007fd610
void Object_beach_gomubane(struct task *tp)
{
	if (!CheckRangeOut(tp))
	{
		Object_beach_gomubane_Init(tp);
	}
}
