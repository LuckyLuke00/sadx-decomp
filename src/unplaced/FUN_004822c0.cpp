#include "decls.h"

extern struct AlrReal *AlrReal_Ptr;
int AlrReal_ini(struct AlrReal *___this);

// FUNCTION: SADX 0x004822c0
struct AlrReal *AlrReal_Constructor()
{
	struct AlrReal *___this = (struct AlrReal *)CAlloc(1, 0x1590);
	if (AlrReal_Ptr == 0)
	{
		AlrReal_Ptr = ___this;
		if (___this == 0)
		{
			return 0;
		}
		else
		{
			if (AlrReal_ini(___this))
			{
				return ___this;
			}
		}
	}
	else
	{
		return 0;
	}
	return 0;
}
