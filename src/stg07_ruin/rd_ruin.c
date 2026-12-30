#include "decls.h"
extern signed char DAT_060d12b6;
extern short DAT_060d12b4;
extern struct taskwk *playertwp[8];
void SetSwitchOnOff(unsigned int ID, int OnOff);
int GetSwitchOnOff(unsigned int ID);
void SetLineringEffect(long on);
static void ExecuteBg(struct task *tp);
static void DisplayBg(struct task *tp);
static void DestructBg(struct task *tp);

// FUNCTION: SADX 0x0084ea40
void RuinBgmControl(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->btimer--;
	if (var1->btimer == 0)
	{
		ADXTaskInit();
		BGM_Play(var1->mode);
		DestroyTask(tp);
	}
}

// FUNCTION: SADX 0x0084eb00
void FUN_0084eb00(struct task *param_1)
{
	struct taskwk *var1;
	float var2;
	var1 = playertwp[0];
	var2 = njSqrt((-2421.0 - var1->pos.y) * (-2421.0 - var1->pos.y) + (6441.0 - var1->pos.x) * (6441.0 - var1->pos.x) + (1162.0 - var1->pos.z) * (1162.0 - var1->pos.z));
	if (var2 < 50.0)
	{
		ADX_Close();
		LandChangeStage(1);
		AddSetStage(1);
		AddCameraStage(1);
		AdvanceAct(1);
		SetPlayerInitialPosition(playertwp[0]);
		param_1->twp->mode = 0;
	}
}

// FUNCTION: SADX 0x0084ec10
void LongLineRingExec()
{
	switch (DAT_060d12b6)
	{
		case 0:
			if (GetSwitchOnOff(2) != 0)
			{
				DAT_060d12b6 = 1;
				DAT_060d12b4 = 0;
			}
			break;
		case 1:
			if (playertwp[0]->pos.x < 7600.0)
			{
				SetSwitchOnOff(3, 1);
				SetLineringEffect(0);
				DAT_060d12b6 = 2;
			}
			else
			{
				DAT_060d12b4++;
				if (DAT_060d12b4 > 600)
				{
					DAT_060d12b4 = 0;
					SetLineringEffect(1);
					SetSwitchOnOff(3, 0);
					DAT_060d12b6 = 0;
				}
			}
			break;
		case 2:
			DAT_060d12b4++;
			if (DAT_060d12b4 > 600)
			{
				DAT_060d12b4 = 0;
				SetLineringEffect(1);
				DAT_060d12b6 = 0;
			}
			SetSwitchOnOff(3, 0);
			break;
	}
}

// STUB: SADX 0x0084edb0
static void DestructBg(struct task *tp)
{
}

// STUB: SADX 0x0084ee80
static void DisplayBg(struct task *tp)
{
}

// STUB: SADX 0x0084f5c0
static void ExecuteBg(struct task *tp)
{
}

// FUNCTION: SADX 0x0084f640
void Bg_Ruin(struct task *tp)
{
	tp->exec = ExecuteBg;
	tp->disp = DisplayBg;
	tp->dest = DestructBg;
}
