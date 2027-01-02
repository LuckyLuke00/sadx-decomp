#include "decls.h"
#include <stdlib.h>
#include <math.h>

// FUNCTION: SADX 0x007fe5e0
static void Draw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetObjectTexture();
	njPushMatrix(NULL);
	FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
	UNKNOWN_ROTATE_Y_MACRO(NULL, var1->ang.y - 0x4000);
	FUN_0067d2d0(NULL, 1.5f, 1.5f, 1.5f);
	FUN_004a88c0(action_seaobj_kamome_a, var1->scl.x);
	njPopMatrix(1);
	if (var1->scl.x >= action_seaobj_kamome_a[0].motion->nbFrame - 1)
	{
		var1->scl.x = 0.0f;
	}
}

// FUNCTION: SADX 0x007fe6a0
static void DrawLow(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;
	float var3 = njSin((int)(var1->wtimer * 65536.0 / 360.0)) * (var2->spd.z * 10.0f);

	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
		UNKNOWN_ROTATE_Y_MACRO(NULL, var1->ang.y - 0x4000);
		FUN_0067d2d0(NULL, 1.5f, 1.5f, 1.5f);
		ds_DrawModelClip(model_seaobj_kamome_b_kamome_b, 1.5f);
		njPushMatrix(NULL);
		if ((int)(var3 * 65536.0 / 360.0) != 0)
		{
			njRotateZ(NULL, (unsigned short)(var3 * 65536.0 / 360.0));
		}
		ds_DrawObjectClip(object_seaobj_kamome_b_kb_03, 1.5f);
		njPopMatrix(1);
		njPushMatrix(NULL);
		if ((int)(var3 * 65536.0 / -360.0) != 0)
		{
			njRotateZ(NULL, (unsigned short)(var3 * 65536.0 / -360.0));
		}
		ds_DrawObjectClip(object_seaobj_kamome_b_kb_01, 1.5f);
		njPopMatrix(1);
		njPopMatrix(1);
	}
}

// DIFF: code: the two vectors are in each other's place on the stack.
// FUNCTION: SADX 0x007fe880
static void Norm(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;
	struct motionwk *var2 = param_1->mwp;
	struct NJS_POINT3 local_20;
	float local_28;

	var1->scl.x += var2->spd.z;
	local_28 = var2->spd.z - 0.02f + 0.02f;
	if (local_28 > 0.3f)
	{
		local_28 = 0.3f;
	}
	else if (local_28 < 0.09f)
	{
		local_28 = 0.09f;
	}
	var2->spd.z -= 0.01f;
	if (var2->spd.z < 0.5f)
	{
		var2->spd.z = 0.5f;
		var1->btimer++;
		if (var1->btimer > 10)
		{
			var1->btimer = 0;
		}
	}
	local_20.x = var1->value.f;
	local_20.y = var1->counter.f;
	local_20.z = var1->timer.f;
	if (njSqrt((var1->pos.x - playertwp[0]->pos.x) * (var1->pos.x - playertwp[0]->pos.x) + (var1->pos.y - playertwp[0]->pos.y) * (var1->pos.y - playertwp[0]->pos.y) + (var1->pos.z - playertwp[0]->pos.z) * (var1->pos.z - playertwp[0]->pos.z)) < 30.0f)
	{
		local_28 *= 2.2f;
	}
	{
		struct NJS_POINT3 local_14;
		long local_24;

		CalcAdvanceAsPossible(&var1->pos, &local_20, local_28, &var1->pos);
		local_14.x = var1->pos.x - local_20.x;
		local_14.y = var1->pos.y - local_20.y;
		local_14.z = var1->pos.z - local_20.z;
		GetAngleYZV(&local_14, &local_24, &var1->ang.z);
		var1->ang.y = AdjustAngle(var1->ang.y, local_24, 0xb6);
	}
}

// FUNCTION: SADX 0x007fea10
static void CreatePoint(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;
	long var3 = (long)((float)(rand() / 32768.0) * 360.0 * 65536.0 / 360.0);

	var2->rad = njSin(var3) * (var1->scl.y + 80.0f) + var2->acc.x;
	var2->height = var2->acc.y + fabsf(njSin(var3) * 80.0f);
	var2->weight = njCos(var3) * (var1->scl.y + 80.0f) + var2->acc.z;
	var2->spd.z = 2.0f;
}

// FUNCTION: SADX 0x007feac0
static void MoveTarget(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;
	struct anywk *var3 = tp->awp;
	struct NJS_POINT3 local_44;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_38;
	struct NJS_POINT3 local_2c;
	struct NJS_POINT3 local_14;

	local_20.x = var1->value.f;
	local_20.y = var1->counter.f;
	local_20.z = var1->timer.f;
	local_38.x = var2->rad;
	local_38.y = var2->height;
	local_38.z = var2->weight;
	CalcAdvanceAsPossible(&local_20, &local_38, 0.7f, &local_44);
	var1->value.f = local_44.x;
	var1->counter.f = local_44.y;
	var1->timer.f = local_44.z;
	local_2c.x = var3->work.f[0] - var1->value.f;
	local_2c.y = var3->work.f[1] - var1->counter.f;
	local_2c.z = var3->work.f[2] - local_44.z;
	local_14.x = var1->pos.x - var3->work.f[0];
	local_14.y = var1->pos.y - var3->work.f[1];
	local_14.z = var1->pos.z - var3->work.f[2];
	if (njScalor(&local_2c) * 0.5f < njScalor(&local_14))
	{
		var3->work.f[0] = var1->value.f;
		var3->work.f[1] = var1->counter.f;
		var3->work.f[2] = var1->timer.f;
		CreatePoint(tp);
	}
}

// FUNCTION: SADX 0x007febd0
void ObjectBeachKamomeLow(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;
	struct anywk *var3 = tp->awp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	if (var1->mode != 0)
	{
		if (var1->mode == 3)
		{
			if (!FUN_004c39c0(tp))
			{
				Norm(tp);
				MoveTarget(tp);
			}
			var1->wtimer++;
			DrawLow(tp);
		}
	}
	else
	{
		var1->mode = 3;
		var2->acc = var1->pos;
		var3->work.f[0] = var1->pos.x;
		var3->work.f[1] = var1->pos.y;
		var3->work.f[2] = var1->pos.z;
		CreatePoint(tp);
		var1->value.f = (var2->rad - var3->work.f[0]) * 0.5f;
		var1->counter.f = (var2->height - var3->work.f[1]) * 0.5f;
		var1->timer.f = (var2->weight - var3->work.f[2]) * 0.5f;
		tp->disp = DrawLow;
	}
}

// FUNCTION: SADX 0x007fec90
void ObjectBeachKamome(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;
	struct anywk *var3 = tp->awp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	if (var1->mode != 0)
	{
		if (var1->mode == 3)
		{
			if (!FUN_004c39c0(tp))
			{
				Norm(tp);
				MoveTarget(tp);
			}
			Draw(tp);
		}
	}
	else
	{
		var1->mode = 3;
		var2->acc = var1->pos;
		var3->work.f[0] = var1->pos.x;
		var3->work.f[1] = var1->pos.y;
		var3->work.f[2] = var1->pos.z;
		CreatePoint(tp);
		var1->value.f = (var2->rad - var3->work.f[0]) * 0.5f;
		var1->counter.f = (var2->height - var3->work.f[1]) * 0.5f;
		var1->timer.f = (var2->weight - var3->work.f[2]) * 0.5f;
		tp->disp = Draw;
	}
}
