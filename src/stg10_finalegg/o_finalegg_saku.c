#include "decls.h"
extern struct taskwk *usobanetwp[20];
extern int nusobaneref;

// FUNCTION: SADX 0x00891720
void Object_finalegg_saku_End(struct task *tp)
{
	int var2;
	struct taskwk *var1 = tp->twp;

	nusobaneref--;
	for (var2 = 0; var2 < 20; var2++)
	{
		if (usobanetwp[var2] == var1)
		{
			usobanetwp[var2] = 0;
		}
	}
}
