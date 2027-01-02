#include "decls.h"
void FUN_007f9f90(struct task *param_1);

// FUNCTION: SADX 0x007f9f00
static void FUN_007f9f00(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;

	SetObjectTexture();
	njPushMatrix(NULL);
	njTranslateV(NULL, &var1->pos);
	njPushMatrix(NULL);
	FUN_0067d2d0(NULL, 4.5f, 4.5f, 4.5f);
	___dsDrawObject(object_sphere01);
	njPopMatrix(1);
	njRotateZ(NULL, 0x8000);
	FUN_0067d2d0(NULL, 0.4f, 0.4f, 0.4f);
	___dsDrawObject(object_seaobj_oruka_oruka);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x007f9f90
void FUN_007f9f90(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;

	if (CheckRangeOut(param_1))
	{
		return;
	}
	if (CheckEditMode())
	{
		FUN_007f9f00(param_1);
		return;
	}
	if (var1->mode == 0)
	{
		if (CheckCollisionP(&var1->pos, 45.0f))
		{
			orDeleteAttackOruka();
		}
	}
}

// FUNCTION: SADX 0x007f9ff0
void ObjectBeachAttackOrukaKill(struct task *tp)
{
	tp->twp->mode = 0;
	tp->exec = FUN_007f9f90;
}
