#include "decls.h"
extern struct taskwk *RocketTaskWorkBuff[];

// FUNCTION: SADX 0x008497b0
void DeadRockets()
{
	int var1;

	for (var1 = 0; var1 < 10; var1++)
	{
		if (RocketTaskWorkBuff[var1])
			RocketTaskWorkBuff[var1]->btimer |= 8;
	}
}
