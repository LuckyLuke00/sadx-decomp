#include "decls.h"
extern struct task *p_ModelTask[10];
void FUN_007d6940(struct task *param_1);

// FUNCTION: SADX 0x007d1ce0
struct task *getobjModel(int model_id)
{
	return p_ModelTask[model_id];
}

// FUNCTION: SADX 0x007d1cf0
void deleteModel(int model_id)
{
	if (p_ModelTask[model_id] != 0)
	{
		FreeTask(p_ModelTask[model_id]);
		p_ModelTask[model_id] = 0;
	}
}

// STUB: SADX 0x007d1d20
void dispModelTask(struct task *p_task)
{
}

// STUB: SADX 0x007d1df0
void dispModelTaskEC(struct task *p_task)
{
}

// FUNCTION: SADX 0x007d1ff0
void initModelTask(struct task *p_task)
{
	p_task->exec = execModelTask;
	p_task->disp = dispModelTask;
	p_task->dest = FUN_007d6940;
}

// FUNCTION: SADX 0x007d2010
void initModelTaskEC(struct task *p_task)
{
	p_task->exec = execModelTaskEC;
	p_task->disp = dispModelTaskEC;
	p_task->dest = FUN_007d6940;
}

// STUB: SADX 0x007d20f0
void createModelEC(float pos_x, float pos_y, float pos_z, long ang_x, long ang_y, long ang_z, float scl_x, float scl_y, float scl_z, struct obj *model, struct NJS_TEXLIST *texlist, int model_id)
{
}
