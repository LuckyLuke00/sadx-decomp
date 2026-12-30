#include "decls.h"
extern float walk_dist;
long AdjustAngle(long ang0, long ang1, long dang);
extern struct CHAOS_PARAM *chaosparam;
extern "C" double atan2(double v, double u);
extern "C" double atan2(double v, double u);
extern "C" double atan2(double v, double u);

// FUNCTION: SADX 0x008c6bd0
void moveToTarget(struct taskwk *twp, struct motionwk2 *mwp, struct bosswk *bwp)
{
	struct bosswk *local_8g;
	int local_cg;
	local_8g = bwp;
	local_cg = (int)(atan2(*(float *)((char *)local_8g + 0x6c) - twp->pos.z, *(float *)((char *)local_8g + 0x64) - twp->pos.x) * 65536.0 / 6.283184);
	twp->ang.y = AdjustAngle(twp->ang.y, local_cg, chaosparam->turn_spd);
	twp->pos.x = njCos(twp->ang.y) * chaosparam->walk_spd + twp->pos.x;
	twp->pos.z = njSin(twp->ang.y) * chaosparam->walk_spd + twp->pos.z;
	walk_dist = walk_dist + chaosparam->walk_spd;
}

// STUB: SADX 0x008c6ca0
void turnToPlayer(struct taskwk *twp, struct bosswk *bwp)
{
}

// FUNCTION: SADX 0x008c6d30
long getForPlayerAngle(struct taskwk *twp, int num)
{
	if (playertwp[num] == 0)
		return 0;
	return (long)(atan2(playertwp[num]->pos.z - twp->pos.z, playertwp[num]->pos.x - twp->pos.x) * 65536.0 / 6.283184);
}
