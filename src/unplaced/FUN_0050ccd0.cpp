#include "decls.h"

// FUNCTION: SADX 0x0050ccd0
void FUN_0050ccd0()
{
	if (Big_Fish_Flag & 0x400)
	{
		if (((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x300 || ((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x800)
		{
		}
		else if (((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x1200)
		{
			GM_SECall(0x57d);
		}
		else
		{
			GM_SECall(0x57a);
		}
	}
	else
	{
		dsPlay_oneshot(0x585, 0, 0, 0);
	}
}
