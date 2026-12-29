#include "decls.h"
extern struct PL_ACTION chaos2_action[14];
extern signed char bossmtn_flag;
extern struct chaoswk *chaosbwp;
extern struct taskwk *chaostwp;
extern signed char chaos_oldmode;
extern signed char chaos_nextmode;
extern signed char chaos_reqmode;

// FUNCTION: SADX 0x00902f90
void EvChaos2Human2Water()
{
	struct taskwk *var1 = chaostwp;
	if (var1->mode != 8)
	{
		chaos_reqmode = 8;
		chaos_oldmode = var1->mode;
	}
	chaos_nextmode = 0x13;
}

// FUNCTION: SADX 0x00902fb0
void EvChaos2Water2Human()
{
	struct taskwk *var1 = chaostwp;
	if (var1->mode != 9)
	{
		chaos_reqmode = 9;
		chaos_oldmode = var1->mode;
	}
	chaos_nextmode = 0x12;
}

// FUNCTION: SADX 0x00902fd0
void EvChaos2Action(float ratio)
{
	struct chaoswk *var1 = chaosbwp;
	bossmtn_flag &= 0xfd;
	*(unsigned short *)((char *)var1 + 8) = 0xd;
	chaos2_action[13].racio = ratio;
}
