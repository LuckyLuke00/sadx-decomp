#include "decls.h"

// GLOBAL: SADX 0x0480c088
static struct TEXUVINFO2 texuv2info[2];

extern struct task *teleporttask;

// FUNCTION: SADX 0x0087af10
void ObjectCasinoTelepotEnd(struct task *tp)
{
	if (tp->twp->mode == 2 && tp->twp->value.w[1] == (ssStageNumber << 8 | ssActNumber))
	{
		lig_fillOffsetPalette(2, 0, 1);
	}
	if (teleporttask == tp)
	{
		teleporttask = 0;
	}
	FUN_007d21b0(texuv2info, 2);
}

// FUNCTION: SADX 0x0087b370
long ObjectCasinoGetTelepotStatus()
{
	return teleporttask != 0;
}
