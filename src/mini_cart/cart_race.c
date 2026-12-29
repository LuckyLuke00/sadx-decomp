#include "decls.h"
extern struct TaskInfo DAT_00a09c28;
extern struct task *RaceManageTask_p;

// FUNCTION: SADX 0x007e5000
void CartRaceDestroyManageTask()
{
	if (RaceManageTask_p)
	{
		DestroyTask(RaceManageTask_p);
		RaceManageTask_p = 0;
	}
}

// STUB: SADX 0x007e5020
long CartRacePrepareRace()
{
	return (long)0;
}

// FUNCTION: SADX 0x007e5050
signed char CartRaceGetMode()
{
	signed char var1 = 0;
	if (RaceManageTask_p != 0)
	{
		var1 = ((struct taskwk *)RaceManageTask_p->mwp)->mode;
	}
	return var1;
}

// FUNCTION: SADX 0x007e5070
signed char CartRaceGetDialState()
{
	signed char var1 = 0;
	if (RaceManageTask_p != 0)
	{
		var1 = RaceManageTask_p->mwp->work.b[3];
	}
	return var1;
}

#pragma optimize("", off)
// STUB: SADX 0x007e5320
long CartRaceInitTime()
{
	return (long)0;
}
#pragma optimize("", on)

// FUNCTION: SADX 0x007e54d0
void initRace(struct task *task_p, const void *param_p)
{
	CartInitLetter();
	RaceManageTask_p = task_p;
	CartRaceInitTime();
}

// FUNCTION: SADX 0x007e5600
struct task *CartRaceSetManageTask()
{
	return MirenSetTask((enum tasklevel)2, &DAT_00a09c28, 0);
}
