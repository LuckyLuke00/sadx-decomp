#include "decls.h"
extern struct _OBJ_ITEMTABLE *pObjItemTable;
static void InitStatusTable();
void SetStatusEntry();
void ProcessStatusTable1P();
void ProcessStatusTable2P();
extern struct _OBJ_EDITTABLE *pObjEditTable;
extern signed char ssItemStage;
extern long boolCheckRangeIn;
extern long boolOneShot;
void InitStatusTable();
void SwitchStatusTable(struct taskwk *pTaskWork);
void DestroyTask(struct task *tp);
extern short numStatusEntry;
extern short DAT_05cc867a[256];
void FUN_00550f60(int param_1);
void FUN_00550170(char *param_1);
void FUN_00550280(void);
extern signed char ssItemAct;
extern struct _OBJ_EDITTABLE *objEditTable[8];
extern long boolStageAdvanced;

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

// STUB: SADX 0x005506a0
long CheckRangeP2XYZRP(float *pf, float rx0, float ry0, float rz0, float R, float *pf2)
{
	return (long)0;
}

// STUB: SADX 0x00550c10
int FUN_00550c10(float *param_1, float param_2, float param_3, float param_4, float param_5)
{
	return (int)0;
}

// STUB: SADX 0x00550cc0
void SwitchStatusTable(struct taskwk *pTaskWork)
{
}

// STUB: SADX 0x00550d90
void FUN_00550d90(void)
{
}

// STUB: SADX 0x00550e00
void SetStatusEntry()
{
}

// FUNCTION: SADX 0x00550f60
void FUN_00550f60(int param_1)
{
	int local_8;
	for (local_8 = 0; local_8 < numStatusEntry; local_8++)
	{
		if ((*(short *)((char *)DAT_05cc867a + local_8 * 16) & 0x4000) == 0)
		{
			*(short *)((char *)DAT_05cc867a + local_8 * 16) &= 0xffff7fe9;
			if ((*(short *)((char *)DAT_05cc867a + local_8 * 16) & 1) != 0)
			{
				(*(struct task **)((char *)DAT_05cc867a + 2 + local_8 * 16))->exec = DestroyTask;
			}
		}
	}
}

// STUB: SADX 0x00550ff0
void ReleaseStatusEntry()
{
}

// STUB: SADX 0x00551150
void ReviveSetObject()
{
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

// STUB: SADX 0x005513e0
long CheckRangeOutWithR(struct task *tp, float fRange)
{
	return (long)0;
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
