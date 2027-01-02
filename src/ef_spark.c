#include "decls.h"
extern short ssGameMode;

// FUNCTION: SADX 0x0060fcb0
void CreateSpark(struct NJS_POINT3 *pos, struct NJS_POINT3 *velo, float scl)
{
	struct task *local_cg;
	struct taskwk *local_8g;

	if (ssGameMode == 0x10)
		return;
	local_cg = CreateElementalTask(2, 6, EffectSpark);
	if (local_cg != NULL)
	{
		local_8g = local_cg->twp;
		local_8g->wtimer = 0;
		local_8g->pos = *pos;
		local_8g->scl = *velo;
	}
}

// FUNCTION: SADX 0x0060fd30
void EffectSpark(struct task *tp)
{
	float local_48;
	float local_44;
	float local_40;
	float local_3cl;
	float *local_38i;
	float local_34m;
	float local_30g;
	float *local_2c;
	float local_28g;
	float local_24g;
	float local_20r;
	float local_1cm;
	float local_18;
	float local_14;
	float local_10;
	float *local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (local_8g->wtimer++ > 0xf)
	{
		FreeTask(tp);
		return;
	}
	if (dsCheckViewV(&local_8g->pos, 5.0f) == 0)
	{
		return;
	}
	local_10 = 0.975f;
	local_ci = &local_8g->scl.x;
	local_24g = *local_ci;
	local_ci++;
	local_14 = *local_ci;
	local_ci++;
	local_20r = *local_ci;
	local_ci++;
	local_ci -= 3;
	local_24g *= local_10;
	local_14 *= local_10;
	local_14 += -0.085f;
	local_20r *= local_10;
	local_ci += 3;
	local_ci--;
	*local_ci = local_20r;
	local_ci--;
	*local_ci = local_14;
	local_ci--;
	*local_ci = local_24g;
	local_ci = &local_8g->pos.x;
	local_1cm = *local_ci;
	local_ci++;
	local_18 = *local_ci;
	local_ci++;
	local_28g = *local_ci;
	local_ci++;
	local_ci -= 3;
	local_1cm += local_24g;
	local_18 += local_14;
	local_28g += local_20r;
	local_ci += 3;
	local_ci--;
	*local_ci = local_28g;
	local_ci--;
	*local_ci = local_18;
	local_ci--;
	*local_ci = local_1cm;
	local_2c = &local_8g->scl.x;
	local_44 = *local_2c;
	local_2c++;
	local_30g = *local_2c;
	local_2c++;
	local_40 = *local_2c;
	local_2c++;
	local_2c -= 3;
	local_3cl = local_44 * local_44 + local_30g * local_30g + local_40 * local_40;
	local_3cl = 1.0f / njSqrt(local_3cl);
	local_44 *= local_3cl;
	local_30g *= local_3cl;
	local_40 *= local_3cl;
	local_3cl = 0.3f;
	local_44 *= local_3cl;
	local_30g *= local_3cl;
	local_40 *= local_3cl;
	local_2c = &local_8g->pos.x;
	local_38i = &l_point->x;
	local_3cl = *local_2c;
	local_2c++;
	local_34m = *local_2c;
	local_2c++;
	local_48 = *local_2c;
	local_2c++;
	local_2c -= 3;
	local_3cl += local_44;
	local_34m += local_30g;
	local_48 += local_40;
	local_38i += 3;
	local_38i--;
	*local_38i = local_48;
	local_38i--;
	*local_38i = local_34m;
	local_38i--;
	*local_38i = local_3cl;
	local_38i = &l_point[1].x;
	local_3cl = *local_2c;
	local_2c++;
	local_34m = *local_2c;
	local_2c++;
	local_48 = *local_2c;
	local_2c++;
	local_2c -= 3;
	local_3cl -= local_44;
	local_34m -= local_30g;
	local_48 -= local_40;
	local_38i += 3;
	local_38i--;
	*local_38i = local_48;
	local_38i--;
	*local_38i = local_34m;
	local_38i--;
	*local_38i = local_3cl;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	___njDrawLine3D(spark_point3col, 1, 0);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}
