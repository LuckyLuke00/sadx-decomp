#include "decls.h"
extern struct task *DAT_05baf518;
extern void *pExecute;
extern void ___OutputDebugString(char *str, ...);
struct task;
struct task *GetTask(long level, void (*exec)(struct task *));
extern struct mhead *fmp;
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
void ExecTask(long level);
void ___OutputDebugString(char *str, ...);
extern void *makethread;
void FreeColliWork(struct taskwk *twp);
void FreeEventWork(struct taskwk *twp);
void FreeTask(struct task *tp);
void FUN_004f3d40(void *param_1);
extern struct task *btp[8];
extern struct task *btp_Pre[8];

// GLOBAL: SADX 0x05baf51c
static struct mhead *memory;

// FUNCTION: SADX 0x004f34a0
void setBtpToBtp_Pre()
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8++)
	{
		btp_Pre[local_8] = btp[local_8];
	}
}

// FUNCTION: SADX 0x004f34e0
void setBtp_PreToBtp()
{
	int local_8;

	for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1)
	{
		btp[local_8] = btp_Pre[local_8];
	}
}

// FUNCTION: SADX 0x004f3520
long checkdestroytaskc(struct task *tp, struct task *ctp)
{
	while (ctp != 0)
	{
		if (ctp == tp)
		{
			return 1;
		}
		if (ctp->ctp != 0)
		{
			if (checkdestroytaskc(tp, ctp->ctp))
			{
				return 1;
			}
		}
		ctp = ctp->next;
	}
	return 0;
}

// FUNCTION: SADX 0x004f3570
long checkdestroytask(struct task *tp)
{
	int local_8g;
	struct task *local_cg;

	for (local_8g = 0; local_8g < 8; local_8g++)
	{
		local_cg = btp[local_8g];
		while (local_cg != 0)
		{
			if (local_cg == tp)
			{
				return 1;
			}
			if (local_cg->ctp != 0)
			{
				if (checkdestroytaskc(tp, local_cg->ctp) != 0)
				{
					return 1;
				}
			}
			local_cg = local_cg->next;
		}
	}
	___OutputDebugString("???????S???@\n");
	return 0;
}

// STUB: SADX 0x004f3600
void InitTask()
{
}

// FUNCTION: SADX 0x004f3750
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *))
{
	struct task *local_18;
	struct taskwk *local_ci;
	struct motionwk *local_8g;
	struct forcewk *local_14;
	struct anywk *local_10;

	local_18 = GetTask(level, exec);
	if (local_18 == 0)
	{
		return 0;
	}
	if ((im & 2) != 0)
	{
		local_ci = (struct taskwk *)FUN_004f3fe0();
		if (local_ci == 0)
		{
			DestroyTask(local_18);
			return 0;
		}
		local_18->twp = local_ci;
	}
	if ((im & 4) != 0)
	{
		local_14 = (struct forcewk *)FUN_004f4000();
		if (local_14 == 0)
		{
			DestroyTask(local_18);
			return 0;
		}
		local_18->fwp = local_14;
	}
	if ((im & 1) != 0)
	{
		local_8g = (struct motionwk *)FUN_004f3fe0();
		if (local_8g == 0)
		{
			DestroyTask(local_18);
			return 0;
		}
		local_18->mwp = local_8g;
	}
	if ((im & 8) != 0)
	{
		local_10 = (struct anywk *)FUN_004f4020();
		if (local_10 == 0)
		{
			DestroyTask(local_18);
			return 0;
		}
		local_18->awp = local_10;
	}
	if (makethread != 0)
	{
		local_18->thp = makethread;
	}
	else
	{
		local_18->thp = cThread;
	}
	return local_18;
}

// FUNCTION: SADX 0x004f3870
struct task *GetTask(long level, void (*exec)(struct task *))
{
	struct task *local_cg;
	struct task *local_8g;
	if (DAT_05baf518 == 0)
	{
		return 0;
	}
	if (level < 0 || level >= 9)
	{
		return 0;
	}
	local_cg = DAT_05baf518;
	local_8g = local_cg->next;
	if (local_8g != 0)
	{
		local_8g->last = 0;
	}
	DAT_05baf518 = local_8g;
	if (exec != 0)
	{
		local_cg->exec = exec;
	}
	else
	{
		local_cg->exec = (void (__cdecl *)(struct task *))FUN_005b5aa0;
	}
	if (level != 7)
	{
		if (level == 8)
		{
			level = 7;
		}
		if (btp[level] == 0)
		{
			btp[level] = local_cg;
			local_cg->next = 0;
			local_cg->last = 0;
		}
		else
		{
			local_8g = btp[level];
			local_cg->last = 0;
			local_cg->next = local_8g;
			local_8g->last = local_cg;
			btp[level] = local_cg;
		}
	}
	local_cg->ocp = 0;
	local_cg->twp = 0;
	local_cg->mwp = 0;
	local_cg->fwp = 0;
	local_cg->awp = 0;
	local_cg->disp = 0;
	local_cg->dest = 0;
	local_cg->ctp = 0;
	local_cg->ptp = 0;
	local_cg->thp = 0;
	return local_cg;
}

// FUNCTION: SADX 0x004f39c0
void DestroyTask(struct task *tp)
{
	struct task *local_ci;
	struct task *local_10;
	int local_8g;

	if (!checkdestroytask(tp))
	{
		return;
	}
	if (tp->dest)
	{
		tp->dest(tp);
	}
	tp->exec = 0;
	tp->disp = 0;
	tp->dest = 0;
	local_10 = tp->next;
	local_ci = tp->last;
	if (tp->ctp)
	{
		FreeTaskC(tp);
	}
	if (local_10 && local_ci)
	{
		local_10->last = local_ci;
		local_ci->next = local_10;
	}
	else if (!local_10 && local_ci)
	{
		local_ci->next = 0;
	}
	else if (tp->ptp)
	{
		if (local_10)
		{
			local_10->last = 0;
		}
		tp->ptp->ctp = local_10;
	}
	else
	{
		if (local_10)
		{
			local_10->last = 0;
		}
		for (local_8g = 0; local_8g < 8; local_8g++)
		{
			if (tp == btp[local_8g])
			{
				btp[local_8g] = local_10;
				break;
			}
		}
	}
	if (tp->twp)
	{
		FUN_004f4040(tp);
	}
	if (tp->fwp)
	{
		FUN_004f40c0(tp);
	}
	if (tp->mwp)
	{
		FUN_004f40a0(tp);
	}
	if (tp->awp)
	{
		FUN_004f40e0(tp);
	}
	if (tp->ocp)
	{
		tp->ocp->pTask = 0;
		tp->ocp->ssCondition &= ~0x1;
		tp->ocp = 0;
	}
	if (!DAT_05baf518)
	{
		DAT_05baf518 = tp;
		tp->last = 0;
		tp->next = 0;
	}
	else
	{
		local_10 = DAT_05baf518;
		local_10->last = tp;
		tp->next = local_10;
		tp->last = 0;
		DAT_05baf518 = tp;
	}
	tp->ctp = 0;
	tp->ptp = 0;
}

// FUNCTION: SADX 0x004f3be0
void FreeTask(struct task *tp)
{
	if (!checkdestroytask(tp))
	{
		return;
	}
	tp->exec = DestroyTask;
}

// FUNCTION: SADX 0x004f3c10
void ExecTask(long level)
{
	struct task *local_10;
	void (*local_8g)(struct task *);
	struct task *local_cj;

	if (level == 8)
	{
		level = 7;
	}
	local_10 = btp[level];
	if (local_10 == 0)
	{
		return;
	}
	while (1)
	{
		local_8g = *(void (**)(struct task *))((char *)local_10 + 0x10);
		local_cj = local_10->next;
		if (local_cj == local_10)
		{
			___OutputDebugString("???????????????[?[?[?[?[?[!!!");
		}
		pExecute = local_8g;
		if (local_8g != 0)
		{
			makethread = local_10->thp;
			local_8g(local_10);
			makethread = 0;
		}
		pExecute = 0;
		local_10 = local_cj;
		if (local_10 == 0)
		{
			return;
		}
	}
}

// FUNCTION: SADX 0x004f3cc0
void FUN_004f3cc0(int param_1)
{
	struct task *local_10;
	void (*local_8g)(struct task *);
	struct task *local_cj;

	if (param_1 == 8)
	{
		param_1 = 7;
	}
	local_10 = btp[param_1];
	if (local_10 == 0)
	{
		return;
	}
	while (1)
	{
		local_8g = *(void (**)(struct task *))((char *)local_10 + 0x14);
		local_cj = local_10->next;
		if (local_8g != 0)
		{
			local_8g(local_10);
		}
		if (local_10->ctp != 0)
		{
			FUN_004f3d40(local_10);
		}
		local_10 = local_cj;
		if (local_10 == 0)
		{
			return;
		}
	}
}

// FUNCTION: SADX 0x004f3d40
void FUN_004f3d40(void *param_1)
{
	struct task *local_8g;
	struct task *local_10;
	void (*local_cj)(struct task *);

	local_8g = (struct task *)*(int *)((char *)param_1 + 0xc);
	if (local_8g == 0)
	{
		return;
	}
	while (1)
	{
		local_cj = *(void (**)(struct task *))((char *)local_8g + 0x14);
		local_10 = local_8g->next;
		if (local_cj != 0)
		{
			local_cj(local_8g);
		}
		if (local_8g->ctp != 0)
		{
			FUN_004f3d40(local_8g);
		}
		local_8g = local_10;
		if (local_8g == 0)
		{
			return;
		}
	}
}

// FUNCTION: SADX 0x004f3db0
void FUN_004f3db0(int param_1)
{
	struct task *local_10;
	struct task *local_8g;
	struct task *local_cj;

	if (param_1 == 8)
	{
		param_1 = 7;
	}
	local_10 = btp[param_1];
	if (local_10 == 0)
	{
		return;
	}
	while (1)
	{
		local_8g = (struct task *)local_10->exec;
		local_cj = local_10->next;
		if (local_8g != 0)
		{
			DestroyTask(local_10);
		}
		local_10 = local_cj;
		if (local_10 == 0)
		{
			return;
		}
	}
}

// STUB: SADX 0x004f3e20
void LoopTask()
{
}

// FUNCTION: SADX 0x004f3ec0
void DisplayTask()
{
	int iVar1;

	ResetMaterial();
	FUN_004f3cc0(8);
	for (iVar1 = 0; iVar1 < 7; iVar1 = iVar1 + 1)
	{
		FUN_004f3cc0(iVar1);
	}
}

// FUNCTION: SADX 0x004f3f00
void FUN_004f3f00(void)
{
	int local_8;

	for (local_8 = 0; local_8 < 7; local_8++)
	{
		FUN_004f3db0(local_8);
	}
}

// FUNCTION: SADX 0x004f3f30
void GenocideTask()
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1)
	{
		FUN_004f3db0(local_8);
	}
}

// FUNCTION: SADX 0x004f3f60
void FUN_004f3f60(void *param_1)
{
	int local_8g;
	struct task *local_14;
	struct task *local_cj;
	struct task *local_10;

	for (local_8g = 0; local_8g < 8; local_8g++)
	{
		if (local_8g == 8)
		{
			local_8g = 7;
		}
		local_14 = btp[local_8g];
		while (local_14 != 0)
		{
			local_cj = (struct task *)local_14->exec;
			local_10 = local_14->next;
			if (local_cj != 0 && local_14->thp == param_1)
			{
				FreeTask(local_14);
			}
			local_14 = local_10;
		}
	}
}

// FUNCTION: SADX 0x004f3fe0
void *FUN_004f3fe0()
{
	void *local_8 = CAlloc(1, 0x40);
	return local_8;
}

// FUNCTION: SADX 0x004f4000
void *FUN_004f4000()
{
	void *local_8 = CAlloc(2, 0x1c);
	return local_8;
}

// FUNCTION: SADX 0x004f4020
void *FUN_004f4020()
{
	void *local_8 = CAlloc(1, 0x10);
	return local_8;
}

// FUNCTION: SADX 0x004f4040
void FUN_004f4040(struct task *param_1)
{
	if (param_1->twp->cwp != 0)
	{
		FreeColliWork(param_1->twp);
	}
	if (param_1->twp->ewp != 0)
	{
		FreeEventWork(param_1->twp);
	}
	Free(param_1->twp);
	param_1->twp = 0;
}

// FUNCTION: SADX 0x004f40a0
void FUN_004f40a0(void *param_1)
{
	Free(*(void **)((char *)param_1 + 0x24));
	*(void **)((char *)param_1 + 0x24) = 0;
}

// FUNCTION: SADX 0x004f40c0
void FUN_004f40c0(void *param_1)
{
	Free(*(void **)((char *)param_1 + 0x28));
	*(void **)((char *)param_1 + 0x28) = 0;
}

// FUNCTION: SADX 0x004f40e0
void FUN_004f40e0(void *param_1)
{
	Free(*(void **)((char *)param_1 + 0x2c));
	*(void **)((char *)param_1 + 0x2c) = 0;
}

// FUNCTION: SADX 0x004f4100
bool IsSafeTask(void *ptask)
{
	if (ptask < memory || (void *)((char *)memory + 0x10000200) <= ptask)
		return false;
	return true;
}

// FUNCTION: SADX 0x004f4130
void InitMemory()
{
	struct mhead *local_8;

	EventSeInitInit();
	if (memory == 0)
	{
		memory = (struct mhead *)_SOCMalloc(0x1000020, "..\\..\\src\\task.c", 0x3b1);
		memset(memory, 0, 0x1000020);
	}
	fmp = memory;
	local_8 = (struct mhead *)((char *)memory + 0x1000000);
	fmp->next_free = local_8;
	fmp->last_free = 0;
	fmp->next_block = local_8;
	fmp->last_block = 0;
	local_8->next_free = 0;
	local_8->last_free = fmp;
	local_8->next_block = 0;
	local_8->last_block = fmp;
}

// STUB: SADX 0x004f41f0
void *MAlloc(unsigned int size)
{
	return (void *)0;
}

// FUNCTION: SADX 0x004f4390
void *CAlloc(unsigned int num, unsigned int size)
{
	unsigned int local_8g;
	unsigned int local_cj;
	unsigned int local_10m;
	unsigned int local_14;

	local_8g = ((size + 3) & 0xfffffffc) * num;
	local_cj = (unsigned int)MAlloc(local_8g);
	if (local_cj != 0)
	{
		local_10m = local_cj;
		for (local_14 = local_8g >> 2; local_14 != 0; local_14--)
		{
			*(unsigned int *)local_10m = 0;
			local_10m = local_10m + 4;
		}
	}
	return (void *)local_cj;
}

// STUB: SADX 0x004f4400
void Free(void *mp)
{
}

// STUB: SADX 0x004f45c0
struct task *CreateChildTask(unsigned short im, void (*exec)(struct task *), struct task *tp)
{
	return (struct task *)0;
}

// STUB: SADX 0x004f46a0
struct task *CreateChildrenTask(struct childtaskset *ctsp, struct task *tp)
{
	return (struct task *)0;
}

// STUB: SADX 0x004f48b0
void FreeTaskC(struct task *tp)
{
}

// FUNCTION: SADX 0x004f49a0
void LoopTaskC(struct task *tp)
{
	struct task *local_cg = tp->ctp;
	struct task *local_8g;

	while (local_cg != 0)
	{
		local_8g = local_cg->next;

		makethread = local_cg->thp;
		local_cg->exec(local_cg);
		makethread = 0;
		local_cg = local_8g;
	}
}
