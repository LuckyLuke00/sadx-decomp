#include "decls.h"

// FUNCTION: SADX 0x00694d30
void FUN_00694d30(struct task *param_1)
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
	ds_DrawObjectClip((struct obj *)var1->counter.ptr, 1.0f);
	njPopMatrix(1);
}

// STUB: SADX 0x00694e20
void ObjectECBook1(struct task *tp)
{
}

// FUNCTION: SADX 0x00694e40
void ObjectECBook2(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct obj *var2 = (struct obj *)___ADV01_OBJECTS;

	var1->counter.ptr = var2->child;
	var1->smode = 0;
	tp->exec = BookRegular;
}

// FUNCTION: SADX 0x00694e60
void ObjectECBook3(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct obj *var2 = (struct obj *)___ADV01_OBJECTS;

	var1->counter.ptr = var2->sibling;
	var1->smode = 0;
	tp->exec = BookRegular;
}
