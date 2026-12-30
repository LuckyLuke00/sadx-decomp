#include "decls.h"
static void TitleMenuWakeProcedure(struct TitleMenuWk *wkp);
#include "../advertise.h"
static void trial_game_exec(struct task *tp);
extern int giExit;
extern Magic::RenderCore::Texture *UC_MenuBackTex;
static void title_menu_disp(struct task *tp);
void FUN_005f2090(float);

// GLOBAL: SADX 0x05edd870
static struct task *TitleMenuTp;

// FUNCTION: SADX 0x005f1030
struct task *SetAdvaAchivementTask(struct ModeSelPrmType *prmp)
{
	void *local_cg;
	struct task *local_8g;

	local_8g = CreateElementalTask(0, 4, trial_game_exec);
	TitleMenuTp = local_8g;
	if (TitleMenuTp != 0)
	{
		local_cg = CAlloc(1, 0x28);
		local_8g->awp = (struct anywk *)local_cg;
		FUN_005f22c0(local_8g, prmp);
		local_8g->exec = trial_game_exec;
		local_8g->disp = title_menu_disp;
	}
	return local_8g;
}

// FUNCTION: SADX 0x005f10a0
static void trial_game_exec(struct task *tp)
{
	struct TitleMenuWk *local_8 = (struct TitleMenuWk *)tp->awp;

	if (SeqTp->awp->work.sl[1] == 0x12 && local_8->Stat == ADVA_STAT_REQWAIT)
	{
		TitleMenuWakeProcedure(local_8);
		local_8->T = 0.0f;
		local_8->Stat = ADVA_STAT_FADEIN;
	}
	if (SeqTp->awp->work.sl[2] == 0x12 && local_8->Stat == ADVA_STAT_KEEP)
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
		achivement_exec(local_8);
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

// STUB: SADX 0x005f1260
static void TitleMenuWakeProcedure(struct TitleMenuWk *wkp)
{
}

// FUNCTION: SADX 0x005f1320
void achivement_exec(struct TitleMenuWk *wkp)
{
	signed char local_5kt = 0;
	signed char local_ci[3];
	signed char cs[5];
	cs[local_5kt] = -1;
	switch (wkp->SubMode)
	{
	case 0:
		wkp->SubMode = (TitleMenuSbMdEnum)1;
	case 1:
	{
		if (FUN_00405f00()->GetActiveController()->IsDown(FUN_00405f00()->GetEnterButtonAssign()))
			giExit = 1;
		if (FUN_00405f00()->GetActiveController()->IsDown(SOCController::BTN_X))
		{
		}
		if (FUN_00405f00()->GetActiveController()->IsDown(FUN_00405f00()->FUN_00424a80()))
		{
			CmnAdvaModeProcedure(wkp->PrevMode);
			wkp->SubMode = (TitleMenuSbMdEnum)6;
			break;
		}
		if (GetStatAdvaBGM() == 5)
		{
			if (GetDialogNoKeyTime() >= 480)
				wkp->SubMode = (TitleMenuSbMdEnum)3;
		}
		else
			SetDialogNoKeyTime(0);
		break;
	}
	break;
	case 2:
	{
		signed char local_19 = GetDialogStat();
		if (local_19 >= 0)
		{
			switch (local_19)
			{
			case 0:
				CharSelAdvaModeProcedure((AdvaModeEnum)3);
				DAT_05cd14e1 = 0;
				wkp->SubMode = (TitleMenuSbMdEnum)6;
				break;
			case 1:
				CharSelAdvaModeProcedure((AdvaModeEnum)9);
				DAT_05cd14e1 = 1;
				wkp->SubMode = (TitleMenuSbMdEnum)6;
				break;
			case 2:
				CmnAdvaModeProcedure(wkp->NextModeSub);
				wkp->SubMode = (TitleMenuSbMdEnum)6;
				break;
			default:
				wkp->SubMode = (TitleMenuSbMdEnum)5;
				break;
			}
		}
		else if (GetStatAdvaBGM() == 5)
		{
			if (GetDialogNoKeyTime() >= 480)
				wkp->SubMode = (TitleMenuSbMdEnum)3;
		}
		else
			SetDialogNoKeyTime(0);
		break;
	}
	case 3:
		if (CloseDialog())
		{
			wkp->Cnt = 0;
			wkp->SubMode = (TitleMenuSbMdEnum)4;
		}
		break;
	case 4:
		if (wkp->Cnt++ >= 20)
		{
			*(int *)((char *)SeqTp->awp + 0x10) = 107;
			CmnAdvaModeProcedure((AdvaModeEnum)0);
			wkp->SubMode = (TitleMenuSbMdEnum)6;
		}
		break;
	case 5:
		if (AvaGetPutiEnable())
			AdvaOpenDialogCsrLet((DiaTypeEnum)3, (signed char)wkp->SelMenu, cs);
		else
			AdvaOpenDialogCsrLet((DiaTypeEnum)3, (signed char)wkp->SelMenu, cs);
		wkp->SubMode = (TitleMenuSbMdEnum)1;
		break;
	}
}

// STUB: SADX 0x005f1600
static void title_menu_disp(struct task *tp)
{
}

// FUNCTION: SADX 0x005f2070
void FUN_005f2070(struct task *param_1)
{
	FUN_005f2090(*(float *)((char *)param_1 + 0x10));
}

// FUNCTION: SADX 0x005f2090
void FUN_005f2090(float param_1)
{
	float local_cg;
	float local_8g;
	___njSetTexture(&texlist_ava_new_menu);
	ghSetPvrTexMaterial(0xffffffff);
	local_cg = 0.0f;
	local_8g = -18.0f;
	DrawTexture(0, 0, 0x280, 0x1e0, 0.99f, UC_MenuBackTex, 0.0f, 0.0f, 1.0f, 1.0f, -1);
	___njSetTexture(&texlist_ava_new_menu);
}

// STUB: SADX 0x005f2110
void FreeAdvaAchivementTask()
{
}

// FUNCTION: SADX 0x005f2230
void FUN_005f2230(void)
{
	TitleMenuTp->awp->work.ul[1] = 5;
}
