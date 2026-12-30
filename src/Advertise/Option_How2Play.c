#include "decls.h"
static void TitleMenuWakeProcedure(struct TitleMenuWk *wkp);
static void option_menu_sub_exec(struct TitleMenuWk *wkp);
static void DisplayTitleNew(float basez);
static void DisplayTitleMenuCsr(struct TitleMenuWk *wkp);
static void FUN_005eae90(struct task *param_1);
static void title_menu_exec(struct task *tp);
static void title_menu_disp(struct task *);

// GLOBAL: SADX 0x05edd784
static struct task *TitleMenuTp;

// FUNCTION: SADX 0x005e9320
void DrawHow2PlayDlgSub(struct DDlgType *dlgp)
{
	___njSetTexture(&texlist_ava_how2play);
	ghSetPvrTexMaterial(0xffffffff);
}

// FUNCTION: SADX 0x005e9340
struct task *SetAdvaHow2PlayTask(struct ModeSelPrmType *prmp)
{
	void *local_cg;
	struct task *local_8g;

	local_8g = CreateElementalTask(0, 4, title_menu_exec);
	TitleMenuTp = local_8g;
	if (TitleMenuTp != 0)
	{
		local_cg = CAlloc(1, 0x28);
		local_8g->awp = (struct anywk *)local_cg;
		FUN_005f22c0(local_8g, prmp);
		local_8g->exec = title_menu_exec;
		local_8g->disp = title_menu_disp;
	}
	return local_8g;
}

// FUNCTION: SADX 0x005e93b0
static void title_menu_exec(struct task *tp)
{
	struct TitleMenuWk *local_8 = (struct TitleMenuWk *)tp->awp;

	if (SeqTp->awp->work.sl[1] == 0x15 && local_8->Stat == ADVA_STAT_REQWAIT)
	{
		TitleMenuWakeProcedure(local_8);
		local_8->T = 0.0f;
		local_8->Stat = ADVA_STAT_FADEIN;
	}
	if (SeqTp->awp->work.sl[2] == 0x15 && local_8->Stat == ADVA_STAT_KEEP)
	{
		FUN_005b5aa0(local_8);
		local_8->T = 0.0f;
		local_8->Stat = ADVA_STAT_FADEOUT;
	}
	switch (local_8->Stat)
	{
	case ADVA_STAT_REQWAIT:
		local_8->BaseCol = 0;
		break;
	case ADVA_STAT_FADEIN:
		local_8->BaseCol = GetFadeInColFromT(local_8->T);
		local_8->T = (float)gu32loop_count * 0.1f + local_8->T;
		if (local_8->T >= 1.0f)
			local_8->Stat = ADVA_STAT_KEEP;
		break;
	case ADVA_STAT_KEEP:
		local_8->WakeFlg = 0;
		*((char *)SeqTp->awp + 0x20) = 0;
		local_8->BaseCol = 0xffffffff;
		SeqTp->awp->work.sl[3] = 6;
		option_menu_sub_exec(local_8);
		break;
	case ADVA_STAT_FADEOUT:
		local_8->BaseCol = GetFadeOutColFromT(local_8->T);
		local_8->T = (float)gu32loop_count * 0.1f + local_8->T;
		if (local_8->T >= 1.0f)
		{
			*((char *)SeqTp->awp + 0x20) = 1;
			*((char *)SeqTp->awp + 0x1f) = 1;
			local_8->Stat = ADVA_STAT_REQWAIT;
		}
		break;
	}
}

// STUB: SADX 0x005e9570
static void TitleMenuWakeProcedure(struct TitleMenuWk *wkp)
{
}

// STUB: SADX 0x005e9630
static void option_menu_sub_exec(struct TitleMenuWk *wkp)
{
}

// FUNCTION: SADX 0x005eaa00
static void title_menu_disp(struct task *tp)
{
	struct TitleMenuWk *local_8;

	local_8 = (struct TitleMenuWk *)tp->awp;
	if (local_8->BaseCol == 0)
	{
		return;
	}
	ghDefaultBlendingMode();
	ghSetPvrTexBaseColor(local_8->BaseCol);
	FUN_005eae90((struct task *)local_8);
	DisplayTitleMenuCsr(local_8);
	f_shadow = 1;
}

// STUB: SADX 0x005eaa60
static void DisplayTitleMenuCsr(struct TitleMenuWk *wkp)
{
}

// FUNCTION: SADX 0x005eae90
static void FUN_005eae90(struct task *param_1)
{
	DisplayTitleNew(*(float *)((char *)param_1 + 0x10));
}

// STUB: SADX 0x005eaeb0
static void DisplayTitleNew(float basez)
{
}

// FUNCTION: SADX 0x005eb250
void FreeAdvaHow2PlayTask()
{
	if (TitleMenuTp)
	{
		DestroyTask(TitleMenuTp);
	}
}

// FUNCTION: SADX 0x005eb270
void FUN_005eb270()
{
	TitleMenuTp->awp->work.sl[1] = 0x13;
}
