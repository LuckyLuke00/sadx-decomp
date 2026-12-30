#include "decls.h"

// GLOBAL: SADX 0x0480d898
static struct NJS_TEXANIM anim_kaos_eme[3];

// GLOBAL: SADX 0x0480d890
static struct NJS_TEXLIST texlist_kaos_eme_eff;

// GLOBAL: SADX 0x060dc4a4
static struct NJS_SPRITE sprite_kaos_eme_eff;

// FUNCTION: SADX 0x008881a0
void FUN_008881a0(void)
{
	sprite_kaos_eme_eff.sx = 0.35f;
	sprite_kaos_eme_eff.tlist = &texlist_kaos_eme_eff;
	sprite_kaos_eme_eff.sy = 0.35f;
	sprite_kaos_eme_eff.tanim = anim_kaos_eme;
	sprite_kaos_eme_eff.p.x = 0.0f;
	sprite_kaos_eme_eff.p.y = 0.0f;
	sprite_kaos_eme_eff.p.z = 0.0f;
}
