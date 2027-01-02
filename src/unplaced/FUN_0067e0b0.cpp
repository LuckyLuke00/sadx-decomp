#include "decls.h"

// FUNCTION: SADX 0x0067e0b0
float FUN_0067e0b0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3)
{
	float var1;
	float var2;
	float var3;
	float var4;
	float var5;

	var4 = param_1->y * param_2->z;
	var5 = param_1->z * param_2->y;
	var1 = var4 - var5;
	var4 = param_1->z * param_2->x;
	var5 = param_1->x * param_2->z;
	var2 = var4 - var5;
	var4 = param_1->x * param_2->y;
	var5 = param_1->y * param_2->x;
	var3 = var4 - var5;
	param_3->x = var1;
	param_3->y = var2;
	param_3->z = var3;
	var1 = var1 * var1;
	var2 = var2 * var2;
	var3 = var3 * var3;
	return njSqrt(var1 + var2 + var3);
}
