#include "decls.h"

// GLOBAL: SADX 0x060ccb08
static struct task *gP;

// FUNCTION: SADX 0x007db720
void MemeDelete()
{
	if (gP)
	{
		FreeTask(gP);
		gP = 0;
	}
}
