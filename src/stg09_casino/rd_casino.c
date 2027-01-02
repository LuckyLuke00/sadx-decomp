#include "decls.h"
#include <string.h>
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
void late_DisplayBalls();
extern struct NJS_TEXLIST texlist_balls;
extern struct NJS_TEXLIST texlist_obj_casino;
extern struct NJS_TEXLIST texlist_obj_casino2;
extern struct NJS_TEXLIST texlist_obj_casino8;
extern struct NJS_TEXLIST texlist_obj_casino9;
extern struct ___stcFog gFog;
extern struct ___stcClip gClipMap;
extern struct NJS_POINT3 gSkyScale;
extern struct ___stcClip gClipSky;
extern int ClipLevel;
extern struct ___stcFog *pFogTable_Stg09[4];
extern struct ___stcClip *pClipSky_Stg09[4];
extern struct ___stcClip *pClipMap_Stg09[4];
extern struct NJS_POINT3 *pScale_Stg09[4];
extern short ssActNumber;
extern unsigned long PinballFlag;
extern unsigned char BallNum;
extern struct taskwk *playertwp[8];
extern int pause_flg;
extern long RdCasino_JumpAct;
extern unsigned char OldActNum;

extern long KinkaiNum;
extern unsigned char OldActNum;
extern unsigned char AmyFourCounter;
extern unsigned char LineKnucklesCounter;
extern unsigned char ThreeCardCounter;
extern unsigned char FullHouseCounter;
extern unsigned char StraightCounter;
extern unsigned char CardStack[5];
extern unsigned char CardCounter;
extern unsigned char BallNum;
extern unsigned char BlueChip;
extern unsigned char IdeaNum;
extern unsigned char PinballCameraMode;
extern unsigned long PinballFlag;

// FUNCTION: SADX 0x00869bc0
void FUN_00869bc0()
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Stg09[local_8][ClipLevel];
	gClipSky = pClipSky_Stg09[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Stg09[local_8][ClipLevel];
	gSkyScale = pScale_Stg09[local_8][ClipLevel];
}

// FUNCTION: SADX 0x00869c70
void CasinoBgmControl(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (EV_CheckCansel() == 0)
	{
		var1->btimer--;
		if (var1->btimer == 0)
		{
			ADXTaskInit();
			BGM_Play(var1->mode);
			DestroyTask(tp);
		}
	}
}

// FUNCTION: SADX 0x00869cb0
void ReleaseTextureOnCasino(long No)
{
	if (No == 0)
	{
		if ((PinballFlag & 0x40000000) != 0)
		{
			PinballFlag &= 0xbfffffff;
			late_ReleaseTexture(&texlist_obj_casino9);
		}
		if ((PinballFlag & 0x80000000) != 0)
		{
			PinballFlag &= 0x7fffffff;
			late_ReleaseTexture(&texlist_obj_casino8);
		}
	}
	else
	{
		if ((PinballFlag & 0x10000000) != 0)
		{
			PinballFlag &= 0xefffffff;
			late_ReleaseTexture(&texlist_obj_casino);
			late_ReleaseTexture(&texlist_balls);
		}
		if ((PinballFlag & 0x20000000) != 0)
		{
			PinballFlag &= 0xdfffffff;
			late_ReleaseTexture(&texlist_obj_casino2);
			late_ReleaseTexture(&texlist_balls);
		}
	}
}

// FUNCTION: SADX 0x00869d60
void RdCasinoCheckAct1toAct3(struct task *tp)
{
	if (ChkGameMode() == 0)
	{
		return;
	}
	if (GetPlayerCharacterName(0) == 3)
	{
		return;
	}
	if (RdCasino_JumpAct != 3)
	{
		return;
	}
	ADX_Close();
	if (PinballFlag & 0x40000000)
	{
		PinballFlag &= 0xbfffffff;
		late_ReleaseTexture(&texlist_obj_casino9);
	}
	if (PinballFlag & 0x80000000)
	{
		PinballFlag &= 0x7fffffff;
		late_ReleaseTexture(&texlist_obj_casino8);
	}
	pause_flg = 1;
	LandChangeStage(2);
	AddSetStage(2);
	AddCameraStage(2);
	AdvanceAct(2);
	SetPlayerInitialPosition(playertwp[0]);
	*(unsigned char *)tp->twp = 0;
	RdCasino_JumpAct = 0;
	BallNum = 3;
}

// FUNCTION: SADX 0x00869e30
void RdCasinoCheckAct1toAct4(struct task *tp)
{
	if (ChkGameMode() == 0)
	{
		return;
	}
	if (GetPlayerCharacterName(0) == 3)
	{
		return;
	}
	if (RdCasino_JumpAct != 4)
	{
		return;
	}
	ADX_Close();
	if (PinballFlag & 0x40000000)
	{
		PinballFlag &= 0xbfffffff;
		late_ReleaseTexture(&texlist_obj_casino9);
	}
	if (PinballFlag & 0x80000000)
	{
		PinballFlag &= 0x7fffffff;
		late_ReleaseTexture(&texlist_obj_casino8);
	}
	pause_flg = 1;
	LandChangeStage(3);
	AddSetStage(3);
	AddCameraStage(3);
	AdvanceAct(3);
	SetPlayerInitialPosition(playertwp[0]);
	*(unsigned char *)tp->twp = 0;
	RdCasino_JumpAct = 0;
	BallNum = 3;
}

// FUNCTION: SADX 0x00869f00
void FUN_00869f00(struct task *param_1)
{
	if (ChkGameMode() != 0 && GetPlayerCharacterName(0) != 3 && RdCasino_JumpAct == 1)
	{
		ADX_Close();
		ReleaseTextureOnCasino(1);
		LandChangeStage(-1);
		AddSetStage(-1);
		AddCameraStage(-1);
		AdvanceAct(-1);
		SetPlayerInitialPosition(playertwp[0]);
		param_1->twp->mode = 0;
		RdCasino_JumpAct = 0;
		OldActNum = 0;
	}
}

// FUNCTION: SADX 0x0086a0d0
void CasinoExit(struct task *tp)
{
	ADX_Close();
	SetViewAngle(0x31c7);
	SetUserGravityXZ(0, 0);
	if (PinballFlag & 0x40000000)
	{
		PinballFlag &= 0xbfffffff;
		late_ReleaseTexture(&texlist_obj_casino9);
	}
	if (PinballFlag & 0x80000000)
	{
		PinballFlag &= 0x7fffffff;
		late_ReleaseTexture(&texlist_obj_casino8);
	}
	if (PinballFlag & 0x10000000)
	{
		PinballFlag &= 0xefffffff;
		late_ReleaseTexture(&texlist_obj_casino);
		late_ReleaseTexture(&texlist_balls);
	}
	if (PinballFlag & 0x20000000)
	{
		PinballFlag &= 0xdfffffff;
		late_ReleaseTexture(&texlist_obj_casino2);
		late_ReleaseTexture(&texlist_balls);
	}
	___njFogDisable();
}

// FUNCTION: SADX 0x0086a190
void SetPlayerPinball(struct task *tp)
{
	short var1;
	var1 = (short)ssActNumber & 0xff;
	if (var1 == 0 || var1 == 1)
	{
		FreeTask(tp);
		return;
	}
	{
		unsigned char var2;
		var2 = tp->twp->btimer;
		tp->twp->btimer = var2 - 1;
		if (var2 != 0)
			return;
		SetInputP(0, 0x2d);
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x0086a350
void InitInitCasino()
{
	KinkaiNum = 0;
	OldActNum = 0xff;
	AmyFourCounter = 0;
	LineKnucklesCounter = 0;
	ThreeCardCounter = 0;
	FullHouseCounter = 0;
	StraightCounter = 0;
	memset(CardStack, 0, sizeof(CardStack));
	CardCounter = 0;
	BallNum = 3;
	BlueChip = 0;
	IdeaNum = 1;
	PinballCameraMode = 0;
	PinballFlag = 0;
}

// FUNCTION: SADX 0x0086a3b0
void SetObjectTexture2(long No)
{
	if (No == 0xc)
	{
		___njSetTexture(&texlist_obj_casino9);
	}
	else if (No == 0x22)
	{
		___njSetTexture(&texlist_obj_casino);
	}
	else
	{
		while (1)
		{
		}
	}
}

// FUNCTION: SADX 0x0086a550
void DisplayBalls(struct task *tp)
{
	if (tp->twp->mode == 4 || tp->twp->mode == 5)
	{
		late_SetFunc((void (__cdecl *)(void *))late_DisplayBalls, (void *)0, -1.1f, 1);
	}
}
