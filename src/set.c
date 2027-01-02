#include "decls.h"

// GLOBAL: SADX 0x025deb14
static long boolCheckRangeIn;

// GLOBAL: SADX 0x05ccc67c
static long boolOneShot;
extern struct _OBJ_ITEMTABLE *pObjItemTable;
static void InitStatusTable();
void SetStatusEntry();
void ProcessStatusTable1P();
void ProcessStatusTable2P();
extern struct _OBJ_EDITTABLE *pObjEditTable;
extern signed char ssItemStage;
void InitStatusTable();
void SwitchStatusTable(struct taskwk *pTaskWork);
void DestroyTask(struct task *tp);
extern short numStatusEntry;
extern struct OBJ_CONDITION objStatusEntry[1024];
void FUN_00550f60();
void FUN_00550170(char *param_1);
void FUN_00550280(void);
extern signed char ssItemAct;
extern struct _OBJ_EDITTABLE *objEditTable[8];
extern long boolStageAdvanced;
static __inline long CheckRangeP2XYZRP(float *pf, float rx0, float ry0, float rz0, float R, float *pf2);

static __inline int FUN_00550c10(float *param_1, float param_2, float param_3, float param_4, float param_5);

// FUNCTION: SADX 0x005500d0
void SetObject(struct task *pTask)
{
	struct taskwk *local_8g;

	local_8g = pTask->twp;
	switch (local_8g->mode)
	{
		case 0:
			pObjEditTable = 0;
			ssItemStage = 0;
			ssItemAct = 0;
			boolCheckRangeIn = 1;
			boolStageAdvanced = 0;
			InitStatusTable();
			local_8g->mode = 1;
			boolOneShot = 0;
			break;
		case 1:
			FUN_00550280();
			FUN_00550170((char *)local_8g);
			break;
		case 2:
			SwitchStatusTable(local_8g);
			break;
	}
}

// FUNCTION: SADX 0x00550170
void FUN_00550170(char *param_1)
{
	if (boolStageAdvanced != 0)
	{
		*param_1 = 2;
		param_1[1] = 0;
		boolStageAdvanced = 0;
	}
}

// FUNCTION: SADX 0x005501a0
static void InitStatusTable()
{
	unsigned short local_8;

	local_8 = (unsigned short)((ssStageNumber << 8) | ssActNumber);
	ssItemStage = (char)((local_8 & 0xff00) >> 8);
	ssItemAct = (char)(local_8 & 0xff);
	FUN_00550d90();
	pObjItemTable = objItemTable[ssItemStage][ssItemAct];
	if (pObjItemTable == 0)
	{
		___OutputDebugString("\nBad STAGE-ACT Number!\n\n");
		pObjItemTable = objItemTable[ssItemStage][0];
	}
	pObjEditTable = objEditTable[ssItemAct];
	if (pObjEditTable == 0)
	{
		pNumEditEntry = 0;
		___objEditEntry = 0;
	}
	else
	{
		pNumEditEntry = (unsigned long *)pObjEditTable;
		___objEditEntry = (struct _OBJ_EDITENTRY *)((char *)pObjEditTable + 0x20);
	}
	SetStatusEntry();
}

// FUNCTION: SADX 0x00550280
void FUN_00550280(void)
{
	if (playertwp[1] == 0 || CheckEditMode() != 0 || playertwp[1]->counter.b[1] == 2)
	{
		ProcessStatusTable1P();
	}
	else
	{
		ProcessStatusTable2P();
	}
	boolOneShot = 1;
}

// FUNCTION: SADX 0x005502c0
void ProcessStatusTable2P()
{
	struct taskwk *local_3cj;
	struct task *local_38g;
	int local_34l;
	long local_30j;
	float local_2cg;
	int local_28;
	float *local_24;
	float local_20;
	float local_1c;
	int local_18;
	struct _OBJ_ITEMENTRY *local_14;
	int local_10;
	void *local_ci;
	float local_8g;

	if (playertwp[0] == 0 || CheckEditMode() != 0)
	{
		if (camera_twp != 0)
		{
			local_20 = camera_twp->pos.x;
			local_8g = camera_twp->pos.y;
			local_1c = camera_twp->pos.z;
		}
		else
		{
			return;
		}
	}
	else
	{
		local_20 = playertwp[0]->pos.x;
		local_8g = playertwp[0]->pos.y;
		local_1c = playertwp[0]->pos.z;
	}
	if (playertwp[1] != 0)
	{
		local_24 = &playertwp[1]->pos.x;
	}
	else
	{
		local_24 = 0;
	}
	local_18 = (long)objStatusEntry;
	for (local_10 = numStatusEntry - 1; local_10 >= 0; local_10--)
	{
		local_28 = *(short *)((char *)local_18 + 2);
		if (local_28 >= 0 || (local_28 & 1) != 0)
		{
			local_18 += 0x10;
			continue;
		}
		local_ci = (void *)*(int *)((char *)local_18 + 8);
		if (pObjItemTable->ssCount <= (*(unsigned short *)local_ci & 0xfff))
		{
			local_18 += 0x10;
			continue;
		}
		switch ((*(unsigned short *)local_ci & 0x7000) >> 0xc)
		{
		case 0:
			break;
		case 1:
			if (ClipLevel >= 1)
			{
				local_18 += 0x10;
				continue;
			}
			break;
		default:
			if (ClipLevel >= 2)
			{
				local_18 += 0x10;
				continue;
			}
		}
		local_14 = pObjItemTable->pObjItemEntry + (*(unsigned short *)local_ci & 0xfff);
		do
		{
			local_34l = local_14->ssAttribute;
			if ((local_34l & 1) != 0)
			{
				local_2cg = local_14->fRange;
			}
			else if ((local_34l & 2) != 0)
			{
				local_2cg = -100.0f;
				local_30j = 1;
				break;
			}
			else
			{
				local_2cg = 160000.0f;
			}
			if ((local_34l & 4) != 0 && boolOneShot == 0)
			{
				local_30j = 1;
				break;
			}
			else if ((local_28 & 2) == 0)
			{
				local_30j = CheckRangeP2XYZRP((float *)((char *)local_ci + 8), local_20, local_8g, local_1c, local_2cg, local_24);
			}
			else
			{
				local_30j = CheckRangeP2XYZRP((float *)(*(int *)((char *)local_18 + 0xc) + 0xc), local_20, local_8g, local_1c, local_2cg, local_24);
			}
		} while (0);
		if (local_30j != 0)
		{
			local_38g = CreateElementalTask((unsigned short)local_14->ucInitMode, local_14->ucLevel, local_14->fnExec);
			if (local_38g != 0)
			{
				(*(signed char *)local_18)++;
				*(short *)((char *)local_18 + 2) |= 1;
				local_38g->ocp = (struct OBJ_CONDITION *)local_18;
				local_3cj = local_38g->twp;
				if (local_3cj != 0)
				{
					if ((local_28 & 2) != 0)
					{
						local_3cj->pos = *(struct NJS_POINT3 *)(*(int *)((char *)local_18 + 0xc) + 0xc);
						local_3cj->ang = *(struct Angle3 *)(*(int *)((char *)local_18 + 0xc));
						local_3cj->scl = *(struct NJS_POINT3 *)(*(int *)((char *)local_18 + 0xc) + 0x18);
						Free((void *)*(int *)((char *)local_18 + 0xc));
						*(short *)((char *)local_18 + 2) &= ~2;
					}
					else
					{
						local_3cj->pos = *(struct NJS_POINT3 *)((char *)local_ci + 8);
						local_3cj->ang.x = *(short *)((char *)local_ci + 2);
						local_3cj->ang.y = *(short *)((char *)local_ci + 4);
						local_3cj->ang.z = *(short *)((char *)local_ci + 6);
						local_3cj->scl = *(struct NJS_POINT3 *)((char *)local_ci + 0x14);
					}
					local_3cj->counter.l = (unsigned long)local_14->ptr;
				}
				*(float *)((char *)local_18 + 0xc) = local_2cg + 100.0f;
				*(int *)((char *)local_18 + 4) = (int)local_38g;
			}
		}
		local_18 += 0x10;
	}
	boolOneShot = 1;
}

// FUNCTION: SADX 0x005506a0
static __inline long CheckRangeP2XYZRP(float *pf, float rx0, float ry0, float rz0, float R, float *pf2)
{
	float local_14;
	float local_10;
	float local_ci;
	float local_8g;

	local_ci = *pf;
	pf++;
	local_8g = *pf;
	pf++;
	local_10 = *pf;
	pf++;
	rx0 -= local_ci;
	local_14 = rx0 * rx0;
	if (local_14 <= R)
	{
		ry0 -= local_8g;
		local_14 = ry0 * ry0 + local_14;
		if (local_14 <= R)
		{
			rz0 -= local_10;
			local_14 = rz0 * rz0 + local_14;
			if (local_14 <= R)
			{
				return 1;
			}
		}
	}
	if (pf2 == 0)
	{
		return 0;
	}
	R = 1600.0f;
	local_ci -= *pf2;
	pf2++;
	local_14 = local_ci * local_ci;
	if (local_14 <= R)
	{
		local_8g -= *pf2;
		pf2++;
		local_14 = local_8g * local_8g + local_14;
		if (local_14 < R)
		{
			local_10 -= *pf2;
			pf2++;
			local_14 = local_10 * local_10 + local_14;
			if (local_14 < R)
			{
				return 1;
			}
		}
	}
	return 0;
}

// FUNCTION: SADX 0x00550800
void ProcessStatusTable1P()
{
	struct taskwk *local_38g;
	struct task *local_34l;
	int local_30j;
	int local_2cg;
	float local_28;
	int local_24;
	float local_20;
	float local_1c;
	int local_18;
	struct _OBJ_ITEMENTRY *local_14;
	int local_10;
	void *local_ci;
	float local_8g;

	if (playertwp[0] == 0 || ((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x2a00 || (GetPlayerNumber() == 7 && (Big_Fish_Flag & 0x40) != 0))
	{
		if (camera_twp != 0)
		{
			local_20 = camera_twp->pos.x;
			local_8g = camera_twp->pos.y;
			local_1c = camera_twp->pos.z;
		}
		else
		{
			return;
		}
	}
	else
	{
		local_20 = playertwp[0]->pos.x;
		local_8g = playertwp[0]->pos.y;
		local_1c = playertwp[0]->pos.z;
	}
	local_18 = (long)objStatusEntry;
	for (local_10 = numStatusEntry - 1; local_10 >= 0; local_10--)
	{
		local_24 = *(short *)((char *)local_18 + 2);
		if (local_24 >= 0 || (local_24 & 1) != 0)
		{
			local_18 += 0x10;
			continue;
		}
		local_ci = (void *)*(int *)((char *)local_18 + 8);
		if (pObjItemTable->ssCount <= (*(unsigned short *)local_ci & 0xfff))
		{
			local_18 += 0x10;
			continue;
		}
		if (local_ci == 0)
		{
			local_18 += 0x10;
			continue;
		}
		if (pObjItemTable == 0)
		{
			___OutputDebugString("\nERROR:ProcessStatusTable1P()!\n\n");
			return;
		}
		switch ((*(unsigned short *)local_ci & 0x7000) >> 0xc)
		{
		case 0:
			break;
		case 1:
			if (ClipLevel >= 1)
			{
				local_18 += 0x10;
				continue;
			}
			break;
		default:
			if (ClipLevel >= 2)
			{
				local_18 += 0x10;
				continue;
			}
		}
		local_14 = pObjItemTable->pObjItemEntry + (*(unsigned short *)local_ci & 0xfff);
		do
		{
			local_30j = local_14->ssAttribute;
			if ((local_30j & 1) != 0)
			{
				local_28 = local_14->fRange;
			}
			else if ((local_30j & 2) != 0)
			{
				local_28 = -100.0f;
				local_2cg = 1;
				break;
			}
			else
			{
				local_28 = 160000.0f;
			}
			if ((local_30j & 4) != 0 && boolOneShot == 0)
			{
				local_2cg = 1;
				break;
			}
			else if ((local_24 & 2) == 0)
			{
				local_2cg = FUN_00550c10((float *)((char *)local_ci + 8), local_20, local_8g, local_1c, local_28);
			}
			else
			{
				local_2cg = FUN_00550c10((float *)(*(int *)((char *)local_18 + 0xc) + 0xc), local_20, local_8g, local_1c, local_28);
			}
		} while (0);
		if (local_2cg != 0)
		{
			local_34l = CreateElementalTask((unsigned short)local_14->ucInitMode, local_14->ucLevel, local_14->fnExec);
			if (local_34l != 0)
			{
				(*(signed char *)local_18)++;
				*(short *)((char *)local_18 + 2) |= 1;
				local_34l->ocp = (struct OBJ_CONDITION *)local_18;
				local_38g = local_34l->twp;
				if (local_38g != 0)
				{
					if ((local_24 & 2) != 0)
					{
						local_38g->pos = *(struct NJS_POINT3 *)(*(int *)((char *)local_18 + 0xc) + 0xc);
						local_38g->ang = *(struct Angle3 *)(*(int *)((char *)local_18 + 0xc));
						local_38g->scl = *(struct NJS_POINT3 *)(*(int *)((char *)local_18 + 0xc) + 0x18);
						Free((void *)*(int *)((char *)local_18 + 0xc));
						*(short *)((char *)local_18 + 2) &= ~2;
					}
					else
					{
						local_38g->pos = *(struct NJS_POINT3 *)((char *)local_ci + 8);
						local_38g->ang.x = *(short *)((char *)local_ci + 2);
						local_38g->ang.y = *(short *)((char *)local_ci + 4);
						local_38g->ang.z = *(short *)((char *)local_ci + 6);
						local_38g->scl = *(struct NJS_POINT3 *)((char *)local_ci + 0x14);
					}
					local_38g->counter.l = (unsigned long)local_14->ptr;
				}
				*(float *)((char *)local_18 + 0xc) = local_28 + 100.0f;
				*(int *)((char *)local_18 + 4) = (int)local_34l;
			}
		}
		local_18 += 0x10;
	}
}

// FUNCTION: SADX 0x00550c10
static __inline int FUN_00550c10(float *param_1, float param_2, float param_3, float param_4, float param_5)
{
	float local_14;
	float local_10;
	float local_ci;
	float local_8g;

	local_ci = *param_1++;
	local_8g = *param_1++;
	local_10 = *param_1++;
	param_2 -= local_ci;
	local_14 = param_2 * param_2;
	if (local_14 <= param_5)
	{
		param_3 -= local_8g;
		local_14 += param_3 * param_3;
		if (local_14 <= param_5)
		{
			param_4 -= local_10;
			local_14 += param_4 * param_4;
			if (local_14 <= param_5)
			{
				return 1;
			}
		}
	}
	return 0;
}

// FUNCTION: SADX 0x00550cc0
void SwitchStatusTable(struct taskwk *pTaskWork)
{
	switch (pTaskWork->smode)
	{
	case 0:
		pObjItemTable = objItemTable[ssItemStage][ssItemAct];
		pObjEditTable = objEditTable[ssItemAct];
		if (pObjEditTable == 0)
		{
			pNumEditEntry = 0;
			___objEditEntry = 0;
		}
		else
		{
			pNumEditEntry = (unsigned long *)pObjEditTable;
			___objEditEntry = (struct _OBJ_EDITENTRY *)&pObjEditTable[2].pTask;
		}
		FUN_00550f60();
		break;
	case 2:
		ReleaseStatusEntry();
		break;
	case 3:
		boolCheckRangeIn = 1;
		pTaskWork->mode = 1;
		SetStatusEntry();
	}
	pTaskWork->smode++;
}

// FUNCTION: SADX 0x00550d90
void FUN_00550d90()
{
	struct OBJ_CONDITION *local_cg;
	short local_8g;

	numStatusEntry = 0;
	local_cg = &objStatusEntry[0x3fe];
	for (local_8g = 0x3fe; local_8g >= 0; local_8g--)
	{
		local_cg->scCount = 0;
		local_cg->scUserFlag = 0;
		local_cg->ssCondition = 0;
		local_cg->pObjEditEntry = 0;
		local_cg->unionStatus.pObjSleepCondition = 0;
		local_cg--;
	}
}

// FUNCTION: SADX 0x00550e00
void SetStatusEntry()
{
	struct _OBJ_EDITENTRY *local_24;
	unsigned int local_20;
	int local_1c;
	int local_18;
	int local_14;
	unsigned long local_10;
	struct OBJ_CONDITION *local_ci;
	int local_8g;

	local_8g = 0;
	local_1c = (ssItemStage << 0x10) + (ssItemAct << 8);
	if (___objEditEntry == 0)
	{
		return;
	}
	local_24 = ___objEditEntry;
	local_10 = *pNumEditEntry;
	if (numStatusEntry + local_10 > 0x3ff)
	{
		local_20 = 0x3ff;
	}
	else
	{
		local_20 = numStatusEntry + local_10;
	}
	local_ci = &objStatusEntry[numStatusEntry];
	for (local_18 = numStatusEntry; local_18 < (int)local_20; local_18++)
	{
		local_ci->ssCondition |= 0x8000;
		local_ci->scUserFlag = 0;
		for (local_14 = 0; local_14 < 1; local_14++)
		{
			if (IsRecCondObj[local_14] == (local_24->usID & 0xfff) + local_1c)
			{
				local_ci->ssCondition |= RecCondObj[GetPlayerNumber()][local_8g];
				local_8g++;
				local_ci->scUserFlag = (signed char)local_8g;
			}
		}
		local_ci->scCount = 0;
		local_ci->pObjEditEntry = local_24;
		local_24++;
		local_ci++;
	}
	numStatusEntry = (short)local_20;
}

// FUNCTION: SADX 0x00550f60
void FUN_00550f60()
{
	int local_8;
	for (local_8 = 0; local_8 < numStatusEntry; local_8++)
	{
		if ((objStatusEntry[local_8].ssCondition & 0x4000) == 0)
		{
			objStatusEntry[local_8].ssCondition &= ~0x8016;
			if ((objStatusEntry[local_8].ssCondition & 1) != 0)
			{
				objStatusEntry[local_8].pTask->exec = DestroyTask;
			}
		}
	}
}

// FUNCTION: SADX 0x00550ff0
void ReleaseStatusEntry()
{
	struct OBJ_CONDITION *local_10;
	int local_ci;
	long local_8g;

	local_ci = 0;
	for (local_8g = local_ci; local_ci < numStatusEntry; local_ci++)
	{
		if ((objStatusEntry[local_ci].ssCondition & 0x4000) != 0)
		{
			objStatusEntry[local_ci].ssCondition &= ~0x4000;
			local_10 = &objStatusEntry[local_8g];
			*local_10 = objStatusEntry[local_ci];
			if (local_10->pTask == 0)
			{
				continue;
			}
			local_10->pTask->ocp = local_10;
			local_8g++;
			if (local_ci == local_8g - 1)
			{
				continue;
			}
		}
		if ((objStatusEntry[local_ci].ssCondition & 2) == 0)
		{
			objStatusEntry[local_ci].ssCondition = 0;
			objStatusEntry[local_ci].pObjEditEntry = 0;
		}
		else
		{
			objStatusEntry[local_ci].ssCondition = 0;
			objStatusEntry[local_ci].pObjEditEntry = 0;
			Free(objStatusEntry[local_ci].unionStatus.pObjSleepCondition);
			objStatusEntry[local_ci].unionStatus.pObjSleepCondition = 0;
		}
	}
	numStatusEntry = (short)local_8g;
}

// FUNCTION: SADX 0x00551150
void ReviveSetObject()
{
	short local_1c;
	struct _OBJ_EDITENTRY *local_18;
	int local_14;
	int local_10;
	unsigned long local_ci;
	struct OBJ_CONDITION *local_8g;

	if (___objEditEntry == 0)
	{
		return;
	}
	local_18 = ___objEditEntry;
	local_ci = *pNumEditEntry;
	local_14 = numStatusEntry + local_ci > 0x3ff ? 0x3ff : numStatusEntry + local_ci;
	local_8g = objStatusEntry;
	for (local_10 = 0; local_10 < local_14; local_10++)
	{
		local_1c = local_8g->ssCondition;
		if ((local_1c & 0x10) == 0)
		{
			local_8g->ssCondition = -0x8000;
			local_8g->scUserFlag = 0;
		}
		local_8g++;
	}
}

// FUNCTION: SADX 0x00551200
void AddSetStage(short ssGap)
{
	if (ChkGameMode() == 0)
		return;
	boolCheckRangeIn = 0;
	boolStageAdvanced = 1;
	ssItemAct += ssGap;
}

// FUNCTION: SADX 0x00551240
long CheckRange(struct task *pTask)
{
	if (pTask->ocp != NULL)
	{
		return CheckRangeWithR(pTask, pTask->ocp->unionStatus.fRangeOut);
	}
	else
	{
		return CheckRangeWithR(pTask, 168100.0f);
	}
}

// STUB: SADX 0x00551290
long CheckRangeWithR(struct task *pTask, float fRange)
{
	return (long)0;
}

// FUNCTION: SADX 0x00551340
long CheckRangeOut(struct task *pTask)
{
	if (pTask->ocp != NULL)
	{
		return CheckRangeOutWithR(pTask, pTask->ocp->unionStatus.fRangeOut);
	}
	else
	{
		return CheckRangeOutWithR(pTask, 168100.0f);
	}
}

// FUNCTION: SADX 0x00551390
long CheckRangeOut_L(struct task *pTask)
{
	float local_8 = 168100.0;

	if ((pTask->ocp != 0) && (pTask->ocp->unionStatus.fRangeOut > local_8))
	{
		local_8 = pTask->ocp->unionStatus.fRangeOut;
	}
	return CheckRangeOutWithR(pTask, local_8);
}

// FUNCTION: SADX 0x005513e0
long CheckRangeOutWithR(struct task *tp, float fRange)
{
	struct taskwk *local_18;
	float local_14;
	float local_10;
	float local_ci;
	struct taskwk *local_8g;

	if (tp->ocp != 0 && (tp->ocp->ssCondition & 8) != 0)
	{
		return 0;
	}
	if (fRange == 0.0f)
	{
		return 0;
	}
	local_18 = tp->twp;
	local_10 = local_18->pos.x;
	local_ci = local_18->pos.y;
	local_14 = local_18->pos.z;
	local_8g = camera_twp;
	if (local_8g != 0 && FUN_00550c10(&local_8g->pos.x, local_10, local_ci, local_14, fRange) != 0)
	{
		return 0;
	}
	local_8g = playertwp[0];
	if (local_8g != 0 && FUN_00550c10(&local_8g->pos.x, local_10, local_ci, local_14, fRange) != 0)
	{
		return 0;
	}
	local_8g = playertwp[1];
	if (local_8g != 0 && local_8g->counter.b[1] == 0 && FUN_00550c10(&local_8g->pos.x, local_10, local_ci, local_14, 1600.0f) != 0)
	{
		return 0;
	}
	tp->exec = DestroyTask;
	return 1;
}

// FUNCTION: SADX 0x00551530
void SetBroken(struct task *pTask)
{
	pTask->ocp->ssCondition |= 4;
}

// FUNCTION: SADX 0x00551550
void SetNoRevive(struct task *pTask)
{
	pTask->ocp->ssCondition |= 0x10;
}

// FUNCTION: SADX 0x00551570
long CheckBroken(struct task *pTask)
{
	return pTask->ocp->ssCondition & 4;
}

// FUNCTION: SADX 0x00551590
void SetContinue(struct task *pTask)
{
	pTask->ocp->ssCondition |= 0x4000;
}

// FUNCTION: SADX 0x005515b0
void Dead(struct task *pTask)
{
	pTask->ocp->ssCondition &= ~0x8000;
	pTask->ocp->ssCondition &= ~0x1;
}

// FUNCTION: SADX 0x005515f0
void DeadOut(struct task *pTask)
{
	pTask->ocp->ssCondition &= ~0x8000;
	pTask->ocp->ssCondition &= ~0x1;
	pTask->exec = DestroyTask;
}

// FUNCTION: SADX 0x00551630
void SetUserFlag(struct task *tp, signed char flag)
{
	if (tp->ocp != NULL)
	{
		tp->ocp->scUserFlag = flag;
	}
}

// FUNCTION: SADX 0x00551650
signed char GetUserFlag(struct task *tp)
{
	if (tp->ocp != 0)
	{
		return tp->ocp->scUserFlag;
	}
	return 0;
}

// FUNCTION: SADX 0x00551670
void SetObjEditTable(void *pTable)
{
	objEditTable[ssItemAct] = (struct _OBJ_EDITTABLE *)pTable;
	boolStageAdvanced = 1;
}
