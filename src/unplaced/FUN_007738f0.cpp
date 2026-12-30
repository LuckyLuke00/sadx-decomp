#include "decls.h"

// GLOBAL: SADX 0x060cba34
static struct task *task_gattai;

// STUB: SADX 0x007738f0
void FUN_007738f0(struct task *param_1)
{
}

// STUB: SADX 0x00773960
void FUN_00773960()
{
}

// FUNCTION: SADX 0x007739c0
void FUN_007739c0()
{
	if (task_gattai)
	{
		FreeTask(task_gattai);
		task_gattai = 0;
	}
}
