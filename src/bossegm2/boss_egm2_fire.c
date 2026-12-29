#include "decls.h"
extern struct NJS_SPRITE spr_kaen;
extern struct NJS_TEXLIST texlist_egm2_fire;
extern struct NJS_TEXANIM anim_kaen[];

// FUNCTION: SADX 0x006ca460
void Egm2_Fire_Init()
{
	initSpriteSub(&spr_kaen, &texlist_egm2_fire, &anim_kaen[0]);
}
