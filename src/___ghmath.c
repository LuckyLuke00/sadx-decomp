#include "decls.h"
#include <math.h>

// FUNCTION: SADX 0x005b4340
void PGetAngleXZFromNormal(float x, float y, float z, long *ax, long *az)
{
	if (z > 0.99996f || (fabsf((double)y) < 0.002f && fabsf((double)x) < 0.002f && z > 0.0f))
	{
		*ax = 0x4000;
		*az = 0;
		return;
	}
	if (z < -0.99996f || (fabsf((double)y) < 0.002f && fabsf((double)x) < 0.002f && z < 0.0f))
	{
		*ax = 0xc000;
		*az = 0;
		return;
	}
	*ax = (long)(asin((double)z) * 65536.0 / 6.283184);
	*az = -((int)(atan2((double)x, (double)y) * 65536.0 / 6.283184));
}
