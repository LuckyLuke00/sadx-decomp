#include "decls.h"
void FUN_005a4e10(void *param_1);
extern char threadAlloc[0x200000];
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
struct thread;
void *FUN_005a4c50(int param_1);
void TH_SetFunc(struct thread *tp, void (*func)(void *), void *pParam);
void FUN_005a4fe0(int param_1, int param_2, int param_3, int param_4);
void FUN_005a4d90(void);
void TH_SetStack(struct thread *param_1, void (*param_2)(void *), void *param_3);
void FUN_005a4db0(void *param_1);
void NextThread();
extern struct thread *cThread;
extern struct thread baseThread;
extern struct thread *g_ThreadQueue[16];
extern int g_ThreadQueueHead;
extern int g_ThreadQueueTail;

// FUNCTION: SADX 0x005a4c00
void TH_Queue_Init()
{
	int local_8;
	for (local_8 = 0; local_8 < 0x10; local_8++)
	{
		g_ThreadQueue[local_8] = (struct thread *)&threadAlloc[local_8 * 0x20000];
	}
	g_ThreadQueueHead = 0xf;
	g_ThreadQueueTail = 0xf;
}

// FUNCTION: SADX 0x005a4c90
void FUN_005a4c90(int param_1)
{
	g_ThreadQueueTail = g_ThreadQueueTail + 1;
	if (g_ThreadQueueTail == 0x10)
	{
		g_ThreadQueueTail = 0;
	}
	g_ThreadQueue[g_ThreadQueueTail] = (struct thread *)param_1;
}

// FUNCTION: SADX 0x005a4cd0
void TH_Init()
{
	TH_Queue_Init();
	memset(&baseThread, 0, 0x24);
	baseThread.prev = &baseThread;
	baseThread.next = baseThread.prev;
	cThread = baseThread.next;
}

// FUNCTION: SADX 0x005a4d10
void NextThread()
{
	void *local_8;
	if (cThread->child != 0)
	{
		local_8 = cThread->child;
	}
	else
	{
		local_8 = cThread->next;
		while (*(void **)((char *)local_8 + 8) != 0 && *(void **)((char *)*(void **)((char *)local_8 + 8) + 0xc) == local_8)
		{
			local_8 = *(void **)(*(void **)((char *)local_8 + 8));
		}
	}
	cThread = (struct thread *)local_8;
}

// STUB: SADX 0x005a4d70
void TH_Wait()
{
}

// FUNCTION: SADX 0x005a4d90
void FUN_005a4d90(void)
{
	FUN_005a4db0(cThread);
}

// FUNCTION: SADX 0x005a4db0
void FUN_005a4db0(void *param_1)
{
	void *local_8;
	local_8 = cThread;
	FUN_005a4e10(param_1);
	if (local_8 != cThread)
	{
		FUN_005a4c90((int)param_1);
		FUN_005a4e00();
	}
	else
	{
		FUN_005a4c90((int)param_1);
	}
}

// STUB: SADX 0x005a4e00
void FUN_005a4e00()
{
}

// FUNCTION: SADX 0x005a4ef0
void TH_DestroyAll()
{
	void *local_8;
	local_8 = baseThread.next;
	while (local_8 != (void *)&baseThread.next)
	{
		void *local_c;
		local_c = *(void **)local_8;
		FUN_005a4db0(local_8);
		local_8 = local_c;
	}
}

// FUNCTION: SADX 0x005a4f30
void TH_SetFunc(struct thread *tp, void (*func)(void *), void *pParam)
{
	if (!tp || tp == cThread)
	{
		TH_SetStack(cThread, func, pParam);
		FUN_005a4e00();
	}
	else
	{
		TH_SetStack(tp, func, pParam);
	}
}

// STUB: SADX 0x005a4f80
void TH_SetStack(struct thread *tp, void (*func)(void *), void *pParam)
{
}

// STUB: SADX 0x005a4fa0
struct thread *TH_Create(void *func, void *pParam, unsigned int stack_size)
{
	return (struct thread *)0;
}

// FUNCTION: SADX 0x005a4fc0
void FUN_005a4fc0(int param_1, int param_2, int param_3, int param_4)
{
	FUN_005a4fe0(*(int *)(param_1 + 4), param_2, param_3, param_4);
}

// FUNCTION: SADX 0x005a5040
void *FUN_005a5040(void *param_1, void *param_2, int param_3)
{
	void *local_8;
	if (param_3 == 0)
	{
		param_3 = 0x20000;
	}
	local_8 = FUN_005a4c50(param_3);
	if (local_8 != 0)
	{
		*(int *)((char *)local_8 + 0x14) = (int)((char *)local_8 + param_3);
		*(int *)((char *)local_8 + 0xc) = 0;
		*(int *)((char *)local_8 + 8) = 0;
		*(int *)((char *)local_8 + 0x18) = 0;
		*(int *)((char *)local_8 + 0x20) = 0;
		*(int *)((char *)local_8 + 0x1c) = 0;
		TH_SetFunc((struct thread *)local_8, (void (*)(void *))param_1, param_2);
	}
	return local_8;
}

// STUB: SADX 0x005a50c0
struct thread *TH_CreateChild(struct thread *parent, void (*func)(void *), void *pParam, unsigned int stack_size)
{
	return (struct thread *)0;
}

// FUNCTION: SADX 0x005a5150
void *TH_GetWork(struct thread *tp)
{
	if (tp == 0)
		tp = (struct thread *)cThread;
	tp = (struct thread *)((char *)tp + 0x24);
	return (void *)tp;
}

// FUNCTION: SADX 0x005a5170
void TH_SetStatus(struct thread *tp, long status)
{
	if (tp == 0)
		tp = (struct thread *)cThread;
	*(long *)((char *)tp + 0x20) = status;
}

// FUNCTION: SADX 0x005a5190
long TH_GetStatus(struct thread *tp)
{
	if (tp == 0)
	{
		tp = (struct thread *)cThread;
	}
	return tp->status;
}

// FUNCTION: SADX 0x005a51b0
void TH_SetDest(struct thread *tp, void (*func)())
{
	if (tp == 0)
	{
		tp = (struct thread *)cThread;
	}
	*(void (**)(void))((char *)tp + 0x18) = func;
}
