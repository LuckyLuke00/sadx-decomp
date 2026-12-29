#include "decls.h"
// GLOBAL: SADX 0x00a09e64
static struct TaskInfo ObjectTaskInfo;

struct FUN_007e5700_0
{
	unsigned char field_0x0;
};

// FUNCTION: SADX 0x007e5700
void ObjectCartPreviousZone(struct task *task_p)
{
	// GLOBAL: SADX 0x00a09e7c
	static struct FUN_007e5700_0 param = {1};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}

// FUNCTION: SADX 0x007e5720
void ObjectCartNextZone(struct task *task_p)
{
	// GLOBAL: SADX 0x00a09e7d
	static struct FUN_007e5700_0 param = {2};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}
