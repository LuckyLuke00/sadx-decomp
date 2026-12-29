#include "decls.h"
extern long ulGlobalMode;
extern unsigned char DAT_05cd14e1;
void AddScore(long add);

// FUNCTION: SADX 0x00547040
void FUN_00547040(int param_1)
{
	if ((ulGlobalMode == 9) && (DAT_05cd14e1 == 1))
	{
		AddScore(param_1);
	}
}

