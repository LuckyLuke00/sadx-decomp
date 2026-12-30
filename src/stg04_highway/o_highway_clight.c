#include "decls.h"

// GLOBAL: SADX 0x03e71b40
struct NJS_TEXANIM anim_clight[1];

extern struct NJS_SPRITE sprite_clight;

// FUNCTION: SADX 0x0081fba0
void FUN_0081fba0(void)
{
	sprite_clight.tlist = &texlist_clight;
	sprite_clight.sx = 0.4f;
	sprite_clight.tanim = anim_clight;
	sprite_clight.sy = 0.4f;
	sprite_clight.p.x = 0.0f;
	sprite_clight.p.y = 0.0f;
	sprite_clight.p.z = 0.0f;
}
