#include "decls.h"

// GLOBAL: SADX 0x060cce58
static struct task *JetTsk;

// FUNCTION: SADX 0x007e0020
void evFreeEgm1JetTask(void)
{
	if (JetTsk != NULL)
	{
		DestroyTask(JetTsk);
	}
}

// FUNCTION: SADX 0x007e0040
void evChgEgm1Jet(enum Egm1JetCmdEnum jet_cmd)
{
	struct anywk *var1;

	var1 = JetTsk->awp;
	*(int *)((char *)var1 + 0xa4) = 0;
	*(int *)((char *)var1 + 0xa8) = jet_cmd;
}
