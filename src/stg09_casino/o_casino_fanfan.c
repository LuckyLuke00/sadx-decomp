#include "decls.h"
static void Exec(struct task *tp);
static void Disp(struct task *tp);
extern void *pkuzubuffer;
extern int kuzuref;
extern long fanstat[5];

// FUNCTION: SADX 0x00874d80
long ObjCasino_GetFanStatus(signed char ID)
{
	if (ID < 5)
	{
		return fanstat[ID];
	}
	return 0;
}

// FUNCTION: SADX 0x008752f0
static void End(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (var1->counter.l != 0)
	{
		if (pkuzubuffer != 0)
		{
			if (--kuzuref == 0)
			{
				Free(pkuzubuffer);
				pkuzubuffer = 0;
			}
		}
		var1->counter.l = 0;
	}
}

// STUB: SADX 0x00875330
static void Disp(struct task *tp)
{
}

// STUB: SADX 0x008753c0
static void Exec(struct task *tp)
{
}

// FUNCTION: SADX 0x00875a30
void ObjectCasinoFanfan(struct task *tp)
{
	struct taskwk *var1;

	var1 = tp->twp;
	if (CheckRangeOutWithR(tp, 2250000.0f) == 0)
	{
		var1->mode = 0;
		var1->value.f = 0.0f;
		var1->wtimer = 0;
		var1->timer.w[0] = 0;
		var1->counter.l = 0;
		tp->exec = Exec;
		tp->disp = Disp;
		tp->dest = End;
	}
}
