#include "decls.h"
extern enum ROBO_PUNCH_MODE nPunchMode;

// STUB: SADX 0x006dd580
void __fastcall FUN_006dd580(int param_1, int param_2)
{
}

// STUB: SADX 0x006dd5b0
void __fastcall FUN_006dd5b0(int param_1, int param_2)
{
}

// FUNCTION: SADX 0x006dd5e0
void FUN_006dd5e0(int param_1)
{
	nPunchMode = (enum ROBO_PUNCH_MODE)param_1;
}

// FUNCTION: SADX 0x006dd5f0
int FUN_006dd5f0()
{
	return nPunchMode;
}
