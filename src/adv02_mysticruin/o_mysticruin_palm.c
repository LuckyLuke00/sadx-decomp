#include "decls.h"
extern float late_z_ofs___;
extern struct obj **___ADV02_OBJECTS;
extern int loop_count;

// FUNCTION: SADX 0x006b2d50
void PalmDisplayer(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count)
	{
		return;
	}
	SetObjectTexture();
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	njRotateZXY(0, var1->ang.x, var1->ang.y, var1->ang.z);
	late_z_ofs___ = -37952.0f;
	late_DrawObjectClipEx((struct obj *)(*(int **)((char *)___ADV02_OBJECTS + 0x16c)), 1, 1.0);
	late_z_ofs___ = 0.0f;
	njPopMatrix(1);
}

// FUNCTION: SADX 0x006b2dd0
void ObjectMysticRuinPalm(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (CheckRangeOut(tp) == 0)
	{
		if (var1->mode == 0)
		{
			tp->disp = PalmDisplayer;
			var1->mode = 1;
		}
		PalmDisplayer(tp);
	}
}
