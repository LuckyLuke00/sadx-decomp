#include "decls.h"
extern struct obj **___ADV01C_OBJECTS;

// FUNCTION: SADX 0x0069f2c0
void LiftBDraw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count)
	{
		return;
	}
	SetObjectTexture();
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (var1->ang.y)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	ds_DrawObjectClip(*(struct obj **)((char *)___ADV01C_OBJECTS + 0x10), 1.0f);
	njPopMatrix(1);
}
