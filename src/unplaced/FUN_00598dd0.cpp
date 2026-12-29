#include "decls.h"
extern unsigned char usMainFadeStatus;

// FUNCTION: SADX 0x00598dd0
void FUN_00598dd0()
{
	usMainFadeStatus = 1;
}

// FUNCTION: SADX 0x00598de0
void FUN_00598de0()
{
	usMainFadeStatus = 0;
}
