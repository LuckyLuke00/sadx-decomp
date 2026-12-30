#include "decls.h"
#include "../advertise.h"
extern unsigned char g_bSetShaderLight;
extern unsigned char DAT_05ab4226;

// FUNCTION: SADX 0x0041a7f0
void FUN_0041a7f0(void)
{
	g_bSetShaderLight = 1;
	DAT_05ab4226 = 1;
}

// FUNCTION: SADX 0x0041a870
void __fastcall FUN_0041a870(int param_1)
{
	delete *(void **)(param_1 + 4);
}
