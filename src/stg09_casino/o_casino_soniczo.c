#include "decls.h"
void FUN_00878e40();
extern struct taskwk *psoniczotwp;

// FUNCTION: SADX 0x00878cf0
void ObjectCasinoSetSoniczoLevel(int lev)
{
	if (psoniczotwp != 0 && lev <= 4)
	{
		psoniczotwp->smode = (char)lev;
	}
}

// FUNCTION: SADX 0x00878d10
void ObjectCasinoSoniczoEnd(struct task *tp)
{
	if (psoniczotwp == tp->twp)
	{
		psoniczotwp = 0;
	}
}

// STUB: SADX 0x00878d30
void ObjectCasinoSoniczoDraw(struct task *tp)
{
}

// STUB: SADX 0x00878df0
void ObjectCasinoSoniczoExec(struct task *tp)
{
}

// FUNCTION: SADX 0x00878e90
void ObjectCasinoSoniczo(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (CheckRangeOutWithR(tp, 360010.0f) == 0)
	{
		if (GetPlayerCharacterName(0) == 3)
		{
			ObjectCasinoCrashSoniczo(tp);
			return;
		}
		FUN_00878e40();
		if (FUN_004c39c0(tp) == 0 && psoniczotwp == 0)
		{
			psoniczotwp = var1;
		}
	}
}
