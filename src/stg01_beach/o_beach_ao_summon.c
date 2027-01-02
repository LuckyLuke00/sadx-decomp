#include "decls.h"
static void Exec(struct task *tp);

// FUNCTION: SADX 0x007fa010
static void FUN_007fa010(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;

	SetObjectTexture();
	njPushMatrix(NULL);
	njTranslateV(NULL, &var1->pos);
	njPushMatrix(NULL);
	FUN_0067d2d0(NULL, 4.5f, 4.5f, 4.5f);
	___dsDrawObject(object_sphere01);
	njPopMatrix(1);
	njTranslateV(NULL, &var1->scl);
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	FUN_0067d2d0(NULL, 0.4f, 0.4f, 0.4f);
	___dsDrawObject(object_seaobj_oruka_oruka);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x007fa0c0
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	if (CheckEditMode())
	{
		FUN_007fa010(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		if (CheckCollisionP(&var1->pos, 45.0f) == 1)
		{
			var1->mode = 1;
		}
		break;
	case 1:
		if (FUN_006411b0() == 0)
		{
			float *var2 = &var1->pos.x;
			float *var3 = &var1->scl.x;
			float var4 = *var2++ + *var3++;
			float var5 = *var2++ + *var3++;
			float var6 = *var2 + *var3;

			orCreateAttackOruka(var4, var5, var6, var1->ang.y);
			var1->mode = 2;
		}
		break;
	}
}

// FUNCTION: SADX 0x007fa170
void ObjectBeachAttackOrukaSummon(struct task *tp)
{
	tp->twp->mode = 0;
	tp->exec = Exec;
}
