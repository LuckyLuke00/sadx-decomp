#pragma once

// FUNCTION: SADX 0x004fd8e0
inline float FUN_004fd8e0(float *param_1, float *param_2)
{
	float local_10;
	float local_ci;
	float local_8g;

	local_10 = *param_2 - *param_1;
	local_8g = param_2[1] - param_1[1];
	local_ci = param_2[2] - param_1[2];
	return (float)(local_10 * local_10 + local_8g * local_8g + local_ci * local_ci);
}
