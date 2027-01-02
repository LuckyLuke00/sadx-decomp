#include "decls.h"
struct GHPARTICLE_INFO;
extern struct task *pTask_Particle;
extern struct GHSPRITE_ANIM_TABLE animtable_part[1];
void ghSpriteAnimTableInit(struct NJS_TEXLIST *pList, struct GHSPRITE_ANIM_TABLE *pTable, int flag);
struct task *ghParticleControlSet(int nMax, struct GHPARTICLE_INFO *pInfo, struct GHSPRITE_ANIM_TABLE *pAnimTable, long (*exec)(struct GHPARTICLE *, struct GHPARTICLE_INFO *, struct GHSPRITE_ANIM_TABLE *));
void FUN_005b9900(void);
extern struct NJS_TEXLIST texlist_e102hit;
extern struct GHSPRITE_ANIM_TABLE animtable_hit[1];

// FUNCTION: SADX 0x005b98e0
void E102Hit_Init(void)
{
	ghSpriteAnimTableInit(&texlist_e102hit, &animtable_hit[0], 0);
	FUN_005b9900();
}

// FUNCTION: SADX 0x005b9900
void FUN_005b9900(void)
{
	struct GHPARTICLE_INFO local_c;
	if (pTask_Particle == 0)
	{
		ghSpriteAnimTableInit(&texlist_e102hit, &animtable_part[0], 0);
		local_c.fFriction = 0.03f;
		local_c.fGravity = 0.0f;
		pTask_Particle = ghParticleControlSet(0x28, &local_c, &animtable_part[0], 0);
	}
}
