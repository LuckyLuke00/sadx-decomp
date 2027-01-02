#include <stdlib.h>
#include "decls.h"
#include "int.h"
static short GameLoop();
#include "advertise.h"
extern void (*RoundMasterList[43])(struct task *);
extern struct task *pRd_Master;
extern void (*ScrollMasterList[43])(struct task *);
extern char flgCompletedActionStage[8][43];
extern int DAT_05ccca0c;
void SetDefaultNumPlayer();
extern short ssPauseEnable;
extern struct GM_EVENT_TABLE starteventtable[1];
extern int GB_demoevent;
extern int GB_endflag;
extern void GM_WaitEventDemo(struct task *tp);
extern struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
extern void GM_WaitEventS(struct task *tp);
extern int EV_CheckExec(int no);
void FUN_004c87a0();
extern struct taskwk *playertwp[8];
void GenocideTask();
extern int GB_demomode;
extern long DemoPause;
extern long DemoFlag;
extern long DemoType;
extern unsigned long LastSwData;
extern struct sDemoChk *DemoChkPtr;
extern signed char debug_c_colli;
extern signed char palloop;
extern signed char scNumPlayer;
extern void TH_Wait();
extern long movie_num;
extern short ssPauseSelect;
extern struct GM_START_POSANG *pReturnPositionAngle;
extern void SetDefaultGravity();
extern void ResetNumPlayer();
extern short GetNumPlayer();
extern void njSetMaterialCallBackFunc(void (*)(void));
extern void ChangePowerMaterial();
extern long GM_CheckMode();
extern struct GM_EVENT_TABLE cleareventtable[1];
extern int fadeout_flg;
void GM_WaitEventE(struct task *tp);
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
void ADX_Close();
void EV_Load2(int no);
void EV_Exec2();
int EV_CheckExec(int no);
void ReleaseMissionObject();
void FUN_007d21b0(...);
extern unsigned char gu8MissionClearDisp;
void FUN_004c8770();
extern short ssEntranceNumber;
extern short DAT_05b9d748;
extern short ssNextActNumber;
extern short ssLastActNumber;
extern short DAT_05b9d730;
void FUN_004c9380();
extern unsigned short usPlayer;
void FUN_004f3f00();
extern int loop_count;
extern int vsync_syoriOchi;
extern short ssNumKilledPlayer;
extern short ssGameModeChange;
extern long ulGlobalMode;
extern short ssGameMode;
void FUN_004c76e0();

extern short ssStageNumber;
extern short ssActNumber;
extern char evMessageOn;
extern signed char debug_flag;

int dsVMSCheckGame();
extern short DAT_05b9d734;
extern short DAT_05b9d71c;
extern short DAT_05b9d738;
extern short DAT_05b9d76c;
extern int seqReturnedValue;
extern int DAT_025d7a98[];
extern int DAT_025d7aa8[];
extern int DAT_05b9d7cc;
extern int DAT_05b9d7c8;
extern struct MSGC DAT_05b9d780;
extern struct sp_task DAT_05b93718[512];
void FUN_00587810();
void FUN_0057cd20();
short FadeOut();
short GameOver(long sel);
long MsMovie(long mn);
unsigned short FUN_004c8570(void);
void FUN_004c85b0();
void FUN_004c85c0();
short FUN_004c85d0();
void FUN_004c93f0();
void FUN_004c9400();
void EndGameOver();
void InitGameOver();
void SeqSetSection(int sec);
long GameStageNameModeInit(long time);
long GameStageNameMode(void *Param);
void FUN_00573e40(void);
void SetNextStageNumber(unsigned char stg, unsigned char act);
short PauseLoop();
unsigned short FUN_004c83c0();
void FUN_004c8170();
short FUN_004c76d0();
void GoNextAdventure();
void InitializeStage();
void InitDisplayStart();
void AL_ExitChaoGarden();
void EndStage();
void InitFadeOut();
void MapDispOn();
void SeqRun();
void SeqSetPlayer(int no);
int dsPause_all();
int dsRelease_all();

// FUNCTION: SADX 0x004c4fa0
void PauseEnable()
{
	ssPauseEnable = 1;
}

// FUNCTION: SADX 0x004c4fb0
void PauseDisable()
{
	ssPauseEnable = 0;
}

// FUNCTION: SADX 0x004c4fc0
void StartTheFirstGame()
{
	int local_8;

	InitGCMemocaState();
	SetPlayerNumberForGame(0);
	InitTime();
	InitScore();
	SeqInit();
	evMessageOn = 0;
	InitGame();
	local_8 = dsVMSCheckGame();
	debug_flag = 0;
	srand(0xdead0cab);
}

// FUNCTION: SADX 0x004c5010
long GM_CheckStartEvent()
{
	struct GM_EVENT_TABLE *local_8g;
	struct task *local_10;
	struct task *local_cj;

	local_8g = starteventtable;
	if (GB_demomode != 0)
	{
		GB_endflag = 0;
		if (GB_demoevent >= 0)
		{
			local_cj = CreateElementalTask(0, 0, GM_WaitEventDemo);
			return 1;
		}
	}
	if (ulGlobalMode == 9)
	{
		return 0;
	}
	while (local_8g->stage != 0x2b)
	{
		if (local_8g->stage == ssStageNumber && local_8g->act == ssActNumber && local_8g->chara == usPlayer)
		{
			if (0 != EV_CheckExec(local_8g->evexe))
			{
				local_8g = local_8g + 1;
				continue;
			}
			local_10 = CreateElementalTask(2, 0, GM_WaitEventS);
			local_10->twp->wtimer = local_8g->evexe;
			local_10->dest = (void (__cdecl *)(struct task *))local_8g->exec;
			return 1;
		}
		local_8g = local_8g + 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004c5120
void GM_WaitEventS(struct task *tp)
{
	ADX_Close();
	EV_Load2(((struct taskwk *)tp->twp)->wtimer);
	EV_Exec2();
	tp->exec = GM_WaitEvent;
}

// FUNCTION: SADX 0x004c5150
void GM_WaitEvent(struct task *tp)
{
	if (EV_CheckCansel() == 0)
	{
		DestroyTask(tp);
		PadReadOn();
		if ((short)ssStageNumber != 0x13)
		{
			PauseEnable();
		}
		WakeTimer();
	}
}

// FUNCTION: SADX 0x004c5190
long GM_CheckClearEvent()
{
	struct GM_EVENT_TABLE *local_8;

	local_8 = cleareventtable;
	if (ulGlobalMode == 9)
	{
		return 0;
	}
	while (local_8->stage != 0x2b)
	{
		if (local_8->stage == ssStageNumber && local_8->act == ssActNumber && local_8->chara == usPlayer)
		{
			if (EV_CheckExec(local_8->evexe) != 0)
			{
				local_8 = local_8 + 1;
				continue;
			}
			ADX_Close();
			EV_Load2(local_8->evexe);
			EV_Exec2();
			CreateElementalTask(0, 0, GM_WaitEventE);
			fadeout_flg = 0xffffffff;
			return 1;
		}
		local_8 = local_8 + 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004c5260
void GM_WaitEventE(struct task *tp)
{
	tp->exec = GM_WaitEvent;
	tp->dest = GM_WaitEventEDestruct;
}

// FUNCTION: SADX 0x004c5280
void GM_WaitEventEDestruct(struct task *tp)
{
	SetChangeGameMode(1);
}

// FUNCTION: SADX 0x004c5290
long GM_CheckMode()
{
	long local_8;

	if ((short)ssStageNumber <= 0xe)
	{
		local_8 = 2;
	}
	else if ((short)ssStageNumber <= 0x19)
	{
		local_8 = 2;
	}
	else if ((short)ssStageNumber <= 0x22)
	{
		local_8 = 1;
	}
	else if ((short)ssStageNumber <= 0x26)
	{
		local_8 = 2;
	}
	else
	{
		local_8 = 1;
	}
	return local_8;
}

// FUNCTION: SADX 0x004c5300
long InitGame()
{
	ssGameMode = 0x15;
	ssGameModeChange = 0;
	movie_num = 0;
	SetDefaultGravity();
	ssPauseSelect = 0;
	pReturnPositionAngle = 0;
	if (SaveData[0].option & 2)
	{
		evMessageOn = 0;
	}
	else
	{
		evMessageOn = 1;
	}
	if (GetNumPlayer() < 4)
	{
		ResetNumPlayer();
	}
	pdVibMxStop(0);
	njSetMaterialCallBackFunc(ChangePowerMaterial);
	return GM_CheckMode();
}

// FUNCTION: SADX 0x004c5390
short Action()
{
	union NJS_COLOR col;
	short local_8gk;

	switch (ssGameMode)
	{
	case 0x15:
		if (now_saving != 0 && pause_flg == 1)
		{
			break;
		}
		PadReadOff();
		if (GB_demomode != 0)
		{
			ssGameMode = 0;
			break;
		}
		col.argb.a = 0;
		col.argb.r = 0;
		col.argb.g = 0;
		col.argb.b = 0;
		SetOffsetColor(&col);
		local_8gk = GameStageNameModeInit(1);
		if (local_8gk == -1)
		{
			ssGameMode = 0;
			break;
		}
		else
		{
			ssGameMode++;
			pause_flg = 1;
		}
		break;
	case 0x16:
		pause_flg = 0;
		loop_count = 0;
		local_8gk = GameStageNameMode(0);
		if (local_8gk == 1)
		{
			pause_flg = 0;
			if (now_saving != 0)
			{
				break;
			}
			InitializeStage();
			FUN_004c79a0();
			InitFadeIn();
			InitDisplayStart();
			ADXTaskInit();
			while (FadeIn() != 0)
			{
			}
			if (GM_CheckStartEvent() != 0)
			{
				ssGameMode = 4;
			}
			else
			{
				ssGameMode = 4;
			}
		}
		break;
	case 0:
		PadReadOff();
		pause_flg = 0;
		InitFadeIn();
		ssGameMode = 1;
	case 1:
		if (FadeIn() == 0)
		{
			InitializeStage();
			FUN_004c79a0();
			InitDisplayStart();
			ADXTaskInit();
			if (GM_CheckStartEvent() != 0)
			{
				ssGameMode = 4;
			}
			else
			{
				ssGameMode = 4;
			}
		}
		break;
	case 2:
		PadReadOff();
		InitFadeIn();
		ssGameMode = 3;
	case 3:
		if (FadeIn() == 0)
		{
			FUN_004c79a0();
			ssGameMode = 4;
		}
		ADXTaskInit();
		break;
	case 4:
		local_8gk = FadeIn();
		FUN_004c8190();
		if (local_8gk != 0)
		{
			ssGameMode = 0xf;
			if (EV_CheckCansel() == 0)
			{
				PadReadOn();
				if (ssStageNumber != 0x13)
				{
					WakeTimer();
				}
				if (DemoPause == 0)
				{
					PauseEnable();
				}
			}
		}
		break;
	case 0x19:
		if ((per[0]->on & 0xe) == 0)
		{
			ssGameMode = 0xf;
		}
		else
		{
			GetSwitchData();
			loop_count = 0;
			DisplayTask();
			DisplayScore();
			DisplayTimer();
			SpLoopOnlyDisplay();
			break;
		}
	case 0xf:
		if (FUN_004c76d0() == 0)
		{
			local_8gk = FUN_004c8190();
		}
		if (FUN_004c76d0() == 6)
		{
LAB_004c5633:
			FUN_004c76e0();
			if ((ssStageNumber <= 0xe || ssStageNumber == 0x23 || ssStageNumber == 0x26) && GB_demomode == 0)
			{
				SetNextStageNumberForReturn();
				ssGameMode = 9;
			}
			else
			{
				ssGameMode = 0xd;
			}
			InitFadeOut();
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 1)
		{
			FUN_004c76e0();
			if (ssStageNumber == 0x13)
			{
				pause_flg = 1;
				ssGameMode = 0xe;
				InitFadeOut();
				PadReadOff();
				SleepTimer();
				PauseDisable();
				if (pCurSequence != 0)
				{
					pCurSequence->sec = -1;
					SeqSetFlag(0x4e);
					if (GB_vmsdisable == 0)
					{
						SaveReady = 1;
					}
					else
					{
						CreateSaveData();
					}
				}
			}
			else
			{
				ssGameMode = 5;
				pdVibMxStop(0);
				if (fadeout_flg != 0)
				{
					FUN_004c66e0();
				}
				else
				{
					InitFadeOut();
					PadReadOff();
					SleepTimer();
					PauseDisable();
				}
			}
		}
		else if (FUN_004c76d0() == 2)
		{
			FUN_004c76e0();
			if (ssStageNumber == 0x23 && ulGlobalMode == 9)
			{
				ResetNumPlayer();
			}
			if (ulGlobalMode == 9 && ssStageNumber > 0xe && ssStageNumber <= 0x19)
			{
				ssGameMode = 6;
				pdVibMxStop(0);
				InitFadeOut();
			}
			else if (GetNumPlayer() <= 0)
			{
				if (ulGlobalMode == 9)
				{
					ssGameMode = 6;
					pdVibMxStop(0);
					InitFadeOut();
				}
				else
				{
					ssGameMode = 8;
					pdVibMxStop(0);
					InitGameOver();
				}
			}
			else
			{
				ssGameMode = 6;
				pdVibMxStop(0);
				InitFadeOut();
			}
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 3)
		{
			FUN_004c76e0();
			ssGameMode = 9;
			InitFadeOut();
			PadReadOff();
			SleepTimer();
			PauseDisable();
			g_pSOCRender->SetSkipPresent(1);
		}
		else if (FUN_004c76d0() == 4)
		{
			ssGameMode = 0xb;
			InitFadeOut();
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 5)
		{
			FUN_004c76e0();
			if (GetNumPlayer() <= 0)
			{
				ssGameMode = 8;
				pdVibMxStop(0);
				InitGameOver();
			}
			else
			{
				ssGameMode = 0xc;
				InitFadeOut();
			}
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if ((per[0]->press & 8) != 0 || GB_endflag != 0 || (DemoPause == 0 && (unsigned char)IsNeedForcePause() != 0))
		{
			if (DemoPause != 0)
			{
				if (GB_demoevent >= 0 && GB_endflag != 0)
				{
					ActionEnd();
					FUN_004c76e0();
					ssGameMode = 0x14;
				}
				else
				{
					SetChangeGameMode(6);
					if (GB_endflag == 0)
					{
						DemoPause = 0;
					}
					goto LAB_004c5633;
				}
			}
			else if (((perG[0].on & 8) != 0 || (unsigned char)IsNeedForcePause() != 0) && ssPauseEnable == 1 && EV_CheckCansel() == 0 && pause_flg == 0)
			{
				dsPlay_oneshot(3, 0, 0, 0);
				ssPauseSelect = 0;
				ssGameMode = 0x10;
				pdVibMxStop(0);
				dsPause_all();
			}
		}
		else if ((per[0]->press & 0x606) != 0 && (per[0]->on & 0x606) == 0x606)
		{
			score_display = ~score_display;
		}
		break;
	case 0x10:
		local_8gk = PauseLoop();
		dsPauseSndOnly();
		snd_pause = 0;
		if (local_8gk == 1)
		{
			local_8gk = 0;
			break;
		}
		else if (local_8gk == 2)
		{
			if (ssStageNumber == 0x23)
			{
				SetDefaultNumPlayer();
				if (GB_vmsdisable == 0)
				{
					SaveReady = 1;
				}
				else
				{
					CreateSaveData();
				}
			}
			if (ulGlobalMode == 9)
			{
				if (ssPauseSelect != 1)
				{
					ActionEnd();
					FUN_00587810();
					SetDefaultNumPlayer();
					if (GB_vmsdisable == 0)
					{
						SaveReady = 1;
					}
					else
					{
						CreateSaveData();
					}
					ssGameMode = 0x17;
				}
				else
				{
					if (ssStageNumber == 0x23)
					{
						ssGameMode = 0xb;
						InitFadeOut();
					}
					else if (ulGlobalMode != 9 && GetNumPlayer() <= 0)
					{
						ssGameMode = 8;
						pdVibMxStop(0);
						InitGameOver();
					}
					else
					{
						ssGameMode = 7;
						pdVibMxStop(0);
						InitFadeOut();
					}
					PadReadOff();
					SleepTimer();
					PauseDisable();
					g_pSOCRender->SetSkipPresent(1);
				}
			}
			else if (ssStageNumber <= 0xe || ssStageNumber == 0x23 || ssStageNumber == 0x26)
			{
				if (ssPauseSelect != 1)
				{
					dsRelease_all();
					ssGameMode = 0xf;
					SetNextStageNumberForReturn();
					ChangeStageWithFadeOut((unsigned char)DAT_05b9d748, (unsigned char)ssNextActNumber);
					ClearDownload();
					ResetNumRing();
				}
				else
				{
					if (ssStageNumber == 0x23)
					{
						ssGameMode = 0xb;
						InitFadeOut();
					}
					else if (ulGlobalMode != 9 && GetNumPlayer() <= 0)
					{
						ssGameMode = 8;
						pdVibMxStop(0);
						InitGameOver();
					}
					else
					{
						ssGameMode = 7;
						pdVibMxStop(0);
						InitFadeOut();
					}
					PadReadOff();
					SleepTimer();
					PauseDisable();
					g_pSOCRender->SetSkipPresent(1);
				}
			}
			else if (ssPauseSelect == 1)
			{
				if (ssStageNumber == 0x23)
				{
					ssGameMode = 0xb;
					InitFadeOut();
				}
				else if (ulGlobalMode != 9 && GetNumPlayer() <= 0)
				{
					ssGameMode = 8;
					pdVibMxStop(0);
					InitGameOver();
				}
				else
				{
					ssGameMode = 7;
					pdVibMxStop(0);
					InitFadeOut();
				}
				PadReadOff();
				SleepTimer();
				PauseDisable();
				g_pSOCRender->SetSkipPresent(1);
			}
			else
			{
				local_8gk = 0;
				dsRelease_all();
				ActionEnd();
				ssGameMode = 0x14;
			}
			break;
		}
		if (IsSOCAVAPress(0, 2) != 0)
		{
			dsRelease_all();
			dsPlay_oneshot(3, 0, 0, 0);
			ssGameMode = 0xf;
		}
		else if (IsSOCAVAPress(0, 8) != 0 || IsSOCAVAPress(0, 4) != 0)
		{
			IsndVolume(vol_save[0], 0);
			snd_pause = 0;
			dsPlay_oneshot(3, 0, 0, 0);
			if (ssPauseSelect == 0)
			{
				dsRelease_all();
				ssGameMode = 0xf;
			}
			else if (ssPauseSelect == 1)
			{
				GameQuitYesNo(1, 3);
			}
			else if (ssPauseSelect == 2)
			{
				padconfig(1);
			}
			else if (ssPauseSelect == 7)
			{
				padconfig(5);
			}
			else if (ssPauseSelect == 5)
			{
				cameramodechange(1);
			}
			else if (ulGlobalMode == 9)
			{
				GameQuitYesNo(1, 2);
			}
			else if (ssStageNumber <= 0xe || ssStageNumber == 0x23 || ssStageNumber == 0x26)
			{
				GameQuitYesNo(1, 1);
			}
			else
			{
				GameQuitYesNo(1, 0);
			}
			if (DemoPause == 0)
			{
				DemoFlag = 0;
			}
			else
			{
				AddNumPlayer(1);
				SetChangeGameMode(2);
			}
		}
		break;
	case 5:
		local_8gk = FadeOut();
		FUN_004c8190();
		if (local_8gk != 0)
		{
			ActionEnd();
			FUN_004c76e0();
			SeqSetClearActionFlag(ssStageNumber);
			if (ssActNumber >= 1 && ssStageNumber == 0x23)
			{
				ssGameMode = 0x14;
			}
			else if (ulGlobalMode == 9)
			{
				if (SetNextTrialStage() != 0)
				{
					ssGameMode = 0x11;
				}
				else
				{
					ssGameMode = 0x17;
				}
			}
			else
			{
				FUN_004c9c90();
				ssGameMode = 0x11;
			}
			if (GB_vmsdisable == 0)
			{
				SaveReady = 1;
			}
			else
			{
				CreateSaveData();
			}
		}
		break;
	case 6:
		local_8gk = FadeOut();
		if (local_8gk != 0)
		{
			ActionEnd();
			FUN_004c76e0();
			if (ulGlobalMode == 9 && ssStageNumber > 0xe && ssStageNumber <= 0x19)
			{
				ssGameMode = 2;
			}
			else if (ulGlobalMode == 9)
			{
				if (GetNumPlayer() == 0)
				{
					ssGameMode = 0x17;
				}
				else
				{
					AddNumPlayer(-1);
					ssGameMode = 2;
				}
			}
			else
			{
				AddNumPlayer(-1);
				ssGameMode = 2;
			}
			ssNumKilledPlayer++;
			ResetNumRing();
		}
		else
		{
			FUN_004c8190();
		}
		break;
	case 7:
		local_8gk = FadeOut();
		local_8gk |= FadeOut();
		if (local_8gk != 0)
		{
			ActionEnd();
			FUN_004c76e0();
			if (ulGlobalMode == 9 && ssStageNumber > 0xe && ssStageNumber <= 0x19)
			{
				ssGameMode = 2;
			}
			else if (ulGlobalMode == 9)
			{
				if (GetNumPlayer() == 0)
				{
					ssGameMode = 0x17;
				}
				else
				{
					AddNumPlayer(-1);
					ssGameMode = 2;
				}
			}
			else
			{
				AddNumPlayer(-1);
				ssGameMode = 2;
			}
			ssNumKilledPlayer++;
			ResetNumRing();
		}
		else
		{
			FUN_004c8570();
		}
		break;
	case 0xc:
		local_8gk = FadeOut();
		if (local_8gk != 0)
		{
			ActionEnd();
			FUN_004c76e0();
			AddNumPlayer(-1);
			if (ulGlobalMode == 9)
			{
				ssGameMode = 0x17;
			}
			else
			{
				ssGameMode = 4;
			}
			ssNumKilledPlayer++;
			GenocideTask();
			InitContinueData();
			SetDefaultGravity();
			InitTimer();
			SleepTimer();
			if (usPlayer == 3)
			{
				Knuckles_KakeraGameInit();
			}
			else if (usPlayer == 7)
			{
				BigStageInit();
			}
			InitMemory();
			InitTask();
			CreateElementalTask(2, 8, SetObject);
			SetScrollTask();
			SetRoundMaster();
			ResetNumRing();
			FUN_004c79a0();
			InitFadeIn();
			while (FadeIn() != 0)
			{
			}
		}
		else
		{
			FUN_004c8190();
		}
		break;
	case 8:
		local_8gk = GameOver(DAT_05b9d76c);
		FUN_004c8190();
		if (local_8gk != 0)
		{
			ActionEnd();
			FUN_004c76e0();
			ssGameMode = 0x12;
			ResetNumRing();
		}
		break;
	case 0xb:
		local_8gk = FadeOut();
		if (local_8gk != 0)
		{
			ActionEnd();
			FUN_004c76e0();
			if (ssStageNumber != 0x23)
			{
				AddNumPlayer(-1);
				ssNumKilledPlayer++;
			}
			ResetNumRing();
			if (ssStageNumber == 9)
			{
				KinkaiNum = 0;
			}
			ssGameMode = 2;
		}
		else
		{
			FUN_004c8570();
		}
		break;
	case 9:
		local_8gk = FadeOut();
		if (local_8gk != 0)
		{
			GoNextAction();
		}
		else
		{
			FUN_004c8190();
		}
		break;
	case 0xa:
		if (FadeIn() == 0)
		{
			ssGameMode = 4;
		}
		break;
	case 0xd:
		local_8gk = FadeOut();
		FUN_004c8190();
		if (local_8gk != 0)
		{
			ActionEnd();
			late_execCancel();
			FUN_004c76e0();
			if (GB_demomode != 0)
			{
				ssGameMode = 0x14;
			}
			else
			{
				ssGameMode = 0x12;
			}
		}
		break;
	case 0xe:
		ActionEnd();
		FUN_004c76e0();
		EndStage();
		ssGameMode = 0x15;
		return 0xa;
		break;
	case 0x11:
		FUN_00587810();
		EndStage();
		FUN_004c9400();
		ssGameMode = 0x18;
		break;
	case 0x18:
		if (now_saving != 0 && pause_flg == 1)
		{
			break;
		}
		if (movie_num != 0)
		{
			if (MsMovie(movie_num) < 0)
			{
				ssGameMode = 0x15;
				FUN_004c76e0();
				return -2;
			}
			ssGameMode = 0;
		}
		else if (DAT_05b9d730 == 0x22)
		{
			ssGameMode = 0;
		}
		else if (ssStageNumber == 0x21 && ssActNumber == 3)
		{
			ssGameMode = 0;
		}
		else if (DAT_05b9d730 > 0xe && DAT_05b9d730 <= 0x19)
		{
			ssGameMode = 0;
		}
		else
		{
			ssGameMode = 0x15;
		}
		return GM_CheckMode();
	case 0x12:
		EndStage();
		InitScore();
		ssGameMode = 0x13;
		DAT_05b9d76c = 0;
		DAT_05b9d738 = 0x4b0;
		FUN_004c85b0();
		ADXTaskInit();
		Jingle_Play(0x1a);
	case 0x13:
		if ((SWDATAE[0] & advance_button) != 0)
		{
			FUN_004c85c0();
			EndGameOver();
			if (DAT_05b9d76c == 0)
			{
				*(signed char *)((char *)SaveData + 0x259) = (signed char)usPlayer;
				ResetNumPlayer();
				ssStageNumber = DAT_05b9d71c;
				ssActNumber = DAT_05b9d734;
				ssGameMode = 0x15;
				return 0;
			}
			else
			{
				ssGameMode = 0x15;
				return -1;
			}
		}
		if ((SWDATAE[0] & 0x300c0) != 0)
		{
			DAT_05b9d76c ^= 1;
		}
		GameOver(DAT_05b9d76c);
		FUN_004c85d0();
		break;
	case 0x14:
		EndStage();
		ssGameMode = 0x15;
		DAT_05b9d76c = 0;
		return -1;
	case 0x17:
		FUN_00587810();
		EndStage();
		ssGameMode = 0x15;
		return -1;
	default:
		ssGameMode = 0x11;
	}
	if (FUN_004c39c0(0) != 0)
	{
		switch (ssGameMode)
		{
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 9:
		case 0xd:
		case 0xf:
		case 0x10:
		case 0x19:
			ActionEnd();
		case 0x11:
		case 0x12:
		case 0x14:
			FUN_00587810();
			EndStage();
			break;
		case 8:
			ActionEnd();
			EndStage();
			break;
		case 0x13:
			EndGameOver();
		}
		ssGameMode = 0x15;
		late_execCancel();
		FUN_004c76e0();
		FUN_0057cd20();
		cameramodechange(2);
		padconfig(2);
		dsStop_all();
		dsPause_all();
		return -2;
	}
	return 0;
}

// FUNCTION: SADX 0x004c66b0
bool IsNeedForcePause()
{
	if (ucInputStatus != 0 && ucInputStatusForEachPlayer[0] != 0)
	{
		return false;
	}
	else
	{
		return false;
	}
}

// FUNCTION: SADX 0x004c66e0
void FUN_004c66e0()
{
	ActionEnd();
	FUN_004c76e0();
	SeqSetClearActionFlag(ssStageNumber);
	if (ulGlobalMode == 9)
	{
		SetNextTrialStage();
	}
	else
	{
		FUN_004c9c90();
	}
	ssGameMode = 0x11;
}

// FUNCTION: SADX 0x004c6720
void GoNextAction()
{
	short local_8;

	ADX_Close();
	if ((short)DAT_05b9d748 == ssStageNumber)
	{
		ssGameMode = 4;
		local_8 = (short)ssNextActNumber - ssActNumber;
		LandChangeStage(local_8);
		AddSetStage(local_8);
		AddCameraStage(local_8);
		AdvanceActLocal(local_8);
		SetPlayerInitialPosition(playertwp[0]);
		SetInputP(0, 0x18);
		FUN_004c76e0();
		InitFadeIn();
		while (FadeIn())
		{}
	}
	else
	{
		ActionEnd();
		FUN_004c76e0();
		ssGameMode = 0x11;
	}
}

// FUNCTION: SADX 0x004c67f0
short Adventure()
{
	int local_18;
	unsigned short local_14;
	union NJS_COLOR local_10;
	union NJS_COLOR local_ci;
	short local_8g;

	if (!FUN_0040ae00())
	{
		if (FUN_00405f00()->GetActiveIndex() != -1)
		{
			StartTheFirstGame();
			FUN_00573e40();
			SetNextStageNumber(1, 0);
			FUN_004c9400();
			return 2;
		}
	}
	switch (ssGameMode)
	{
	case 0x15:
		if (ssStageNumber == 0x22 || (usPlayer == 3 && EV_CheckExec(0x80) == 0))
		{
			ssGameMode = 0;
			break;
		}
		else if (ssStageNumber == 0x21 && ssActNumber == 3)
		{
			ssGameMode = 0;
			break;
		}
		else if (GB_demomode != 0)
		{
			ssGameMode = 0;
			gu8flgPlayingMetalSonic = 0;
			break;
		}
		local_ci.argb.a = 0;
		local_ci.argb.r = 0;
		local_ci.argb.g = 0;
		local_ci.argb.b = 0;
		SetOffsetColor(&local_ci);
		local_8g = GameStageNameModeInit(1);
		if (local_8g == -1)
		{
			ssGameMode = 0;
			break;
		}
		else
		{
			ssGameMode++;
			pause_flg = 1;
		}
		break;
	case 0x16:
		pause_flg = 0;
		loop_count = 0;
		local_8g = GameStageNameMode(0);
		if (local_8g == 1)
		{
			pause_flg = 0;
			InitializeStage();
			FUN_004c8170();
			InitFadeIn();
			InitDisplayStart();
			ADXTaskInit();
			while (FadeIn())
			{
			}
			if (GM_CheckStartEvent())
			{
				ssGameMode = 4;
			}
			else
			{
				ssGameMode = 4;
			}
		}
		break;
	case 0:
		pause_flg = 0;
		InitFadeIn();
		ssGameMode = 1;
	case 1:
		if (now_saving == 0 && FadeIn() == 0)
		{
			InitializeStage();
			FUN_004c8170();
			while (FadeIn() != 0)
			{
			}
			GM_CheckStartEvent();
			ssGameMode = 4;
		}
		break;
	case 2:
		InitFadeIn();
		ssGameMode = 3;
	case 3:
		if (FadeIn() == 0)
		{
			FUN_004c8170();
			ssGameMode = 4;
		}
		ADXTaskInit();
		break;
	case 4:
		local_8g = FadeIn();
		SeqCtrl();
		FUN_004c83c0();
		if (local_8g != 0)
		{
			ssGameMode = 0xf;
			if (EV_CheckCansel() == 0)
			{
				PadReadOn();
			}
			WakeTimer();
			PauseEnable();
		}
		break;
	case 0x19:
		if ((per[0]->on & 0xe) == 0)
		{
			ssGameMode = 0xf;
		}
		else
		{
			GetSwitchData();
			loop_count = 0;
			DisplayTask();
			DisplayScore();
			DisplayTimer();
			SpLoopOnlyDisplay();
			break;
		}
	case 0xf:
		SeqCtrl();
		if (seqReturnedValue != 0)
		{
			SetChangeGameMode(1);
		}
		if (FUN_004c76d0() == 0)
		{
			local_8g = FUN_004c83c0();
		}
		if (FUN_004c76d0() == 6)
		{
		LAB_004c6b14:
			FUN_004c76e0();
			ssGameMode = 0xd;
			InitFadeOut();
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 1)
		{
			FUN_004c76e0();
			if (seqReturnedValue == 0)
			{
				if (fadeout_flg != 0)
				{
					ssGameMode = 0x11;
					FUN_004c87a0();
				}
				else
				{
					ssGameMode = 5;
					pdVibMxStop(0);
					InitFadeOut();
				}
			}
			else
			{
				pause_flg = 1;
				ssGameMode = 0xe;
			}
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 2)
		{
			FUN_004c76e0();
			if (GetNumPlayer() > 0)
			{
				InitFadeOut();
				ssGameMode = 6;
				pdVibMxStop(0);
			}
			else
			{
				InitGameOver();
				ssGameMode = 8;
				pdVibMxStop(0);
			}
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 3)
		{
			FUN_004c76e0();
			ssGameMode = 9;
			if (fadeout_flg != 0)
			{
				GoNextAdventure();
			}
			else
			{
				InitFadeOut();
			}
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 4)
		{
			FUN_004c76e0();
			ssGameMode = 0xb;
			InitFadeOut();
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if ((per[0]->press & 8) != 0 || GB_endflag != 0 || (DemoPause == 0 && IsNeedForcePause()))
		{
			if (DemoPause != 0)
			{
				if (GB_demoevent >= 0 && GB_endflag != 0)
				{
					FUN_004c87a0();
					FUN_004c76e0();
					ssGameMode = 0x14;
				}
				else
				{
					SetChangeGameMode(6);
					if (GB_endflag == 0)
					{
						DemoPause = 0;
					}
					goto LAB_004c6b14;
				}
			}
			else if ((perG[0].on & 8) != 0 || IsNeedForcePause())
			{
				if (ssPauseEnable == 1 && EV_CheckCansel() == 0 && pause_flg == 0)
				{
					dsPlay_oneshot(3, 0, 0, 0);
					ssPauseSelect = 0;
					ssGameMode = 0x10;
					pdVibMxStop(0);
					dsPause_all();
				}
			}
		}
		else if ((per[0]->press & 0x606) != 0 && (per[0]->on & 0x606) == 0x606)
		{
			score_display = ~score_display;
		}
		break;
	case 0x10:
		if (now_saving != 0)
		{
			break;
		}
		local_8g = PauseLoop();
		snd_pause = 0;
		if (local_8g == 1)
		{
			local_8g = 0;
			break;
		}
		else if (local_8g == 2)
		{
			if (ssStageNumber >= 0x27 && ssStageNumber <= 0x2a)
			{
				local_8g = 0;
				FUN_00587810();
				AL_ExitChaoGarden();
				ssGameMode = 0xf;
			}
			else
			{
				local_8g = 0;
				FUN_004c87a0();
				FUN_00587810();
				ssGameMode = 0x14;
			}
			break;
		}
		else if (local_8g == 3)
		{
			dsRelease_all();
			ssGameMode = 0xf;
			local_8g = 0;
			break;
		}
		if (IsSOCAVAPress(0, 2))
		{
			dsRelease_all();
			dsPlay_oneshot(3, 0, 0, 0);
			ssGameMode = 0xf;
		}
		else if (IsSOCAVAPress(0, 8) || IsSOCAVAPress(0, 4))
		{
			IsndVolume(vol_save[0], 0);
			IsndVolume(vol_save[1], 1);
			snd_pause = 0;
			dsPlay_oneshot(3, 0, 0, 0);
			if (ssPauseSelect == 0)
			{
				dsRelease_all();
				ssGameMode = 0xf;
			}
			else if (ssPauseSelect == 1)
			{
				dsRelease_all();
				ssGameMode = 0xf;
				FUN_004c93f0();
			}
			else if (ssPauseSelect == 2)
			{
				padconfig(1);
			}
			else if (ssPauseSelect == 7)
			{
				padconfig(5);
			}
			else if (ssPauseSelect == 5)
			{
				cameramodechange(1);
			}
			else if (ssPauseSelect == 4)
			{
				MapDispOn();
			}
			else if (ssStageNumber >= 0x27 && ssStageNumber <= 0x2a)
			{
				GameQuitYesNo(1, 0);
			}
			else
			{
				GameQuitYesNo(1, 0);
			}
			if (DemoPause == 0)
			{
				DemoFlag = 0;
			}
			else
			{
				AddNumPlayer(1);
				SetChangeGameMode(2);
			}
		}
		break;
	case 5:
		if (now_saving != 0)
		{
			break;
		}
		local_8g = FadeOut();
		SeqCtrl();
		FUN_004c83c0();
		if (local_8g != 0)
		{
			FUN_004c87a0();
			FUN_004c76e0();
			ssGameMode = 0x11;
		}
		break;
	case 6:
		local_8g = FadeOut();
		if (local_8g != 0)
		{
			FUN_004c87a0();
			FUN_004c76e0();
			AddNumPlayer(-1);
			ssGameMode = 2;
			ResetNumRing();
		}
		else
		{
			FUN_004c83c0();
		}
		break;
	case 8:
		local_8g = GameOver(DAT_05b9d76c);
		FUN_004c83c0();
		if (local_8g != 0)
		{
			FUN_004c87a0();
			FUN_004c76e0();
			ssGameMode = 0x12;
			ResetNumRing();
		}
		break;
	case 9:
		local_8g = FadeOut();
		SeqCtrl();
		if (local_8g != 0)
		{
			GoNextAdventure();
		}
		else
		{
			FUN_004c83c0();
		}
		break;
	case 0xd:
		local_8g = FadeOut();
		FUN_004c83c0();
		if (local_8g != 0)
		{
			FUN_004c87a0();
			FUN_004c76e0();
			ssGameMode = 0x14;
		}
		break;
	case 0xe:
		FUN_004c87a0();
		FUN_004c76e0();
		EndStage();
		ssGameMode = 0x15;
		local_10.color = 0;
		SetOffsetColor(&local_10);
		return 10;
		break;
	case 0xb:
		local_8g = FadeOut();
		if (local_8g != 0)
		{
			FUN_004c87a0();
			FUN_004c76e0();
			local_14 = DAT_05b9d734 - ssActNumber;
			ssGameMode = 2;
			AddSetStage(local_14);
			AdvanceActLocal(local_14);
		}
		else
		{
			FUN_004c8570();
		}
		break;
	case 0x11:
		FUN_00587810();
		EndStage();
		FUN_004c9400();
		if (movie_num != 0)
		{
			if (MsMovie(movie_num) < 0)
			{
				ssGameMode = 0x15;
				FUN_004c76e0();
				return -2;
			}
			ssGameMode = 0;
		}
		else if (DAT_05b9d730 == 0x22)
		{
			ssGameMode = 0;
		}
		else if (ssStageNumber == 0x21 && ssActNumber == 3)
		{
			ssGameMode = 0;
		}
		else
		{
			ssGameMode = 0x15;
		}
		return GM_CheckMode();
	case 0x12:
		EndStage();
		ssGameMode = 0x13;
		DAT_05b9d76c = 0;
		DAT_05b9d738 = 0x4b0;
		FUN_004c85b0();
		ADXTaskInit();
		Jingle_Play(0x1a);
	case 0x13:
		if (SWDATAE[0] & advance_button)
		{
			FUN_004c85c0();
			EndGameOver();
			if (DAT_05b9d76c == 0)
			{
				InitScore();
				SeqInit();
				SaveData[0].lastPlayer = usPlayer;
				local_18 = dsVMSCheckGame();
				if (local_18 & 1)
				{
					dsVMSLoadGame();
				}
				SaveData[0].lastPlayer = usPlayer;
				ExtractLoadData();
				if (GetNumPlayer() < 4)
				{
					ResetNumPlayer();
				}
				SeqRun();
				SeqSetPlayer(usPlayer);
				SeqSetSection(pCurSequence->sec);
				if (flgPlayingSuperSonic == 0)
				{
					ssStageNumber = DAT_05b9d71c;
					ssActNumber = DAT_05b9d734;
					SeqInitStage();
				}
				ssGameMode = 0x15;
				return 0;
			}
			else
			{
				ssGameMode = 0x15;
				return -1;
			}
		}
		if (SWDATAE[0] & 0x300c0)
		{
			DAT_05b9d76c = DAT_05b9d76c ^ 1;
		}
		GameOver(DAT_05b9d76c);
		FUN_004c85d0();
		break;
	case 0x14:
		EndStage();
		ssGameMode = 0x15;
		DAT_05b9d76c = 0;
		return -1;
	default:
		ssGameMode = 0x11;
		break;
	}
	if (FUN_004c39c0(0) != 0)
	{
		switch (ssGameMode)
		{
		case 0xb:
			if ((((ssStageNumber << 8) | ssActNumber) & 0xff00) == 0x2700 || (((ssStageNumber << 8) | ssActNumber) & 0xff00) == 0x2800 || (((ssStageNumber << 8) | ssActNumber) & 0xff00) == 0x2900)
			{
				FUN_004c87a0();
				EndStage();
			}
			break;
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 9:
		case 0xd:
		case 0xf:
		case 0x10:
		case 0x19:
			FUN_004c87a0();
		case 0x11:
		case 0x12:
		case 0x14:
			FUN_00587810();
			EndStage();
			break;
		case 8:
			FUN_004c87a0();
			EndStage();
			break;
		case 0x13:
			EndGameOver();
			break;
		}
		ssGameMode = 0x15;
		FUN_004c76e0();
		FUN_0057cd20();
		cameramodechange(2);
		padconfig(2);
		dsStop_all();
		dsPause_all();
		return -2;
	}
	return 0;
}

// FUNCTION: SADX 0x004c75c0
void GoNextAdventure()
{
	short local_8;

	if (DAT_05b9d748 == ssStageNumber)
	{
		ssGameMode = 4;
		local_8 = (short)ssNextActNumber - ssActNumber;
		LandChangeStage(local_8);
		AddSetStage(local_8);
		AddCameraStage(local_8);
		DAT_05b9d730 = ssStageNumber;
		ssLastActNumber = ssActNumber;
		AdvanceActLocal(local_8);
		SetPlayerInitialPosition(playertwp[0]);
		SetInputP(0, 0x18);
		FUN_004c76e0();
		InitFadeIn();
		while (FadeIn())
		{}
	}
	else
	{
		FUN_004c87a0();
		FUN_004c76e0();
		ssGameMode = 0x11;
	}
}

// FUNCTION: SADX 0x004c76a0
void SetChangeGameMode(short mode)
{
	if (mode == 1 && GM_CheckClearEvent() != 0)
		return;
	ssGameModeChange = mode;
}

// FUNCTION: SADX 0x004c76d0
short FUN_004c76d0()
{
	return ssGameModeChange;
}

// FUNCTION: SADX 0x004c76e0
void FUN_004c76e0()
{
	ssGameModeChange = 0;
}

// FUNCTION: SADX 0x004c76f0
void InitializeStage()
{
	short local_cg;
	unsigned short local_8g;

	gbLoadTexByThread = 1;
	DAT_05b9d71c = ssStageNumber;
	DAT_05b9d734 = ssActNumber;
	FUN_005b5aa0();
	CHAOS_SetChaosNo(0);
	___OutputDebugString("=== eventModule?? [?????????] ===\n");
	ReleaseModule(4);
	ReleaseModule(0);
	ReleaseModule(5);
	ReleaseModule(7);
	ReleaseModule(6);
	ReleaseModule(8);
	if (ulGlobalMode != 0xa)
	{
		ReleaseModule(9);
	}
	if (mesdatareserve != 0)
	{
		syFree(mesdatareserve);
		mesdatareserve = 0;
	}
	local_8g = ssStageNumber << 8 | ssActNumber;
	local_cg = local_8g & 0xff;
	local_8g = (local_8g & 0xff00) >> 8;
	switch (local_8g)
	{
	case 0x24:
	case 0x25:
		ReleaseTextureForEachGameMode();
		ReleaseAllPlayersTexture();
		___njReleaseTextureAll();
		dsLoadStageSound();
		LoadSubPrg_TEST();
		LoadPlayerMotionData(GetPlayerNumber());
		LoadPlayersTexture(GetPlayerNumber());
		LoadTextureForEachGameMode(2);
		break;
	default:
		ReleaseTextureForEachGameMode();
		ReleaseAllPlayersTexture();
		___njReleaseTextureAll();
		dsLoadStageSound();
		LoadSubPrg_TEST();
		LoadPlayerMotionData(GetPlayerNumber());
		LoadPlayersTexture(GetPlayerNumber());
		if (gu8flgPlayingMetalSonic != 0)
		{
			LoadPlayersTexture(8);
		}
		LoadTextureForEachGameMode(0);
	}
	LoadTexture();
	LoadPvmT(ssStageNumber << 8 | ssActNumber);
	LandLoad(ssStageNumber, ssActNumber);
	FUN_004c7950();
	ssPauseEnable = 0;
	InitTimer();
	SleepTimer();
	if (ulGlobalMode == 9)
	{
		ResetNumPlayer();
	}
	if (usPlayer == 3)
	{
		Knuckles_KakeraGameInit();
	}
	else if (usPlayer == 7)
	{
		BigStageInit();
	}
	InitMemory();
	InitTask();
	CreateElementalTask(2, 8, SetObject);
	pdVibMxStop(0);
	g_pSOCRender->SetDrawLoadingCount(6);
	gbLoadTexByThread = 0;
}

// FUNCTION: SADX 0x004c7950
void FUN_004c7950()
{
	ssNumKilledPlayer = 0;
	InitContinueData();
	SetDefaultGravity();
	if ((short)ssStageNumber == 0x23)
	{
		ResetNumRing();
	}
	if ((short)ssStageNumber == 9)
	{
		if (GetPlayerCharacterName(0) == 0)
		{
			ResetNumRing();
		}
	}
}

// FUNCTION: SADX 0x004c79a0
void FUN_004c79a0()
{
	GameInit();
}

// FUNCTION: SADX 0x004c79b0
void GameInit()
{
	int local_c0;

	if (NewExitTipTex == 0)
	{
		SOCFileStream fileStream;

		switch (DAT_05b42a90)
		{
		case 5:
			if (fileStream.ReadFile("system\\tips_exit\\tips_it.dds"))
			{
				NewExitTipTex = new Magic::RenderCore::Texture();
				NewExitTipTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		case 4:
			if (fileStream.ReadFile("system\\tips_exit\\tips_de.dds"))
			{
				NewExitTipTex = new Magic::RenderCore::Texture();
				NewExitTipTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		case 3:
			if (fileStream.ReadFile("system\\tips_exit\\tips_es.dds"))
			{
				NewExitTipTex = new Magic::RenderCore::Texture();
				NewExitTipTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		case 2:
			if (fileStream.ReadFile("system\\tips_exit\\tips_fr.dds"))
			{
				NewExitTipTex = new Magic::RenderCore::Texture();
				NewExitTipTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		case 0:
			if (fileStream.ReadFile("system\\tips_exit\\tips_jp.dds"))
			{
				NewExitTipTex = new Magic::RenderCore::Texture();
				NewExitTipTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		default:
			if (fileStream.ReadFile("system\\tips_exit\\tips_en.dds"))
			{
				NewExitTipTex = new Magic::RenderCore::Texture();
				NewExitTipTex->Load(fileStream.GetBuffer(), 1, fileStream.GetSize(), 0, 1, 0);
			}
			break;
		}
	}
	local_c0 = ssStageNumber << 8 | ssActNumber;
	dsInitInt(1, 1);
	InitGameWorks();
	TH_Init();
	SetCameraTask();
	CreateElementalTask(2, 0, Light);
	switch (local_c0)
	{
	case 0x500:
	case 0xc00:
		SetScrollTask();
		SetRoundMaster();
		CreateElementalTask(2, 1, SetLandform);
		break;
	default:
		SetRoundMaster();
		CreateElementalTask(2, 1, SetLandform);
		SetScrollTask();
		break;
	}
	SetPlayer();
	CreateElementalTask(2, 1, FUN_004efd80);
	InitObjects();
	ExtraDisplayInit();
	InputHookInit();
	CL_ColPolListInit();
	InitPathWork();
	FUN_004d0500();
	SpInitialize(DAT_05b93718, 0x200);
	SetParticle();
	InitDownload();
	fadeout_flg = 0;
	if (GB_demomode != 0)
	{
		struct task *local_cc;

		if (FUN_0040ae00())
		{
			texLoadTexturePvmFile("PRESSSTART", &texlist_pressstart);
		}
		else if (DAT_05b42a90 == 0)
		{
			texLoadTexturePvmFile("PRESSSTART_DC_J", &texlist_pressstart);
		}
		else
		{
			texLoadTexturePvmFile("PRESSSTART_DC", &texlist_pressstart);
		}
		local_cc = CreateElementalTask(2, 1, DisplayPress);
		local_cc->dest = EndDisplayPress;
	}
}

// FUNCTION: SADX 0x004c80c0
void InitGameWorks()
{
	if (GB_demomode == 1)
	{
		srand(0xdead0cab);
	}
	ssPauseEnable = 0;
	debug_c_colli = 0xff;
	if (DemoPause == 0)
	{
		DemoFlag = 0;
	}
	else
	{
		DemoFlag = 1;
		srand(0);
		if (DemoPause == 1)
		{
			DemoType = 0;
		}
		else
		{
			DemoType = 1;
		}
	}
	LastSwData = 0;
	DemoChkPtr = (struct sDemoChk *)0xcbc0000;
	PadReadOnP(3);
	InitRing();
	InitActionScore();
	palloop = 0;
}

// FUNCTION: SADX 0x004c8170
void FUN_004c8170()
{
	SeqInitStage();
	GameInit();
	ADXTaskInit();
}

// FUNCTION: SADX 0x004c8190
short FUN_004c8190(void)
{
	short local_cg;
	int local_8g;
	local_cg = 0;
	local_8g = vsync_syoriOchi;
	GameLoop_with_SyoriOchiTaisaku();
	DisplayScore();
	DisplayTimer();
	return local_cg;
}

// FUNCTION: SADX 0x004c81c0
void GameLoop_with_SyoriOchiTaisaku()
{
	unsigned long local_18;
	int local_14;
	unsigned long local_10;
	unsigned long local_ci;
	unsigned long local_8g;

	local_ci = per[0]->press;
	local_18 = per[1]->press;
	local_8g = per[2]->press;
	local_10 = per[3]->press;
	SaveKeyCheckData(0);
	FlagHiresoWaku = 0;
	if (vsync_syoriOchiTaisakuFlgRq != 0)
	{
		vsync_syoriOchiTaisakuFlg = 1;
	}
	if (vsync_syoriOchiTaisakuFlg != 0)
	{
		calcvsyncsyoriochi();
		local_14 = 0;
		while (--loop_count >= 0)
		{
			if (local_14 != 0)
			{
				input_padUpdate();
				local_ci |= per[0]->press;
				local_18 |= per[1]->press;
				local_8g |= per[2]->press;
				local_10 |= per[3]->press;
				SaveKeyCheckData(1);
			}
			GameLoop();
			local_14++;
		}
	}
	else
	{
		gu32loop_count = 1;
		GameLoop();
	}
	loop_count = 0;
	if (loop_const == 2)
	{
		dsInitInt(1, 1);
	}
	per[0]->press |= local_ci;
	per[1]->press |= local_18;
	per[2]->press |= local_8g;
	per[3]->press |= local_10;
	SaveKeyCheckData(2);
}

// FUNCTION: SADX 0x004c8330
static short GameLoop()
{
	short local_8;

	local_8 = 0;
	GetSwitchData();
	TH_Wait();
	if (ulGlobalMode == 0xa)
	{
		MissionMain();
	}
	LoopTask();
	CCL_Analyze();
	SpLoop();
	CL_ColPolListUpRangeIn();
	if (EV_CheckCansel() == 0)
	{
		if (GM_CheckMode() != 1)
		{
			AdvanceTime();
		}
		score_display = 0;
	}
	else
	{
		score_display = 0xff;
	}
	if (ulGlobalMode == 9)
	{
		if ((short)ssStageNumber <= 0x19)
		{
			if ((short)ssStageNumber > 0xe)
			{
				score_d_display = 0xff;
			}
		}
	}
	return local_8;
}

// FUNCTION: SADX 0x004c83c0
unsigned short FUN_004c83c0()
{
	unsigned short local_8;
	local_8 = 0;
	GameLoop_with_SyoriOchiTaisaku();
	DisplayScore();
	return local_8;
}

// FUNCTION: SADX 0x004c83e0
short PauseLoop()
{
	int local_8g;
	int local_cj;
	int local_10;
	local_8g = per[0]->press;
	local_10 = per[1]->press;
	GetSwitchData();
	pdVibMxStop(0);
	if (padconfig(0) != 0)
	{
		return 1;
	}
	if (cameramodechange(0) != 0)
	{
		return 1;
	}
	local_cj = GameQuitYesNo(0, 0);
	if (local_cj != 0)
	{
		return (short)local_cj;
	}
	local_cj = DisplayMap();
	if (local_cj != 0)
	{
		DisplayTask();
		if (local_cj == 2)
		{
			local_cj = 3;
		}
		return (short)local_cj;
	}
	if (ulGlobalMode == 0xa)
	{
		if (DispMiClearStatus() != 0)
		{
			DisplayTask();
			return 1;
		}
	}
	loop_count = 0;
	DisplayTask();
	DisplayScore();
	if ((SWDATAE[0] & 0x20) != 0)
	{
		ssPauseSelect = PauseNext((signed char)ssPauseSelect);
	}
	if ((SWDATAE[0] & 0x10) != 0)
	{
		ssPauseSelect = PausePrev((signed char)ssPauseSelect);
	}
	DisplayPauseMenu(ssPauseSelect);
	DisplayTimer();
	SpLoopOnlyDisplay();
	if ((SWDATAE[0] & 0x20) != 0 || (SWDATAE[0] & 0x10) != 0 || (per[0]->press & 0x20) != 0 || (per[0]->press & 0x10) != 0)
	{
		snd_pause = 0;
		dsPlay_oneshot(1, 0, 0, 0);
	}
	return 0;
}

// FUNCTION: SADX 0x004c8570
unsigned short FUN_004c8570(void)
{
	unsigned short local_8;
	local_8 = 0;
	GetSwitchData();
	loop_count = 0;
	DisplayTask();
	DisplayScore();
	DisplayTimer();
	SpLoopOnlyDisplay();
	return local_8;
}

// FUNCTION: SADX 0x004c85b0
void FUN_004c85b0()
{
	InitMemory();
	InitTask();
}

// FUNCTION: SADX 0x004c85c0
void FUN_004c85c0()
{
	dsStop_all();
	GenocideTask();
}

// FUNCTION: SADX 0x004c85d0
short FUN_004c85d0()
{
	short local_8;
	local_8 = 0;
	GetSwitchData();
	loop_count = 0;
	LoopTask();
	return local_8;
}

// FUNCTION: SADX 0x004c8600
void ActionEnd()
{
	unsigned char local_5;

	FUN_004c8770();
	if (ssGameMode == 5 || ssGameMode == 0xe)
	{
		if (ssStageNumber <= 0x19 || ssStageNumber == 0x24 || ssStageNumber == 0x25 || ssStageNumber == 0x26 || ssStageNumber == 0x23)
		{
			local_5 = flgCompletedActionStage[usPlayer][ssStageNumber];
			if (local_5 < 0x100)
			{
				local_5++;
			}
			flgCompletedActionStage[usPlayer][ssStageNumber] = local_5;
			if (ssStageNumber == 3)
			{
				local_5 = flgCompletedActionStage[usPlayer][35];
				if (local_5 == 0)
				{
					local_5 = 1;
				}
				flgCompletedActionStage[usPlayer][35] = local_5;
			}
			if (flgCompletedActionStage[0][3] != 0 && flgCompletedActionStage[5][3] != 0 && flgCompletedActionStage[7][3] != 0)
			{
				flgCompletedActionStage[6][35] = 1;
				flgCompletedActionStage[2][35] = flgCompletedActionStage[6][35];
				flgCompletedActionStage[3][35] = flgCompletedActionStage[2][35];
			}
			if (ssStageNumber == 0x26 && flgCompletedActionStage[0][38] == 0 && flgCompletedActionStage[2][38] == 1)
			{
				flgCompletedActionStage[0][38] = 1;
			}
			DAT_05ccca0c = ssStageNumber;
			SetDefaultNumPlayer();
		}
	}
}

// FUNCTION: SADX 0x004c8770
void FUN_004c8770()
{
	dsStop_all();
	TH_DestroyAll();
	FUN_004f3f00();
	SpDestroyAll();
	pdVibMxStop(0);
}

// FUNCTION: SADX 0x004c87a0
void FUN_004c87a0()
{
	FUN_004c8770();
}

// FUNCTION: SADX 0x004c87b0
void EndStage()
{
	short local_cg;
	unsigned short local_8g;

	gbLoadTexByThread = 1;
	GenocideTask();
	SetDefaultNumPlayer();
	ReleaseTexture();
	ReleasePvmT(ssStageNumber << 8 | ssActNumber);
	LandRelease(ssStageNumber, ssActNumber);
	CloseDownload();
	local_8g = ssStageNumber << 8 | ssActNumber;
	local_cg = local_8g & 0xff;
	local_8g = (local_8g & 0xff00) >> 8;
	switch (local_8g)
	{
	case 0x24:
	case 0x25:
		ReleaseTextureForEachGameMode();
		LoadTextureForEachGameMode(0);
	}
	current_event = -1;
	pdVibMxStop(0);
	gbLoadTexByThread = 0;
}

// FUNCTION: SADX 0x004c8880
void GM_SECall(long se)
{
	struct task *local_8;

	local_8 = CreateElementalTask(8, 1, GM_SEControle);
	if (local_8 != NULL)
	{
		*(int *)local_8->awp = 5;
		local_8->awp->work.sl[1] = se;
		local_8->awp->work.sl[2] = 1;
	}
}

// FUNCTION: SADX 0x004c88d0
void GM_SEControle(struct task *tp)
{
	struct anywk *local_8;

	local_8 = tp->awp;
	local_8->work.sl[0]--;
	if (local_8->work.sl[0] <= 0)
	{
		switch (local_8->work.sl[2])
		{
		case 0:
			BGM_Play(local_8->work.sl[1]);
			break;
		case 1:
			dsPlay_oneshot(local_8->work.sl[1], 0, 0, 0);
			break;
		}
		DestroyTask(tp);
	}
}

// FUNCTION: SADX 0x004c8950
void GM_BGM_Play(long bgm)
{
	struct task *local_8;

	local_8 = CreateElementalTask(8, 1, GM_SEControle);
	if (local_8 != 0)
	{
		local_8->awp->work.sl[0] = 5;
		local_8->awp->work.sl[1] = bgm;
		local_8->awp->work.sl[2] = 0;
	}
}

// FUNCTION: SADX 0x004c89a0
void SetFinishAction()
{
	struct NJS_POINT3 t;
	struct NJS_POINT3 s;

	PadReadOffP(0);
	PauseDisable();
	SleepTimer();
	if (ulGlobalMode == 0xa)
	{
		InitMissionCtrl();
	}
	switch (usPlayer)
	{
	case 2:
		if (GetMRaceResult() == 1)
		{
			CreateElementalTask(0, 3, WaitLandPlayer);
			return;
		}
		else
		{
			SetInputP(0, 0x13);
			SetMilesFinishAction();
			InitDisplayGoal();
			CreateElementalTask(2, 5, CalcTotalScore);
			return;
		}
	case 3:
		SetInputP(0, 0x13);
		SetLocalPathCamera(&pathtag_k_camera0, 3, 0x2d0);
		InitDisplayGoal();
		CreateElementalTask(2, 5, CalcTotalScore);
		if ((ssStageNumber << 8 | ssActNumber) < 0xf00)
		{
			ADX_Close();
			GM_SECall(0x5a5);
			GM_BGM_Play(0x4b);
		}
		else
		{
			ADX_Close();
			GM_SECall(0x5a8);
			GM_BGM_Play(0x4b);
		}
		return;
	case 5:
		if ((ssStageNumber << 8 | ssActNumber) < 0xf00)
		{
			SetInputP(0, 0x13);
			InitDisplayGoal();
			CreateElementalTask(2, 5, CalcTotalScore);
			ADX_Close();
			GM_SECall(0x56c);
			GM_BGM_Play(0x4b);
		}
		else
		{
			CreateElementalTask(0, 3, WaitLandPlayer);
		}
		return;
	case 7:
		SetInputP(0, 0x13);
		s.x = -36.0729f;
		s.y = 5.7132f;
		s.z = -1.5176f;
		PConvertVector_P2G(playertwp[0], &s);
		t = playertwp[0]->cwp->info->center;
		externCameraParam.xDirPos = t.x;
		externCameraParam.yDirPos = t.y;
		externCameraParam.zDirPos = t.z;
		njSubVector(&t, &s);
		externCameraParam.xCamPos = t.x;
		externCameraParam.yCamPos = t.y;
		externCameraParam.zCamPos = t.z;
		CameraSetEventCameraFunc(CameraEventPointToPoint, 1, 2);
		InitDisplayGoal();
		CreateElementalTask(2, 5, CalcTotalScore);
		if ((ssStageNumber << 8 | ssActNumber) < 0xf00)
		{
			ADX_Close();
			GM_BGM_Play(0x4b);
		}
		else
		{
			GM_BGM_Play(0x4b);
		}
		return;
	}
	CreateElementalTask(0, 3, WaitLandPlayer);
	ADX_Close();
}

// FUNCTION: SADX 0x004c8c90
void WaitLandPlayer(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = GetPlayerTaskPointer(0)->twp;
	if (playertwp[1] != 0 && IsReleaseBoxActive() != 0 && GetReleaseBoxOpenID() == 1)
	{
		local_8 = playertwp[1];
	}
	if ((local_8->flag & 3) != 0)
	{
		SetInputP(0, 0x13);
		if (usPlayer == 0)
		{
			SetLocalPathCamera(&pathtag_s_camera0, 3, 0x2d0);
			if (gu8flgPlayingMetalSonic != 0)
			{
				Serif_Play(0x7fc);
			}
			else if (ssStageNumber <= 0xe)
			{
				GM_SECall(0x5d7);
			}
			else
			{
				GM_SECall(0x5da);
			}
		}
		else if (usPlayer == 2)
		{
			SetMilesFinishAction();
		}
		else if (usPlayer == 6)
		{
			SetLocalPathCamera(&pathtag_e_camera0, 3, 0x2d0);
			switch (ssStageNumber)
			{
			case 1:
				GM_SECall(0x593);
				break;
			case 0xc:
				GM_SECall(0x594);
				break;
			case 5:
				GM_SECall(0x595);
				break;
			case 2:
				GM_SECall(0x596);
				break;
			default:
				GM_SECall(0x591);
			}
		}
		else if (usPlayer == 5)
		{
			SetLocalPathCamera(&pathtag_a_camera0, 3, 0x2d0);
			GM_SECall(0x56e);
		}
		InitDisplayGoal();
		CreateElementalTask(2, 5, CalcTotalScore);
		GM_BGM_Play(0x4b);
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x004c8e80
void SetPlayer()
{
	struct task *tp;
	short local_18;
	struct NJS_POINT3 local_14;

	SetUpPlayerWork();
	for (local_18 = 0; local_18 < 2; local_18++)
	{
		if (local_18 == 0)
		{
			if (usPlayer == 0)
			{
				if (ssStageNumber == 0x24 || ssStageNumber == 0x25)
				{
					tp = CreateElementalTask(7, 1, SonicMilesTornade);
				}
				else
				{
					tp = CreateElementalTask(7, 1, SonicTheHedgehog);
				}
				tp->twp->counter.b[1] = (signed char)usPlayer;
			}
			if (usPlayer == 3)
			{
				tp = CreateElementalTask(7, 1, KnucklesTheEchidna);
				tp->twp->counter.b[1] = (signed char)usPlayer;
			}
			if (usPlayer == 2)
			{
				if (ssStageNumber == 0x24 || ssStageNumber == 0x25)
				{
					tp = CreateElementalTask(7, 1, SonicMilesTornade);
				}
				else
				{
					tp = CreateElementalTask(7, 1, MilesTalesPrower);
				}
				tp->twp->counter.b[1] = (signed char)usPlayer;
			}
			if (usPlayer == 7)
			{
				tp = CreateElementalTask(7, 1, BigTheCat);
				tp->twp->counter.b[1] = (signed char)usPlayer;
			}
			if (usPlayer == 5)
			{
				tp = CreateElementalTask(7, 1, AmyRose);
				tp->twp->counter.b[1] = (signed char)usPlayer;
			}
			if (usPlayer == 6)
			{
				tp = CreateElementalTask(7, 1, E102);
				tp->twp->counter.b[1] = (signed char)usPlayer;
			}
			tp->twp->counter.b[0] = (signed char)local_18;
			playertwp[local_18] = tp->twp;
			playermwp[local_18] = (struct motionwk2 *)tp->mwp;
			SetPlayerInitialPosition(tp->twp);
			local_14 = tp->twp->pos;
		}
		else
		{
			if (usPlayer == 0 && local_18 == 1 && ulGlobalMode != 0xa && gu8flgPlayingMetalSonic == 0)
			{
				NpcMilesSet(tp);
			}
			Set_NPC_Sonic(usPlayer, (unsigned short)local_18, (unsigned short)ssStageNumber);
		}
	}
}

// FUNCTION: SADX 0x004c9100
void SetRoundMaster()
{
	if (RoundMasterList[(short)ssStageNumber] != 0)
	{
		if ((short)ssStageNumber == 0x13)
		{
			pRd_Master = CreateElementalTask(2, 1, RoundMasterList[(short)ssStageNumber]);
		}
		else
		{
			pRd_Master = CreateElementalTask(2, 0, RoundMasterList[(short)ssStageNumber]);
		}
	}
	else
	{
		pRd_Master = 0;
	}
}

// FUNCTION: SADX 0x004c9170
void SetScrollTask()
{
	___njSetBackColor(((unsigned long (*)[3])BackColorList)[(short)ssStageNumber][0], ((unsigned long (*)[3])BackColorList)[(short)ssStageNumber][1], ((unsigned long (*)[3])BackColorList)[(short)ssStageNumber][2]);
	if (ScrollMasterList[(short)ssStageNumber] != 0)
	{
		CreateElementalTask(2, 1, ScrollMasterList[(short)ssStageNumber]);
	}
}

// FUNCTION: SADX 0x004c91e0
void SetPlayerNumberForGame(unsigned short pno)
{
	long local_8;

	ReleasePlayersTexture(usPlayer);
	local_8 = usPlayer;
	if (local_8 > 4)
	{
		local_8--;
	}
	if (local_8 > 1)
	{
		local_8--;
	}
	usPlayer = pno;
	LoadPlayerMotionData(usPlayer);
	local_8 = usPlayer;
	if (local_8 > 4)
	{
		local_8--;
	}
	if (local_8 > 1)
	{
		local_8--;
	}
	scNumPlayer = SaveData[0].charenge[local_8];
	if (GetNumPlayer() < 4)
	{
		ResetNumPlayer();
	}
	ClearExtraDisplay();
}

// FUNCTION: SADX 0x004c9290
void SetPlayerNumber(unsigned short pno)
{
	usPlayer = pno;
}

// FUNCTION: SADX 0x004c92a0
long GetPlayerNumber()
{
	return usPlayer;
}

// FUNCTION: SADX 0x004c92b0
long GetCountKilledPlayer()
{
	return ssNumKilledPlayer;
}

// FUNCTION: SADX 0x004c92c0
void SetNextStageNumberForReturn()
{
	struct GM_START_POSANG *local_8;

	DAT_05b9d748 = DAT_05b9d730;
	ssNextActNumber = ssLastActNumber;
	local_8 = paRPTable[usPlayer];
	pReturnPositionAngle = 0;
	while (local_8->stage != 0x2b)
	{
		if (local_8->stage == ssStageNumber)
		{
			pReturnPositionAngle = local_8;
			if (ssStageNumber == 3)
			{
				ssNextActNumber = 5;
			}
			break;
		}
		local_8 = (struct GM_START_POSANG *)((char *)local_8 + 0x14);
	}
}

// FUNCTION: SADX 0x004c9350
void SetStageNumber(unsigned char stg, unsigned char act)
{
	FUN_004c9380();
	ssStageNumber = stg;
	ssActNumber = act;
}

// FUNCTION: SADX 0x004c9380
void FUN_004c9380()
{
	DAT_05b9d730 = ssStageNumber;
	ssLastActNumber = ssActNumber;
}

// FUNCTION: SADX 0x004c93a0
void SetNextStageNumber(unsigned char stg, unsigned char act)
{
	DAT_05b9d748 = stg;
	ssNextActNumber = act;
}

// FUNCTION: SADX 0x004c93c0
void ChangeStageWithFadeOut(unsigned char stg, unsigned char act)
{
	SetChangeGameMode(3);
	DAT_05b9d748 = stg;
	ssNextActNumber = act;
}

// FUNCTION: SADX 0x004c93f0
void FUN_004c93f0()
{
	SetChangeGameMode(4);
}

// FUNCTION: SADX 0x004c9400
void FUN_004c9400()
{
	FUN_004c9380();
	ssStageNumber = DAT_05b9d748;
	ssActNumber = ssNextActNumber;
}

// FUNCTION: SADX 0x004c9430
unsigned short GetStageNumber()
{
	return ssStageNumber << 8 | ssActNumber;
}

// FUNCTION: SADX 0x004c9450
unsigned short GetLastStageNumber()
{
	return (unsigned short)((DAT_05b9d730 << 8) | ssLastActNumber);
}

// FUNCTION: SADX 0x004c9470
unsigned short GetNextStageNumber()
{
	return (unsigned short)(((short)DAT_05b9d748 << 8) | (short)ssNextActNumber);
}

// FUNCTION: SADX 0x004c9490
long NP_ChkStageChaoGarden()
{
	if ((short)ssStageNumber == 0x27 || (short)ssStageNumber == 0x29 || (short)ssStageNumber == 0x28 || (short)ssStageNumber == 0x2a)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004c94d0
void AdvanceAct(short ssActAddition)
{
	if (ChkGameMode() == 0)
	{
		return;
	}
	AdvanceActLocal(ssActAddition);
}

// FUNCTION: SADX 0x004c94f0
void AdvanceActLocal(short ssActAddition)
{
	TempEraseSound();
	if (ulGlobalMode == 0xa)
	{
		ReleaseMissionObject();
	}
	ReleasePvmT(ssStageNumber << 8 | ssActNumber);
	LandRelease(ssStageNumber, ssActNumber);
	CloseDownload();
	ssActNumber += ssActAddition;
	if (ssActNumber >= 8)
	{
		ssActNumber = 0;
	}
	switch (ssStageNumber)
	{
	case 0x27:
		UNKNOWN_NO_CODE();
	case 0x28:
		UNKNOWN_NO_CODE();
	case 0x29:
		UNKNOWN_NO_CODE();
	case 0x2a:
		LandClearLandTable(ssStageNumber, ssActNumber);
	}
	if (ssStageNumber != 0x21 && ssStageNumber != 0x22)
	{
		dsEditLightInit();
	}
	LoadPvmT(ssStageNumber << 8 | ssActNumber);
	LandLoad(ssStageNumber, ssActNumber);
	InitDownload();
	slSeqSleepCounter = 0;
	if (ulGlobalMode == 0xa)
	{
		InitMissionObject();
		InitMissionCtrl();
	}
}

// FUNCTION: SADX 0x004c9630
void SetEntranceNumber(signed char number)
{
	ssEntranceNumber = number;
}

// FUNCTION: SADX 0x004c9640
signed char GetEntranceNumber()
{
	return (signed char)ssEntranceNumber;
}

// FUNCTION: SADX 0x004c9650
void SetPlayerInitialPosition(struct taskwk *twp)
{
	struct Angle3 tmp_ang;
	int local_10;
	unsigned char local_a;
	unsigned char local_9;
	struct GM_START_POSANG *local_8g;

	local_8g = 0;
	if (CheckContinueData() != 0)
	{
		RestoreContinueData(&twp->pos, &twp->ang);
	}
	else
	{
		if (DAT_05b9d734 == ssActNumber && ssStageNumber != 9)
		{
			InitTimer();
		}
		if (GetPlayerNumber() == 6)
		{
			SetTime(3, 0);
		}
		if (pReturnPositionAngle != 0)
		{
			twp->ang.y = pReturnPositionAngle->angy;
			twp->pos = pReturnPositionAngle->p;
			pReturnPositionAngle = 0;
		}
		else if (ssStageNumber == 0x1a || ssStageNumber == 0x1b || ssStageNumber == 0x1c)
		{
			SetPlayerInitialPositionSS(twp);
		}
		else if (ssStageNumber == 0x1d || ssStageNumber == 0x20)
		{
			SetPlayerInitialPositionEC(twp);
		}
		else if (ssStageNumber == 0x21)
		{
			SetPlayerInitialPositionMR(twp);
		}
		else if (ssStageNumber == 0x22)
		{
			SetPlayerInitialPositionPast(twp);
		}
		else
		{
			switch (twp->counter.b[1])
			{
			case 0:
				local_8g = paSonicIP;
				break;
			case 2:
				local_8g = paMilesIP;
				break;
			case 3:
				local_8g = paKnucklesIP;
				break;
			case 7:
				local_8g = paBigIP;
				break;
			case 5:
				local_8g = paAmyIP;
				break;
			case 6:
				local_8g = paE102IP;
			}
			while (1)
			{
				if (local_8g->stage == ssStageNumber && local_8g->act == ssActNumber)
				{
					if ((ulGlobalMode != 9 || DAT_05cd14e1 != 1) && ssStageNumber == 8 && (ssActNumber == 2 || ssActNumber == 1) && GetPlayerNumber() == 0)
					{
						break;
					}
					twp->ang.y = local_8g->angy;
					twp->pos = local_8g->p;
					break;
				}
				else if (local_8g->stage == 0x2b)
				{
					twp->ang.y = 0;
					twp->pos.x = 0.0f;
					twp->pos.y = 0.0f;
					twp->pos.z = 0.0f;
					break;
				}
				local_8g++;
			}
		}
	}
	if (ssStageNumber != 9 && ssStageNumber != 8)
	{
		SetPlayerPosition(twp->counter.b[0], 0, &twp->pos, 0);
	}
	if (GetPlayerNumber() == 6)
	{
		GetTime(&local_a, &local_9);
		local_10 = local_a * 0x3c + local_9;
		if (local_10 < 0x3c)
		{
			SetTime(1, 0);
		}
	}
	if (twp->counter.b[0] == 0 && ssStageNumber <= 0xe)
	{
		if ((ulGlobalMode != 9 || DAT_05cd14e1 != 1) && ssStageNumber == 8 && (ssActNumber == 2 || ssActNumber == 1) && GetPlayerNumber() == 0)
		{
			if (local_8g != 0)
			{
				tmp_ang = twp->ang;
				tmp_ang.y = local_8g->angy;
				updateContinueData(&local_8g->p, &tmp_ang);
			}
			return;
		}
		updateContinueData(&twp->pos, &twp->ang);
	}
}

// FUNCTION: SADX 0x004c9a20
void GM_SetNextAdventureStage(unsigned short stage, unsigned short act)
{
	struct NEXT_ADVENTURE *local_8g;
	int local_cg;

	if (stage == 0x23)
	{
		DAT_05b9d748 = 0x1a;
		ssNextActNumber = 5;
		ssEntranceNumber = 2;
		return;
	}
	local_8g = nextadv_table[usPlayer];
	DAT_05b9d748 = 0x1a;
	ssNextActNumber = 0;
	ssEntranceNumber = 0;
	while (local_8g->stage != 0xffff)
	{
		if (local_8g->stage == stage)
		{
			if (flgCompletedActionStage[usPlayer][stage] == 1)
			{
				DAT_05b9d748 = local_8g->stg1;
				ssNextActNumber = local_8g->act1;
				ssEntranceNumber = local_8g->entrance1;
			}
			else if (local_8g->stg2 != 0)
			{
				DAT_05b9d748 = local_8g->stg2;
				ssNextActNumber = local_8g->act2;
				ssEntranceNumber = local_8g->entrance2;
			}
			else
			{
				DAT_05b9d748 = local_8g->stg1;
				ssNextActNumber = local_8g->act1;
				ssEntranceNumber = local_8g->entrance1;
			}
			if (pCurSequence)
			{
				pCurSequence->stage = (unsigned short)((DAT_05b9d748 << 8) | ssNextActNumber);
				pCurSequence->nextsec = ssEntranceNumber;
				if (GB_vmsdisable == 0)
				{
					SaveReady = 1;
				}
				else
				{
					CreateSaveData();
				}
			}
			return;
		}
		local_8g = local_8g + 1;
		local_cg = local_8g->mu_bi_;
		switch (usPlayer)
		{
		case 0:
			if (seqVars[72])
			{
				local_cg = 0;
			}
			break;
		case 2:
			if (seqVars[73])
			{
				local_cg = 0;
			}
			break;
		case 3:
			if (seqVars[74])
			{
				local_cg = 0;
			}
			break;
		case 5:
			if (seqVars[75])
			{
				local_cg = 0;
			}
			break;
		case 6:
			if (seqVars[76])
			{
				local_cg = 0;
			}
			break;
		case 7:
			if (seqVars[77])
			{
				local_cg = 0;
			}
			break;
		}
		movie_num = local_cg;
	}
}

// FUNCTION: SADX 0x004c9c90
void FUN_004c9c90()
{
	GM_SetNextAdventureStage(ssStageNumber, ssActNumber);
}

// FUNCTION: SADX 0x004c9cb0
long SetNextTrialStage()
{
	short *pNext;

	if (ssStageNumber <= 0xe || ssStageNumber > 0x19)
	{
		DAT_05b9d748 = 0x1a;
		ssNextActNumber = 0;
		return 0;
	}
	switch (usPlayer)
	{
	case 0:
		pNext = nextTrialBossSonic;
		break;
	case 2:
		pNext = nextTrialBossMiles;
		break;
	case 3:
		pNext = nextTrialBossKnuckles;
		break;
	case 5:
		pNext = nextTrialBossAmy;
		break;
	case 6:
		pNext = nextTrialBossE102;
		break;
	case 7:
		pNext = nextTrialBossBig;
	}
	while (*pNext != 0x2b)
	{
		if (*pNext == ssStageNumber)
		{
			if (pNext[2] != 0x2b)
			{
				DAT_05b9d748 = pNext[2];
				ssNextActNumber = pNext[3];
				return 1;
			}
			else
			{
				return 0;
			}
		}
		pNext += 2;
	}
	return 0;
}

// FUNCTION: SADX 0x004c9dc0
long ChkPause()
{
	long local_8;
	if (!((short)ssGameMode == 0x10 || (short)ssGameMode == 0x19))
	{
		local_8 = 0;
	}
	else
	{
		local_8 = 1;
	}
	return local_8;
}

// FUNCTION: SADX 0x004c9e00
long ChkGameMode()
{
	int local_8;

	if (ssGameMode != 0xf && ssGameMode != 4 && ssGameMode != 2)
	{
		local_8 = 0;
	}
	else
	{
		local_8 = 1;
	}
	return local_8;
}

// FUNCTION: SADX 0x004c9e40
short Mission()
{
	int local_14n;
	unsigned short local_10g;
	union NJS_COLOR col;
	short local_8gk;

	switch (ssGameMode)
	{
	case 0x15:
		if (ssStageNumber == 0x21 && ssActNumber == 3)
		{
			ssGameMode = 0;
			break;
		}
		col.argb.a = 0;
		col.argb.r = 0;
		col.argb.g = 0;
		col.argb.b = 0;
		SetOffsetColor(&col);
		local_8gk = GameStageNameModeInit(1);
		if (local_8gk == -1)
		{
			ssGameMode = 0;
			break;
		}
		else
		{
			ssGameMode = 0x16;
			pause_flg = 1;
		}
		break;
	case 0x16:
		pause_flg = 0;
		local_8gk = GameStageNameMode(0);
		if (local_8gk == 1)
		{
			pause_flg = 0;
			InitializeStage();
			MissionInit();
			InitMissionObject();
			InitMissionCtrl();
			InitFadeIn();
			ADXTaskInit();
			while (FadeIn() != 0)
			{
			}
			ssGameMode = 4;
		}
		break;
	case 0:
		pause_flg = 0;
		InitFadeIn();
		ssGameMode = 1;
	case 1:
		if (now_saving == 0 && FadeIn() == 0)
		{
			InitializeStage();
			MissionInit();
			InitMissionObject();
			InitMissionCtrl();
			ssGameMode = 4;
		}
		break;
	case 2:
		InitFadeIn();
		ssGameMode = 3;
	case 3:
		if (FadeIn() == 0)
		{
			ReleaseMissionObject();
			MissionInit();
			InitMissionObject();
			InitMissionCtrl();
			ssGameMode = 4;
		}
		ADXTaskInit();
		break;
	case 4:
		local_8gk = FadeIn();
		FUN_004cac90();
		if (local_8gk != 0)
		{
			ssGameMode = 0xf;
			PadReadOn();
			WakeTimer();
			PauseEnable();
		}
		break;
	case 0x19:
		if ((per[0]->on & 0xe) == 0)
		{
			ssGameMode = 0xf;
		}
		else
		{
			GetSwitchData();
			loop_count = 0;
			DisplayTask();
			DisplayScore();
			DisplayTimer();
			SpLoopOnlyDisplay();
			break;
		}
	case 0xf:
		if (FUN_004c76d0() == 0)
		{
			local_8gk = FUN_004cac90();
		}
		if (FUN_004c76d0() == 6)
		{
			FUN_004c76e0();
			ssGameMode = 0xd;
			InitFadeOut();
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 1)
		{
			FUN_004c76e0();
			ssGameMode = 5;
			pdVibMxStop(0);
			InitFadeOut();
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 2)
		{
			FUN_004c76e0();
			InitMissionCtrl();
			if (GetNumPlayer() > 0)
			{
				InitFadeOut();
				ssGameMode = 6;
				pdVibMxStop(0);
			}
			else
			{
				InitGameOver();
				ssGameMode = 8;
				pdVibMxStop(0);
			}
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 3)
		{
			FUN_004c76e0();
			ssGameMode = 9;
			if (fadeout_flg != 0)
			{
				GoNextAdventure();
			}
			else
			{
				InitFadeOut();
			}
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 4)
		{
			InitMissionCtrl();
			FUN_004c76e0();
			ssGameMode = 0xb;
			InitFadeOut();
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if (FUN_004c76d0() == 5)
		{
			FUN_004c76e0();
			if (GetNumPlayer() <= 0)
			{
				ssGameMode = 8;
				pdVibMxStop(0);
				InitGameOver();
			}
			else
			{
				ssGameMode = 0xc;
				InitFadeOut();
			}
			PadReadOff();
			SleepTimer();
			PauseDisable();
		}
		else if ((per[0]->press & 8) != 0 || GB_endflag != 0 || (DemoPause == 0 && (unsigned char)IsNeedForcePause() != 0))
		{
			if (DemoPause != 0)
			{
				if (GB_demoevent >= 0 && GB_endflag != 0)
				{
					FUN_004cacc0();
					FUN_004c76e0();
					ssGameMode = 0x14;
				}
				else
				{
					SetChangeGameMode(6);
				}
				if (GB_endflag == 0)
				{
					DemoPause = 0;
				}
			}
			else if (((perG[0].on & 8) != 0 || (unsigned char)IsNeedForcePause() != 0) && ssPauseEnable == 1 && EV_CheckCansel() == 0 && pause_flg == 0)
			{
				dsPlay_oneshot(3, 0, 0, 0);
				ssPauseSelect = 0;
				ssGameMode = 0x10;
				pdVibMxStop(0);
				dsPause_all();
			}
		}
		else if ((per[0]->press & 0x606) != 0 && (per[0]->on & 0x606) == 0x606)
		{
			score_display = ~score_display;
		}
		break;
	case 0x10:
		local_8gk = PauseLoop();
		snd_pause = 0;
		if (local_8gk == 1)
		{
			local_8gk = 0;
			break;
		}
		else if (local_8gk == 2)
		{
			if (ssPauseSelect != 1)
			{
				InitMissionCtrl();
				ResetNumRing();
				if (ssStageNumber == 0x23)
				{
					if (GB_vmsdisable == 0)
					{
						SaveReady = 1;
					}
					else
					{
						CreateSaveData();
					}
				}
				if (ssStageNumber >= 0x27 && ssStageNumber <= 0x2a)
				{
					local_8gk = 0;
					ReleaseMissionObject();
					FUN_007d21b0();
					AL_ExitChaoGarden();
					ssGameMode = 0xf;
					return 0;
				}
				FUN_00587810();
				FUN_004cacc0();
				ssGameMode = 0x14;
				if (ssStageNumber <= 0xe || ssStageNumber == 0x23 || ssStageNumber == 0x26)
				{
					dsRelease_all();
					ssGameMode = 0xf;
					SetNextStageNumberForReturn();
					ChangeStageWithFadeOut((unsigned char)DAT_05b9d748, (unsigned char)ssNextActNumber);
					ClearDownload();
				}
				break;
			}
			else
			{
				InitMissionCtrl();
				dsRelease_all();
				if (ssStageNumber == 0x23)
				{
					ssGameMode = 0xb;
					InitFadeOut();
				}
				else if (ulGlobalMode != 9 && GetNumPlayer() <= 0)
				{
					ssGameMode = 8;
					pdVibMxStop(0);
					InitGameOver();
				}
				else
				{
					ssGameMode = 7;
					pdVibMxStop(0);
					InitFadeOut();
				}
				PadReadOff();
				SleepTimer();
				PauseDisable();
				g_pSOCRender->SetSkipPresent(1);
				break;
			}
		}
		else if (local_8gk == 3)
		{
			dsRelease_all();
			ssGameMode = 0xf;
			local_8gk = 0;
			break;
		}
		if (IsSOCAVAPress(0, 2) != 0)
		{
			dsRelease_all();
			FUN_00587810();
			dsPlay_oneshot(3, 0, 0, 0);
			ssGameMode = 0xf;
		}
		else if (IsSOCAVAPress(0, 8) != 0 || IsSOCAVAPress(0, 4) != 0)
		{
			IsndVolume(vol_save[0], 0);
			snd_pause = 0;
			dsPlay_oneshot(3, 0, 0, 0);
			if (ssPauseSelect == 0)
			{
				dsRelease_all();
				ssGameMode = 0xf;
			}
			else if (ssPauseSelect == 1)
			{
				if (local_8gk == 0)
				{
					GameQuitYesNo(1, 3);
				}
			}
			else if (ssPauseSelect == 2)
			{
				padconfig(1);
			}
			else if (ssPauseSelect == 7)
			{
				padconfig(5);
			}
			else if (ssPauseSelect == 5)
			{
				cameramodechange(1);
			}
			else if (ssPauseSelect == 4)
			{
				MapDispOn();
			}
			else if (ssPauseSelect == 6)
			{
				DispMiClearStatusOn();
			}
			else if ((ssStageNumber >= 0x1a && ssStageNumber <= 0x22) || (ssStageNumber >= 0x27 && ssStageNumber <= 0x29))
			{
				GameQuitYesNo(1, 2);
			}
			else
			{
				GameQuitYesNo(1, 1);
			}
		}
		break;
	case 5:
		if (now_saving != 0)
		{
			break;
		}
		local_8gk = FadeOut();
		FUN_004cac90();
		if (local_8gk != 0)
		{
			FUN_004cacc0();
			FUN_004c76e0();
			ssGameMode = 0x11;
			if (GM_CheckMode() == 2)
			{
				SetNextStageNumberForReturn();
				if (GB_vmsdisable == 0)
				{
					SaveReady = 1;
				}
				else
				{
					CreateSaveData();
				}
			}
		}
		break;
	case 6:
		local_8gk = FadeOut();
		if (local_8gk != 0)
		{
			FUN_004cacc0();
			FUN_004c76e0();
			AddNumPlayer(-1);
			ssGameMode = 2;
			ResetNumRing();
		}
		else
		{
			FUN_004cac90();
		}
		break;
	case 8:
		local_8gk = GameOver(DAT_05b9d76c);
		FUN_004cac90();
		if (local_8gk != 0)
		{
			FUN_004cacc0();
			FUN_004c76e0();
			ssGameMode = 0x12;
			ResetNumRing();
		}
		break;
	case 9:
		local_8gk = FadeOut();
		if (local_8gk != 0)
		{
			if (GM_CheckMode() == 2)
			{
				GoNextAction();
			}
			else
			{
				GoNextAdventure();
			}
		}
		else
		{
			FUN_004cac90();
		}
		break;
	case 0xd:
		local_8gk = FadeOut();
		FUN_004cac90();
		if (local_8gk != 0)
		{
			FUN_004cacc0();
			FUN_004c76e0();
			ssGameMode = 0x14;
		}
		break;
	case 0xb:
		local_8gk = FadeOut();
		if (local_8gk != 0)
		{
			FUN_004cacc0();
			FUN_004c76e0();
			local_10g = DAT_05b9d734 - ssActNumber;
			ssGameMode = 2;
			AddSetStage(local_10g);
			AdvanceActLocal(local_10g);
			ResetNumRing();
		}
		else
		{
			FUN_004c8570();
		}
		break;
	case 7:
		local_8gk = FadeOut();
		local_8gk |= FadeOut();
		if (local_8gk != 0)
		{
			FUN_004cacc0();
			FUN_004c76e0();
			AddNumPlayer(-1);
			ssGameMode = 2;
			ssNumKilledPlayer++;
			ResetNumRing();
		}
		else
		{
			FUN_004c8570();
		}
		break;
	case 0x11:
		FUN_00587810();
		EndStage();
		FUN_004c9400();
		if (DAT_05b9d730 <= 0xe)
		{
			u8SaveFlag = 1;
		}
		ssGameMode = 0x18;
		break;
	case 0x18:
		if (DAT_05b9d730 == 0x22)
		{
			ssGameMode = 0;
		}
		else if (ssStageNumber == 0x21 && ssActNumber == 3)
		{
			ssGameMode = 0;
		}
		else
		{
			ssGameMode = 0x15;
		}
		return GM_CheckMode();
		break;
	case 0x12:
		EndStage();
		ssGameMode = 0x13;
		DAT_05b9d76c = 0;
		DAT_05b9d738 = 0x4b0;
		FUN_004c85b0();
		ADXTaskInit();
		Jingle_Play(0x1a);
	case 0x13:
		if ((SWDATAE[0] & advance_button) != 0)
		{
			FUN_004c85c0();
			EndGameOver();
			if (DAT_05b9d76c == 0)
			{
				InitScore();
				SeqInit();
				*(signed char *)((char *)SaveData + 0x259) = (signed char)usPlayer;
				local_14n = dsVMSCheckGame();
				if ((local_14n & 1) != 0)
				{
					dsVMSLoadGame();
				}
				*(signed char *)((char *)SaveData + 0x259) = (signed char)usPlayer;
				ExtractLoadData();
				if (GetNumPlayer() < 4)
				{
					ResetNumPlayer();
				}
				SeqRun();
				SeqSetPlayer(usPlayer);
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
				ssGameMode = 0x15;
				return 0;
			}
			else
			{
				ssGameMode = 0x15;
				return -1;
			}
		}
		if ((SWDATAE[0] & 0x300c0) != 0)
		{
			DAT_05b9d76c ^= 1;
		}
		GameOver(DAT_05b9d76c);
		FUN_004c85d0();
		break;
	case 0x14:
		EndStage();
		ssGameMode = 0x15;
		DAT_05b9d76c = 0;
		return -1;
	}
	if (FUN_004c39c0(0) != 0)
	{
		switch (ssGameMode)
		{
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 9:
		case 0xd:
		case 0xf:
		case 0x10:
		case 0x19:
			FUN_004cacc0();
		case 0x11:
		case 0x12:
		case 0x14:
			FUN_00587810();
			EndStage();
			break;
		case 8:
			FUN_004cacc0();
			EndStage();
			break;
		case 0x13:
			EndGameOver();
		}
		ssGameMode = 0x15;
		FUN_004c76e0();
		ReleaseMissionObject();
		InitMissionCtrl();
		FUN_0057cd20();
		cameramodechange(2);
		padconfig(2);
		dsStop_all();
		dsPause_all();
		return -2;
	}
	return 0;
}

// FUNCTION: SADX 0x004cac60
void MissionInit()
{
	if (GM_CheckMode() == 1)
	{
		SeqInitStage();
	}
	GameInit();
	InitMission();
	ADXTaskInit();
}

// FUNCTION: SADX 0x004cac90
unsigned short FUN_004cac90()
{
	unsigned short uVar1;
	uVar1 = 0;
	GameLoop_with_SyoriOchiTaisaku();
	DisplayScore();
	DisplayTimer();
	return uVar1;
}

// FUNCTION: SADX 0x004cacc0
void FUN_004cacc0()
{
	FUN_004c8770();
	ReleaseMissionObject();
	FUN_007d21b0();
}

// FUNCTION: SADX 0x004cace0
int GameQuitYesNo(int sw, int meskind)
{
	int local_8;

	local_8 = 0;
	if (sw != 0)
	{
		DAT_05b9d7cc = 1;
	}
	else if (YesNoDialog == 0)
	{
		DAT_05b9d7cc = 0;
	}
	switch (DAT_05b9d7cc)
	{
	case 0:
		YesNoDialog = 0;
		break;
	case 1:
		PadReadOffP(0);
		if (Language == 0)
		{
			texLoadTexturePvmFile("ava_dlg", &texlist_ava_dlg);
		}
		else
		{
			texLoadTexturePvmFile("ava_dlg_e", &texlist_ava_dlg);
		}
		texLoadTexturePvmFile("adv_window", &texlist_adv_window);
		texLoadTexturePvmFile("ava_csr", &texlist_ava_csr);
		DAT_05b9d7c8 = (int)SetDialogTask();
		MSG_Open(&DAT_05b9d780, 0x40, 0xbc, 0x200, 0x54, 0xd0000020);
		DAT_05b9d780.bc.argb.a = 0x80;
		DAT_05b9d780.sx = 0;
		if ((unsigned char)FUN_0040ae00() == 0 && meskind == 1)
		{
			MSG_Puts(&DAT_05b9d780, (char *)DAT_025d7aa8[Language]);
		}
		else
		{
			MSG_Puts(&DAT_05b9d780, (char *)*(int *)((char *)DAT_025d7a98[meskind] + Language * 4));
		}
		MSG_LoadTexture(&DAT_05b9d780);
		OpenDialog(&DAT_0098fa78, 1);
		DialogExec();
		DisplayTask();
		SpLoopOnlyDisplay();
		DAT_05b9d7cc = 2;
		local_8 = 1;
		YesNoDialog = 1;
		break;
	case 2:
		YesNoDialog = 1;
		local_8 = 1;
		MSG_Disp(&DAT_05b9d780);
		DialogExec();
		DisplayTask();
		SpLoopOnlyDisplay();
		switch (GetDialogStat())
		{
		case 0:
			DAT_05b9d7cc = 3;
			break;
		case 1:
			DAT_05b9d7cc = 4;
		}
		break;
	case 3:
		local_8 = 2;
	case 4:
		FreeDialogTask();
		MSG_Close(&DAT_05b9d780);
		MSG_Disp(0);
		YesNoDialog = 0;
		PadReadOnP(0);
		late_ReleaseTexture(&texlist_ava_dlg);
		late_ReleaseTexture(&texlist_adv_window);
		late_ReleaseTexture(&texlist_ava_csr);
		DAT_05b9d7cc = 0;
	}
	return local_8;
}

// FUNCTION: SADX 0x004caf50
long isMissionClearDisp()
{
	long local_8 = 0;
	if (ulGlobalMode == 0xa && gu8MissionClearDisp != 0)
	{
		local_8 = 1;
	}
	return local_8;
}
