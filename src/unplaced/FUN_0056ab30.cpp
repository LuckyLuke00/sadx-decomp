#include "decls.h"

// FUNCTION: SADX 0x0056ab30
void FUN_0056ab30()
{
	ADX_Close();
	ADXTaskInit();
	dsInitInt(2, 1);
	EV_PcNpcEnd();
}

// FUNCTION: SADX 0x0056ab50
int FUN_0056ab50(struct EVINFO2 *param_1)
{
	if (param_1->tp != 0)
	{
		return TH_GetStatus((struct thread *)param_1->tp);
	}
	else
	{
		return 4;
	}
}
