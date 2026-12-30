#include "decls.h"
void FUN_008c1fb0(struct task *param_1);

// FUNCTION: SADX 0x008c1f20
void FUN_008c1f20(struct task *param_1, short *param_2)
{
	struct motionwk *local_8;
	local_8 = param_1->mwp;
	local_8->work.w[0] = 0;
	local_8->work.w[1] = param_2[0];
	*(int *)((char *)local_8 + 4) = *(int *)(param_2 + 2);
	*(int *)((char *)local_8 + 8) = *(int *)(param_2 + 4);
}

// FUNCTION: SADX 0x008c1f60
void FUN_008c1f60(struct task *param_1)
{
	struct motionwk *local_8;
	local_8 = param_1->mwp;
	FUN_008c1fb0(param_1);
	local_8->work.w[0]++;
	if (local_8->work.w[0] >= local_8->work.w[1])
	{
		local_8->work.w[0] = 0;
	}
}

// FUNCTION: SADX 0x008c1fb0
void FUN_008c1fb0(struct task *param_1)
{
	int *local_cg;
	struct taskwk *local_8g;
	if (loop_count != 0)
	{
		return;
	}
	local_8g = param_1->twp;
	local_cg = (int *)param_1->mwp;
	njPushMatrix(0);
	njTranslateV(0, &local_8g->pos);
	MirenObjRotateMobileLandObject(&local_8g->ang);
	___njDrawSprite3D((struct NJS_SPRITE *)local_cg[1], *(short *)local_cg, local_cg[2]);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x008c2030
void FUN_008c2030(const struct Angle3 *param_1)
{
	if (param_1->x != 0)
	{
		njRotateX(0, (Uint16)param_1->x);
	}
}
