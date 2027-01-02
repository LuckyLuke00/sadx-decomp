#include "decls.h"

extern int DAT_05cbf198;

// FUNCTION: SADX 0x004ff320
void FUN_004ff320(int param_1)
{
	struct EXTRA *local_cg;
	struct EXTRA *local_8g;

	if (nbExtra < 0xa)
	{
		extra_list[nbExtra].num = (signed char)param_1;
		extra_list[nbExtra].scale = 2.5f;
		nbExtra++;
	}
	else
	{
		local_8g = &extra_list[9];
		for (local_cg = extra_list; local_cg < local_8g; local_cg++)
		{
			*local_cg = local_cg[1];
		}
		local_cg->num = (signed char)param_1;
		local_cg->scale = 2.5f;
		local_cg->alpha = 0.0f;
	}
	DAT_05cbf198 = 1;
}
