#include "decls.h"
extern struct task *kikan_tp;

// GLOBAL: SADX 0x060d0ac8
static struct _KIKANSLOT *pslottop;

// FUNCTION: SADX 0x0083d9b0
void ObjectSkydeck_kikanjyu1_End(struct task *tp)
{
	struct _KIKANSLOT *var1 = pslottop;
	while (var1 != 0)
	{
		struct _KIKANSLOT *var2 = var1->pprev;
		struct _KIKANSLOT *var3 = var1->pnext;
		struct _KIKANSLOT *var4 = var3;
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
		Free(var1);
		var1 = var4;
	}
	if (kikan_tp == tp)
	{
		kikan_tp = 0;
	}
}

// STUB: SADX 0x0083da10
void ObjectSkydeck_kikanjyu1_Draw(struct task *tp)
{
}

// FUNCTION: SADX 0x0083de50
void ObjectSkydeck_kikanjyu1(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (FUN_004c39c0(tp) == 0)
	{
		CCL_Init(tp, object_kikanjyu1_info, 2, 4);
	}
	tp->disp = ObjectSkydeck_kikanjyu1_Draw;
	tp->exec = ObjectSkydeck_kikanjyu1_Exec;
	tp->dest = ObjectSkydeck_kikanjyu1_End;
	var1->wtimer = 0;
}
