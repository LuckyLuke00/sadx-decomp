#include "decls.h"

// STUB: SADX 0x007dd900
void mghand_exec(struct task *tp)
{
}

// FUNCTION: SADX 0x007dd9b0
struct task *mghand_init(float x, float y, float z, long ax, long ay, long az)
{
	struct task *var1;
	var1 = CreateElementalTask(3, 3, mghand_exec);
	if (var1 != 0)
	{
		var1->twp->pos.x = x;
		var1->twp->pos.y = y;
		var1->twp->pos.z = z;
		var1->twp->ang.x = ax;
		var1->twp->ang.y = ay;
		var1->twp->ang.z = az;
		var1->twp->wtimer = 0;
		var1->twp->counter.l = 0;
		var1->mwp->ang_spd.x = 0x20;
		var1->mwp->ang_spd.y = 0x200;
		var1->disp = mghand_draw;
		var1->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
	}
	return var1;
}

// FUNCTION: SADX 0x007dda40
void chgMghandMod(struct task *tp, signed char mode)
{
	if (tp != NULL)
	{
		if (tp->twp->mode == 0)
		{
			tp->twp->mode = mode;
		}
	}
}

// FUNCTION: SADX 0x007dda60
void mghandsetspd(struct task *tp, long open_spd, long close_spd)
{
	if (tp != 0)
	{
		tp->mwp->ang_spd.x = open_spd;
		tp->mwp->ang_spd.y = close_spd;
	}
}
