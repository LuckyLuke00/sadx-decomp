#include "decls.h"
void FUN_00880ac0(struct task *param_1);
struct task;
extern struct NJS_SPRITE sprite_bigstar;

// FUNCTION: SADX 0x00880ac0
void FUN_00880ac0(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;

	if (loop_count)
	{
		return;
	}
	___njSetTexture(&texlist_bigstar);
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (camera_twp->ang.y)
	{
		njRotateY(0, (Uint16)camera_twp->ang.y);
	}
	FUN_0067d2d0(0, var1->scl.x, var1->scl.x, var1->scl.x);
	___njDrawSprite3D(&sprite_bigstar, var1->btimer, 0x20);
	njPopMatrix(1);
}

// STUB: SADX 0x00880b50
void FUN_00880b50(struct task *tp)
{
}
