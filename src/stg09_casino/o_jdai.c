#include "decls.h"
extern unsigned long PinballFlag;
extern unsigned char PinballCameraMode;

// FUNCTION: SADX 0x00885010
void cCameraReturn(struct task *ctp)
{
	struct taskwk *var1 = ctp->twp;
	if (--var1->btimer == 0)
	{
		PinballCameraMode = 0x80;
		if (var1->smode != 0)
		{
			PinballFlag |= 2;
		}
		else
		{
			PinballFlag |= 4;
		}
		ctp->ptp->twp->flag &= 0xfeff;
		FreeTask(ctp);
	}
}

// STUB: SADX 0x00885060
void cNormal(struct task *ctp)
{
}
