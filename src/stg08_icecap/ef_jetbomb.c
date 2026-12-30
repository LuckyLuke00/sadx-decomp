#include "decls.h"

// GLOBAL: SADX 0x045db000
static struct NJS_TEXANIM anim_bomb[10];

extern struct NJS_SPRITE sprite_bomb;

// FUNCTION: SADX 0x00869900
void CreateJetBomb(struct NJS_POINT3 *pos)
{
	struct task *var1 = CreateElementalTask(2, 6, EffectJetBomb);
	var1->twp->pos = *pos;
	sprite_bomb.sx = 5.0f;
	sprite_bomb.sy = 5.0f;
	sprite_bomb.tlist = &texlist_jetbomb;
	sprite_bomb.p.x = 0.0f;
	sprite_bomb.tanim = anim_bomb;
	sprite_bomb.p.y = 0.0f;
	sprite_bomb.p.z = 0.0f;
	var1->disp = EffectJetBomb;
}
