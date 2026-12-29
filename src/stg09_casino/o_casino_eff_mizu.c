#include "decls.h"
extern struct task *mizu_tp;

// GLOBAL: SADX 0x060dc4cc
static struct _MIZUSLOT *pslottop;

// FUNCTION: SADX 0x0088c400
void ObjectCasinoMizuEnd(struct task *tp)
{
	struct _MIZUSLOT *var1 = pslottop;
	while (var1 != 0)
	{
		struct _MIZUSLOT *var2 = var1->pprev;
		struct _MIZUSLOT *var3 = var1->pnext;
		struct _MIZUSLOT *var4 = var3;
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
	if (mizu_tp == tp)
	{
		mizu_tp = 0;
	}
}

// STUB: SADX 0x0088c460
void ObjectCasinoMizuDraw(struct task *tp)
{
}

// STUB: SADX 0x0088c640
void MizuSmoke1(float x, float y, float z, float spd)
{
}

// STUB: SADX 0x0088c720
void MizuSmoke2(float x, float y, float z, float spd)
{
}

// FUNCTION: SADX 0x0088ce20
void ObjectCasinoMizu1(struct task *tp)
{
	tp->disp = ObjectCasinoMizuDraw;
	tp->exec = ObjectCasinoMizuExec;
	tp->dest = ObjectCasinoMizuEnd;
}
