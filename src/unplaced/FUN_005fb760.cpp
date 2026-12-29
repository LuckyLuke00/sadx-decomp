#include "decls.h"
#include "../advertise.h"
#include <new>
extern Magic::RenderCore::Texture *LB_MenuBackTex;
extern Magic::RenderCore::Texture *g_LoadingTipTex;
extern struct task *DAT_05edd91c;

// FUNCTION: SADX 0x005fb760
void FUN_005fb760()
{
	if (DAT_05edd91c)
	{
		DestroyTask(DAT_05edd91c);
	}
	if (LB_MenuBackTex)
	{
		delete LB_MenuBackTex;
		LB_MenuBackTex = 0;
	}
	if (g_LoadingTipTex)
	{
		PopDrawTexture(g_LoadingTipTex);
		delete g_LoadingTipTex;
		g_LoadingTipTex = 0;
	}
	DestroyLB();
}

// FUNCTION: SADX 0x005fb820
void FUN_005fb820()
{
	DAT_05edd91c->awp->work.sl[1] = 0xe;
}

// FUNCTION: SADX 0x005fbb40
void FUN_005fbb40()
{
	ghSetPvrTexMaterial(0xffffffff);
}
