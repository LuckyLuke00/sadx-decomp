#include "decls.h"
#include <stdlib.h>

// FUNCTION: SADX 0x0054fcb0
void CreateKiranR(struct NJS_POINT3 *pos, struct NJS_POINT3 *velo, float scl, long ang)
{
	struct sp_task *local_cg;
	struct sp_link *local_8g;

	local_8g = particle_kiran.link;
	local_cg = SpCreateTask(local_8g, effectKiran);
	if (local_cg != 0)
	{
		local_cg->pos = *pos;
		local_cg->spd = *velo;
		local_cg->scl = scl * 1.0f;
		local_cg->frame = 0.0f;
		local_cg->ang = (long)((float)(rand() / 32768.0) * 360.0 * 65536.0 / 360.0);
		local_cg->argb.a = 1.0f;
		local_cg->argb.r = 1.0f;
		local_cg->argb.g = 1.0f;
		local_cg->argb.b = 1.0f;
		local_cg->work[0].l = (long)(ang * (float)(rand() / 32768.0) - (float)(ang / 2));
	}
}

// FUNCTION: SADX 0x0054fdc0
void effectKiran(struct sp_task *tp, struct sp_link *lp)
{
	tp->no = (short)tp->frame;
	if (tp->no >= (short)lp->info->animnum)
	{
		tp->no = (short)lp->info->animnum - 1;
		SpFreeTask(tp);
		return;
	}
	tp->frame += 0.01f;
	tp->spd.x *= 1.02f;
	tp->spd.y *= 0.98f;
	tp->spd.z *= 1.02f;
	tp->pos.x += tp->spd.x;
	tp->pos.y += tp->spd.y;
	tp->pos.z += tp->spd.z;
	tp->ang += tp->work[0].l;
	tp->scl *= 0.98333335f;
}

// FUNCTION: SADX 0x0054fec0
void CreateKiran2(struct NJS_POINT3 *pos, float scl, float spd)
{
	struct task *local_cg;
	struct taskwk *local_8g;

	local_cg = CreateElementalTask(2, 3, effectKiran2);
	if (local_cg != NULL)
	{
		local_8g = local_cg->twp;
		local_cg->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
		local_cg->disp = drawEffectKiran2;
		local_8g->scl.x = scl * 0.10000000149011612;
		local_8g->scl.z = 0.0f;
		local_8g->value.f = spd;
		local_8g->pos = *pos;
	}
}

// FUNCTION: SADX 0x0054ff40
void effectKiran2(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	local_8->scl.z += local_8->value.f;
	if ((unsigned int)local_8->scl.z >= 7)
	{
		FreeTask(tp);
		return;
	}
	drawEffectKiran2(tp);
}
