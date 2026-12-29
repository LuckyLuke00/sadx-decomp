#include "decls.h"
static void initBg(struct task *task_p, const void *param_p);
static void execBg(struct task *task_p);
static void dispBg(struct task *task_p);
static void destBg(struct task *task_p);

// GLOBAL: SADX 0x00a0a32c
static struct TaskInfo DAT_00a0a32c = {12, 2, (void (__cdecl *)(struct task *, void *))initBg, execBg, dispBg, destBg};

// STUB: SADX 0x007e6be0
static void dispBg(struct task *task_p)
{
}

// STUB: SADX 0x007e6cc0
static void destBg(struct task *task_p)
{
}

// STUB: SADX 0x007e6cf0
static void execBg(struct task *task_p)
{
}

// STUB: SADX 0x007e6e00
static void initBg(struct task *task_p, const void *param_p)
{
}

// FUNCTION: SADX 0x007e6e40
void Bg_SandBoard(struct task *task_p)
{
	MirenInitTask(task_p, &DAT_00a0a32c, 0);
}
