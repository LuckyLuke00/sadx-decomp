#include "decls.h"
static void EffectBomb(struct sp_task *tp, struct sp_link *lp);
extern struct particle_entry particle_bomb;
extern struct particle_info default_bomb;

// FUNCTION: SADX 0x0060d560
void CreateBomb(struct NJS_POINT3 *pos, float scl)
{
	struct sp_link *local_8g;
	struct sp_task *local_cg;

	local_8g = particle_bomb.link;
	local_cg = SpCreateTask(local_8g, EffectBomb);
	if (local_cg != NULL)
	{
		local_cg->pos = *pos;
		local_cg->scl = scl * 0.5f;
		local_cg->frame = 0.0f;
		local_cg->ang = 0;
		local_cg->argb = default_bomb.argb;
		local_cg->work[0].ptr = &default_bomb;
	}
}

// FUNCTION: SADX 0x0060d600
static void EffectBomb(struct sp_task *tp, struct sp_link *lp)
{
	void *local_8;

	local_8 = (void *)tp->work[0].l;
	tp->no = (short)tp->frame;
	if (tp->no >= (short)lp->info->animnum)
	{
		tp->no = (short)lp->info->animnum - 1;
		SpFreeTask(tp);
		return;
	}
	if (tp->frame < 15.0f)
	{
		tp->frame += *(float *)((char *)local_8 + 8);
		return;
	}
	tp->frame = *(float *)((char *)local_8 + 8) * 2.0f + tp->frame;
}
