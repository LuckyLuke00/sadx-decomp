#include "decls.h"
extern int nAfterImageStart;
extern int nAfterImagePartsStart[2];
extern struct AI_POS AfterImagePos[32];

// FUNCTION: SADX 0x0070efd0
void E101R_InitAfterImagePartsPos(struct task *pTask)
{
	nAfterImagePartsStart[0] = 0;
	nAfterImagePartsStart[1] = 0;
}

// STUB: SADX 0x0070f020
void E101R_CalcAfterImageNum(struct E101R_WK *pE101RWk, int flag, int *pNum)
{
}

// STUB: SADX 0x0070f400
void E101R_SetAfterImagePos(struct task *pTask)
{
}

// FUNCTION: SADX 0x0070fb50
void E101R_AfterImageMagni(struct E101R_WK *pE101RWk, struct NJS_ACTION *pAction)
{
	struct task *var1 = CreateElementalTask(2, 4, aiMagniExec);
	if (var1 != 0)
	{
		struct AI_MAGNI_WK *var2 = (struct AI_MAGNI_WK *)MAlloc(sizeof(struct AI_MAGNI_WK));
		if (var2 != 0)
		{
			int var3 = nAfterImageStart;
			var1->awp = (struct anywk *)var2;
			var2->fScale = 1.0f;
			var2->fRate = 0.5f;
			var2->pAfpos = &AfterImagePos[var3 - 1];
			var2->pAction = pAction;
		}
		else
		{
			DestroyTask(var1);
		}
	}
}
