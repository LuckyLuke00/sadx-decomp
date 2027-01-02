#include "decls.h"

// FUNCTION: SADX 0x007f6280
float FUN_007f6280(struct NJS_POINT3 *param_1)
{
	struct taskwk *var4 = camera_twp;
	float var1 = param_1->x - var4->pos.x;
	float var2 = param_1->y - var4->pos.y;
	float var3 = param_1->z - var4->pos.z;

	return var1 * var1 + var2 * var2 + var3 * var3;
}
