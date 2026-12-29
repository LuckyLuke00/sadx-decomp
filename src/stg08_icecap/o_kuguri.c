#include "decls.h"

// GLOBAL: SADX 0x045d9f54
static struct CCL_INFO object_c_info[1];

static void Normal(struct task *tp);
static void Normal2(struct task *tp);
static void Disp2(struct task *tp);
extern unsigned char KuguriCount;
extern short ssStageNumber;
extern short ssActNumber;
extern unsigned char KuguriTimer;

// STUB: SADX 0x0085dc90
static void Normal(struct task *tp)
{
}

// FUNCTION: SADX 0x0085ddb0
void ObjectKuguri(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	if (CheckEditMode() != 0)
	{
		var1->flag &= 0xfdff;
		CCL_Init(tp, &object_c_info[0], 1, 4);
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->exec = Normal;
		return;
	}
	if (ulGlobalMode == 9 && DAT_05cd14e1 == 1)
	{
		var1->flag &= 0xfdff;
		CCL_Init(tp, &object_c_info[0], 1, 4);
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->exec = Normal;
		tp->disp = Normal;
		return;
	}
	DeadOut(tp);
}

// STUB: SADX 0x0085de40
static void Disp2(struct task *tp)
{
}

// FUNCTION: SADX 0x0085df60
void late_Disp2(struct task *tp)
{
	late_SetFunc((void (__cdecl *)(void *))Disp2, tp, 22047.99f, 1);
}

// FUNCTION: SADX 0x0085df80
static void Normal2(struct task *tp)
{
	if ((ssStageNumber << 8 | ssActNumber) != 0x802)
	{
		FreeTask(tp);
		return;
	}
	if (KuguriTimer != 0)
	{
		KuguriTimer--;
	}
	late_SetFunc((void (__cdecl *)(void *))Disp2, tp, 22047.99f, 1);
}

// FUNCTION: SADX 0x0085dfd0
void ObjectKuguriControl(struct task *tp)
{
	KuguriCount = 1;
	KuguriTimer = 0;
	tp->exec = Normal2;
	tp->disp = late_Disp2;
}
