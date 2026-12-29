#include "decls.h"
extern struct obj **___ADV03_OBJECTS;
extern struct NJS_ACTION **___ADV03_ACTIONS;

// FUNCTION: SADX 0x006c0de0
void DisplayTree(struct task *tp)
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
	if (var1->value.f <= 0.01f)
	{
		late_DrawObjectClipEx(___ADV03_OBJECTS[11], 1, 1.0f);
	}
	else
	{
		late_ActionClipEx((struct NJS_ACTION *)(*(struct obj **)((char *)___ADV03_ACTIONS + 0x20)), var1->value.f, 1, 1.0f);
	}
	njPopMatrix(1);
}
