#include "decls.h"

// GLOBAL: SADX 0x045da0c8
static struct NJS_TEXANIM anim_kaos_eme[3];

// GLOBAL: SADX 0x045da0c0
static struct NJS_TEXLIST texlist_kaos_eme_eff;

// GLOBAL: SADX 0x060dbb90
static struct NJS_SPRITE sprite_kaos_eme_eff;

// FUNCTION: SADX 0x0085e210
void FUN_0085e210(void)
{
	sprite_kaos_eme_eff.sx = 0.35f;
	sprite_kaos_eme_eff.tlist = &texlist_kaos_eme_eff;
	sprite_kaos_eme_eff.sy = 0.35f;
	sprite_kaos_eme_eff.tanim = anim_kaos_eme;
	sprite_kaos_eme_eff.p.x = 0.0f;
	sprite_kaos_eme_eff.p.y = 0.0f;
	sprite_kaos_eme_eff.p.z = 0.0f;
}
