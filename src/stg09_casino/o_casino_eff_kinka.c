#include "decls.h"

struct _EFFSLOT
{
	int field_0x0[15];
	struct _EFFSLOT *field_0x3c;
	struct _EFFSLOT *field_0x40;
};

// GLOBAL: SADX 0x060dc4d0
static struct task *eff_tp;

// GLOBAL: SADX 0x060dc4d4
static struct _EFFSLOT *pslottop;

// FUNCTION: SADX 0x0088d030
void ObjectCasino_eff_kinka1_End(struct task *tp)
{
	struct _EFFSLOT *var1 = pslottop;
	while (var1 != 0)
	{
		struct _EFFSLOT *var2 = var1->field_0x3c;
		struct _EFFSLOT *var3 = var1->field_0x40;
		struct _EFFSLOT *var4 = var3;
		if (var2 == 0)
		{
			pslottop = var3;
		}
		else
		{
			var2->field_0x40 = var3;
		}
		var3 = var1->field_0x40;
		if (var3 != 0)
		{
			var3->field_0x3c = var1->field_0x3c;
		}
		Free(var1);
		var1 = var4;
	}
	if (eff_tp == tp)
	{
		eff_tp = 0;
	}
}

// FUNCTION: SADX 0x0088d4f0
void ObjectCasino_eff_kinka1(struct task *tp)
{
	tp->disp = ObjectCasino_eff_kinka1_Draw;
	tp->exec = ObjectCasino_eff_kinka1_Exec;
	tp->dest = ObjectCasino_eff_kinka1_End;
}
