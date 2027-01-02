#include "decls.h"
#include "../advertise.h"

extern int g_SavDisTime;
extern int g_SavintStartTime;

// FUNCTION: SADX 0x0041b450
void SOCDrawNowSaving(int param_1)
{
	g_SavDisTime = param_1;
	g_SavintStartTime = FUN_0041a800()->TimeGetTime();
}

