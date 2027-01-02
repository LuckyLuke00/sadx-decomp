#include "decls.h"
#include "../advertise.h"

extern unsigned int DAT_05bb00ac;
extern unsigned int DAT_05bb00b0;

// FUNCTION: SADX 0x004f6250
void FUN_004f6250(unsigned int param_1)
{
	DAT_05bb00ac = param_1;
	DAT_05bb00b0 = FUN_0041a800()->TimeGetTime();
}

// FUNCTION: SADX 0x004f6280
int FUN_004f6280()
{
	if (FUN_0041a800()->TimeGetTime() - DAT_05bb00b0 >= DAT_05bb00ac)
	{
		return 5;
	}
	else
	{
		return 3;
	}
}
