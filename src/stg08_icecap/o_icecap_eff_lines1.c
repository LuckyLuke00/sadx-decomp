#include "decls.h"

struct _EFFSLOT
{
	struct NJS_POINT3 *points;
	union NJS_COLOR *colors;
	struct NJS_POINT3 *vecspds;
	int nelement;
	int timer;
	struct _EFFSLOT *pprev;
	struct _EFFSLOT *pnext;
};

// GLOBAL: SADX 0x060dbbec
static struct task *eff_tp;

// GLOBAL: SADX 0x060dbbf0
static struct _EFFSLOT *pslottop;

// FUNCTION: SADX 0x00868f20
void ObjectIcecap_eff_lines1_End(struct task *tp)
{
	struct _EFFSLOT *var1 = pslottop;
	while (var1 != 0)
	{
		struct _EFFSLOT *var2 = var1->pprev;
		struct _EFFSLOT *var3 = var1->pnext;
		struct _EFFSLOT *var4 = var3;
		if (var2 == 0)
		{
			pslottop = var3;
		}
		else
		{
			var2->pnext = var3;
		}
		var3 = var1->pnext;
		if (var3 != 0)
		{
			var3->pprev = var1->pprev;
		}
		Free(var1->colors);
		Free(var1->points);
		Free(var1->vecspds);
		Free(var1);
		var1 = var4;
	}
	if (eff_tp == tp)
	{
		eff_tp = 0;
	}
}

// FUNCTION: SADX 0x008691c0
void ObjectIcecap_eff_lines1(struct task *tp)
{
	tp->exec = ObjectIcecap_eff_lines1_Exec;
	tp->dest = ObjectIcecap_eff_lines1_End;
}
