#include "decls.h"

// FUNCTION: SADX 0x007e7240
static void DrawSippoAriKaeru(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		___njSetTexture(&texlist_big_kaeru);
		njPushMatrix(NULL);
		FUN_0067d830(NULL, var1->pos.x, var1->pos.y + 10.0f + var1->scl.y, var1->pos.z);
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
		ds_DrawObjectClip(object_big_kaeru, 1.0f);
		___njSetTexture(&texlist_al_barria);
		if ((int)(var1->wtimer * 65536.0 / 360.0) != 0)
		{
			njRotateY(NULL, (unsigned short)(var1->wtimer * 65536.0 / 360.0));
		}
		ds_DrawObjectClip(object_al_barria_barria, 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x007e7380
static void FUN_007e7380(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;

	var1->wtimer++;
	var1->scl.y = njSin((int)(var1->wtimer * 65536.0 / 360.0)) * 2.5f;
}

// FUNCTION: SADX 0x007e73c0
static void FUN_007e73c0(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;
	struct NJS_POINT3 var2;

	var2.x = var1->scl.x + 1.0f;
	njPushMatrix(NULL);
	FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
	FUN_0067d2d0(NULL, var2.x, var2.x, var2.x);
	ds_DrawObjectClip(object_sphere01, var2.x);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x007e7440
static void FUN_007e7440(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;

	if (CheckCollisionP(&var1->pos, (var1->scl.x + 1.0f) * 14.0f) == 1)
	{
		SetFinishAction();
		var1->mode = 3;
	}
}

// FUNCTION: SADX 0x007e7480
void ObjectSandFrog(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	switch (var1->mode)
	{
	case 0:
		var1->mode = 2;
		tp->disp = DrawSippoAriKaeru;
		break;
	case 2:
		if (!FUN_004c39c0(tp))
		{
			FUN_007e7440(tp);
		}
		if (FUN_004c39c0(tp))
		{
			njPrintC(0x110013, "<- SCALE");
			FUN_007e73c0(tp);
		}
		FUN_007e7380(tp);
		if (!SeqCheckFlag(0xe6))
		{
			DrawSippoAriKaeru(tp);
		}
		break;
	}
}
