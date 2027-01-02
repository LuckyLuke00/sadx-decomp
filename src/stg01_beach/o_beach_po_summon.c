#include "decls.h"
static void Exec(struct task *tp);

// FUNCTION: SADX 0x007f9da0
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		njPushMatrix(NULL);
		FUN_0067d2d0(NULL, 4.5f, 4.5f, 4.5f);
		___dsDrawObject(object_sphere01);
		njPopMatrix(1);
		njTranslateV(NULL, &var1->scl);
		njRotateX(NULL, 0x2000);
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		FUN_0067d2d0(NULL, 0.4f, 0.4f, 0.4f);
		ds_DrawObjectClip(object_seaobj_oruka_oruka, 0.4f);
		njPopMatrix(1);
	}
	var1->ang.z += 0x20;
}

// FUNCTION: SADX 0x007f9e70
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	if (CheckEditMode())
	{
		Disp(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		if (CheckCollisionP(&var1->pos, 45.0f))
		{
			var1->mode = 1;
		}
		break;
	case 1:
		if (FUN_006411b0() == 0)
		{
			orCreatePathOruka();
			var1->mode = 2;
		}
		break;
	}
}

// FUNCTION: SADX 0x007f9ee0
void ObjectBeachPathOrukaSummon(struct task *tp)
{
	tp->twp->mode = 0;
	tp->exec = Exec;
}
