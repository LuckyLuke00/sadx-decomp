#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00436aa0
void FUN_00436aa0(int param_1, Uint32 param_2)
{
	Uint32 var1;
	SOCController *var2;

	var1 = (Float)param_2 * 32767.0 / 10000.0;
	if (param_1 == 0)
	{
		var2 = FUN_00405f00()->GetActiveController();
		if (var2 != NULL)
		{
			var2->VibStart(var1, var1);
		}
	}
}

// FUNCTION: SADX 0x00436b70
void FUN_00436b70(int param_1)
{
	SOCController *var1;

	if (param_1 == 0)
	{
		var1 = FUN_00405f00()->GetActiveController();
		if (var1 != NULL)
		{
			var1->VibStop();
		}
	}
}
