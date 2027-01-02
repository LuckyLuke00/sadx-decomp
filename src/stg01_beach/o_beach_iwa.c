#include "decls.h"
#include <math.h>

// FOLD: the game's link folded this copy into the one of o_lost_jumpdai.c (0x00855000).
static void Die(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	WithdrawCollisionEntry(tp, (struct obj *)var1->counter.ptr);
	ReleaseMobileLandObject((struct obj *)var1->counter.ptr);
}

// FUNCTION: SADX 0x007ff4a0
static void FUN_007ff4a0(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;
	struct obj *var2 = GetMobileLandObject();

	var1->counter.ptr = var2;
	var2->scl[0] = 1.0f;
	var2->scl[1] = 1.0f;
	var2->scl[2] = 1.0f;
	var2->evalflags = 0x10;
	var2->ang[0] = var1->ang.x;
	var2->ang[1] = 0;
	var2->ang[2] = var1->ang.z;
	var2->pos[0] = var1->pos.x;
	var2->pos[1] = var1->pos.y;
	var2->pos[2] = var1->pos.z;
	var2->model = object_seaobj_flootiwa_flootiwa[0].model;
	var2->child = NULL;
	var2->sibling = NULL;
	RegisterCollisionEntry(0x48000000, param_1, var2);
}

// FUNCTION: SADX 0x007ff500
static bool FUN_007ff500(struct taskwk *param_1)
{
	struct task *var1 = GetPlayerTaskPointer(0);

	if (var1 != NULL)
	{
		struct taskwk *var2 = var1->twp;
		float var3 = (var2->pos.x - param_1->pos.x) * (var2->pos.x - param_1->pos.x) + (var2->pos.z - param_1->pos.z) * (var2->pos.z - param_1->pos.z);
		float var4 = var2->pos.y - param_1->pos.y;
		float var5 = njSin(0x238e) * 23.0f;

		if (529.0 > var3)
		{
			if (fabsf(var4) < var5)
			{
				return true;
			}
		}
	}
	return false;
}

// FUNCTION: SADX 0x007ff590
static void Draw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (dsCheckViewV(&var1->pos, 20.0f))
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)var1->ang.z);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		ds_DrawModelClip(model_seaobj_flootiwa_flootiwa, 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x007ff650
static void Normal(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct forcewk *var2 = tp->fwp;
	struct anywk *var3 = tp->awp;
	long var4 = 0;
	long var5 = 0;
	struct task *var6 = GetPlayerTaskPointer(0);

	if (var6 != NULL)
	{
		struct taskwk *var7 = var6->twp;
		struct obj *var8;

		if (FUN_007ff500(var1) == true)
		{
			int var9;
			float var10;
			float var11;

			if (var1->btimer == 0)
			{
				var1->value.f = -0.035f;
			}
			var9 = 200 / (var1->btimer + 1);
			if (var9 < 1)
			{
				var1->value.f = 0.0f;
			}
			else
			{
				var1->btimer++;
			}
			var1->wtimer += var9;
			var10 = var7->pos.x - var1->pos.x;
			if (var10 > 0.0f)
			{
				var5 = (long)(atan2((double)var10, (double)(var7->pos.y - var1->pos.y)) * 65536.0 / -6.283184) / 12.0;
			}
			else
			{
				var5 = (long)(atan2((double)fabsf(var10), (double)(var7->pos.y - var1->pos.y)) * 65536.0 / 6.283184) / 12.0;
			}
			var11 = var7->pos.z - var1->pos.z;
			if (var11 > 0.0f)
			{
				var4 = (long)(atan2((double)var11, (double)(var7->pos.y - var1->pos.y)) * 65536.0 / 6.283184) / 12.0;
			}
			else
			{
				var4 = (long)(atan2((double)fabsf(var11), (double)(var7->pos.y - var1->pos.y)) * 65536.0 / -6.283184) / 12.0;
			}
			if (var7->flag & 3)
			{
				float var12;

				var3->work.f[0] += 1.7f;
				var3->work.f[1] -= var3->work.f[2];
				if (var3->work.f[1] < 0.0f)
				{
					var3->work.f[1] = 0.0f;
				}
				var12 = var3->work.f[3] - fabsf(njSin((long)(var3->work.f[0] * 65536.0 / 360.0)) * var3->work.f[1]);
				var2->pos_spd.y = var12 - var1->pos.y;
				var1->pos.y = var12;
			}
		}
		else
		{
			var1->btimer = 0;
			var1->wtimer = 0;
			var3->work.f[1] = 15.0f;
			var3->work.f[0] = 0.0f;
			var3->work.f[2] = 0.08f;
			var1->pos.y += 0.2f;
			if (var1->pos.y > var3->work.f[3])
			{
				var1->pos.y = var3->work.f[3];
			}
		}
		var1->ang.x = AdjustAngle(var1->ang.x, var4 * 2, 0xf);
		var1->ang.z = AdjustAngle(var1->ang.z, var5 * 2, 0xf);
		var8 = (struct obj *)var1->counter.ptr;
		var8->pos[0] = var1->pos.x;
		var8->pos[1] = var1->pos.y;
		var8->pos[2] = var1->pos.z;
		var8->ang[0] = var1->ang.x;
		var8->ang[1] = var1->ang.y;
		var8->ang[2] = var1->ang.z;
		if (CheckCollisionP(&var1->pos, var8->model->r + 20.0f))
		{
			var1->flag |= 0x100;
		}
		else
		{
			var1->flag &= ~0x100;
		}
	}
}

// FUNCTION: SADX 0x007ff930
void ObjectBeachIwa(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct anywk *var2 = tp->awp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = Die;
		tp->disp = Draw;
		var2->work.f[3] = var1->pos.y;
		FUN_007ff4a0(tp);
		var1->mode = 1;
		break;
	case 1:
		if (!FUN_004c39c0(tp))
		{
			Normal(tp);
		}
		break;
	}
	Draw(tp);
}
