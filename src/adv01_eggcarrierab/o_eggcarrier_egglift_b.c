#include "decls.h"
extern unsigned char seqVars[512];

// STUB: SADX 0x00699870
void LiftDisplayer(struct task *tp)
{
}

// FUNCTION: SADX 0x00699a90
int chk_active()
{
	if (slEventBossName != -1)
	{
		seqVars[43] = 1;
		return 0;
	}
	switch (GetPlayerNumber())
	{
		case 0:
			return seqVars[144];
		case 2:
			return seqVars[207];
		case 3:
			return seqVars[267];
		case 5:
			return seqVars[329];
		case 6:
			return seqVars[391];
		case 7:
			return seqVars[456];
	}
	return 0;
}
