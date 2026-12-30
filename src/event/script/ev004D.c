#include "decls.h"
extern struct NJS_POINT3 *pScale_Adv00[];

// GLOBAL: SADX 0x060cbb94
static struct task *task_gattai;

// FUNCTION: SADX 0x0078da40
void FUN_0078da40()
{
	int var1 = ssActNumber;
	struct NJS_POINT3 *var2 = pScale_Adv00[var1 & 0xff];
	struct NJS_POINT3 *var3 = &var2[ClipLevel];

	gSkyScale = *var3;
}

// FUNCTION: SADX 0x0078da80
void gattai_exec(struct task *tp)
{
	struct task *var1;
	struct task *var2;
	struct taskwk *var3;
	struct taskwk *var4;
	struct taskwk *var5;
	var1 = FUN_0056b1f0(0);
	var3 = var1->twp;
	var2 = FUN_0056b1f0(2);
	var4 = var2->twp;
	var5 = tp->twp;
	var4->pos.x = var5->pos.x + var3->pos.x + 0.0;
	var4->pos.y = var5->pos.y + var3->pos.y - 2.0;
	var4->pos.z = var5->pos.z + var3->pos.z - 3.5;
	var4->ang.y = var5->ang.y + var3->ang.y;
}

// STUB: SADX 0x0078dae0
void FUN_0078dae0()
{
}

// FUNCTION: SADX 0x0078db30
void FUN_0078db30()
{
	if (task_gattai)
	{
		FreeTask(task_gattai);
		task_gattai = 0;
	}
}
