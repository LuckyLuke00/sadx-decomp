#include "decls.h"
#include <windows.h>
#include "advertise.h"
extern int DAT_05a92378;
extern unsigned char DAT_05ab834c;
extern float DAT_05ab4248;
extern int vsync_syoriOchiTaisakuFlgRq;
extern unsigned char SaveCount;
extern unsigned char SaveReady;
extern unsigned long gu32GameCnt;
extern unsigned long gu32LocalCnt;
extern unsigned char SaveExecFlag;
extern unsigned char TEXTURE_FLAG;
extern struct MSGC savemsgc;
extern Magic::RenderCore::Texture *MenuBackTex;
extern Magic::RenderCore::Texture *ExitTipsTex;
extern Magic::RenderCore::Texture *MenuTipsTex;
extern Magic::RenderCore::Texture *DCTitleTex;
extern Magic::RenderCore::Texture *DCTitleTex1;
extern Magic::RenderCore::Texture *NewExitTipTex;
extern unsigned long ulFrame;
extern unsigned long ulFrame_s;
void FUN_007d21b0(...);
void FUN_004cb840();
void FUN_0056a5d0();
void FUN_00573280(int param_1);
void FUN_004ade40();
extern char *AlertMsgBuf;
extern struct MSGC *pMsgDVD;
extern int YesNoDialog;
extern short ssEditorStatus;
extern float fog_table[128];
extern void voicevolresume();
extern void npSetZCompareMode(int flag);
extern void late_execCancel();
extern void BGM_RequestClear();
extern void Serif_RequestClear();
extern int dsStop_all();
extern void StopPCM(int ch);
extern void wmastop(int ch);
extern void Draw_Reset();
extern void InitMemory();
extern void InitTask();
extern void ReleaseModule(unsigned long u32ModuleType);
extern void l_edit_Init();
extern void ___njFogEnable();
extern "C" void srand(unsigned int param_1);
extern void MSG_Disp(struct MSGC *msgc);
extern long ulGlobalMode;
extern long GD_Door_Open;
void FUN_004addf0();
void ADX_Init();
int le_load_stagelight();
void NH_MSG_Close(struct MSGC *msgc);
extern void *jimakubuf;
extern int DAT_05b3e06c;
extern int jimakucnt;
extern struct MSGC jimakumsgc;

// FUNCTION: SADX 0x004abe70
void _prolog()
{
	njUserInit();
	mesdatareserve = 0;
	FUN_005b5aa0();
	if (DCTitleTex == 0)
	{
		SOCFileStream local_b4;

		if (local_b4.ReadFile("system\\DC\\DC_Title2.dds"))
		{
			DCTitleTex = new Magic::RenderCore::Texture;
			DCTitleTex->Load(local_b4.GetBuffer(), 1, local_b4.GetSize(), 0, 1, 0);
		}
	}
	if (DCTitleTex1 == 0)
	{
		SOCFileStream local_bc;

		if (local_bc.ReadFile("system\\DC\\DC_Title0.dds"))
		{
			DCTitleTex1 = new Magic::RenderCore::Texture;
			DCTitleTex1->Load(local_bc.GetBuffer(), 1, local_bc.GetSize(), 0, 1, 0);
		}
	}
	npSetZCompareMode(1);

	const int local_a0h = 45;
	const int local_ac = 16;
	const int local_50p = 356;
	int local_9c = 0;
	int local_54h = 0;
	int local_a4k = 0;
	int local_a8i = 0;
	int local_98g[16] = { 0 };

	while (1)
	{
		MSG local_d8;

		if (giExit)
			break;
		if (PeekMessageA(&local_d8, 0, 0, 0, 1))
		{
			TranslateMessage(&local_d8);
			DispatchMessageA(&local_d8);
		}
		else if (DAT_05a92378 || !DAT_05ab834c)
		{
			FUN_004b5ad0();
			local_54h = FUN_0041a800()->TimeGetTime();
			if (local_9c)
			{
				local_a8i -= local_98g[local_a4k];
				local_98g[local_a4k] = local_54h - local_9c;
				local_a8i += local_98g[local_a4k];
				local_a4k++;
				if (local_a4k == 16)
					local_a4k = 0;
			}
			local_9c = local_54h;
			DAT_05ab4248 = 16000.0 / local_a8i;
			if (UNKNOWN_CONDITION)
			{
				UNKNOWN_NO_CODE();
			}
			vsync_syoriOchiTaisakuFlgRq = 1;
			FUN_007d21b0();
			input_padUpdate();
			if (!DAT_05a92378)
			{
				_neExecServer();
				_neWaitVsync();
				continue;
			}
			gc_draw_start();
			FUN_004a27c0();
			FUN_00422560(3);
			njUserMain();
			dsSoundServer();
			if ((gFogEmu.u8Emulation & 2) >> 1 && gFogEmu.u8Emulation & 1 && gu8FogEnbale)
			{
				FUN_00573280(0);
				___njClipZ(gClipSky.f32Near, gClipSky.f32Far);
			}
			late_exec();
			if ((gFogEmu.u8Emulation & 2) >> 1 && gFogEmu.u8Emulation & 1 && gu8FogEnbale)
				___njClipZ(gClipMap.f32Near, gClipMap.f32Far);
			if (SaveReady)
			{
				SaveCount++;
				now_saving = 1;
				SaveExecFlag = 1;
			}
			if (now_saving == 1 || now_saving == -1)
			{
				UNKNOWN_NO_CODE();
			}
			else if (TEXTURE_FLAG)
			{
				NH_MSG_Close(&savemsgc);
				TEXTURE_FLAG = 0;
			}
			if (YesNoDialog)
				DialogDisplay();
			MSG_Disp2();
			drawmouseshot();
			FUN_0056a5d0();
			MSG_ReleaseTexture2();
			gc_draw_end();
			FUN_004cb840();
			if (SaveExecFlag)
			{
				SaveExecFlag = 0;
				FUN_00503160();
			}
			if (now_saving == 0)
			{
				if (TEXTURE_FLAG)
				{
					NH_MSG_Close(&savemsgc);
					TEXTURE_FLAG = 0;
				}
				if (pause_flg == 2)
					pause_flg = 1;
			}
			gu32GameCnt++;
			if (ssGameMode != 16)
				gu32LocalCnt++;
			if (KeyCtrlGetOn() & 0x44 && KeyGetOn(0x3d))
				giExit = 1;
		}
		else if (DAT_05ab834c)
			g_pSOCRender->FUN_004207c0();
	}
	if (MenuBackTex)
	{
		delete MenuBackTex;
		MenuBackTex = 0;
	}
	if (MenuTipsTex)
	{
		PopDrawTexture(MenuTipsTex);
		delete MenuTipsTex;
		MenuTipsTex = 0;
	}
	if (ButtonTex)
	{
		FUN_004b5e70(&ButtonTex);
		PopDrawTexture(ButtonTex);
		delete ButtonTex;
		ButtonTex = 0;
	}
	if (ExitTipsTex)
	{
		PopDrawTexture(ExitTipsTex);
		delete ExitTipsTex;
		ExitTipsTex = 0;
	}
	if (DCTitleTex)
	{
		PopDrawTexture(DCTitleTex);
		delete DCTitleTex;
		DCTitleTex = 0;
	}
	if (DCTitleTex1)
	{
		PopDrawTexture(DCTitleTex1);
		delete DCTitleTex1;
		DCTitleTex1 = 0;
	}
	if (NewFileTex1)
	{
		PopDrawTexture(NewFileTex1);
		delete NewFileTex1;
		NewFileTex1 = 0;
	}
	if (NewFileTex2)
	{
		PopDrawTexture(NewFileTex2);
		delete NewFileTex2;
		NewFileTex2 = 0;
	}
	if (NewExitTipTex)
	{
		PopDrawTexture(NewExitTipTex);
		delete NewExitTipTex;
		NewExitTipTex = 0;
	}
	njDirectReleaseAll();
	if (InGameGear)
		FUN_007f2150();
	FUN_004adc90();
}

// FUNCTION: SADX 0x004ac820
void DialogJimakuInit()
{
	if (jimakubuf == 0)
	{
		jimakubuf = syMalloc(0x40040);
		DAT_05b3e06c = 0;
		NH_MSG_Open(&jimakumsgc, 0x40, 0x190, 0x200, 0x28, 0xd0000030, (char *)jimakubuf);
		jimakumsgc.sx = 0;
		jimakumsgc.sy = 0;
		jimakumsgc.bc.color = 0x80000000;
		jimakucnt = 1;
	}
}

// FUNCTION: SADX 0x004ac8a0
void DialogJimakuEnd()
{
	if (jimakucnt > 0)
	{
		jimakucnt = jimakucnt - 1;
	}
	if (jimakubuf != 0 && jimakucnt == 0)
	{
		NH_MSG_Close(&jimakumsgc);
		syFree((void *)jimakubuf);
		jimakubuf = 0;
	}
}

// FUNCTION: SADX 0x004ac900
void DialogJimakuPut(char *str)
{
	if (!jimakubuf)
	{
		return;
	}
	if (!str)
	{
		return;
	}
	if (!*str)
	{
		return;
	}
	jimakucnt = 2;
	if ((char *)DAT_05b3e06c != str)
	{
		MSG_Cls(&jimakumsgc);
		MSG_Puts(&jimakumsgc, str);
		MSG_LoadTexture(&jimakumsgc);
		DAT_05b3e06c = (int)str;
	}
	MSG_Disp(&jimakumsgc);
}

// FUNCTION: SADX 0x004ac980
void njUserInit()
{
	FUN_004addf0();
	ulGlobalMode = 0;
	ADX_Init();
	GD_Door_Open = 0;
	le_load_stagelight();
}

// FUNCTION: SADX 0x004ac9b0
Sint32 njUserMain(void)
{
	long local_2cg;
	int local_28;
	long local_24;
	int local_20;
	long local_1c;
	long local_18;
	long local_14;
	int local_10;
	int local_ci;
	long local_8g;

	local_8g = 0;
	switch (ulGlobalMode)
	{
	case 0:
		StartTheFirstGame();
		FUN_00573e40();
		if (FUN_005030e0() == 0 || (dsVMSCheckGame() == 0 && FUN_005030e0() < 1))
		{
			ulGlobalMode = 0xd;
		}
		else
		{
			ulGlobalMode = 0x18;
		}
		break;
	case 0xd:
		FUN_004c39c0("alertwnd.rel", 0);
		local_8g = FUN_006411b0();
		ulGlobalMode++;
	case 0xe:
		ulGlobalMode = 0x17;
		break;
	case 0x17:
		if (FUN_005030e0() == 0)
		{
			ulGlobalMode = 0xd;
		}
		else
		{
			ulGlobalMode = 0x18;
		}
		break;
	case 0x18:
		InitDemoSequence();
		ulGlobalMode = 1;
	case 1:
		local_8g = SegaLogo();
		if (local_8g == 1)
		{
			dsInitInt(1, 1);
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
		}
		else if (local_8g == 3)
		{
			dsInitInt(1, 1);
			movie_num = 0;
			ulGlobalMode = 8;
		}
		break;
	case 2:
		pause_flg = 0;
		local_8g = Title();
		if (local_8g == 1)
		{
			pause_flg = 1;
			LoadTextureForEachGameMode(0);
			if (InitGame() == 1)
			{
				ulGlobalMode = 5;
			}
			else
			{
				ulGlobalMode = 4;
			}
			local_8g = 0;
		}
		else if (local_8g == -1)
		{
			ulGlobalMode = 3;
			local_8g = 0;
			SelectPlayerInit();
		}
		GetSwitchData();
		PadReadOn();
		break;
	case 3:
		local_8g = SelectPlayer();
		if (local_8g == 1)
		{
			LoadTextureForEachGameMode(0);
			if (InitGame() == 1)
			{
				ulGlobalMode = 5;
			}
			else
			{
				ulGlobalMode = 4;
			}
			local_8g = 0;
		}
		break;
	case 4:
		if (EndingFlag != 0)
		{
			if (now_saving == 0)
			{
				Clear();
				Reset();
				ulGlobalMode = 0x15;
				EndingFlag = 0;
				local_8g = 0;
			}
			break;
		}
		local_8g = Action();
		if (local_8g == -2)
		{
			SaveReady = 0;
			Clear();
			Reset();
			local_8g = 0;
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
		}
		else if (local_8g == 1)
		{
			ulGlobalMode = 5;
			local_8g = 0;
			if (!FUN_0040ae00())
			{
				SaveReady = 0;
				Clear();
				Reset();
				dsInitTitle();
				ulGlobalMode = 0xb;
				TitleArgs.FMode = 0;
				Magic::Base::App::Set("PreMode", 0);
				Magic::Base::App::Set("NextMode", (void *)5);
				Magic::Base::App::Set("InitAdvaMode", (void *)0x10);
			}
		}
		else if (local_8g == -1)
		{
			if (!FUN_0040ae00() && FUN_00405f00()->GetActiveIndex() != -1)
			{
				SaveReady = 0;
				Clear();
				Reset();
				dsInitTitle();
				ulGlobalMode = 0xb;
				TitleArgs.FMode = 0;
				Magic::Base::App::Set("PreMode", 0);
				Magic::Base::App::Set("NextMode", (void *)5);
				Magic::Base::App::Set("InitAdvaMode", (void *)0x10);
			}
			else
			{
				Clear();
				Reset();
				local_8g = 0;
				DemoInputDestructor();
				local_ci = dsReturnCheck();
				if (local_ci == 0)
				{
					dsInitTitle();
					ulGlobalMode = 0xb;
					TitleArgs.FMode = 0;
				}
				else
				{
					ulGlobalMode = local_ci;
				}
			}
		}
		else if (local_8g == 0xa)
		{
			EndingFlag = 1;
		}
		break;
	case 5:
		local_8g = Adventure();
		if (local_8g == -2)
		{
			SaveReady = 0;
			Clear();
			Reset();
			local_8g = 0;
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
		}
		else if (local_8g == 2)
		{
			ulGlobalMode = 4;
			local_8g = 0;
		}
		else if (local_8g == -1)
		{
			Clear();
			Reset();
			local_8g = 0;
			local_10 = dsReturnCheck();
			if (local_10 == 0)
			{
				dsInitTitle();
				ulGlobalMode = 0xb;
				TitleArgs.FMode = 0;
				activeIndex_Pre = FUN_00405f00()->GetActiveIndex();
			}
			else
			{
				ulGlobalMode = local_10;
			}
		}
		else if (local_8g == 0xa)
		{
			Clear();
			Reset();
			ulGlobalMode = 0x15;
			local_8g = 0;
		}
		break;
	case 8:
		if (MsMovie(movie_num) != 0)
		{
			Clear();
			Reset();
			local_8g = 0;
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
		}
		else
		{
			Clear();
			Reset();
			pause_flg = 1;
			LoadTextureForEachGameMode(0);
			if (InitGame() == 1)
			{
				ulGlobalMode = 5;
			}
			else
			{
				ulGlobalMode = 4;
			}
			local_8g = 0;
		}
		break;
	case 9:
		local_8g = Action();
		if (local_8g == -2)
		{
			SaveReady = 0;
			Clear();
			Reset();
			local_8g = 0;
			PadReadOnP(2);
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
		}
		else if (local_8g == 1)
		{
			local_8g = 0;
			PadReadOnP(2);
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 2;
		}
		else if (local_8g == -1)
		{
			local_8g = 0;
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 2;
			PadReadOnP(2);
		}
		break;
	case 0xa:
		local_8g = Mission();
		if (local_8g == -2)
		{
			SaveReady = 0;
			Clear();
			Reset();
			local_8g = 0;
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
		}
		else if (local_8g == 1)
		{
			ulGlobalMode = 0xa;
			local_8g = 0;
		}
		else if (local_8g == -1)
		{
			Clear();
			Reset();
			local_8g = 0;
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 1;
			PadReadOnP(2);
		}
		else
		{
			local_8g = 0;
		}
		break;
	case 0x1a:
		___njSetBackColor(0xff000022, 0xff660000, 0xff000000);
		Reset();
		local_8g = 0;
		dsInitTitle();
		ulGlobalMode = 0xb;
		TitleArgs.FMode = 0;
		break;
	case 0xb:
		if (TitleArgs.LoadingMode != 2)
		{
			ReleaseModule(4);
			ReleaseModule(0);
			ReleaseModule(5);
			ReleaseModule(7);
			ReleaseModule(6);
			ReleaseModule(8);
			ReleaseModule(9);
			if (mesdatareserve != 0)
			{
				syFree(mesdatareserve);
				mesdatareserve = 0;
			}
			ReleaseTextureForEachGameMode();
			ReleaseAllPlayersTexture();
			___njReleaseTextureAll();
			_advertise_prolog();
			FUN_004c39c0("Advertise.rel", 0);
			if (TitleArgs.LoadingMode == 1)
			{
				FUN_005b5aa0();
				TitleArgs.LoadingMode = 2;
				break;
			}
		}
		local_8g = Title2Init(&TitleArgs);
		njSetWaitVsyncCount(1);
		ulGlobalMode++;
		flgPlayingSuperSonic = 0;
		dsLoadStageSound();
		if (TitleArgs.LoadingMode == 2)
		{
			TitleArgs.LoadingMode = 0;
			break;
		}
	case 0xc:
		local_8g = Title2Loop(&TitleArgs);
		switch (local_8g)
		{
			break;
		case -1:
			Title2Exit(0);
			ulGlobalMode = 2;
			InitTitle();
			break;
		case -2:
			Clear();
			Reset();
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
			local_8g = 0;
			break;
			break;
		case 0x64:
			Title2Exit(0);
			InitFadeOut();
			pause_flg = 1;
			LoadTextureForEachGameMode(0);
			SetPlayerNumberForGame(GetPlayerNumber());
			InitGame();
			InitScore();
			InitBossTrialScore();
			ulGlobalMode = 9;
			local_8g = 0;
			break;
		case 1:
			Title2Exit(0);
			pause_flg = 1;
			LoadTextureForEachGameMode(0);
			InitGame();
			ulGlobalMode = 9;
			local_8g = 0;
			break;
		case 0x65:
			Title2Exit(0);
			ulGlobalMode = 0x11;
			local_8g = 0;
			break;
		case 0x68:
			ulGlobalMode = 0x13;
			local_8g = 0;
			break;
		case 0x6d:
			Title2Exit(0);
			ulGlobalMode = 0x2b;
			local_8g = 0;
			break;
			break;
		case 0x67:
			Title2Exit(0);
			ulGlobalMode = 0x15;
			local_8g = 0;
			break;
		case 0x66:
			Title2Exit(0);
			InitFadeOut();
			pause_flg = 1;
			local_14 = GetPlayerNumber();
			ExtractLoadData();
			SeqRun();
			SetPlayerNumberForGame((unsigned short)local_14);
			SeqSetPlayer(local_14);
			SeqSetSection(pCurSequence->sec);
			switch (GetPlayerNumber())
			{
			default:
				SetStageNumber(0x1a, 3);
				break;
			case 2:
			case 5:
			case 6:
				SetStageNumber(0x21, 0);
				break;
			}
			SetEntranceNumber(0);
			SeqSetTime(0);
			LoadTextureForEachGameMode(0);
			SetPlayerNumberForGame(GetPlayerNumber());
			InitGame();
			InitScore();
			ulGlobalMode = 0xa;
			local_8g = 0;
			break;
		case 0x6b:
			dsGoDemoLoop();
			LoadTextureForEachGameMode(0);
			if (InitGame() == 1)
			{
				ulGlobalMode = 5;
			}
			else
			{
				ulGlobalMode = 4;
			}
			local_8g = 0;
		}
		break;
	case 0x11:
		FUN_004c39c0("summary.rel", 0);
		local_8g = SummaryInit(0);
		if (local_8g == -1)
		{
			local_8g = 0;
			ulGlobalMode = 5;
			InitScore();
			local_18 = GetPlayerNumber();
			ExtractLoadData();
			if (local_18 == 3 && SeqCheckFlag(0x4a) == 0 && MsMovie(5) < 0)
			{
				Clear();
				Reset();
				dsInitTitle();
				ulGlobalMode = 0xb;
				TitleArgs.FMode = 0;
				local_8g = 0;
				break;
			}
			SeqRun();
			SetPlayerNumberForGame((unsigned short)local_18);
			SeqSetPlayer(local_18);
			SeqSetSection(pCurSequence->sec);
			pause_flg = 1;
			LoadTextureForEachGameMode(0);
			break;
		}
		else
		{
			ulGlobalMode++;
		}
	case 0x12:
		local_8g = SummaryLoop(0);
		if (local_8g == 1)
		{
			local_8g = 0;
			local_1c = GetPlayerNumber();
			InitScore();
			ExtractLoadData();
			SeqRun();
			SetPlayerNumberForGame((unsigned short)local_1c);
			SeqSetPlayer(local_1c);
			SeqSetSection(pCurSequence->sec);
			pause_flg = 1;
			LoadTextureForEachGameMode(0);
			if (GM_CheckMode() == 2)
			{
				ulGlobalMode = 4;
			}
			else
			{
				ulGlobalMode = 5;
			}
		}
		else if (local_8g == -1)
		{
			local_8g = 0;
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 1;
		}
		else if (local_8g == -2)
		{
			Clear();
			Reset();
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
			local_8g = 0;
		}
		break;
	case 0x13:
		FUN_004c39c0("summary.rel", 0);
		local_8g = TutorialInit(0);
		ulGlobalMode++;
	case 0x14:
		local_20 = 2;
		local_8g = TutorialLoop(&local_20);
		if (local_8g == 1)
		{
			if (DAT_05cd14ea != 2)
			{
				local_8g = 0;
				ulGlobalMode = 0x11;
			}
			else
			{
				InitFadeOut();
				pause_flg = 1;
				local_24 = GetPlayerNumber();
				ExtractLoadData();
				SeqRun();
				SetPlayerNumberForGame((unsigned short)local_24);
				SeqSetPlayer(local_24);
				SeqSetSection(pCurSequence->sec);
				switch (GetPlayerNumber())
				{
				default:
					SetStageNumber(0x1a, 3);
					break;
				case 2:
				case 5:
				case 6:
					SetStageNumber(0x21, 0);
					break;
				}
				SetEntranceNumber(0);
				SeqSetTime(0);
				LoadTextureForEachGameMode(0);
				SetPlayerNumberForGame(GetPlayerNumber());
				InitGame();
				InitScore();
				ulGlobalMode = 0xa;
				local_8g = 0;
				break;
			}
		}
		else if (local_8g == -1)
		{
			local_8g = 0;
			if (g_bUsePreMode != 0)
			{
				ulGlobalMode = g_preMode;
				g_bUsePreMode = 0;
			}
			else
			{
				ulGlobalMode = 0xb;
			}
			TitleArgs.FMode = 3;
		}
		else if (local_8g == -2)
		{
			Clear();
			Reset();
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
			local_8g = 0;
		}
		break;
	case 0x2b:
		FUN_004c39c0("summary.rel", 0);
		local_8g = TutorialInit(0);
		ulGlobalMode++;
	case 0x2c:
		local_28 = 1;
		local_8g = TutorialLoop(&local_28);
		if (local_8g == 1)
		{
			if (DAT_05cd14ea != 2)
			{
				local_8g = 0;
				ulGlobalMode = 0x11;
				if (g_bUsePreMode != 0)
				{
					ulGlobalMode = g_preMode;
					g_bUsePreMode = 0;
				}
			}
			else
			{
				InitFadeOut();
				pause_flg = 1;
				local_2cg = GetPlayerNumber();
				ExtractLoadData();
				SeqRun();
				SetPlayerNumberForGame((unsigned short)local_2cg);
				SeqSetPlayer(local_2cg);
				SeqSetSection(pCurSequence->sec);
				switch (GetPlayerNumber())
				{
				default:
					SetStageNumber(0x1a, 3);
					break;
				case 2:
				case 5:
				case 6:
					SetStageNumber(0x21, 0);
					break;
				}
				SetEntranceNumber(0);
				SeqSetTime(0);
				LoadTextureForEachGameMode(0);
				SetPlayerNumberForGame(GetPlayerNumber());
				InitGame();
				InitScore();
				ulGlobalMode = 0xa;
				if (g_bUsePreMode != 0)
				{
					ulGlobalMode = g_preMode;
					g_bUsePreMode = 0;
				}
				local_8g = 0;
				break;
			}
		}
		else if (local_8g == -1)
		{
			if (FUN_004c39c0(0) != 0)
			{
				PadReadOff();
				TutorialExit(0);
				Clear();
				Reset();
				dsInitTitle();
				ulGlobalMode = 0xb;
				TitleArgs.FMode = 0;
				local_8g = 0;
			}
			local_8g = 0;
			ulGlobalMode = 0xb;
			if (g_bUsePreMode != 0)
			{
				ulGlobalMode = g_preMode;
				g_bUsePreMode = 0;
			}
			TitleArgs.FMode = 1;
			TitleArgs.LoadingMode = 1;
		}
		else if (local_8g == -2)
		{
			if (g_bUsePreMode != 0)
			{
				ulGlobalMode = g_preMode;
				g_bUsePreMode = 0;
			}
			if (ulGlobalMode == 0x2c || ulGlobalMode == 0x14)
			{
				Clear();
				Reset();
				dsInitTitle();
				ulGlobalMode = 0xb;
				TitleArgs.FMode = 0;
			}
			local_8g = 0;
		}
		break;
	case 0x15:
		FUN_004c39c0("summary.rel", 0);
		local_8g = StaffRollInit(0);
		pause_flg = 0;
		ulGlobalMode++;
		dsInitInt(1, 1);
		njSetWaitVsyncCount(1);
	case 0x16:
		local_8g = StaffRollLoop(0);
		switch (local_8g)
		{
			break;
		case 1:
			InitSegaLogo();
			ulGlobalMode = 1;
			break;
		case -1:
			dsInitInt(1, 1);
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 1;
			break;
		case -2:
			dsInitInt(1, 1);
			Clear();
			Reset();
			dsInitTitle();
			ulGlobalMode = 0xb;
			TitleArgs.FMode = 0;
			local_8g = 0;
		}
		break;
	default:
		local_8g = 0;
	}
	if (DAT_05cc356c != 0 && AlertFlag != 0 && u8FirstSaveFlag == 0 && now_saving == 0)
	{
		pdVibMxStop(0);
		dsPause_all();
		if (ulGlobalMode == 0xa && GetMiClearStatus() != 0)
		{
			ReleaseMiClearStatus();
			MSG_Disp(0);
		}
		FUN_005b5aa0();
	}
	ColorOffset();
	AdvanceGlobalTime();
	if (local_8g == -2)
	{
		return 0;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x004adc90
void FUN_004adc90(void)
{
	EndPlaySound();
	Clear();
}

// FUNCTION: SADX 0x004adca0
void Clear()
{
	ReleaseTextureForEachGameMode();
	ReleaseAllPlayersTexture();
	njExitTexture();
}

// FUNCTION: SADX 0x004adcc0
void Reset()
{
	unsigned int local_8;
	voicevolresume();
	npSetZCompareMode(1);
	pdVibMxStop(0);
	YesNoDialog = 0;
	ssEditorStatus = 0;
	late_execCancel();
	BGM_RequestClear();
	Serif_RequestClear();
	dsStop_all();
	StopPCM(-1);
	wmastop(0);
	wmastop(1);
	Draw_Reset();
	MSG_Disp(0);
	InitMemory();
	InitTask();
	for (local_8 = 0; local_8 <= 9; local_8++)
	{
		ReleaseModule(local_8);
	}
	l_edit_Init();
	if (AlertMsgBuf != 0)
	{
		syFree(AlertMsgBuf);
		AlertMsgBuf = 0;
	}
	if (pMsgDVD != 0)
	{
		syFree(pMsgDVD);
		pMsgDVD = 0;
	}
	FUN_005b5aa0(-1);
	FUN_005b5aa0(0xff12);
	FUN_005b5aa0(fog_table);
	FUN_005b5aa0(fog_table);
	___njFogEnable();
	srand(0xdead0cab);
}

// FUNCTION: SADX 0x004addf0
void FUN_004addf0()
{
	ulFrame_s = 0;
	ulFrame = ulFrame_s;
	InitSystemTV();
	FUN_007d21b0(0);
	dsInitInt(1, 1);
	FUN_004ade40();
	Reset();
	input_reset();
}
