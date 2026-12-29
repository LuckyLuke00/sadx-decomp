#include "decls.h"

// FUNCTION: SADX 0x00903040
void EvChaos7Howl1()
{
	if (*(unsigned char *)((char *)chaostwp) != 0xd)
	{
		chaos_reqmode = 0xd;
		chaos_oldmode = *(unsigned char *)((char *)chaostwp);
	}
}

// FUNCTION: SADX 0x00903060
void EvChaos7Breath(float len)
{
	if (*(char *)chaostwp != 0x10)
	{
		chaos_reqmode = 0x10;
		chaos_oldmode = *(char *)chaostwp;
		*(float *)((char *)chaostwp + 8) = len;
	}
}
