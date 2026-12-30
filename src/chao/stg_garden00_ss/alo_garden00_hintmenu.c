#include "decls.h"
void ALO_XYButtonShow(int id);
void Free(void *mp);

struct FUN_00479000_0
{
	int field_0x0[5];
	struct SAlMsgWin *field_0x14;
	struct SAlMsgWin *field_0x18;
	struct SAlMsgWin *field_0x1c;
};

// FUNCTION: SADX 0x00479000
static void FUN_00479000(struct FUN_00479000_0 *param_1)
{
	if (param_1->field_0x14 != 0)
	{
		AlMsgWinDelete(param_1->field_0x14);
		Free(param_1->field_0x14);
		param_1->field_0x14 = 0;
	}
	if (param_1->field_0x18 != 0)
	{
		AlMsgWinDelete(param_1->field_0x18);
		Free(param_1->field_0x18);
		param_1->field_0x18 = 0;
	}
	if (param_1->field_0x1c != 0)
	{
		AlMsgWinDelete(param_1->field_0x1c);
		Free(param_1->field_0x1c);
		param_1->field_0x1c = 0;
	}
}

// FUNCTION: SADX 0x00479840
static void FUN_00479840(struct FUN_00479000_0 *param_1)
{
	FUN_00479000(param_1);
	ALO_XYButtonShow(1);
}

// FUNCTION: SADX 0x00479910
void AlgKinderPrDest(struct task *tp)
{
	struct FUN_00479000_0 *var1 = (struct FUN_00479000_0 *)tp->awp;

	FUN_00479840(var1);
	Free(var1);
	tp->awp = 0;
}

// FUNCTION: SADX 0x00479ac0
long AloG00HintmenuOver(struct task *tp)
{
	if ((tp->awp != 0) && (*(int *)tp->awp == 3))
	{
		return 1;
	}
	return 0;
}
