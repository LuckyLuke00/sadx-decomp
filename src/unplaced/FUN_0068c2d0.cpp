#include "decls.h"

// FUNCTION: SADX 0x0068c2d0
void FUN_0068c2d0(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;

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
	ds_DrawObjectClip(object_ssobj_twtesuri_twtesuri, 1.0f);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x0068c340
void FUN_0068c340(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	if (!FUN_004c39c0(tp))
	{
		EntryColliList(var1);
	}
	FUN_0068c2d0(tp);
}
