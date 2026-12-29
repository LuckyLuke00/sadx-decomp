#include "decls.h"
extern "C" int rand(void);
void FUN_0043ef90();
void AL_PackageSaveDataCrc();
extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
void FUN_0043ede0();
void AL_InitTreeSaveInfo();
unsigned long chRandomU32(void);
void FUN_0043eea0();
void AL_ClearItemSaveInfoList(long category);
extern long gIsAnotherGardenLoaded;
extern struct CHAO_GARDEN_INFO GardenInfoList[2];
struct CHAO_GARDEN_INFO *AL_GetCurrGardenInfo();
extern struct AL_HOLDING_ITEM_INFO HoldingItemInfo;

// FUNCTION: SADX 0x0043ed90
struct CHAO_GARDEN_INFO *AL_GetCurrGardenInfo()
{
	return &GardenInfoList[ALMC_GetSystemSlot()];
}

// FUNCTION: SADX 0x0043edb0
struct CHAO_GARDEN_INFO *AL_GetAnotherGardenInfo()
{
	return &GardenInfoList[~ALMC_GetSystemSlot() & 1];
}

// FUNCTION: SADX 0x0043edd0
struct CHAO_GARDEN_INFO *AL_GetGardenInfo2(long slot)
{
	return &GardenInfoList[slot];
}

// FUNCTION: SADX 0x0043ede0
void FUN_0043ede0()
{
	struct CHAO_GARDEN_INFO *var1 = AL_GetCurrGardenInfo();
	var1->GardenID.id[0] = syTmrGetCount();
	var1->GardenID.id[1] = chRandomU32();
}

// FUNCTION: SADX 0x0043ee00
void AL_InitTreeSaveInfo()
{
	int var1;
	int var2;
	struct TREE_SAVE_INFO *var3;
	float var4;
	float var5;

	for (var1 = 0; var1 < 3; var1++)
	{
		var3 = AL_GetCurrGardenInfo()->tree[var1];
		for (var2 = 0; var2 < 5; var2++)
		{
			*var3 = TreeInitSaveInfoDX;
			var4 = (float)rand() * 3.0517578e-5f;
			var5 = var4 * 79.9999f;
			var3->FruitGrowth[0] = (signed char)var5;
			var4 = (float)rand() * 3.0517578e-5f;
			var5 = var4 * 99.9999f;
			var3->FruitGrowth[1] = (signed char)var5;
			var3->FruitGrowth[2] = -10;
			var3++;
		}
	}
}

// STUB: SADX 0x0043eea0
void FUN_0043eea0()
{
}

// FUNCTION: SADX 0x0043ef60
void AL_SetAnotherGardenLoaded()
{
	gIsAnotherGardenLoaded = 1;
}

#pragma optimize("", off)
// STUB: SADX 0x0043f000
void FUN_0043f000()
{
}
#pragma optimize("", on)

// STUB: SADX 0x0043f060
void AL_ExtractKinderSaveInfo()
{
}

// FUNCTION: SADX 0x0043f0a0
void FUN_0043f0a0()
{
	struct race_save_info local_12c;

	memcpy(&local_12c, AL_GetRaceInfo(), sizeof(local_12c));
	AL_GetCurrGardenInfo()->race = local_12c;
}

// STUB: SADX 0x0043f0e0
void FUN_0043f0e0(int param_1, int param_2)
{
}

// STUB: SADX 0x0043f300
void FUN_0043f300()
{
}

// FUNCTION: SADX 0x0043f310
struct race_save_info *AL_GetRaceSaveInfo()
{
	return &AL_GetCurrGardenInfo()->race;
}

// FUNCTION: SADX 0x0043f320
struct GARDEN_ID *AL_GetGardenID()
{
	return &AL_GetCurrGardenInfo()->GardenID;
}

// FUNCTION: SADX 0x0043f330
long AL_GetMaxChao()
{
	return 0x18;
}

// FUNCTION: SADX 0x0043f340
void AL_OnGardenFlag(unsigned long flag)
{
	AL_GetCurrGardenInfo()->flag |= flag;
}

// FUNCTION: SADX 0x0043f350
void AL_ClearHoldingItemInfo()
{
	HoldingItemInfo.category = -1;
	HoldingItemInfo.pSaveInfo = 0;
}

// FUNCTION: SADX 0x0043f370
void AL_SetHoldingItemInfo(long category, struct ITEM_SAVE_INFO *pSaveInfo)
{
	HoldingItemInfo.category = category;
	HoldingItemInfo.pSaveInfo = pSaveInfo;
}

// FUNCTION: SADX 0x0043f390
long AL_GetHoldingItemCategory()
{
	return HoldingItemInfo.category;
}

// FUNCTION: SADX 0x0043f3a0
void *AL_GetHoldingItemSaveInfo()
{
	return HoldingItemInfo.pSaveInfo;
}

// FUNCTION: SADX 0x0043f3b0
long AL_GetHoldingItemKind()
{
	if (HoldingItemInfo.pSaveInfo != 0)
	{
		return HoldingItemInfo.pSaveInfo->kind;
	}
	return -1;
}

// FUNCTION: SADX 0x0043f3d0
long AL_GetCurrGardenFruitNum()
{
	int var1;
	int var2;
	AL_GetStageNumber();
	for (var1 = 5; var1 != 0; var1--)
	{
		for (var2 = 3; var2 != 0; var2--)
		{
			AL_GetCurrGardenInfo();
		}
	}
	return ALW_CountEntry(3);
}

// FUNCTION: SADX 0x0043f510
long AL_GetMaxItemNum(long category)
{
	if (category != 3)
	{
		int var1 = category != 9;
		return ((var1 - 1) & 0x18);
	}
	return 0x28;
}

// FUNCTION: SADX 0x0043f530
void AL_ClearItemSaveInfo(struct ITEM_SAVE_INFO *pSaveInfo)
{
	pSaveInfo->kind = -1;
	pSaveInfo->place = -1;
	pSaveInfo->status = 0;
	pSaveInfo->nbVisit = 0;
	pSaveInfo->pos.x = 0.0f;
	pSaveInfo->pos.y = 0.0f;
	pSaveInfo->pos.z = 0.0f;
}

// FUNCTION: SADX 0x0043f560
struct ITEM_SAVE_INFO *AL_GetItemSaveInfo(struct task *pItemTask)
{
	struct task *var1;
	var1 = (struct task *)pItemTask->fwp;
	if (var1 != NULL)
	{
		return (struct ITEM_SAVE_INFO *)var1->ptp;
	}
	return NULL;
}

// FUNCTION: SADX 0x0043f580
void AL_ClearItemSaveInfoPtr(struct task *pItemTask)
{
	if (pItemTask->fwp != NULL)
	{
		pItemTask->fwp->ang_spd.y = 0;
	}
}

// FUNCTION: SADX 0x0043f5a0
void AL_ClearItemSaveInfoList(long category)
{
	struct CHAO_GARDEN_INFO *var1;
	int var2;
	struct ITEM_SAVE_INFO *var3;
	var1 = AL_GetCurrGardenInfo();
	switch (category)
	{
		case 9:
			for (var2 = 0; var2 < 0x18; var2++)
			{
				var3 = &var1->mask[var2];
				AL_ClearItemSaveInfo(var3);
			}
			return;
		case 3:
			for (var2 = 0; var2 < 0x28; var2++)
			{
				var3 = &var1->fruit[var2];
				AL_ClearItemSaveInfo(var3);
			}
			return;
		case 2:
			for (var2 = 0; var2 < 0xa; var2++)
			{
				var3 = &var1->minimal[var2];
				AL_ClearItemSaveInfo(var3);
			}
			return;
	}
}

// FUNCTION: SADX 0x0043f620
struct ITEM_SAVE_INFO *AL_GetNewItemSaveInfo(long category)
{
	struct CHAO_GARDEN_INFO *var1;
	int var2;
	struct ITEM_SAVE_INFO *var3;
	var1 = AL_GetCurrGardenInfo();
	switch (category)
	{
		case 9:
			for (var2 = 0; var2 < 0x18; var2++)
			{
				if (var1->mask[var2].kind == -1)
				{
					var3 = &var1->mask[var2];
					return var3;
				}
			}
			return 0;
		case 3:
			for (var2 = 0; var2 < 0x28; var2++)
			{
				if (var1->fruit[var2].kind == -1)
				{
					var3 = &var1->fruit[var2];
					return var3;
				}
			}
			return 0;
		case 2:
			for (var2 = 0; var2 < 0xa; var2++)
			{
				if (var1->minimal[var2].kind == -1)
				{
					var3 = &var1->minimal[var2];
					return var3;
				}
			}
			return 0;
	}
	return 0;
}

// FUNCTION: SADX 0x0043f8e0
void FUN_0043f8e0()
{
	AL_PackageItemSaveInfo(2);
	AL_PackageItemSaveInfo(3);
	AL_PackageItemSaveInfo(9);
}

// STUB: SADX 0x0043fae0
void AL_SetObjectOnTheGarden()
{
}

// FUNCTION: SADX 0x0043fb50
void AL_PackageAllSaveInfo()
{
	FUN_0043ef90();
	FUN_0043f8e0();
	FUN_0043f000();
	if (AL_GetStageNumber() - 1 == 0)
	{
		FUN_0043f0a0();
	}
	AL_PackageSaveDataCrc();
}

// STUB: SADX 0x0043fb80
void AL_CreateGardenInfo()
{
}
