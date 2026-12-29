#include "decls.h"
extern struct NJS_ACTION **___ADV01_ACTIONS;

// FUNCTION: SADX 0x00698440
void SeatDisplayer(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count)
	{
		return;
	}
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	SetObjectTexture();
	ds_ActionClip(*(struct NJS_ACTION **)((char *)___ADV01_ACTIONS + 8), var1->value.f, 1.0f);
	njPopMatrix(1);
}
