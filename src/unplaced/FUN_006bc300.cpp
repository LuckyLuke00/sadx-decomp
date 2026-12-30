#include "decls.h"
extern struct task *pTaskTable[8];

// FUNCTION: SADX 0x006bc300
void FUN_006bc300(void)
{
	struct task **var1 = (struct task **)&pTaskTable[0];

	do
	{
		if (*var1 != NULL)
		{
			FreeTask(*var1);
			*var1 = NULL;
		}
		var1++;
	} while ((long)var1 < (long)&pTaskTable[8]);
}
