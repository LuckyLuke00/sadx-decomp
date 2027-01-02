#include "decls.h"
extern char flgCompletedActionStage[8][43];
extern int evfadeouttbl[25];
extern int evno;
extern int evfadeintbl[77];
extern int GB_demomode;
void SeqNext();
extern int canselcansel;
void dsLoadEVBossSound();
struct task *GetPlayerTaskPointer(unsigned char pno);
void FreeTask(struct task *tp);
struct task *EV_CreateBossPlayerTask(struct BOSSPLAYER_CREATE_PARAM *Param);
struct task *EV_CreateBossController(struct BOSSPLAYER_CREATE_PARAM *Param);
extern int last_eventlist[16];
extern void SetStageNumber(unsigned char stg, unsigned char act);
extern void SetEntranceNumber(signed char number);
void FUN_005b5aa0(...);
extern int pause_flg;
void SeqTaskFadeOut(struct task *tp);
void SeqTaskFadeIn(struct task *tp);
void SeqCtrl();
long FUN_004f4bb0();
long GetPlayerNumber();
void SeqResetLastScenario();
void EventBossExecutor(struct task *tp);
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
void FUN_004f4b70(void);
void SeqPlayable(long playerno);
void ADX_Close();
void EV_PcNpcEnd();
void plboss_destruct(struct task *tp);
extern int slEventBossName;
extern unsigned short plboss_name[6];
extern int plboss_type;
extern unsigned short plboss_equ[6][2];
extern struct BOSSPLAYER_CREATE_PARAM DAT_05bafd1c;
extern unsigned char seqVars[512];
extern int GB_demoevent;
void SeqSave();
extern int evfade;
extern short ssStageNumber;
extern short ssActNumber;
extern int GB_vmsdisable;
extern unsigned char SaveReady;
extern unsigned char flgPlayingSuperSonic;
extern short ssSceneNo;
extern struct SEQ_SECTIONTBL *pCurSectionList;
void SeqSetFlag(long no);
extern long slSeqRunning;
extern struct SEQUENCE *pCurSequence;
extern char evExecFlag[512];
// GLOBAL: SADX 0x05baf6a0
struct SEQUENCE seqTable[8];
extern struct SEQ_SECTION *pCurSection;
extern int DAT_05bafd00;
extern int DAT_05bafd50;
extern int DAT_05baff50;

// FUNCTION: SADX 0x004f49f0
void SeqInit()
{
	int local_3cj;
	struct SEQUENCE *local_38g;
	int local_34l;
	int *local_30j;
	int local_2cg;
	int *local_28;
	int local_24;
	int *local_20;
	int local_1c;
	char *local_18;
	int local_14;
	unsigned char *local_10;
	int local_ci;
	struct SEQUENCE *local_8g;

	local_8g = seqTable;
	for (local_ci = 0x60; local_ci != 0; local_ci--)
	{
		local_8g->time = 0;
		local_8g = (struct SEQUENCE *)&local_8g->emerald;
	}
	local_10 = seqVars;
	for (local_14 = 0x200; local_14 != 0; local_14--)
	{
		*local_10 = 0;
		local_10++;
	}
	local_18 = flgCompletedActionStage[0];
	for (local_1c = 0x158; local_1c != 0; local_1c--)
	{
		*local_18 = 0;
		local_18++;
	}
	local_20 = &DAT_05bafd00;
	for (local_24 = 0x60; local_24 != 0; local_24--)
	{
		*(signed char *)local_20 = 0;
		local_20 = (int *)((char *)local_20 + 1);
	}
	local_28 = &DAT_05bafd50;
	for (local_2cg = 0x200; local_2cg != 0; local_2cg--)
	{
		*(signed char *)local_28 = 0;
		local_28 = (int *)((char *)local_28 + 1);
	}
	local_30j = &DAT_05baff50;
	for (local_34l = 0x158; local_34l != 0; local_34l--)
	{
		*(signed char *)local_30j = 0;
		local_30j = (int *)((char *)local_30j + 1);
	}
	local_38g = &seqTable[8];
	for (local_3cj = 0x200; local_3cj != 0; local_3cj--)
	{
		local_38g->time = 0;
		local_38g = (struct SEQUENCE *)&local_38g->emerald;
	}
	FUN_004f4b70();
	SeqPlayable(0);
	EV_Init();
	evfade = 0;
}

// FUNCTION: SADX 0x004f4b70
void FUN_004f4b70(void)
{
	pCurSequence = 0;
	pCurSection = 0;
}

// FUNCTION: SADX 0x004f4b90
void SeqRun()
{
	slSeqRunning = 1;
}

// FUNCTION: SADX 0x004f4ba0
void SeqStop()
{
	slSeqRunning = 0;
}

// FUNCTION: SADX 0x004f4bb0
long FUN_004f4bb0()
{
	return slSeqRunning;
}

// FUNCTION: SADX 0x004f4bc0
void SeqSetPlayer(int no)
{
	if (FUN_004f4bb0() == 0)
	{
		return;
	}
	if (flgPlayingSuperSonic != 0)
	{
		SeqSetFlag(0x58);
		ssSceneNo = 4;
	}
	else
	{
		SeqClrFlag(0x58);
		ssSceneNo = (short)no;
	}
	pCurSequence = &seqTable[ssSceneNo];
	pCurSectionList = SeqGetSectionList(ssSceneNo);
}

// FUNCTION: SADX 0x004f4c40
void SeqSetSection(int sec)
{
	if (FUN_004f4bb0() == 0)
		return;
	if (pCurSectionList == 0)
		return;
	if (pCurSequence->seqno == 0 && pCurSequence->sec == 0)
	{
		struct SEQ_SECTIONTBL *local_8 = &pCurSectionList[pCurSequence->sec];
		SetEntranceNumber((signed char)local_8->entrance);
		SetStageNumber(local_8->stg, local_8->act);
		pCurSequence->stage = (local_8->stg << 8) | local_8->act;
		pCurSequence->nextsec = local_8->entrance;
		pCurSequence->destination = (short)((ssStageNumber << 8) | ssActNumber);
	}
	else if (pCurSequence->sec < 0)
	{
		if (ssSceneNo == 4)
		{
			SeqResetLastScenario();
		}
		else
		{
			SetEntranceNumber(0);
			SetStageNumber(0x1a, 3);
		}
	}
	else
	{
		SetStageNumber((unsigned char)((pCurSequence->stage) >> 8), (unsigned char)((pCurSequence->stage) & 0xff));
		SetEntranceNumber((signed char)pCurSequence->nextsec);
	}
	slEventBossName = 0xffffffff;
	if (GetPlayerNumber() == 0 && (unsigned char)seqVars[131] == 1 && (unsigned char)seqVars[132] == 0 && (unsigned char)seqVars[141] == 1)
	{
		SetEntranceNumber(0);
		SetStageNumber(0x1a, 2);
	}
	if (GetPlayerNumber() == 6 && seqVars[391] == 0 && seqVars[393] == 1)
	{
		SetEntranceNumber(0);
		SetStageNumber(0x20, 0);
	}
}

// FUNCTION: SADX 0x004f4e10
void SeqInitStage()
{
	struct SEQ_SECTIONTBL *local_10;
	int local_ci;
	unsigned char *local_8g;

	local_8g = seqVars;
	for (local_ci = 0; local_ci < 0x40; local_ci++)
	{
		*local_8g = 0;
		local_8g++;
	}
	slSeqSleepCounter = 0;
	pCurSection = 0;
	if (FUN_004f4bb0() == 0)
	{
		return;
	}
	if (pCurSequence == 0)
	{
		return;
	}
	if (pCurSequence->sec < 0)
	{
		return;
	}
	if (chk_advstage() == 0)
	{
		return;
	}
	local_10 = pCurSectionList + pCurSequence->sec;
	pCurSection = local_10->psec;
	if (pCurSequence->seqno < 0)
	{
		pCurSequence->seqno = 0;
		pCurSequence->destination = local_10->stg << 8 | local_10->act;
	}
	if (slEventBossName != -1)
	{
		CreateElementalTask(2, 1, EventBossExecutor);
	}
	if (pCurSection->init != 0)
	{
		pCurSection->init();
	}
}

// FUNCTION: SADX 0x004f4f20
int chk_advstage()
{
	int local_8;

	local_8 = pCurSectionList[(short)pCurSequence->sec].stg;
	switch (((ssStageNumber << 8 | ssActNumber) >> 8))
	{
		case 0x1a:
			return local_8 == 0x1a;
		case 0x1d:
		case 0x20:
			return local_8 == 0x1d || local_8 == 0x20;
		case 0x21:
			return local_8 == 0x21;
		case 0x22:
			return local_8 == 0x22;
	}
	return 0;
}

// FUNCTION: SADX 0x004f4fe0
void SeqCtrl()
{
	int *local_10;
	int local_ci;
	int local_8g;

	seqReturnedValue = 0;
	if (slSeqSleepCounter++ < 2)
	{
		return;
	}
	if (FUN_004f4bb0() == 0)
	{
		return;
	}
	if (pCurSequence == 0)
	{
		return;
	}
	if (pCurSection == 0)
	{
		return;
	}
	if (PlayableWait() != 0)
	{
		return;
	}
	if (EV_CheckCansel() != 0)
	{
		return;
	}
	if (pCurSequence->destination != 0xffff && (ssStageNumber << 8 | ssActNumber) != pCurSequence->destination)
	{
		return;
	}
	else
	{
		pCurSequence->destination = 0xffff;
	}
	if (pCurSequence->sec == -1)
	{
		seqReturnedValue = 1;
	}
	if (evfade != 0)
	{
		evfade--;
		if (evfade == 1)
		{
			EV_Load2(evno);
			EV_Exec2();
			local_ci = 0;
			local_10 = evfadeintbl;
			while (*local_10 >= 0 || local_ci != 0)
			{
				if (evno == *local_10)
				{
					local_ci = -1;
					break;
				}
				local_10++;
			}
			if (local_ci != 0)
			{
				CreateElementalTask(2, 5, SeqTaskFadeIn);
			}
			else
			{
				pause_flg = 0;
			}
			evfade = 0;
			local_8g = pCurSequence->seqno;
			pCurSection->main(pCurSequence->seqno);
			if (pCurSequence->seqno != -1 && local_8g == pCurSequence->seqno)
			{
				SeqNext();
			}
		}
		return;
	}
	pCurSection->main(pCurSequence->seqno);
}

// FUNCTION: SADX 0x004f51d0
void SeqSave()
{
	if (pCurSequence != 0)
	{
		pCurSequence->stage = (short)(ssStageNumber << 8 | ssActNumber);
		pCurSequence->nextsec = GetEntranceNumber();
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

// FUNCTION: SADX 0x004f5230
void SeqNext()
{
	if (pCurSequence->seqno < 0)
	{
		return;
	}
	if (evfade != 0)
	{
		return;
	}
	(pCurSequence->seqno)++;
}

// STUB: SADX 0x004f5270
void SeqEndSection()
{
}

// FUNCTION: SADX 0x004f52e0
void SeqEvent(long no)
{
	int local_8g;
	int *local_cj;
	int local_10m;
	int *local_14;
	if (EV_CheckExec(no) != 0)
	{
		return;
	}
	local_8g = 0;
	if (evfade != 0)
	{
		return;
	}
	local_cj = evfadeouttbl;
	while (*local_cj >= 0 || local_8g != 0)
	{
		if (no == *local_cj)
		{
			local_8g = -1;
			break;
		}
		local_cj++;
	}
	if (local_8g != 0)
	{
		CreateElementalTask(2, 5, SeqTaskFadeOut);
		PadReadOff();
		evfade = 0x12;
		evno = no;
	}
	else
	{
		evfade = 0;
	}
	if (evfade == 0)
	{
		EV_Load2(no);
		EV_Exec2();
		local_10m = 0;
		local_14 = evfadeintbl;
		while (*local_14 >= 0 || local_10m != 0)
		{
			if (evno == *local_14)
			{
				local_10m = -1;
				break;
			}
			local_14++;
		}
		if (local_10m != 0)
		{
			CreateElementalTask(2, 5, SeqTaskFadeIn);
		}
		else
		{
			pause_flg = 0;
		}
	}
}

// FUNCTION: SADX 0x004f5400
void SeqSetTime(long time)
{
	if (pCurSequence != 0)
	{
		pCurSequence->time = (char)time;
	}
}

// FUNCTION: SADX 0x004f5420
long SeqGetTime()
{
	if (pCurSequence == 0)
	{
		if (GB_demoevent == 0x12)
		{
			return 1;
		}
		else
		{
			return 0;
		}
	}
	return pCurSequence->time;
}

// FUNCTION: SADX 0x004f5450
long SeqCheckPlayable(long playerno)
{
	switch (playerno)
	{
		case 0:
			return seqVars[65];
		case 2:
			return seqVars[66];
		case 3:
			return seqVars[67];
		case 5:
			return seqVars[68];
		case 6:
			return seqVars[69];
		case 7:
			return seqVars[70];
	}
	return 0;
}

// FUNCTION: SADX 0x004f54d0
void SeqPlayable(long playerno)
{
	switch (playerno)
	{
		case 0:
			seqVars[65] = 1;
			break;
		case 2:
			seqVars[66] = 1;
			break;
		case 3:
			seqVars[67] = 1;
			break;
		case 5:
			seqVars[68] = 1;
			break;
		case 6:
			seqVars[69] = 1;
			break;
		case 7:
			seqVars[70] = 1;
			break;
	}
}

// FUNCTION: SADX 0x004f5550
void SeqSetFlag(long no)
{
	seqVars[no] = 1;
}

// FUNCTION: SADX 0x004f5560
void SeqClrFlag(long no)
{
	seqVars[no] = 0;
}

// FUNCTION: SADX 0x004f5570
long SeqCheckFlag(long no)
{
	return (long)((unsigned char)*(unsigned char *)(seqVars + no) != 0);
}

// FUNCTION: SADX 0x004f5590
long SeqCheckStage(long stg, long act)
{
	int local_8g;
	local_8g = (stg << 8) | act;
	if (((ssStageNumber << 8) | ssActNumber) != local_8g)
	{
		pCurSequence->destination = (short)local_8g;
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x004f55e0
void SeqChangeStage(long stg, long act)
{
	ChangeStageWithFadeOut((unsigned char)stg, (unsigned char)act);
}

// FUNCTION: SADX 0x004f5600
long SeqCheckNextStage(unsigned char stg, unsigned char act)
{
	pCurSequence->destination = 0xffff;
	return GetNextStageNumber() == ((stg << 8) | act);
}

// FUNCTION: SADX 0x004f5640
void EventBossExecutor(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	switch (local_8->mode)
	{
		case 0:
			ADX_Close();
			EV_PcNpcEnd();
			dsLoadEVBossSound();
			local_8->mode = 1;
		case 1:
			if (GetPlayerTaskPointer(0) != 0)
			{
				DAT_05bafd1c.type = (enum EVBOSS_TYPE)plboss_equ[plboss_type][0];
				DAT_05bafd1c.player_tp = GetPlayerTaskPointer(0);
				DAT_05bafd1c.boss_tp = 0;
				DAT_05bafd1c.exec = 0;
				DAT_05bafd1c.exit = plboss_destruct;
				EV_CreateBossPlayerTask(&DAT_05bafd1c);
				EV_CreateBossController(&DAT_05bafd1c);
				local_8->mode = 2;
			}
			break;
		case 2:
			local_8->mode = 3;
			break;
		case 3:
			FreeTask(tp);
			break;
	}
}

// FUNCTION: SADX 0x004f5720
void plboss_destruct(struct task *tp)
{
	ADX_Close();
	if (GetBossPlayerResult() == 1)
	{
		SeqSetFlag(plboss_equ[plboss_type][1]);
		slEventBossName = 0xffffffff;
	}
	EV_FreeBossPlayerTask(&DAT_05bafd1c);
	dsReloadEVBossSound();
}

// FUNCTION: SADX 0x004f5770
void SeqExecBossPlayer(long type)
{
	slEventBossName = plboss_name[type];
	plboss_type = type;
	CreateElementalTask(2, 1, EventBossExecutor);
}

// FUNCTION: SADX 0x004f57a0
long SeqCheckClearAction(long stg)
{
	return flgCompletedActionStage[GetPlayerNumber()][stg] != 0;
}

// FUNCTION: SADX 0x004f57c0
void SeqSetClearActionFlag(long stg)
{
	struct SEQ_CLEAR_EQUIV *local_8;

	local_8 = actionEquivTable[GetPlayerNumber()];
	while (local_8->stageno != -1)
	{
		if (local_8->stageno == stg)
		{
			SeqSetFlag(local_8->flagno);
			return;
		}
		local_8 = (struct SEQ_CLEAR_EQUIV *)((char *)local_8 + 4);
	}
}

// FUNCTION: SADX 0x004f5810
long CheckEggCarrierInTheSea(void)
{
	return SeqCheckFlag(flgEggCarrierInTheSea[GetPlayerNumber()]);
}

// FUNCTION: SADX 0x004f5830
void EV_PcNpcInit()
{
	if (GB_demomode != 0)
		return;
	switch (((ssStageNumber << 8 | ssActNumber) >> 8) & 0xff)
	{
		case 0x1a:
			SSPcInit();
			break;
		case 0x1d:
			ECPcSet();
			break;
		case 0x20:
			EC_CPcSet();
			break;
		case 0x21:
			MRPcInit();
			break;
		case 0x22:
			PASTPcInit();
			break;
	}
}

// FUNCTION: SADX 0x004f58c0
void EV_PcNpcEnd()
{
	switch (((ssStageNumber << 8 | ssActNumber) >> 8) & 0xff)
	{
		case 0x1a:
			SSPcEnd();
			break;
		case 0x1d:
			ECPcDelete();
			break;
		case 0x20:
			EC_CPcDelete();
			break;
		case 0x21:
			MRPcEnd();
			break;
		case 0x22:
			PASTPcEnd();
			break;
	}
}

// FUNCTION: SADX 0x004f5950
void SeqTaskFadeIn(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (canselcansel != 0)
	{
		local_8->mode = 2;
	}
	switch (local_8->mode)
	{
		case 0:
			tp->disp = DisplayFade;
			tp->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
			local_8->mode = 1;
			local_8->value.f = 255.0;
			break;
		case 1:
			pause_flg = 0;
			DisplayFade(tp);
			local_8->value.f -= 16.0;
			if (local_8->value.f < 0.0)
			{
				local_8->value.f = 0.0;
				local_8->mode = 2;
			}
			break;
		case 2:
			FreeTask(tp);
			break;
	}
}

// FUNCTION: SADX 0x004f5a10
void DisplayFade(struct task *tp)
{
	float local_14;
	float local_10;
	int local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	local_14 = ScreenRaitoX * 640.0f;
	local_10 = ScreenRaitoY * 480.0f;
	local_ci = (unsigned char)local_8g->value.f << 0x18;
	late_DrawBoxFill2D(0.0f, 0.0f, local_14, local_10, 22047.0f, local_ci, 4);
}

// FUNCTION: SADX 0x004f5ac0
void SeqTaskFadeOut(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	switch (local_8->mode)
	{
		case 0:
			tp->disp = DisplayFade;
			tp->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
			local_8->mode = 1;
			local_8->value.f = 15.0;
		case 1:
			DisplayFade(tp);
			local_8->value.f += 16.0;
			if (local_8->value.f > 255.0)
			{
				local_8->value.f = 255.0;
				local_8->mode = 2;
				pause_flg = 1;
			}
			break;
		case 2:
			DisplayFade(tp);
			FreeTask(tp);
			break;
	}
}

// FUNCTION: SADX 0x004f5ee0
void SeqResetLastScenario()
{
	int local_8g;
	struct SEQ_SECTIONTBL *local_cg;
	pCurSequence->sec = 0;
	pCurSequence->seqno = 0;
	local_cg = pCurSectionList;
	SetEntranceNumber((signed char)local_cg->entrance);
	SetStageNumber(local_cg->stg, local_cg->act);
	pCurSequence->destination = (short)(ssStageNumber << 8 | ssActNumber);
	for (local_8g = 0; last_eventlist[local_8g] != 0; local_8g++)
	{
		evExecFlag[last_eventlist[local_8g]] = 0;
	}
}
