#include "decls.h"
extern struct taskwk *playertwp[8];
extern short ssStageNumber;
extern short ssActNumber;
void AmyBirdInit(struct task *tp);

// FUNCTION: SADX 0x005d5780
struct task *AmyBirdStart()
{
	// GLOBAL: SADX 0x009979a8
	static const unsigned short DAT_009979a8[6] = { 0x0301, 0x0302, 0x0a00, 0x0c00, 0x0c01, 0x7fff };
	const unsigned short *local_4;
	struct task *local_8;
	unsigned short local_c;
	if (GetPlayerNumber() != 5)
	{
		return 0;
	}
	if (ulGlobalMode != 4 && ulGlobalMode != 5 && ulGlobalMode != 9)
	{
		return 0;
	}
	local_c = (unsigned short)((ssStageNumber << 8) | ssActNumber);
	if (local_c < 0xf00)
	{
		for (local_4 = DAT_009979a8; *local_4 != local_c; local_4++)
		{
			if (*local_4 == 0x7fff)
			{
				return 0;
			}
		}
	}
	else if (local_c >= 0x1a00 && local_c < 0x2300)
	{
		if (EV_CheckCansel())
		{
			return 0;
		}
	}
	else
	{
		return 0;
	}
	local_8 = CreateElementalTask(2, 3, AmyBirdInit);
	if (local_8 == 0)
	{
		return 0;
	}
	return local_8;
}

// FUNCTION: SADX 0x005d5870
void AmyBirdInit(struct task *tp)
{
	struct taskwk *local_cg;
	struct taskwk *local_8g;

	local_cg = tp->twp;
	local_8g = playertwp[0];
	if (local_8g == 0)
	{
		FreeTask(tp);
	}
	local_cg->pos = local_8g->pos;
	local_cg->pos.y = local_cg->pos.y + 12.0f;
	local_cg->ang.y = 0x8000 - local_8g->ang.y;
	tp->disp = AmyBirdDisplay;
	if ((((ssStageNumber << 8) | (short)ssActNumber) & 0xff00) == 0x300)
	{
		createMirrorTask(tp);
	}
	tp->exec = AmyBirdExe;
}
