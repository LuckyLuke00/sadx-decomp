#include "decls.h"
extern struct task *pWhiteTask;

// FUNCTION: SADX 0x00489870
void AlrWhite_In(int nCount)
{
	struct task *var1;
	struct taskwk *var2;

	var1 = pWhiteTask;
	if (var1 != 0)
	{
		var2 = var1->twp;
		var2->mode = 1;
		if (nCount > 0)
		{
			var2->scl.y = -var2->scl.x / (float)nCount;
		}
		else
		{
			var2->scl.y = -var2->scl.x;
		}
	}
}

// FUNCTION: SADX 0x004898a0
void AlrWhite_Out(int nCount)
{
	struct task *var1;
	struct taskwk *var2;

	var1 = pWhiteTask;
	if (var1 != 0)
	{
		var2 = var1->twp;
		if (nCount > 0)
		{
			var2->mode = 2;
			var2->scl.y = (1.0f - var2->scl.x) / (float)nCount;
		}
		else
		{
			var2->mode = 2;
			var2->scl.y = 1.0f - var2->scl.x;
		}
	}
}
