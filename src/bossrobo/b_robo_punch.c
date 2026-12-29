#include "decls.h"
extern struct CCL_INFO colliInfoPunch[1];
extern enum ROBO_PUNCH_MODE nPunchMode;
void punchColliSet();
void FUN_006df170();
extern struct task *pTask_ChainElec;
extern int nChainElecArrival;
extern int loop_count;
extern struct task *pTaskColli;
extern long flagColli;

// FUNCTION: SADX 0x006de450
void dest_colli(struct task *pTask)
{
	pTaskColli = 0;
	flagColli = 0;
}

// FUNCTION: SADX 0x006de460
void exec_colli(struct task *pTask)
{
	if (loop_count == 0 && flagColli != 0)
	{
		EntryColliList(pTask->twp);
	}
}

// STUB: SADX 0x006de490
void disp_ChainElec(struct task *pTask)
{
}

// FUNCTION: SADX 0x006de6d0
void dest_ChainElec(struct task *pTask)
{
	nChainElecArrival = 0;
	pTask_ChainElec = 0;
}

// FUNCTION: SADX 0x006df100
void punchColliSet()
{
	struct task *var1;
	struct taskwk *var2;

	var1 = CreateElementalTask(2, 4, exec_colli);
	if (var1 != NULL)
	{
		var2 = var1->twp;
		var2->pos.x = 0.0f;
		var2->pos.y = 752.09f;
		var2->pos.z = -385.89f;
		CCL_Init(var1, (struct CCL_INFO *)&colliInfoPunch, 0x20, 4);
		SET_COLLI_RANGE(var1->twp->cwp, 1000.0f);
		var1->dest = dest_colli;
	}
	pTaskColli = var1;
}

#pragma optimize("", off)
// STUB: SADX 0x006df170
void FUN_006df170()
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x006df1f0
void RoboPunch_Init()
{
	nPunchMode = ROBO_PUNCH_MODE_INIT;
	punchColliSet();
	FUN_006df170();
}
