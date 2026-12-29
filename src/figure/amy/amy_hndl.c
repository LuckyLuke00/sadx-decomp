#include "decls.h"
extern struct taskwk *playertwp[8];
extern struct amyhndlstr amyhndlstatus;

// STUB: SADX 0x005d55f0
long AmyHndlGetHandleAngle(long *ang)
{
	return (long)0;
}

// STUB: SADX 0x005d5680
struct amyhndlstr *AmyHndlEntryTouchHandle(struct NJS_POINT3 *hndlpos, long hndlangy)
{
	return (struct amyhndlstr *)0;
}

// FUNCTION: SADX 0x005d5740
int FUN_005d5740()
{
	int local_8;

	local_8 = (int)playertwp[0];
	if (local_8 == 0 || GetPlayerNumber() != 5)
		return 0;
	return local_8;
}

// FUNCTION: SADX 0x005d5770
struct amyhndlstr *AmyHndlGetInfoStrP()
{
	return &amyhndlstatus;
}
