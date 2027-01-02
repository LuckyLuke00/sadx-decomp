#include "decls.h"

void ObjectReleaseBox(struct task *task_p);

// GLOBAL: SADX 0x03a0beb4
static struct particle_info effect_sand;

// FOLD: the game's link folded this copy into the one of o_finalegg_release.c (0x00891110).
static void FUN_00891110(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;

	if (CheckCollisionP(&var1->pos, (var1->scl.x + 1.0f) * 14.0f) == 1)
	{
		SetFinishAction();
		var1->mode = 5;
	}
}

// FOLD: the game's link folded this copy into the one of o_frog.c (0x007f8390).
static void FUN_007f8390(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;
	struct NJS_POINT3 var2;

	var2.x = var1->scl.x + 1.0f;
	njPushMatrix(NULL);
	FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
	FUN_0067d2d0(NULL, var2.x, var2.x, var2.x);
	___dsDrawObject(object_sphere01);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x007f7d90
static void DrawZangai(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct NJS_POINT3 pos;

	pos.x = 3.0f;
	pos.y = 0.0f;
	pos.z = 0.0f;
	if (var1->counter.f >= action_m_m0118_miles[0].motion->nbFrame - 1)
	{
		var1->counter.f = 0.0f;
	}
	var1->wtimer++;
	if (loop_count == 0)
	{
		___njSetTexture(&texlist_miles);
		njPushMatrix(NULL);
		FUN_0067d830(NULL, var1->pos.x, var1->pos.y + 5.0f, var1->pos.z);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)var1->ang.z);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		UNKNOWN_ROTATE_Y_MACRO(NULL, var1->ang.y + 0xc000);
		late_ActionClipMesh(action_m_m0118_miles, var1->counter.f, 0, 1.0f);
		njPopMatrix(1);
	}
	pos.x = 50.0f;
	pos.y = 0.0f;
	pos.z = 0.0f;
	njPushMatrix(&_nj_unit_matrix_);
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	njCalcPoint(NULL, &pos, &pos);
	njPopMatrix(1);
	if (var1->wtimer > 10)
	{
		effect_sand.pos.x = var1->pos.x + pos.x;
		effect_sand.pos.y = var1->pos.y;
		effect_sand.pos.z = var1->pos.z + pos.z;
		var1->wtimer = 0;
		CreateSmoke2(&effect_sand);
	}
	if (loop_count == 0)
	{
		SetRegularTexture();
		njPushMatrix(NULL);
		FUN_0067d830(NULL, var1->pos.x + pos.x, var1->pos.y, var1->pos.z + pos.z);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)var1->ang.z);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		ds_DrawObjectClip(object_zangai_toru_toru, 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x007f7ff0
void ObjectBeachZangai(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct task *var2;

	if (CheckRangeOut(tp))
	{
		return;
	}
	switch (var1->mode)
	{
	case 0:
		var1->mode = 2;
		break;
	case 2:
		if (SeqCheckFlag(0xa6))
		{
			var1->mode = 3;
			break;
		}
		tp->disp = DrawZangai;
		if (!FUN_004c39c0(tp))
		{
			FUN_00891110(tp);
		}
		if (FUN_004c39c0(tp))
		{
			njPrintC(0x110013, "<- SCALE");
			FUN_007f8390(tp);
		}
		var1->counter.f += 0.5f;
		DrawZangai(tp);
		break;
	case 3:
		var2 = CreateElementalTask(2, 2, ObjectReleaseBox);
		var2->twp->pos.x = var1->pos.x;
		var2->twp->pos.y = var1->pos.y;
		var2->twp->pos.z = var1->pos.z;
		var1->mode = 4;
		break;
	case 5:
		DrawZangai(tp);
		break;
	}
}
