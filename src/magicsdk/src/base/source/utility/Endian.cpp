#include "decls.h"
#include "../../../../../advertise.h"
#include <string.h>

// FUNCTION: SADX 0x00929f70
void Magic::Base::SwapMemory(void *param_1, const void *param_2, int param_3, int param_4)
{
	if (param_1 == NULL || param_2 == NULL || param_3 <= 0 || param_4 <= 0)
	{
		return;
	}
	bool var1 = param_1 == param_2;
	if (param_3 == 1)
	{
		if (var1)
		{
			return;
		}
		memcpy(param_1, param_2, param_4);
	}
	char *var2 = (char *)param_1;
	char *var3 = (char *)param_2;
	for (int var4 = 0; var4 < param_4; var4++)
	{
		int var5 = param_3 - 1;
		int var6 = var1 ? param_3 / 2 : 0;
		char *var7 = var2;
		do
		{
			char var8 = var3[var5];
			var3[var5] = *var7;
			*var7 = var8;
			var7++;
			var5--;
		}
		while (var5 >= var6);
		var2 += param_3;
		var3 += param_3;
	}
}
