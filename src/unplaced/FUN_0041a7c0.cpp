#include "decls.h"
#include "../advertise.h"
extern bool DAT_05ab4225;
extern bool DAT_05ab4226;

// FUNCTION: SADX 0x0041a7f0
void SOCRender::FUN_0041a7f0()
{
	DAT_05ab4225 = true;
	DAT_05ab4226 = true;
}

// FUNCTION: SADX 0x0041a870
void __fastcall FUN_0041a870(int param_1)
{
	delete *(void **)(param_1 + 4);
}
