#pragma once
#include <math.h>

// FUNCTION: SADX 0x00437c40
inline float ___njUnitVector(struct NJS_POINT3 *p)
{
	float local_c;
	float local_8;

	local_8 = sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
	if (local_8 == 0.0f)
	{
		p->x = p->y = p->z = 0.0f;
	}
	else
	{
		local_c = 1.0f / local_8;
		p->x *= local_c;
		p->y *= local_c;
		p->z *= local_c;
	}
	return local_8;
}

// FUNCTION: SADX 0x004a1e90
inline float FUN_004a1e90(float *param_1)
{
	float local_cg = fabsf(param_1[0]);
	float local_8g = fabsf(param_1[1]);
	float local_10g = fabsf(param_1[2]);

	local_cg = local_cg > local_8g ? (local_cg > local_10g ? local_cg : local_10g) : (local_8g > local_10g ? local_8g : local_10g);
	return local_cg;
}
