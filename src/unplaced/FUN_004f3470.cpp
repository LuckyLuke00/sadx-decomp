#include "decls.h"
extern struct task *btp[8];

// FUNCTION: SADX 0x004f3470
void clearBTP(void)
{
	int local_8;

	for (local_8 = 0; local_8 < 8; local_8++)
	{
		btp[local_8] = 0;
	}
}
