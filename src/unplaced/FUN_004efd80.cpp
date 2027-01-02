#include "decls.h"
#include <math.h>

// FUNCTION: SADX 0x004efd80
void FUN_004efd80(struct task *param_1)
{
	float local_74;
	int local_70;
	struct zxsdwstr local_6c;
	struct PL_KILLCOLLI **local_18;
	unsigned short local_14;
	unsigned short local_10;
	struct PL_KILLCOLLI *local_ci;
	struct taskwk *local_8g;

	local_8g = playertwp[0];
	LoopTaskC(param_1);
	if (local_8g == 0 || param_1->ctp != 0 || (param_1->twp->flag & 4) != 0)
	{
		return;
	}
	local_14 = ssStageNumber << 8 | ssActNumber;
	local_10 = local_14 & 0xff;
	local_14 = (local_14 & 0xff00) >> 8;
	local_18 = KillingCollisionModelsListList[local_14];
	if (local_18 == 0)
	{
		return;
	}
	local_ci = local_18[local_10];
	if (local_ci == 0 || local_ci->object == 0)
	{
		return;
	}
	local_70 = 1 << GetPlayerNumber();
	local_6c.pos = local_8g->pos;
	while (local_ci->object != 0)
	{
		if (debug_c_colli >= 0)
		{
			___dsDrawObject(local_ci->object);
		}
		if ((local_ci->character & local_70) != 0 && GetZxShadowOnFDPolygon(&local_6c, local_ci->object) != 0)
		{
			if (local_6c.lower.findflag != 0)
			{
				local_ci++;
				continue;
			}
			if (local_6c.upper.findflag != 0)
			{
				local_74 = fabs(local_6c.pos.y - local_6c.upper.onpos);
				if (local_74 <= 30.0f)
				{
					FUN_004f02a0(param_1, 0);
				}
				local_ci++;
				continue;
			}
		}
		local_ci++;
	}
	if ((ssStageNumber << 8 | ssActNumber) == 0x2100)
	{
		if (local_8g->pos.y < -432.07904f)
		{
			FUN_004f02a0(param_1, 0);
		}
		return;
	}
	if ((ssStageNumber << 8 | ssActNumber) == 0x202)
	{
		if (local_8g->pos.y < -11050.0f)
		{
			FUN_004f02a0(param_1, 0);
		}
		return;
	}
	if ((ssStageNumber << 8 | ssActNumber) == 0x400)
	{
		if (local_8g->pos.y < -3176.0f)
		{
			FUN_004f02a0(param_1, 0);
		}
		return;
	}
	if ((ssStageNumber << 8 | ssActNumber) == 0x402 && local_8g->pos.y < -100.0f)
	{
		FUN_004f02a0(param_1, 0);
	}
}
