#include "decls.h"
#include "../int.h"
extern int SummaryFlag;
extern int SummaryMode;
extern float DAT_05b360cc;
extern int pause_flg;

// GLOBAL: SADX 0x02346a00
static unsigned char DAT_02346a00[7] = {94, 93, 92, 89, 90, 91, 20};

// FUNCTION: SADX 0x004947b0
long SummaryExit(void *Param)
{
	npSetZCompareMode(1);
	pause_flg = 1;
	ADX_Close();
	GenocideTask();
	LoopTask();
	FUN_007d21b0((void *)1);
	pause_flg = 0;
	return 0;
}

// FUNCTION: SADX 0x00494950
void SummaryTaskDestructor(struct task *tp)
{
	struct anywk *var1 = tp->awp;
	if (var1 != 0)
	{
		if (*(int *)((char *)var1 + 0x28) != 0)
		{
			MSG_Close((struct MSGC *)var1);
		}
		if (*(void (**)(void))((char *)var1 + 0x17c) != 0)
		{
			(*(void (**)(void))((char *)var1 + 0x17c))();
		}
		Free(var1);
		tp->awp = 0;
	}
	SummaryFlag |= 1;
}

// FUNCTION: SADX 0x00494b30
void SummaryBgmTask(struct task *tp)
{
	int iVar1;
	iVar1 = GetAdvertisePlayerNumber((unsigned char)GetPlayerNumber());
	if (iVar1 != -1)
	{
		BGM_Play(DAT_02346a00[iVar1]);
	}
	FreeTask(tp);
}

// FUNCTION: SADX 0x00494de0
long SummaryLoop(void *Param)
{
	struct SUMMARY_TASK_PARAM param;

	if (SummaryMode == 4)
	{
		return 1;
	}
	npSetZCompareMode(7);
	GetSwitchData();
	PadReadOn();
	LoopTask();
	DisplayTask();
	switch (SummaryMode)
	{
	case 0:
		ghSetFadeFlag(1);
		DAT_05b360cc -= 0.05f;
		if (DAT_05b360cc <= 0.0f)
		{
			DAT_05b360cc = 0.0f;
			SummaryMode = 1;
			param.task_level = 5;
			param.init_callback = NULL;
			param.main_callback = NULL;
			param.exit_callback = NULL;
			calcvsyncsyoriochi();
			param.chara_no = GetAdvertisePlayerNumber((unsigned char)GetPlayerNumber());
			param.event_flag = 0;
			CreateSummaryTask(&param);
		}
		ghFade(DAT_05b360cc);
		break;
	case 1:
		ghSetFadeFlag(0);
		if ((SummaryFlag & 1) || IsSOCAVAPress(0, 0xc))
		{
			SummaryFlag &= ~1;
			DAT_05b360cc = 0.0f;
			SummaryMode = 2;
		}
		break;
	case 2:
		ghSetFadeFlag(1);
		DAT_05b360cc += 0.05f;
		if (DAT_05b360cc >= 1.0f)
		{
			DAT_05b360cc = 1.0f;
			SummaryMode = 3;
		}
		ghFade(DAT_05b360cc);
		break;
	case 3:
		ghSetFadeFlag(1);
		DAT_05b360cc = 1.0f;
		ghFade(DAT_05b360cc);
		SummaryExit(NULL);
		if (SummaryFlag & 2)
		{
			return -1;
		}
		SummaryMode = 4;
		return 1;
	}
	if (FUN_004c39c0(0))
	{
		npSetZCompareMode(1);
		pause_flg = 1;
		ADX_Close();
		GenocideTask();
		LoopTask();
		FUN_007d21b0((void *)1);
		pause_flg = 0;
		return -2;
	}
	return 0;
}
