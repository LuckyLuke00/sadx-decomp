#include "decls.h"
#include "../int.h"
#include "../advertise.h"
extern bool g_bWaitForEnterGame;
extern unsigned char DAT_05cd14ec;
extern unsigned char DAT_05cd14e3;
extern int adva_loop_count;
extern int GB_activeport;
extern bool g_bGoToMenu;
extern int activeIndex_Pre;


extern unsigned char DAT_026313a8;
extern int DAT_026313a4;
extern int Bgm_Switch;
extern int DAT_05cda1ac;
void DisplayFinTitle(struct TitleNewWk *wkp, float basez);
void DrawDXTitle(struct TitleNewWk *wkp);
void FUN_005fe110(struct task *param_1, struct ModeSelPrmType *param_2);
void title_new_disp(struct task *tp);
void title_new_disp(struct task *tp);
extern struct task *TitleNewTp;

// FUNCTION: SADX 0x0059f950
struct task *SetAdvaTitleNewTask(struct ModeSelPrmType *prmp)
{
	void *local_cg;
	struct task *local_8g;

	local_8g = CreateElementalTask(8, 3, title_new_exec);
	TitleNewTp = local_8g;
	if (TitleNewTp)
	{
		local_cg = CAlloc(1, 0x48);
		local_8g->awp = (struct anywk *)local_cg;
		FUN_005fe110(local_8g, prmp);
		local_8g->exec = title_new_exec;
		local_8g->disp = title_new_disp;
	}
	return local_8g;
}

// FUNCTION: SADX 0x0059fc10
void TitleNewWakeProcedure(struct TitleNewWk *wkp)
{
	bool local_5;
	FUN_00405f00()->SetActiveIndex(-1);
	local_5 = gbLoadTexByThread;
	gbLoadTexByThread = 1;
	g_bWaitForEnterGame = 0;
	SetStageNumber(0, 0);
	dsEditLightInit();
	wkp->titletimer = 0;
	wkp->movetimer = 0;
	wkp->kumotimer = 0.0f;
	wkp->kumoindex = 0;
	FUN_005988f0();
	if (!wkp->CamTskPtr)
	{
		if ((wkp->CamTskPtr = CreateElementalTask(2, 0, ghAdvertiseCamera)) != 0)
		{
			struct taskwk *local_c = wkp->CamTskPtr->twp;
			local_c->ang.z = 0;
			local_c->ang.y = 0;
			local_c->ang.x = 0;
			local_c->pos.z = 0.0f;
			local_c->pos.y = 0.0f;
			local_c->pos.x = 0.0f;
		}
	}
	wkp->wavetimer = 0;
	AvaLoadTexForEachMode((AdvaModeEnum)5);
	g_pSOCRender->SetDrawLoadingCount(6);
	if (!Language)
		texLoadTexturePvmFile("ava_gtitle0", &texlist_ava_title_sub);
	if (DAT_05cd14ec || DAT_05cd14e3 == 1)
	{
		SetSerifuChar();
		ChgSeqTitleNew();
		ChgSeqTitleMenu();
		wkp->SubMode = (TitleNewSbMdEnum)2;
	}
	else
		wkp->SubMode = (TitleNewSbMdEnum)0;
	wkp->bBgmEnabled = 0;
	gbLoadTexByThread = local_5;
}

// FUNCTION: SADX 0x0059fd80
void FUN_0059fd80(struct task *param_1)
{
	if (param_1->awp)
	{
		DestroyTask((struct task *)param_1->awp);
		param_1->awp = NULL;
	}
}

// FUNCTION: SADX 0x0059fdb0
void title_new_sub_exec(struct TitleNewWk *wkp)
{
	int local_8;
	switch (wkp->SubMode)
	{
	case 0:
		wkp->SubMode = (TitleNewSbMdEnum)2;
		calcvsyncsyoriochi();
		loop_count = 0;
		adva_loop_count = gu32loop_count;
		wkp->titletimer = 0;
		wkp->titleblinktimer = 0;
		DAT_05cd14e3 = 0;
		GB_vmsdisable = 1;
		GB_activeport = 0;
		GB_playnum = 0;
		break;
	case 2:
		gu32loop_count = adva_loop_count;
		if (!wkp->bBgmEnabled)
		{
			wkp->bBgmEnabled = 1;
			SetAdvaModeBGM((AvaBgmEnum)0);
		}
		if (wkp->titletimer < 0)
		{
			wkp->titletimer = gu32loop_count + wkp->titletimer;
			wkp->titleblinktimer = 0;
			break;
		}
		KeyGetPress(0x29);
		local_8 = -1;
		FUN_00405f00()->SetActiveIndex(-1);
		if (g_bGoToMenu || ((local_8 = FUN_00405f00()->WhoPress(SOCController::BTN_START)) != -1 && TldFlg == 1))
		{
			if (g_bGoToMenu)
				local_8 = activeIndex_Pre;
			FUN_00405f00()->SetActiveIndex(local_8);
			g_bGoToMenu = 0;
			if (!FUN_0040ae00())
			{
				if (DAT_026313a8)
				{
					CreateInitData();
					DAT_026313a8 = 0;
				}
				else
				{
					char local_9g = SaveData[0].option;
					char local_ag = SaveData[0].vibration;
					CreateInitData();
					SaveData[0].vibration = local_ag;
					SaveData[0].option = local_9g;
				}
				ExtractLoadData();
				CmnAdvaModeProcedure((AdvaModeEnum)14);
			}
			else
				CmnAdvaModeProcedure(wkp->NextMode);
			AdvaSndCsrClick();
			wkp->SubMode = (TitleNewSbMdEnum)3;
			break;
		}
		{
		int local_10 = 0;
		if (IsSoundSystem() && Bgm_Switch)
		{
			if (g_bWaitForEnterGame)
				DAT_026313a4 = FUN_0041a800()->TimeGetTime();
			else if (FUN_0041a800()->TimeGetTime() - DAT_026313a4 > 5000 && GetStatAdvaBGM() == 5)
				local_10 = 1;
		}
		else
		{
			DAT_05cda1ac += gu32loop_count;
			if (DAT_05cda1ac >= 300)
			{
				DAT_05cda1ac = 0;
				local_10 = 1;
			}
		}
		if (local_10)
		{
			*(int *)((char *)SeqTp->awp + 0x10) = 107;
			CmnAdvaModeProcedure((AdvaModeEnum)0);
			wkp->SubMode = (TitleNewSbMdEnum)3;
		}
		}
		break;
	}
}

// FUNCTION: SADX 0x005a0070
void title_new_disp(struct task *tp)
{
	struct anywk *local_8;

	local_8 = tp->awp;
	if (*(int *)((char *)local_8 + 0x14) == 0)
	{
		return;
	}
	if (*(int *)((char *)local_8 + 0x18) < 0)
	{
		return;
	}
	ghDefaultBlendingMode();
	ghSetPvrTexBaseColor(*(unsigned long *)((char *)local_8 + 0x14));
	FUN_007d21b0((void *)3);
	FUN_005a00d0((struct task *)local_8);
}

// FUNCTION: SADX 0x005a00d0
void FUN_005a00d0(struct task *param_1)
{
	if (!FUN_0040ae00())
	{
		DisplayFinTitle((struct TitleNewWk *)param_1, ((struct TitleNewWk *)param_1)->BaseZ);
	}
	DrawDXTitle((struct TitleNewWk *)param_1);
}

// FUNCTION: SADX 0x005a06b0
void FreeAdvaTitleNewTask()
{
	if (TitleNewTp)
	{
		DestroyTask(TitleNewTp);
	}
}

// FUNCTION: SADX 0x005a06d0
void ChgSeqTitleNew()
{
	TitleNewTp->awp->work.ul[2] = 0xe;
}
