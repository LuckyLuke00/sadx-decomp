#include "decls.h"
extern struct taskwk *chaostwp;
extern struct task *g_chaos0_ctrl_task_p;
void FUN_007d6940(struct task *param_1);

// FUNCTION: SADX 0x007dc950
void initChaos0CtrlTask(struct task *task_p)
{
	task_p->exec = execChaos0CtrlTask;
	task_p->disp = 0;
	task_p->dest = FUN_007d6940;
}

// FUNCTION: SADX 0x007e0520
void StgChaos0CtrlOff()
{
	struct task *var1;
	struct taskwk *var2;
	void *var3;

	if (g_chaos0_ctrl_task_p == 0)
		return;
	var1 = g_chaos0_ctrl_task_p;
	var2 = var1->twp;
	var3 = var2->value.ptr;
	chaostwp->pos.x = *(float *)var3;
	chaostwp->pos.y = *(float *)((char *)var3 + 4);
	chaostwp->pos.z = *(float *)((char *)var3 + 8);
	chaostwp->ang.x = *(int *)((char *)var3 + 0xc);
	chaostwp->ang.y = *(int *)((char *)var3 + 0x10);
	chaostwp->ang.z = *(int *)((char *)var3 + 0x14);
	DestroyTask(var1);
	g_chaos0_ctrl_task_p = 0;
	EvChaosExit();
}

// FUNCTION: SADX 0x007e05a0
void StgChaos0SetPos(float pos_x, float pos_y, float pos_z)
{
	struct taskwk *var1 = g_chaos0_ctrl_task_p->twp;
	var1->pos.x = pos_x;
	var1->pos.y = pos_y;
	var1->pos.z = pos_z;
	chaostwp->pos.x = pos_x;
	chaostwp->pos.y = pos_y;
	chaostwp->pos.z = pos_z;
}

// FUNCTION: SADX 0x007e05e0
void StgChaos0SetAng(long ang_x, long ang_y, long ang_z)
{
	struct taskwk *var1;

	var1 = g_chaos0_ctrl_task_p->twp;
	var1->ang.x = ang_x;
	var1->ang.y = ang_y;
	var1->ang.z = ang_z;
	chaostwp->ang.x = ang_x;
	chaostwp->ang.y = ang_y;
	chaostwp->ang.z = ang_z;
}

// STUB: SADX 0x007e0620
void StgChaos0CtrlOn(float pos_x, float pos_y, float pos_z, long ang_x, long ang_y, long ang_z, long rot_spd)
{
}
