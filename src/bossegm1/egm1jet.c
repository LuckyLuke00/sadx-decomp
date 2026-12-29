#include "decls.h"
void FreeTask(struct task *tp);

// GLOBAL: SADX 0x060b9954
static struct task *JetTsk;

// FUNCTION: SADX 0x006c2720
void FreeEgm1JetTask()
{
	FreeTask(JetTsk);
}

// FUNCTION: SADX 0x006c2730
void ChgEgm1Jet(enum Egm1JetCmdEnum jet_cmd)
{
	struct anywk *local_8 = JetTsk->awp;
	if (*(int *)((char *)local_8 + 0xa8) != 0)
	{
		*(int *)((char *)local_8 + 0xa4) = 0;
		*(int *)((char *)local_8 + 0xa8) = (int)jet_cmd;
	}
}

// FUNCTION: SADX 0x006c2760
unsigned long GetEgm1JetPassFrame()
{
	struct anywk *var1 = JetTsk->awp;
	return *(unsigned long *)((char *)var1 + 0xa4);
}
