#include "decls.h"
extern int SW_COLORBOX[8];

// FUNCTION: SADX 0x008a2b60
void InitBoxSwitch()
{
	SW_COLORBOX[0] = 0;
	SW_COLORBOX[1] = 0;
	SW_COLORBOX[2] = 0;
	SW_COLORBOX[3] = 0;
	SW_COLORBOX[4] = 0;
	SW_COLORBOX[5] = 0;
	SW_COLORBOX[6] = 0;
	SW_COLORBOX[7] = 0;
}

// FUNCTION: SADX 0x008a2b90
int GetBoxSwitchOnOff(int no)
{
	return SW_COLORBOX[no];
}
