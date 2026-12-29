#include "decls.h"
struct playerwk *GetPlayerWorkPointer(unsigned char pno);
void PadReadOffP(unsigned char pno);
void PClearSpeed(struct motionwk2 *mwp, struct playerwk *pwp);
extern struct motionwk2 *playermwp[8];

// FUNCTION: SADX 0x008c9d30
void MirenPlyInitPlayerPos(signed char player)
{
	struct taskwk *local_8;
	local_8 = (struct taskwk *)playertwp[player];
	if (local_8 != 0)
	{
		SetPlayerInitialPosition(local_8);
	}
}

// FUNCTION: SADX 0x008c9d60
void MirenPlyStopPlayer(signed char player)
{
	struct playerwk *local_8;
	PadReadOffP(player);
	local_8 = GetPlayerWorkPointer(player);
	PClearSpeed(playermwp[player], local_8);
}
