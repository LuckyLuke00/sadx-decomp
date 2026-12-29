#include "decls.h"
extern struct taskwk *chaostwp;
extern struct task *g_Chaos6CtrlTask_p;

// FUNCTION: SADX 0x007d7f00
void StgChaos6CtrlOff()
{
	struct task *var1;
	struct taskwk *var2;
	void *var3;

	if (g_Chaos6CtrlTask_p == 0)
		return;
	var1 = g_Chaos6CtrlTask_p;
	var2 = var1->twp;
	var3 = var2->value.ptr;
	chaostwp->pos.x = *(float *)var3;
	chaostwp->pos.y = *(float *)((char *)var3 + 4);
	chaostwp->pos.z = *(float *)((char *)var3 + 8);
	chaostwp->ang.x = *(int *)((char *)var3 + 0xc);
	chaostwp->ang.y = *(int *)((char *)var3 + 0x10);
	chaostwp->ang.z = *(int *)((char *)var3 + 0x14);
	DestroyTask(var1);
	g_Chaos6CtrlTask_p = 0;
	EvChaosExit();
}

// FUNCTION: SADX 0x007d7f80
void StgChaos6Human2Water()
{
	EvChaos6Human2Water();
}

// FUNCTION: SADX 0x007d7f90
void StgChaos6Water2Human()
{
	EvChaos6Water2Human();
}

// FUNCTION: SADX 0x007d7fa0
void StgChaos6SetPos(float pos_x, float pos_y, float pos_z)
{
	struct taskwk *var1 = g_Chaos6CtrlTask_p->twp;
	var1->pos.x = pos_x;
	var1->pos.y = pos_y;
	var1->pos.z = pos_z;
	chaostwp->pos.x = pos_x;
	chaostwp->pos.y = pos_y;
	chaostwp->pos.z = pos_z;
}

// FUNCTION: SADX 0x007d7fe0
void StgChaos6SetAng(long ang_x, long ang_y, long ang_z)
{
	struct taskwk *var1;

	var1 = g_Chaos6CtrlTask_p->twp;
	var1->ang.x = ang_x;
	var1->ang.y = ang_y;
	var1->ang.z = ang_z;
	chaostwp->ang.x = ang_x;
	chaostwp->ang.y = ang_y;
	chaostwp->ang.z = ang_z;
}

// STUB: SADX 0x007d8020
void StgChaos6CtrlOn(float pos_x, float pos_y, float pos_z, long ang_x, long ang_y, long ang_z, long rot_spd)
{
}
