#include "decls.h"
#include "../advertise.h"

extern int g_SavintStartTime;
extern int DAT_05ab42a4;

// STUB: SADX 0x0041b2d0
void SOCRender::UIShaderSet()
{
}

// FUNCTION: SADX 0x0041b450
void SOCDrawNowSaving(int param_1)
{
	g_SavintStartTime = param_1;
	DAT_05ab42a4 = FUN_0041a800()->TimeGetTime();
}

