#include "decls.h"

// FUNCTION: SADX 0x0056db40
void FUN_0056db40(struct MSGC *param_1, long param_2, long param_3)
{
	long local_8;
	for (local_8 = param_2; local_8 != 0; local_8--)
	{
		param_1->bc.argb.a = param_1->bc.argb.a + param_3 < 0 ? 0 : (param_1->bc.argb.a + param_3 > 255 ? 255 : param_1->bc.argb.a + param_3);
		UNKNOWN_WAIT_MACRO(1, param_1);
	}
}
