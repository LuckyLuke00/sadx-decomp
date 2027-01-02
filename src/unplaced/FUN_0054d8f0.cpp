#include "decls.h"

// FUNCTION: SADX 0x0054d8f0
int FUN_0054d8f0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	float local_10;
	struct motionwk *local_ci;
	long local_8g;

	local_ci = param_3->htp->mwp;
	local_10 = param_3->mj.nframe;
	if (local_ci == 0 || local_ci->rad == 0.0f)
	{
		local_8g = 0x100;
	}
	else
	{
		local_8g = (long)(65536.0 / (local_ci->rad * 10.47197f));
	}
	if (local_10 >= 28.0f || local_10 <= 4.0f)
	{
		local_8g = 0;
	}
	else if (local_10 >= 18.0f)
	{
		local_8g = (long)(local_8g * (28.0f - local_10) / 10.0f);
	}
	else if (local_10 <= 14.0f)
	{
		local_8g = (long)(local_8g * (local_10 - 4.0f) / 10.0f);
	}
	return local_8g;
}
