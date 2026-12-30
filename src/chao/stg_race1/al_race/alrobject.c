#include "decls.h"
extern struct TaskInfo DAT_00961adc;
struct task *AlrObjSetTask(const struct TaskInfo *info_p, void *param_p);

// GLOBAL: SADX 0x05b35c50
static struct task *ObjectManageTask_p;

// STUB: SADX 0x0048a780
void UvScroll(union NJS_COLOR *pUv, int num, int inc_u, int inc_v)
{
}

// FUNCTION: SADX 0x0048a7f0
void AlrObjFreeManageTask()
{
	if (ObjectManageTask_p)
	{
		FreeTask(ObjectManageTask_p);
		ObjectManageTask_p = 0;
	}
}

// FUNCTION: SADX 0x0048a810
struct task *AlrObjSetTask(const struct TaskInfo *info_p, void *param_p)
{
	if (ObjectManageTask_p == 0)
	{
		return 0;
	}
	return MirenSetChildTask(ObjectManageTask_p, info_p, param_p);
}

// STUB: SADX 0x0048a830
void AlrObjSetTaskWork(struct taskwk *taskWk_p, const struct obj *obj_p)
{
}

// FUNCTION: SADX 0x0048a950
struct task *AlrObjSetManageTask()
{
	return MirenSetTask((enum tasklevel)3, &DAT_00961adc, 0);
}
