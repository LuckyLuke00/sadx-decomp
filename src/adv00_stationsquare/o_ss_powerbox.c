#include "decls.h"

// GLOBAL: SADX 0x026dcd30
static struct CCL_INFO object_c_info[1];

// FUNCTION: SADX 0x006868b0
void FUN_006868b0(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;

	if (loop_count)
	{
		return;
	}
	SetObjectTexture();
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (var1->ang.y)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	ds_DrawObjectClip(object_sikake_powerbox_powerbox, 1.0f);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00686920
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	if (!FUN_004c39c0(tp))
	{
		EntryColliList(var1);
	}
	FUN_006868b0(tp);
}

// FUNCTION: SADX 0x00686960
void ObjectSSPowerbox(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	var1->ang.x = 0;
	var1->ang.z = 0;
	if (FUN_004c39c0(tp) == 0)
	{
		CCL_Init(tp, object_c_info, 1, 4);
	}
	tp->exec = Exec;
	tp->disp = FUN_006868b0;
}
