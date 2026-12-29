#include "decls.h"
void FreeColliWork(struct taskwk *twp);
extern long FruitCounterSwitch;
extern long FruitCounter[2];

// FUNCTION: SADX 0x004405d0
void AL_ClearFruitNum()
{
	if (FruitCounterSwitch != 0)
	{
		FruitCounterSwitch = 0;
		FruitCounter[1] = 0;
	}
	else
	{
		FruitCounterSwitch = 1;
		FruitCounter[0] = 0;
	}
}

// FUNCTION: SADX 0x00440600
void FUN_00440600()
{
	if (FruitCounterSwitch != 0)
	{
		FruitCounter[0]++;
	}
	else
	{
		FruitCounter[1]++;
	}
}

// FUNCTION: SADX 0x00440c80
void ALO_GrowTreeDestructor(struct task *tp)
{
	ALW_CancelEntry(tp);
	if (tp->twp != 0)
	{
		if (tp->twp->cwp != 0)
		{
			FreeColliWork(tp->twp);
		}
		syFree(tp->twp);
		tp->twp = 0;
	}
	if (tp->mwp != 0)
	{
		syFree(tp->mwp);
		tp->mwp = 0;
	}
}

// STUB: SADX 0x00440cd0
void AL_PackageTreeSaveInfo(struct task *pTreeTask)
{
}
