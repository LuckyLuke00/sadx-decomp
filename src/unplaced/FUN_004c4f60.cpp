#include "decls.h"

// FUNCTION: SADX 0x004c4f60
void FUN_004c4f60()
{
	if (NP_ChkStageChaoGarden() == 1)
	{
		action_button = 2;
		hold_button = 0x402;
	}
	else
	{
		action_button = 0x402;
		hold_button = 0x402;
	}
}
