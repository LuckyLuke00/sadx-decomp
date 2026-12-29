#include "decls.h"
extern struct obj **___KNUCKLES_OBJECTS;
extern struct NJS_MOTION **___KNUCKLES_MOTIONS;

// FUNCTION: SADX 0x0052e810
void FUN_0052e810(struct task *param_1)
{
	struct motionwk *local_8;

	local_8 = (struct motionwk *)CAlloc(1, 0x20);
	if (local_8 == 0)
	{
		return;
	}
	param_1->mwp = local_8;
	*(long *)((char *)local_8 + 0x10) = (long)___KNUCKLES_OBJECTS[54];
	*(long *)((char *)local_8 + 0x14) = (long)___KNUCKLES_OBJECTS[55];
	*(long *)((char *)local_8 + 0x18) = (long)___KNUCKLES_OBJECTS[56];
	local_8->ang_aim.x = *(long *)___KNUCKLES_MOTIONS;
	param_1->dest = PlayerFaceMotionEnd;
	param_1->exec = PlayerFaceMotionExec;
}
