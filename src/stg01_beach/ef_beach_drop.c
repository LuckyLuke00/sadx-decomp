#include "decls.h"

// GLOBAL: SADX 0x03a0be5c
static struct NJS_TEXLIST texlist_beach_drop;
// GLOBAL: SADX 0x03a0be64
static struct NJS_TEXANIM anim_beach_drop[1];
// GLOBAL: SADX 0x03a0be78
static struct particle_info effect_snow;
// GLOBAL: SADX 0x060cea20
static struct NJS_SPRITE sprite_beach_drop;

// FUNCTION: SADX 0x007f7bd0
static void DrawDropSprite(struct taskwk *twp)
{
	if (loop_count == 0)
	{
		float var1;

		___njSetTexture(&texlist_beach_drop);
		njPushMatrix(NULL);
		FUN_0067d830(NULL, twp->pos.x, twp->pos.y, twp->pos.z);
		var1 = twp->scl.x + 1.7f;
		FUN_0067d2d0(NULL, var1, var1, var1);
		___njDrawSprite3D(&sprite_beach_drop, 0, 0x31);
		njPopMatrix(1);
		if (twp->scl.z < 0.0f && twp->btimer > 5)
		{
			effect_snow.pos.x = twp->pos.x;
			effect_snow.pos.y = twp->pos.y;
			effect_snow.pos.z = twp->pos.z;
			effect_snow.scl = -twp->scl.z * 0.02f;
			CreateSnow2(&effect_snow);
			twp->btimer = 0;
		}
	}
}

// FUNCTION: SADX 0x007f7ca0
static void EffectBeachDropDisplayer(struct task *tp)
{
	DrawDropSprite(tp->twp);
}

// FUNCTION: SADX 0x007f7cb0
void EffectBeachDrop(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	switch (var1->mode)
	{
	case 0:
		sprite_beach_drop.tlist = &texlist_beach_drop;
		sprite_beach_drop.tanim = anim_beach_drop;
		sprite_beach_drop.sx = 0.07f;
		sprite_beach_drop.sy = 0.07f;
		sprite_beach_drop.p.x = 0.0f;
		sprite_beach_drop.p.y = 0.0f;
		sprite_beach_drop.p.z = 0.0f;
		var1->mode = 1;
		tp->disp = EffectBeachDropDisplayer;
		break;
	case 1:
		var1->pos.x += var1->counter.f;
		var1->pos.y += var1->value.f - var1->wtimer * 0.04f;
		var1->pos.z += var1->timer.f;
		var1->btimer++;
		var1->scl.x -= var1->wtimer * 0.04f;
		if (var1->scl.x < 0.0f)
		{
			var1->scl.x = 0.0f;
		}
		DrawDropSprite(var1);
		var1->wtimer++;
		if (var1->wtimer > 60)
		{
			var1->mode = 2;
		}
		break;
	case 2:
		FreeTask(tp);
		break;
	}
}
