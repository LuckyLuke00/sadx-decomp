#include "decls.h"
static void FExec(struct task *tp);
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
extern long gLoaded;

// GLOBAL: SADX 0x05b2889c
static long gBusy;

// FUNCTION: SADX 0x00442db0
long AL_ConfirmLoadIsBusy()
{
	return gBusy;
}

// FUNCTION: SADX 0x00442dc0
long AL_ConfirmLoadIsLoaded()
{
	return gLoaded;
}

// STUB: SADX 0x00442dd0
static void FExec(struct task *tp)
{
}

// FUNCTION: SADX 0x00443320
void AL_ConfirmLoadStart()
{
	if (gBusy == 0)
	{
		gBusy = 1;
		gLoaded = 0;
		CreateElementalTask(0, 2, FExec);
	}
}
