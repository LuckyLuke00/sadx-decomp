#include "decls.h"

extern float DAT_00956ef8[1025];

// FUNCTION: SADX 0x00431ac0
Float njSin(Angle n)
{
	int var1;
	unsigned int var2;
	float var3;
	float var4;
	int var6;

	var2 = n & 0xf;
	var1 = (n >> 4) & 0xfff;
	var6 = var1 + 1;
	if (var2 == 0)
	{
		switch (var1 & 0xc00)
		{
		case 0:
			var3 = DAT_00956ef8[var1];
			break;
		case 0x400:
			var3 = DAT_00956ef8[0x800 - var1];
			break;
		case 0x800:
			var3 = -DAT_00956ef8[var1 - 0x800];
			break;
		case 0xc00:
			var3 = -DAT_00956ef8[0x1000 - var1];
			break;
		}
	}
	else
	{
		switch (var1 & 0xc00)
		{
		case 0:
			var3 = DAT_00956ef8[var1];
			var4 = DAT_00956ef8[var6];
			break;
		case 0x400:
			var3 = DAT_00956ef8[0x800 - var1];
			var4 = DAT_00956ef8[0x800 - var6];
			break;
		case 0x800:
			var3 = -DAT_00956ef8[var1 - 0x800];
			var4 = -DAT_00956ef8[var6 - 0x800];
			break;
		case 0xc00:
			var3 = -DAT_00956ef8[0x1000 - var1];
			var4 = -DAT_00956ef8[0x1000 - var6];
			break;
		}
		var3 = var3 + (float)(var4 - var3) * (float)(var2 * 0.0625f);
	}
	return var3;
}
