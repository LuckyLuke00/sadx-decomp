#include "decls.h"
extern int gOneshotId;

// FUNCTION: SADX 0x00718120
void EventSe_Oneshot(int se, int volume, int pan, int pitch)
{
	void *local_8 = TH_GetWork(0);
	local_8 = (char *)local_8 + gOneshotId;
	dsPlay_timer(se, (int)local_8, 1, 0, 0x78);
	dsVolume_id((int)local_8, volume);
	dsPan_id((int)local_8, pan);
	dsPitch_id((int)local_8, pitch);
	gOneshotId = (gOneshotId + 1) & 0x1f;
}
