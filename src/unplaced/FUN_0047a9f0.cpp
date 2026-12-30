#include "decls.h"
extern struct ODE_MENU_MASTER_WORK *pMaster;

// FUNCTION: SADX 0x0047a9f0
void FUN_0047a9f0()
{
	if (pMaster)
	{
		if (pMaster->mfStageExit)
		{
			(*(void (**)(void *))((char *)pMaster + 0x34))(pMaster);
		}
	}
}
