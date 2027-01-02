#include "decls.h"
#include "../advertise.h"
#include "../SteamManager.h"
extern unsigned char DAT_05cd14e1;
extern unsigned char DAT_05cd14ed;
extern struct SAVE_DATA SaveData[3];
extern char flgCompletedActionStage[8][43];
extern bool blMetalSonicChk;
extern class SOCRender *g_pSOCRender;
unsigned char FUN_0056f450(void);
void SetPlayerNumber(unsigned short pno);
unsigned char FUN_0059dc20(int param_1);

// GLOBAL: SADX 0x00990e2c
struct AvaStgActPrmT DAT_00990e2c[7];
extern int DAT_00990ecc[7];
extern unsigned char DAT_05cd14ea;
int AvaCheckMetalSonic();
extern struct ADVERTISE_WORK AdvertiseWork;
extern int GB_vmsdisable;
extern unsigned char SaveReady;
void CreateSaveData();
int AvaGetEndingEnable(enum AvaCharEnum chnum);
unsigned char FUN_0059db20(int param_1);
extern struct AvaCmnPrmT AvaCmnPrm;

// FUNCTION: SADX 0x0059db00
void InitAvaCmnPrm()
{
	AvaCmnPrm.StgAct.Stg = 0;
	AvaCmnPrm.StgAct.Act = 0;
}

// FUNCTION: SADX 0x0059db20
unsigned char FUN_0059db20(int param_1)
{
	struct AvaStgActPrmT *local_cg = &StageNoTblPtrs[param_1];
	unsigned char local_6h = 0;
	unsigned char local_5i;
	if (AdvertiseWork.flags[0])
	{
		return local_cg->Num;
	}
	local_5i = 0;
	if (flgCompletedActionStage[PlayerNoTbl[param_1]][local_cg->StgActPtr[local_5i].Stg])
	{
		for (local_5i = 1; local_5i < local_cg->Num; local_5i++)
		{
			if (flgCompletedActionStage[PlayerNoTbl[param_1]][local_cg->StgActPtr[local_5i].Stg])
			{
				local_6h++;
			}
		}
		local_5i = local_cg->Num - 1;
		if (flgCompletedActionStage[PlayerNoTbl[DAT_05cd14ed]][local_cg->StgActPtr[local_5i].Stg])
		{
			local_6h = local_cg->Num;
		}
	}
	return local_6h;
}

// FUNCTION: SADX 0x0059dc20
unsigned char FUN_0059dc20(int param_1)
{
	struct AvaStgActPrmT *local_cg = &DAT_00990e2c[param_1];
	unsigned char local_6h = 0;
	unsigned char local_5i;
	for (local_5i = 0; local_5i < local_cg->Num; local_5i++)
	{
		if (flgCompletedActionStage[PlayerNoTbl[param_1]][local_cg->StgActPtr[local_5i].Stg] || AdvertiseWork.flags[0])
		{
			local_6h++;
		}
	}
	return local_6h;
}

// FUNCTION: SADX 0x0059dca0
unsigned char GetEnableTrialActNumAll()
{
	unsigned char local_9 = 0;
	int local_8g;
	for (local_8g = 0; local_8g < 6; local_8g++)
	{
		local_9 += FUN_0059db20(local_8g);
	}
	return local_9;
}

// FUNCTION: SADX 0x0059dcf0
unsigned char GetEnableMiniGameNumAll()
{
	unsigned char local_9 = 0;
	int local_8g;
	for (local_8g = 0; local_8g < 6; local_8g++)
	{
		local_9 += FUN_0059dc20(local_8g);
	}
	return local_9;
}

// FUNCTION: SADX 0x0059dd40
void GetTrialActNowAvaStgActPrm(struct AvaStgActPrmT *stgactprmptr)
{
	struct AvaStgActPrmT *local_cg = &StageNoTblPtrs[DAT_05cd14ed];
	unsigned char local_6h = 0;
	unsigned char local_5i;
	unsigned char local_d;
	if (AdvertiseWork.flags[0])
	{
		for (local_5i = 0; local_5i < local_cg->Num; local_5i++)
		{
			stgactprmptr->StgActPtr[local_6h] = local_cg->StgActPtr[local_5i];
			local_6h++;
		}
		stgactprmptr->Num = local_6h;
		return;
	}
	local_5i = 0;
	local_d = (unsigned char)PlayerNoTbl[DAT_05cd14ed];
	if (flgCompletedActionStage[local_d][local_cg->StgActPtr[local_5i].Stg])
	{
		for (local_5i = 1; local_5i < local_cg->Num; local_5i++)
		{
			if (flgCompletedActionStage[local_d][local_cg->StgActPtr[local_5i].Stg])
			{
				stgactprmptr->StgActPtr[local_6h] = local_cg->StgActPtr[local_5i - 1];
				local_6h++;
			}
		}
		local_5i = local_cg->Num - 1;
		if (flgCompletedActionStage[local_d][local_cg->StgActPtr[local_5i].Stg])
		{
			stgactprmptr->StgActPtr[local_6h] = local_cg->StgActPtr[local_5i];
			local_6h = local_cg->Num;
		}
	}
	stgactprmptr->Num = local_6h;
}

// FUNCTION: SADX 0x0059deb0
void GetMiniGameNowAvaStgActPrm(struct AvaStgActPrmT *stgactprmptr)
{
	struct AvaStgActPrmT *local_cg = &DAT_00990e2c[DAT_05cd14ed];
	unsigned char local_6h = 0;
	unsigned char local_5i;
	for (local_5i = 0; local_5i < local_cg->Num; local_5i++)
	{
		if (flgCompletedActionStage[PlayerNoTbl[DAT_05cd14ed]][local_cg->StgActPtr[local_5i].Stg] || AdvertiseWork.flags[0])
		{
			stgactprmptr->StgActPtr[local_6h] = local_cg->StgActPtr[local_5i];
			local_6h++;
		}
	}
	stgactprmptr->Num = local_6h;
}

// FUNCTION: SADX 0x0059df60
long GetEachCharEnable(enum AvaCharEnum chnum)
{
	long rt;
	if (AdvertiseWork.flags[0])
	{
		return 1;
	}
	switch (chnum)
	{
		case AVA_SONIC:
			rt = SeqCheckFlag(0x41);
			break;
		case AVA_MILES:
			rt = SeqCheckFlag(0x42);
			break;
		case AVA_KNUCKLES:
			rt = SeqCheckFlag(0x43);
			break;
		case AVA_AMY:
			rt = SeqCheckFlag(0x44);
			break;
		case AVA_BIG:
			rt = SeqCheckFlag(0x46);
			break;
		case AVA_E_102:
			rt = SeqCheckFlag(0x45);
			break;
		case AVA_METALSONIC:
			if (DAT_05cd14ea == 1)
			{
				rt = AvaCheckMetalSonic();
			}
			else
			{
				rt = SeqCheckFlag(0x47);
			}
			break;
	}
	return rt;
}

// FUNCTION: SADX 0x0059e040
int FUN_0059e040(enum AvaCharEnum param_1)
{
	if (AdvertiseWork.flags[0])
	{
		return 1;
	}
	if (!GetEachCharEnable(param_1))
	{
		return 0;
	}
	if (param_1 == AVA_SUPERSONIC)
	{
		return 1;
	}
	if (DAT_05cd14e1 == 0)
	{
		if (flgCompletedActionStage[PlayerNoTbl[param_1]][StageNoTblPtrs[param_1].StgActPtr[1].Stg])
		{
			return 1;
		}
	}
	else
	{
		return FUN_0059dc20(param_1) != 0;
	}
	return 0;
}

// FUNCTION: SADX 0x0059e0d0
int AvaGetEndingEnable(enum AvaCharEnum chnum)
{
	if (AdvertiseWork.flags[0] != 0)
	{
		return 1;
	}
	if (SeqCheckFlag(DAT_00990ecc[chnum]) != 0)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0059e110
int AvaGetTrialEnable()
{
	unsigned char local_5;
	if (AdvertiseWork.flags[0])
	{
		return 1;
	}
	for (local_5 = 0; local_5 < AVA_SUPERSONIC; local_5++)
	{
		if (GetEachCharEnable((enum AvaCharEnum)local_5))
		{
			if (local_5 == AVA_SUPERSONIC)
			{
				return 1;
			}
			if (flgCompletedActionStage[PlayerNoTbl[local_5]][StageNoTblPtrs[local_5].StgActPtr[1].Stg])
			{
				return 1;
			}
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0059e1a0
int AvaGetMissionEnable()
{
	unsigned char local_5;
	if (AdvertiseWork.flags[0])
	{
		return 1;
	}
	for (local_5 = 0; local_5 < AVA_SUPERSONIC; local_5++)
	{
		if (AvaGetEndingEnable((enum AvaCharEnum)local_5))
		{
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0059e1f0
int AvaGetPutiEnable()
{
	if (AdvertiseWork.flags[0])
	{
		return 1;
	}
	if (GetTotalNumberEmblem(SaveData) >= 20 || FUN_0056f450() >= 20)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0059e230
int AvaCheckMetalSonic()
{
	int local_8;
	if (AdvertiseWork.flags[0])
	{
		return 1;
	}
	local_8 = SeqCheckFlag(0x59);
	if (local_8 == 0 && AvaGetTotalNumberEmblem() >= 130)
	{
		if (!blMetalSonicChk)
		{
			STEAM::StatsAchievementsManager::FUN_00418a40()->FUN_00419040(12);
			blMetalSonicChk = true;
		}
		EnableMetalSonic();
		local_8 = 1;
	}
	return local_8;
}

// FUNCTION: SADX 0x0059e2a0
void SetGblPlayerAndStage()
{
	struct AvaCmnPrmT *local_8g = &AvaCmnPrm;
	struct AvaStgActT local_cg;
	evMessageOn = AvaGetOnseiSettei() ? 0 : 1;
	gu8flgPlayingMetalSonic = 0;
	flgPlayingSuperSonic = 0;
	if (DAT_05cd14ea == 1)
	{
		if (DAT_05cd14ed == AVA_METALSONIC)
		{
			gu8flgPlayingMetalSonic = 1;
		}
	}
	else if (DAT_05cd14ed == AVA_SUPERSONIC)
	{
		flgPlayingSuperSonic = 1;
	}
	SetPlayerNumber(PlayerNoTbl[DAT_05cd14ed]);
	local_cg = AvaCmnPrm.StgAct;
	if (DAT_05cd14e1)
	{
		switch (DAT_05cd14ed)
		{
		case AVA_SONIC:
		case AVA_SUPERSONIC:
			if (local_cg.Stg == 0x16)
			{
				local_cg.Stg = 0xf;
				local_cg.Act = 0;
			}
			break;
		case AVA_MILES:
			if (local_cg.Stg == 0x15)
			{
				local_cg.Stg = 0x14;
				local_cg.Act = 0;
			}
			break;
		case AVA_KNUCKLES:
			if (local_cg.Stg == 0x12)
			{
				local_cg.Stg = 0x10;
				local_cg.Act = 0;
			}
			break;
		case AVA_E_102:
			if (local_cg.Stg == 0x19)
			{
				local_cg.Stg = 0x18;
				local_cg.Act = 0;
			}
			break;
		}
	}
	SetStageNumber(local_cg.Stg, local_cg.Act);
	ReleaseAllPlayersTexture();
}

// FUNCTION: SADX 0x0059e3d0
void AvaInitFiles()
{
	SeqInit();
	CreateInitData();
}

// FUNCTION: SADX 0x0059e3e0
int AvaSaveFiles()
{
	if (GB_vmsdisable == 0)
	{
		SaveReady = 1;
	}
	else
	{
		CreateSaveData();
	}
	return 0;
}

// FUNCTION: SADX 0x0059e400
int AvaLoadFiles()
{
	return dsVMSLoadGame();
}

// FUNCTION: SADX 0x0059e410
int AvaCheckFiles()
{
	return dsVMSCheckGame();
}

// FUNCTION: SADX 0x0059e420
void AvaExtractFile()
{
	ExtractLoadData();
}

// FUNCTION: SADX 0x0059e430
unsigned long GetFadeInColFromT(float t)
{
	g_pSOCRender->SetSpecularEnable(false);
	return BetweenCol(0xffffff, 0xffffffff, t);
}

// FUNCTION: SADX 0x0059e460
unsigned long GetFadeOutColFromT(float t)
{
	g_pSOCRender->SetSpecularEnable(false);
	if (t < 0.75)
	{
		return (unsigned long)((0.75 - t) * 255.0 + 0.0 * t) << 24 | 0xff0000 | 0xff00 | 0xff;
	}
	else
	{
		return 0;
	}
}
