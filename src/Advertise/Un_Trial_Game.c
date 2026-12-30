#include "decls.h"
#include "../advertise.h"
extern Magic::RenderCore::Texture *UTG_MenuBackTex;
extern Magic::RenderCore::Texture *UTG_MenuBackTex2;
extern unsigned char DAT_0267b758;
extern void LoadTrialPicture();
extern void FUN_005f45f0(struct task *param_1);
static void DisplayTitleMenuCsr(struct TitleMenuWk *wkp);
extern void ghDefaultBlendingMode();
extern void ghSetPvrTexBaseColor(unsigned long color);
extern long f_shadow;
static void title_menu_disp(struct task *tp);
void FUN_005f3540(struct task *);
void FUN_005f4610(float);

// GLOBAL: SADX 0x05edd89c
static struct task *TitleMenuTp;

// FUNCTION: SADX 0x005f3480
struct task *SetAdvaTrialGameTask(struct ModeSelPrmType *prmp)
{
	void *local_cg;
	struct task *local_8g;

	local_8g = CreateElementalTask(0, 4, FUN_005f3540);
	TitleMenuTp = local_8g;
	if (TitleMenuTp != 0)
	{
		local_cg = CAlloc(1, 0x28);
		local_8g->awp = (struct anywk *)local_cg;
		FUN_005f22c0(local_8g, prmp);
		local_8g->exec = FUN_005f3540;
		local_8g->disp = title_menu_disp;
	}
	return local_8g;
}

// FUNCTION: SADX 0x005f3b60
static void title_menu_disp(struct task *tp)
{
	struct TitleMenuWk *local_8;

	local_8 = (struct TitleMenuWk *)tp->awp;
	if (local_8->BaseCol == 0 || DAT_0267b758 != 0)
	{
		return;
	}
	ghDefaultBlendingMode();
	ghSetPvrTexBaseColor(local_8->BaseCol);
	LoadTrialPicture();
	FUN_005f45f0((struct task *)local_8);
	DisplayTitleMenuCsr(local_8);
	f_shadow = 1;
}

// STUB: SADX 0x005f3bd0
static void DisplayTitleMenuCsr(struct TitleMenuWk *wkp)
{
}

// FUNCTION: SADX 0x005f45f0
void FUN_005f45f0(struct task *param_1)
{
	FUN_005f4610(*(float *)((char *)param_1 + 0x10));
}

// FUNCTION: SADX 0x005f4610
void FUN_005f4610(float param_1)
{
	float local_8g;
	float local_cg;

	___njSetTexture(&texlist_ava_new_menu);
	ghSetPvrTexMaterial(0xffffffff);
	local_cg = 0.0f;
	local_8g = -18.0f;
	DrawTexture(0, 0, 0x280, 0x1e0, 0.99f, UTG_MenuBackTex, 0.0f, 0.0f, 1.0f, 1.0f, -1);
	___njSetTexture(&texlist_ava_new_menu);
}

// FUNCTION: SADX 0x005f4690
void FreeAdvaTrialGameTask()
{
	if (TitleMenuTp != 0)
	{
		DestroyTask(TitleMenuTp);
	}
	if (UTG_MenuBackTex != 0)
	{
		PopDrawTexture(UTG_MenuBackTex);
		delete UTG_MenuBackTex;
		UTG_MenuBackTex = 0;
	}
	if (UTG_MenuBackTex2 != 0)
	{
		PopDrawTexture(UTG_MenuBackTex2);
		delete UTG_MenuBackTex2;
		UTG_MenuBackTex2 = 0;
	}
}

// FUNCTION: SADX 0x005f4760
void FUN_005f4760(void)
{
	TitleMenuTp->awp->work.ul[1] = 5;
}
