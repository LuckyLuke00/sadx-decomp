#include "decls.h"
struct taskwk *FUN_007430b0(struct task *param_1);

// GLOBAL: SADX 0x060cb770
static struct task *task_gattai;

// STUB: SADX 0x007430b0
struct taskwk *FUN_007430b0(struct task *param_1)
{
	return (struct taskwk *)0;
}

// STUB: SADX 0x00743120
void FUN_00743120()
{
}

// FUNCTION: SADX 0x00743180
void FUN_00743180()
{
	if (task_gattai)
	{
		FreeTask(task_gattai);
		task_gattai = 0;
	}
}
