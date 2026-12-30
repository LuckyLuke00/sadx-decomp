#include "decls.h"

// GLOBAL: SADX 0x05b28890
static long gBusy;

// STUB: SADX 0x00442c50
void FUN_00442c50()
{
}

// STUB: SADX 0x00442c90
void AL_ConfirmSaveStart()
{
}

// FUNCTION: SADX 0x00442ca0
long AL_ConfirmSaveIsBusy()
{
	return gBusy;
}
