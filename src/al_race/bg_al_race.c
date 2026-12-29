#include "decls.h"
static void initBg(struct task *task_p, const void *param_p);
static void execBg(struct task *task_p);
static void dispBg(struct task *task_p);
static void destBg(struct task *task_p);

// GLOBAL: SADX 0x0099226c
static struct TaskInfo BgTaskInfo = {12, 2, (void (__cdecl *)(struct task *, void *))initBg, execBg, dispBg, destBg};

// FUNCTION: SADX 0x005a51d0
void Bg_AL_Race(struct task *task_p)
{
	MirenInitTask(task_p, &BgTaskInfo, 0);
}

// STUB: SADX 0x005a51f0
static void initBg(struct task *task_p, const void *param_p)
{
}

// STUB: SADX 0x005a5260
static void execBg(struct task *task_p)
{
}

// STUB: SADX 0x005a5360
static void dispBg(struct task *task_p)
{
}

// FUNCTION: SADX 0x005a5450
static void destBg(struct task *task_p)
{
	struct BgTask *local_8g = (struct BgTask *)task_p->mwp;
	struct NJS_TEXLIST *local_cg = local_8g->texList_p;

	if (local_cg != 0)
	{
		late_ReleaseTexture(local_cg);
		local_8g->texList_p = 0;
	}
}
