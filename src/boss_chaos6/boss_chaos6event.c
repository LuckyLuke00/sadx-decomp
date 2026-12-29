#include "decls.h"
extern struct taskwk *chaostwp;
extern signed char chaos_oldmode;
extern signed char chaos_nextmode;
extern signed char chaos_reqmode;

// FUNCTION: SADX 0x00903000
void EvChaos6Human2Water()
{
	struct taskwk *var1 = chaostwp;
	if (var1->mode != 8)
	{
		chaos_reqmode = 8;
		chaos_oldmode = var1->mode;
	}
	chaos_nextmode = 0x12;
}

// FUNCTION: SADX 0x00903020
void EvChaos6Water2Human()
{
	struct taskwk *var1 = chaostwp;
	if (var1->mode != 9)
	{
		chaos_reqmode = 9;
		chaos_oldmode = var1->mode;
	}
	chaos_nextmode = 0x11;
}
