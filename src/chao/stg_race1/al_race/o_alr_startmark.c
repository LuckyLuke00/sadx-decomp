#include "decls.h"
extern struct obj object_cr4_gate_gate[];
extern struct obj object_cr_obj_cr_iwa_cr_iwa[];
extern struct obj object_cr_obj_cr_swaki_cr_swaki[];
// GLOBAL: SADX 0x009c8ab8
static struct TaskInfo ObjectTaskInfo;

struct FUN_00717450_0
{
	struct obj *field_0x0;
};

// FUNCTION: SADX 0x00717450
void ObjectAlrStartMark(struct task *task_p)
{
	// GLOBAL: SADX 0x009c8ad0
	static struct FUN_00717450_0 param = {object_cr4_gate_gate};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}

// FUNCTION: SADX 0x00717470
void ObjectAlrSmallScreen(struct task *task_p)
{
	// GLOBAL: SADX 0x009c8ad4
	static struct FUN_00717450_0 param = {object_cr_obj_cr_swaki_cr_swaki};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}

// FUNCTION: SADX 0x00717490
void ObjectAlrIslet(struct task *task_p)
{
	// GLOBAL: SADX 0x009c8ad8
	static struct FUN_00717450_0 param = {object_cr_obj_cr_iwa_cr_iwa};

	MirenInitTask(task_p, &ObjectTaskInfo, &param);
}
