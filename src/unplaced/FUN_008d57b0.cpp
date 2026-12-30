#include "decls.h"
extern struct PDS_PERIPHERAL *per[8];

// FUNCTION: SADX 0x008d57b0
int FUN_008d57b0()
{
	return per[3]->on;
}

// FUNCTION: SADX 0x008d57c0
long FUN_008d57c0()
{
	return per[3]->press;
}

// FUNCTION: SADX 0x008d57d0
long FUN_008d57d0()
{
	return SWDATAE[0];
}
