#include "decls.h"
#include "../advertise.h"

extern int DAT_00956a4c[8];

// FUNCTION: SADX 0x00422560
void FUN_00422560(int param_1)
{
	g_pRenderDevice->SetRenderState(4, DAT_00956a4c[param_1 & 7]);
}
