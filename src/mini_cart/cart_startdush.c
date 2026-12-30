#include "decls.h"
extern void setDashParam(struct task *tp);
void setDashParam(struct task *tp);
void SetCartBonusAdd(float spd);
void FreeTask(struct task *tp);
extern float add_rate;
extern long e_flame;

// FUNCTION: SADX 0x007e4e70
void setDashParam(struct task *tp)
{
	unsigned short var1;

	SetCartBonusAdd(add_rate);
	var1 = tp->twp->wtimer;
	tp->twp->wtimer = var1 + 1;
	if (var1 > 0x3c)
	{
		FreeTask(tp);
	}
}

// STUB: SADX 0x007e4eb0
void startDushCheck(struct task *tp)
{
}

// FUNCTION: SADX 0x007e4f60
void InitStartDushCheck()
{
	CreateElementalTask(2, 3, startDushCheck);
	e_flame = 0;
}
