#include "decls.h"
#include <math.h>
extern int DAT_05ada5b4;

// FUNCTION: SADX 0x00435b20
void njFogEnable(void)
{
	stFogEnable();
	DAT_05ada5b4 = 1;
}

// FUNCTION: SADX 0x00435b30
void njFogDisable(void)
{
	stFogDisable();
	DAT_05ada5b4 = 0;
}

// FUNCTION: SADX 0x00435b40
void njSetFogColor(Uint32 param_1)
{
	stFogColor(param_1);
}

// FUNCTION: SADX 0x00435b50
void njSetFogTable(NJS_FOG_TABLE param_1)
{
	stSetFogTable(param_1);
}

// DIFF: code: the game keeps the last argument in a register across the loop.
// FUNCTION: SADX 0x00435b60
void njGenerateFogTable3(NJS_FOG_TABLE param_1, Float param_2, Float param_3)
{
	Uint32 var1;
	int var2;
	Float var3;
	Float var4;
	Float var5;
	int var6;
	int var7;
	Uint16 var8;
	Float var10;
	Float *var9;

	var7 = 0;
	if (param_2 < -65535.0)
	{
		var1 = 0x8010;
	}
	else
	{
		var3 = frexp(-param_3, &var2);
		var8 = var3 * 65536.0;
		var8 &= 0xff00;
		var2--;
		var1 = (Sint8)var2 | var8;
	}
	stFogDensity(var1);
	if (param_2 < param_3 * 0.00390625)
	{
		var4 = -param_3;
	}
	else
	{
		var4 = 1.0f;
	}
	for (var6 = 0; var6 < 128; var6++)
	{
		param_1[var6] = var4 / ((1 << (var6 >> 4)) * (Float)((var6 & 0xf) + 16.0) * 0.0625);
		if (param_1[var6] > -param_2)
		{
			var7++;
		}
	}
	if (var4 == -param_3)
	{
		var9 = param_1;
		var5 = var9[var7];
		for (var6 = 0; var6 < var7; var6++)
		{
			var10 = *var9;
			*var9++ = 1.0 - (var10 + param_2) / (var5 + param_2);
		}
		for (var6 = var7; var6 < 128; var6++)
		{
			*var9++ = 0.0f;
		}
	}
}
