#include "decls.h"
extern struct task *g_Chaos7CtrlTask_p;

// FUNCTION: SADX 0x007d5620
void StgChaos7CtrlOff(int fexit)
{
	struct task *var1;
	struct taskwk *var2;
	void *var3;

	if (g_Chaos7CtrlTask_p == 0)
		return;
	var1 = g_Chaos7CtrlTask_p;
	var2 = var1->twp;
	var3 = var2->value.ptr;
	*(float *)((char *)chaostwp + 0x20) = *(float *)var3;
	*(float *)((char *)chaostwp + 0x24) = *(float *)((char *)var3 + 4);
	*(float *)((char *)chaostwp + 0x28) = *(float *)((char *)var3 + 8);
	*(int *)((char *)chaostwp + 0x14) = *(int *)((char *)var3 + 0xc);
	*(int *)((char *)chaostwp + 0x18) = *(int *)((char *)var3 + 0x10);
	*(int *)((char *)chaostwp + 0x1c) = *(int *)((char *)var3 + 0x14);
	DestroyTask(var1);
	g_Chaos7CtrlTask_p = 0;
	if (fexit != 0)
		EvChaosExit();
}
