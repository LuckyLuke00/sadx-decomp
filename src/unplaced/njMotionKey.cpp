#include "decls.h"

// FUNCTION: SADX 0x00435e00
Uint32 _njMotionSearchKey(const void *param_1, Uint32 param_2, Uint32 param_3, Float param_4)
{
	Uint32 var1;
	Uint32 var2;
	Sint32 var3;

	var1 = 0;
	var3 = (Sint32)param_4;
	while (param_3 - var1 > 1)
	{
		var2 = (var1 + param_3) / 2;
		if (var3 >= *(Sint32 *)((char *)param_1 + var2 * param_2))
		{
			var1 = var2;
		}
		else
		{
			param_3 = var2;
		}
	}
	return var1;
}

// FUNCTION: SADX 0x00435e50
static Uint32 FUN_00435e50(const struct NJS_MKEY_SA *param_1, Uint16 param_2, Float param_3)
{
	Uint16 var1;
	Uint16 var2;
	Uint16 var3;

	var1 = 0;
	var3 = (Uint16)param_3;
	while (param_2 - var1 > 1)
	{
		var2 = (var1 + param_2) >> 1;
		if (var3 >= param_1[var2].keyframe)
		{
			var1 = var2;
		}
		else
		{
			param_2 = var2;
		}
	}
	return var1;
}

// FUNCTION: SADX 0x00435ec0
void _njGetMotionLinearKeysShort(const struct NJS_MKEY_SA *param_1, Uint32 param_2, Float param_3, const struct NJS_MKEY_SA **param_4, const struct NJS_MKEY_SA **param_5, Float *param_6)
{
	Uint32 var1;
	const struct NJS_MKEY_SA *var2;
	const struct NJS_MKEY_SA *var3;
	Uint32 var4;
	Sint32 var5;

	var1 = FUN_00435e50(param_1, param_2, param_3);
	var2 = &param_1[var1];
	var3 = var1 < param_2 - 1 ? var2 + 1 : param_1;
	*param_4 = var2;
	*param_5 = var3;
	var4 = var2->keyframe;
	var5 = var3->keyframe - var4;
	if (var5 > 0)
	{
		*param_6 = (param_3 - var4) / var5;
	}
	else
	{
		*param_6 = param_3 - var4;
	}
}

// FUNCTION: SADX 0x00435f40
void _njGetMotionLinearKeys(const void *param_1, Uint32 param_2, Uint32 param_3, Float param_4, const void **param_5, const void **param_6, Float *param_7)
{
	Uint32 var1;
	const Uint32 *var2;
	const Uint32 *var3;
	Uint32 var4;
	Sint32 var5;

	var1 = _njMotionSearchKey(param_1, param_2, param_3, param_4);
	var2 = (const Uint32 *)((char *)param_1 + var1 * param_2);
	var3 = (const Uint32 *)(var1 < param_3 - 1 ? (char *)param_1 + (var1 + 1) * param_2 : param_1);
	*param_5 = var2;
	*param_6 = var3;
	var4 = *var2;
	var5 = *var3 - var4;
	if (var5 > 0)
	{
		*param_7 = (param_4 - var4) / var5;
	}
	else
	{
		*param_7 = param_4 - var4;
	}
}
