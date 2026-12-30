#include <stdlib.h>
#include "decls.h"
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
		label_6:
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
					goto label_6;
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

// STUB: SADX 0x004c76f0
void InitializeStage()
{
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

// STUB: SADX 0x004c81c0
void GameLoop_with_SyoriOchiTaisaku()
{
}

// FUNCTION: SADX 0x004c8330
short GameLoop()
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

// STUB: SADX 0x004c87b0
void EndStage()
{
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

// STUB: SADX 0x004c89a0
void SetFinishAction()
{
}

// STUB: SADX 0x004c8c90
void WaitLandPlayer(struct task *tp)
{
}

// STUB: SADX 0x004c8e80
void SetPlayer()
{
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

// STUB: SADX 0x004c94f0
void AdvanceActLocal(short ssActAddition)
{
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

// STUB: SADX 0x004c9cb0
long SetNextTrialStage()
{
	return (long)0;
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

// STUB: SADX 0x004cace0
int GameQuitYesNo(int sw, int meskind)
{
	return (int)0;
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
