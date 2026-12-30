#include "decls.h"
extern struct TaskInfo DAT_00a0a678;

// GLOBAL: SADX 0x060cd388
static struct task *ObjectManageTask_p;

// FUNCTION: SADX 0x007e7150
struct task *SandObjSetChildTask(const struct TaskInfo *info_p, void *param_p)
{
	if (ObjectManageTask_p == 0)
	{
		return 0;
	}
	return MirenSetChildTask(ObjectManageTask_p, info_p, param_p);
}

// STUB: SADX 0x007e7170
void initObject(struct task *task_p, const void *param_p)
{
}

// FUNCTION: SADX 0x007e7220
struct task *SandObjSetManageTask()
{
	return MirenSetTask((enum tasklevel)3, &DAT_00a0a678, 0);
}
