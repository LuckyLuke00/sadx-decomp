#include "decls.h"

// FUNCTION: SADX 0x008cb190
void EggmanDestruct(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	PDestruct(local_8->counter.b[0]);
	ReleasePlayersTexture(1);
}

// STUB: SADX 0x008cb460
void EggmanChangeRunningMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x008cb540
long EggmanCheckJump(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (PCheckJump(twp, pwp))
	{
		twp->mode = 5;
		if (pwp->ttp)
		{
			struct forcewk *local_8 = pwp->ttp->fwp;
			if (local_8)
			{
				SetAccelerationP(twp->counter.b[0], local_8->pos_spd.x, local_8->pos_spd.y, local_8->pos_spd.z);
			}
		}
		pwp->spd.y = pwp->p.jmp_y_spd;
		pwp->mj.reqaction = 9;
		pwp->work.f = 2.0f;
		twp->flag &= ~2;
		twp->flag |= 0x500;
		pwp->jumptimer = 0;
		dsPlay_oneshot(0x11, 0, 0, 0);
		return 1;
	}
	else
	{
		return 0;
	}
}

// STUB: SADX 0x008cb620
long EggmanCheckInput(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x008cb6b0
long EggmanCheckAutoPilot(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x008cb770
long EggmanCheckBeInTheAir(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x008cb7c0
long EggmanCheckStop(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}
