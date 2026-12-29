#include "decls.h"
void FUN_008a2300();
extern long sen_flag;
extern int BigAquariumFlag;
extern int BigSenFlag;

// FUNCTION: SADX 0x008a2240
void ACT1_init(struct task *tp)
{
	ADXTaskInit();
	RoundBGM_Play(0x4f);
	InitAquariumSequence();
	InitialDynamite();
	ClearAllSwitches();
	if (GetPlayerNumber() == 7)
	{
		if (BigAquariumFlag != 0)
		{
			SetSwitchOnOff(0, 1);
		}
		if (BigSenFlag != 0)
		{
			sen_flag |= 1;
		}
	}
}

// FUNCTION: SADX 0x008a2290
void FUN_008a2290()
{
	ADXTaskInit();
	RoundBGM_Play(0x50);
	InitialDynamite();
	InitBoxSwitch();
	ClearAllSwitches();
}

// FUNCTION: SADX 0x008a22b0
void FUN_008a22b0()
{
	ADXTaskInit();
	RoundBGM_Play(0x50);
	InitialDynamite();
	ClearAllSwitches();
	InitTunnelManager();
}

// FUNCTION: SADX 0x008a22d0
void FUN_008a22d0()
{
	ADXTaskInit();
	RoundBGM_Play(0x50);
	InitialDynamite();
	ClearAllSwitches();
}

// FUNCTION: SADX 0x008a22f0
void InitInitShelter()
{
	BigAquariumFlag = 0;
	BigSenFlag = 0;
}

// FUNCTION: SADX 0x008a2300
void FUN_008a2300()
{
	SetViewAngle(0x31c7);
	___njSetBackColor(0, 0, 0);
}

// STUB: SADX 0x008a23d0
void Bg_HotShelter(struct task *tp)
{
}
