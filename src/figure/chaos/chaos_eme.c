#include "decls.h"
void ChaosEmerald(struct task *tp);
extern struct task *chaoseme_tp[7];

// FUNCTION: SADX 0x008c8a40
void InitChaosEmerald()
{
	int local_8;
	for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1)
	{
		chaoseme_tp[local_8] = 0;
	}
}

// FUNCTION: SADX 0x008c8a70
struct task *SetDisplayChaosEmerald(struct NJS_POINT3 *pos, int color)
{
	struct task *local_8g;
	struct taskwk *local_10;
	struct anywk *local_cj;

	if (chaoseme_tp[color] != 0)
		DestroyTask(chaoseme_tp[color]);
	local_8g = CreateElementalTask(3, 2, ChaosEmerald);
	if (local_8g != 0)
	{
		local_10 = local_8g->twp;
		local_8g->awp = (struct anywk *)MAlloc(0x18);
		local_10->pos = *pos;
		local_10->value.b[0] = (signed char)(color * 3);
		local_cj = local_8g->awp;
		*(void **)((char *)local_cj + 0x14) = (void *)pos;
		chaoseme_tp[color] = local_8g;
	}
	return local_8g;
}

// STUB: SADX 0x008c8f40
void ChaosEmeraldDisplay(struct task *tp)
{
}

// FUNCTION: SADX 0x008c9030
void ReturnChaosEmerald()
{
	int local_8g;
	struct task *local_cg;

	for (local_8g = 0; local_8g < 7; local_8g++)
	{
		local_cg = chaoseme_tp[local_8g];
		if (local_cg != 0)
		{
			if (local_cg->twp == 0)
			{
				continue;
			}
			if (local_cg->twp->mode != 4)
			{
				local_cg->twp->mode = 3;
			}
		}
	}
}
