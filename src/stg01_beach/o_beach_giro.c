#include "decls.h"

// GLOBAL: SADX 0x03a0c968
static struct CCL_INFO object_c_info[2];

// GLOBAL: SADX 0x03a0c9c8
static struct CCL_INFO object_damege[1];

// FUNCTION: SADX 0x007ff9a0
static void Draw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (dsCheckViewV(&var1->pos, 25.0f))
	{
		struct NJS_POINT3 vec;
		float var2;

		SetObjectTexture();
		njPushMatrix(NULL);
		FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		ds_DrawModelClip(model_seaobj_guillotine_guillotine, 1.0f);
		njPushMatrix(NULL);
		FUN_0067d830(NULL, object_seaobj_guillotine_hashira[0].pos[0], object_seaobj_guillotine_hashira[0].pos[1], object_seaobj_guillotine_hashira[0].pos[2]);
		vec.x = 0.0f;
		vec.z = 0.0f;
		vec.y = var1->scl.y;
		njTranslateV(NULL, &vec);
		ds_DrawModelClip(object_seaobj_guillotine_hashira[0].model, 1.0f);
		njPopMatrix(1);
		njPopMatrix(1);
		var2 = var1->scl.y * 0.0325f + 0.82f;
		njPushMatrixEx();
		FUN_0067d830(NULL, var1->pos.x, var1->pos.y - 46.0f + var1->scl.y + 0.05f, var1->pos.z);
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		FUN_0067d2d0(NULL, 1.0f, 1.0f, var2);
		late_DrawShadowModel(model_seaobj_kage_kage, var2 > 1.0f ? var2 : 1.0f);
		njPopMatrixEx();
	}
}

// FUNCTION: SADX 0x007ffb60
void GiroColliOnly(struct task *tp)
{
	struct task *var1 = tp->ptp;
	struct taskwk *var2 = tp->twp;
	struct taskwk *var3 = var1->twp;

	switch (var2->mode)
	{
	case 0:
		CCL_Init(tp, object_c_info, 2, 4);
		var2->mode = 1;
		var2->pos.x = var3->pos.x;
		var2->pos.y = var3->pos.y;
		var2->pos.z = var3->pos.z;
		var2->ang.x = var3->ang.x;
		var2->ang.y = var3->ang.y;
		var2->ang.z = var3->ang.z;
		break;
	case 1:
		EntryColliList(var2);
		break;
	}
}

// FUNCTION: SADX 0x007ffbd0
static void SmokeEff(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct NJS_POINT3 local_14;
	int local_30;

	local_14.x = 0.0f;
	local_14.y = 0.0f;
	local_14.z = 0.0f;
	for (local_30 = 0; local_30 < 27; local_30 += 3)
	{
		struct NJS_POINT3 local_2c;
		struct NJS_POINT3 local_20;

		local_2c.x = (float)local_30;
		local_2c.y = 0.0f;
		local_2c.z = 0.0f;
		njPushMatrix(&_nj_unit_matrix_);
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		njCalcPoint(NULL, &local_2c, &local_20);
		njPopMatrix(1);
		local_2c.y = var1->timer.f - 38.0f;
		local_2c.x = var1->pos.x + local_20.x;
		local_2c.z = var1->pos.z + local_20.z;
		CreateSmoke(&local_2c, &local_14, 2.4f);
		local_2c.x = var1->pos.x - local_20.x;
		local_2c.z = var1->pos.z - local_20.z;
		CreateSmoke(&local_2c, &local_14, 2.4f);
	}
}

// FUNCTION: SADX 0x007ffce0
static void Norm(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (0 < var1->wtimer && var1->wtimer < 90)
	{
		var1->wtimer += 2;
		var1->btimer = 0;
		var1->counter.b[0] = 0;
	}
	else if (var1->btimer == 0)
	{
		var1->counter.b[0]++;
		if (var1->counter.b[0] == 1 && var1->scl.z == 0.0f)
		{
			SmokeEff(tp);
			dsPlay_oneshot_Dolby(0x2d, 0, 0, 0, 0x78, tp->twp);
		}
		if (var1->counter.b[0] > 0x1e)
		{
			var1->btimer = 1;
		}
	}
	else
	{
		var1->scl.z = 0.0f;
		var1->wtimer++;
	}
	var1->scl.y = njSin((int)(var1->wtimer * 65536.0 / 360.0)) * 38.0f;
	if (var1->scl.y < 0.0f)
	{
		var1->scl.y = 0.0f;
	}
	if (var1->wtimer > 0x168)
	{
		var1->wtimer = 0;
	}
	var1->pos.y = var1->timer.f - var1->scl.y;
}

// FUNCTION: SADX 0x007ffdc0
void ObjectBeachGiro(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	switch (var1->mode)
	{
	case 0:
		CreateChildTask(2, GiroColliOnly, tp);
		if (!FUN_004c39c0(tp))
		{
			CCL_Init(tp, object_damege, 1, 4);
		}
		tp->dest = ExplosionRockDestructor;
		tp->disp = Draw;
		var1->timer.f = var1->pos.y;
		var1->mode = 1;
		var1->scl.z = 1.0f;
		var1->wtimer = 0;
		break;
	case 1:
		if (!FUN_004c39c0(tp))
		{
			Norm(tp);
			EntryColliList(var1);
			ObjectSetupInput(var1, NULL);
		}
		Draw(tp);
		LoopTaskC(tp);
		break;
	}
}
