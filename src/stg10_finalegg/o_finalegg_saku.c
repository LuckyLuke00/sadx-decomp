#include "decls.h"
#include <string.h>
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);

// GLOBAL: SADX 0x060dd0c0
static struct taskwk *usobanetwp[20];

// GLOBAL: SADX 0x060dd110
static int nusobaneref;

// FUNCTION: SADX 0x008916b0
static void SetGomuFlag(float x, float y, struct taskwk *twp)
{
	twp->counter.w[1] = 0;
	switch ((signed char)x % 3)
	{
	case 0:
		twp->counter.w[1] = 8;
		break;
	case 1:
		twp->counter.w[1] = 0x18;
		break;
	case 2:
		twp->counter.w[1] = 4;
		break;
	}
	switch ((signed char)y % 3)
	{
	case 0:
		twp->counter.w[1] |= 1;
		break;
	case 1:
		twp->counter.w[1] |= 2;
		break;
	}
}

// FUNCTION: SADX 0x00891720
void Object_finalegg_saku_End(struct task *tp)
{
	int var2;
	struct taskwk *var1 = tp->twp;

	nusobaneref--;
	for (var2 = 0; var2 < 20; var2++)
	{
		if (usobanetwp[var2] == var1)
		{
			usobanetwp[var2] = 0;
		}
	}
}

// STUB: SADX 0x00891750
static void Object_finalegg_saku_Draw(struct task *tp)
{
}

// STUB: SADX 0x00891c70
static void Object_finalegg_saku_Exec(struct task *tp)
{
}

// FUNCTION: SADX 0x00892480
static void Object_finalegg_saku_Init(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	int var2;

	if (!FUN_004c39c0(tp))
	{
		CCL_Init(tp, object_finalegg_saku_info, 3, 4);
	}
	tp->disp = Object_finalegg_saku_Draw;
	tp->exec = Object_finalegg_saku_Exec;
	tp->dest = Object_finalegg_saku_End;
	SetGomuFlag(var1->scl.x, var1->scl.y, var1);
	var1->btimer = (unsigned char)var1->scl.z;
	var1->wtimer = 2;
	var1->timer.f = 0.0f;
	var1->value.f = 0.0f;
	var1->scl.z = 0.0f;
	if (nusobaneref++ == 0)
	{
		memset(usobanetwp, 0, sizeof(usobanetwp));
	}
	if (var1->btimer != 0)
	{
		for (var2 = 0; var2 < 20; var2++)
		{
			if (usobanetwp[var2] == NULL)
			{
				usobanetwp[var2] = var1;
				break;
			}
		}
	}
}

// FUNCTION: SADX 0x00892570
void Object_finalegg_saku(struct task *tp)
{
	if (!CheckRangeOut(tp))
	{
		Object_finalegg_saku_Init(tp);
	}
}
