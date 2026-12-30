#include "decls.h"
extern struct TaskInfo DAT_00961f14;
static void destObject(struct task *task_p);
static void dispObject(struct task *task_p);
static void execObject(struct task *task_p);
static void initObject(struct task *task_p, const struct ActionParam *param_p);
extern NJS_POINT3 TargetPos_a[8];

// FUNCTION: SADX 0x004900e0
long SendTargetCoconutCommand(struct task *objTask_p, struct task *chaoTask_p, signed char cmnd)
{
	struct motionwk *var1;
	long var2;
	var1 = objTask_p->mwp;
	var2 = 0;
	if (*(struct task **)((char *)var1 + 0x18) == chaoTask_p)
	{
		switch (cmnd)
		{
		case 0:
			*(struct task **)((char *)var1 + 0x18) = NULL;
			var2 = 1;
			break;
		case 3:
			if (*(signed char *)var1 == 2)
			{
				var1->work.w[1] = 0;
				*(signed char *)var1 = 3;
				var2 = 1;
			}
			break;
		case 4:
			if (*(signed char *)var1 == 3)
			{
				*(struct task **)((char *)var1 + 0x18) = NULL;
				FreeTask(objTask_p);
				var2 = 1;
			}
			break;
		}
	}
	return var2;
}

// FUNCTION: SADX 0x00490140
long GetTargetCoconutPosition(struct NJS_POINT3 *pos_p, int chaoId)
{
	if (pos_p && (unsigned int)chaoId <= 7)
	{
		*pos_p = TargetPos_a[chaoId];
		return 1;
	}
	return 0;
}

// STUB: SADX 0x00490180
static void initObject(struct task *task_p, const struct ActionParam *param_p)
{
}

// STUB: SADX 0x00490270
static void dispObject(struct task *task_p)
{
}

// FUNCTION: SADX 0x00490310
static void destObject(struct task *task_p)
{
	AlrCommuSendChaoCommand((struct task *)*(int **)((char *)task_p->mwp + 0x18), task_p, 0, 1);
}

// STUB: SADX 0x00490330
float FUN_00490330(struct task *param_1)
{
	return (float)0;
}

// STUB: SADX 0x00490380
static void execObject(struct task *task_p)
{
}

// STUB: SADX 0x00490490
struct task *SetTargetCoconut(int id, const struct NJS_POINT3 *pos_p, const struct Angle3 *ang_p, struct task *chaoTask_p)
{
	return (struct task *)0;
}

// GLOBAL: SADX 0x00961f14
static struct TaskInfo DAT_00961f14 = {32, 2, (void (__cdecl *)(struct task *, void *))initObject, execObject, dispObject, destObject};
