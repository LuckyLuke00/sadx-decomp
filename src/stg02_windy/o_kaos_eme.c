#include "decls.h"

// GLOBAL: SADX 0x03b750d4
static struct NJS_TEXANIM anim_kaos_eme[1];

// GLOBAL: SADX 0x03b750cc
static struct NJS_TEXLIST texlist_kaos_eme_eff;

// GLOBAL: SADX 0x060cee78
static struct NJS_SPRITE sprite_kaos_eme_eff;

// FUNCTION: SADX 0x00805f40
void FUN_00805f40(void)
{
	sprite_kaos_eme_eff.sx = 0.35f;
	sprite_kaos_eme_eff.tlist = &texlist_kaos_eme_eff;
	sprite_kaos_eme_eff.sy = 0.35f;
	sprite_kaos_eme_eff.tanim = anim_kaos_eme;
	sprite_kaos_eme_eff.p.x = 0.0f;
	sprite_kaos_eme_eff.p.y = 0.0f;
	sprite_kaos_eme_eff.p.z = 0.0f;
}

// STUB: SADX 0x00805f80
void CheckGameClear(struct task *tp)
{
}
