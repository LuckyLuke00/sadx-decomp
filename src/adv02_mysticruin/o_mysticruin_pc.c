#include "decls.h"
extern long mrpc_num;
extern struct task *mrpc_tasks[3];

// FUNCTION: SADX 0x006a9470
void MRPcInitInit()
{
	mrpc_num = 0;
	mrpc_tasks[0] = 0;
	mrpc_tasks[1] = 0;
	mrpc_tasks[2] = 0;
}

// STUB: SADX 0x006a9490
void MRPcEnd()
{
}

// STUB: SADX 0x006a9910
void mrpc_exec_always(struct task *task_p)
{
}

// STUB: SADX 0x006a99a0
void mrpc_talk(struct task *task_p)
{
}

// STUB: SADX 0x006a9b80
void MRPcInit()
{
}
