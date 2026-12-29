#include "decls.h"
void FUN_007d6940(struct task *);
int FUN_007d5120();
extern struct task *p_ScanLineTask;

// FUNCTION: SADX 0x007d4f70
void deleteScanLine()
{
	if (p_ScanLineTask)
	{
		FreeTask(p_ScanLineTask);
		p_ScanLineTask = 0;
	}
}

// STUB: SADX 0x007d50e0
void dispScanLineTask(struct task *p_task)
{
}

#pragma optimize("", off)
// STUB: SADX 0x007d5120
int FUN_007d5120()
{
	return (int)0;
}
#pragma optimize("", on)

// FUNCTION: SADX 0x007d5140
int FUN_007d5140()
{
	return FUN_007d5120();
}

// FUNCTION: SADX 0x007d5150
void initScanLineTask(struct task *p_task)
{
	p_task->exec = (void (__cdecl *)(struct task *))FUN_007d5140;
	p_task->disp = (void (__cdecl *)(struct task *))FUN_007d5120;
	p_task->dest = FUN_007d6940;
}

// FUNCTION: SADX 0x007d5170
void createScanLine(unsigned char a, unsigned char r, unsigned char g, unsigned char b, int res)
{
	p_ScanLineTask = CreateElementalTask(2, 5, initScanLineTask);
	unsigned char *var1 = (unsigned char *)MAlloc(8);
	struct taskwk *var2 = p_ScanLineTask->twp;
	var2->value.ptr = var1;
	var2->mode = 0;
	var2->counter.l = 0;
	var1[3] = a;
	var1[2] = r;
	var1[1] = g;
	var1[0] = b;
	*(int *)(var1 + 4) = res;
}
