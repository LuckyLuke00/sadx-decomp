#include "decls.h"
extern int loop_count;
extern float late_z_ofs___;
extern struct obj **___ADV02_OBJECTS;
long SetObjectTexture();
void late_DrawObjectClipEx(struct obj *obj, int flgs, float clipScl);

// FUNCTION: SADX 0x006b2ca0
void TreeDisplayer(struct task *tp)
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
	late_DrawObjectClipEx(*(struct obj **)((char *)___ADV02_OBJECTS + 0x168), 1, 1.0);
	late_z_ofs___ = 0.0f;
	njPopMatrix(1);
}

// FUNCTION: SADX 0x006b2d20
void ObjectMysticRuinTree(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (CheckRangeOut(tp) == 0)
	{
		if (var1->mode == 0)
		{
			tp->disp = TreeDisplayer;
			var1->mode = 1;
		}
		TreeDisplayer(tp);
	}
}
