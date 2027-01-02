#pragma once
#include <math.h>

// FUNCTION: SADX 0x00500c70
inline float FUN_00500c70(float param_1, float param_2, float param_3)
{
	float local_10;
	float local_ci;
	float local_8g;

	local_ci = fabs(param_1);
	local_8g = fabs(param_2);
	local_10 = fabs(param_3);
	local_ci = local_ci > local_8g ? (local_ci > local_10 ? local_ci : local_10) : local_8g > local_10 ? local_8g : local_10;
	return local_ci;
}
