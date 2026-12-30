#include "decls.h"
struct task *FUN_00717eb0(int param_1, int param_2);
void FreeTask(struct task *tp);
void Free(void *mp);
extern int gMaxId;
extern struct task **gCEventSePP;

// STUB: SADX 0x00717f90
void FUN_00717f90(int param_1)
{
}

// FUNCTION: SADX 0x00717fc0
void FUN_00717fc0()
{
	if (gCEventSePP)
	{
		int var1;
		struct task *var2;
		for (var1 = 0; var1 < gMaxId; var1++)
		{
			var2 = gCEventSePP[var1];
			if (var2)
			{
				FreeTask(var2);
			}
		}
		Free(gCEventSePP);
		gCEventSePP = 0;
	}
}

// FUNCTION: SADX 0x00718010
void FUN_00718010(int param_1, int param_2, int param_3)
{
	if (param_1 < gMaxId && gCEventSePP[param_1] == 0)
	{
		gCEventSePP[param_1] = FUN_00717eb0(param_2, param_3);
	}
}

// FUNCTION: SADX 0x00718050
void EventSe_Stop(int id)
{
	if (id < gMaxId)
	{
		struct task *var1 = gCEventSePP[id];
		if (var1 != 0)
		{
			FreeTask(var1);
			gCEventSePP[id] = 0;
		}
	}
}
