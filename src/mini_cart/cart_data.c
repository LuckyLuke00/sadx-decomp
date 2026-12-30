#include "decls.h"

// GLOBAL: SADX 0x060cd250
static long CartDataSubTotalTime_a[3];

// GLOBAL: SADX 0x060cd25c
static long CartDataLapTime_a[3];

// FUNCTION: SADX 0x007e4b90
void CartDataSetSubTotalTime(signed char lap, long time)
{
	CartDataSubTotalTime_a[lap] = time;
}

// FUNCTION: SADX 0x007e4bb0
void CartDataSetLapTime(signed char lap, long time)
{
	CartDataLapTime_a[lap] = time;
}

// FUNCTION: SADX 0x007e4c10
int FUN_007e4c10(struct BEST3_CART *param_1)
{
	char local_18[16];
	int var1;
	int var2;
	int var3;
	int var4;

	MirenSaveDataLoadCartData((struct BEST3_CART *)local_18);
	var1 = *(char *)local_18;
	if (var1 < 0)
	{
		var1 = 0;
	}
	else if (var1 >= 0x64)
	{
		var1 = 0x63;
	}
	var2 = *(char *)(local_18 + 1);
	if (var2 < 0)
	{
		var2 = 0;
	}
	else if (var2 >= 0x3c)
	{
		var2 = 0x3b;
	}
	var3 = *(char *)(local_18 + 2);
	if (var3 < 0)
	{
		var3 = 0;
	}
	else if (var3 >= 0x64)
	{
		var3 = 0x63;
	}
	var4 = var1 * 16 - var1;
	return (var2 + var4 * 4) * 100 + var3;
}
