#include "decls.h"

// GLOBAL: SADX 0x060cbb9c
static struct task *task_gattai;

// STUB: SADX 0x007911a0
void FUN_007911a0(struct task *param_1)
{
}

// STUB: SADX 0x00791210
void FUN_00791210()
{
}

// FUNCTION: SADX 0x00791270
void FUN_00791270()
{
	if (task_gattai)
	{
		FreeTask(task_gattai);
		task_gattai = 0;
	}
}
