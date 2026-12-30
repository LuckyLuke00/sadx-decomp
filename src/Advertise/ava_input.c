#include "decls.h"
extern struct PDS_PERIPHERAL *per[8];
extern unsigned long SWDATAE[4];

// FUNCTION: SADX 0x0055e260
int IsBtnDecide()
{
	return (SWDATAE[0] & 4) | (SWDATAE[0] & 8);
}

// FUNCTION: SADX 0x0055e280
int IsBtnCancel(void)
{
	return (SWDATAE[0] & 2) | (SWDATAE[0] & 0x400);
}

// FUNCTION: SADX 0x0055e2a0
int IsSOCAVAPress(int padno, int keys)
{
	return per[padno]->press & keys;
}
