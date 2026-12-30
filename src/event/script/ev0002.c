#include "decls.h"
static void dispChaos0Task(struct task *p_task);
static void execChaos0Task(struct task *p_task);
static void initChaos0Task(struct task *p_task);

// GLOBAL: SADX 0x060cbf64
static struct task *p_Chaos0Task;

// FUNCTION: SADX 0x007ce580
void FUN_007ce580()
{
	if (p_Chaos0Task)
	{
		FreeTask(p_Chaos0Task);
		p_Chaos0Task = 0;
	}
}

// STUB: SADX 0x007ce5a0
void FUN_007ce5a0(float param_1, float param_2, float param_3, int param_4)
{
}

// STUB: SADX 0x007ce600
void FUN_007ce600(int param_1)
{
}

// STUB: SADX 0x007ce640
static void dispChaos0Task(struct task *p_task)
{
}

// STUB: SADX 0x007ce6a0
static void execChaos0Task(struct task *p_task)
{
}

// FUNCTION: SADX 0x007ce8c0
static void initChaos0Task(struct task *p_task)
{
	p_task->exec = execChaos0Task;
	p_task->disp = dispChaos0Task;
	p_task->dest = FUN_007d6940;
}

// FUNCTION: SADX 0x007ce8e0
void FUN_007ce8e0(float param_1, float param_2, float param_3, long param_4)
{
	struct taskwk *var1;
	char *var2;

	p_Chaos0Task = CreateElementalTask(2, 5, initChaos0Task);
	var2 = (char *)MAlloc(0x20);
	var1 = p_Chaos0Task->twp;
	var1->pos.x = param_1;
	var1->value.ptr = var2;
	var1->pos.y = param_2;
	var1->mode = 0;
	var1->ang.y = param_4;
	var1->pos.z = param_3;
	var1->scl.x = 0.8f;
	var1->scl.y = 0.8f;
	var1->scl.z = 0.8f;
	var1->counter.f = 0.0f;
	*(unsigned char *)(var2 + 0x1c) = 0x99;
}
