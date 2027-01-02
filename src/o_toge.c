#include "decls.h"

extern int DAT_05a82450;

// FUNCTION: SADX 0x008bc1f0
void ObjectToge(struct task *tp)
{
	struct CCL_INFO *local_cg;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (FUN_004c39c0(tp) == 0)
	{
		FUN_008bc5e0(local_8g);
		local_8g->mode = 0;
		local_8g->btimer = 0;
		local_8g->ang.x &= 0xc000;
		local_8g->ang.z = 0;
		CCL_Init(tp, toge_colli_info, 2, 4);
		local_cg = local_8g->cwp->info;
		if ((local_8g->ang.x & 0xc000) == 0 || (local_8g->ang.x & 0xc000) == 0x8000)
		{
			local_cg->a = local_8g->timer.w[0] * 7.5f;
			local_cg->b = 3.5f;
			local_cg->c = local_8g->timer.w[1] * 7.5f;
		}
		else
		{
			local_cg->a = local_8g->timer.w[0] * 7.5f;
			local_cg->b = local_8g->timer.w[1] * 7.5f;
			local_cg->c = 3.5f;
		}
		local_cg = local_8g->cwp->info + 1;
		if ((local_8g->ang.x & 0xc000) == 0 || (local_8g->ang.x & 0xc000) == 0x8000)
		{
			local_cg->a = local_8g->timer.w[0] * 7.5f - 1.0f;
			local_cg->b = 2.0f;
			local_cg->c = local_8g->timer.w[1] * 7.5f - 1.0f;
		}
		else
		{
			local_cg->a = local_8g->timer.w[0] * 7.5f - 1.0f;
			local_cg->b = local_8g->timer.w[1] * 7.5f - 1.0f;
			local_cg->c = 2.0f;
		}
	}
	tp->exec = TogeExecutor;
	tp->dest = (void (*)( task *))FUN_005b5aa0;
	tp->disp = TogeDisplayer;
}

// FUNCTION: SADX 0x008bc3f0
void TogeDisplayer(struct task *tp)
{
	displayToge(tp->twp);
}

// FUNCTION: SADX 0x008bc410
void TogeExecutor(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	if (FUN_004c39c0(tp) != 0)
	{
		njPrintC(0xa001f, "SCL X -> X NUMBER");
		njPrintC(0xa0021, "SCL Z -> Z NUMBER");
		FUN_008bc5e0(local_8);
	}
	else
	{
		switch (local_8->mode)
		{
		case 0:
			local_8->btimer++;
			if (local_8->btimer == 0x3c)
			{
				local_8->btimer = 0;
				local_8->mode = 1;
			}
			break;
		case 1:
			local_8->value.f += 0.6f;
			local_8->btimer++;
			if (local_8->btimer == 0xa)
			{
				local_8->btimer = 0;
				local_8->mode = 2;
				local_8->value.f = 6.0f;
				local_8->cwp->info[1].attr &= ~0x10;
			}
			break;
		case 2:
			local_8->btimer++;
			if (local_8->btimer == 0x3c)
			{
				local_8->btimer = 0;
				local_8->mode = 3;
				local_8->cwp->info[1].attr |= 0x10;
			}
			break;
		case 3:
			local_8->value.f -= 0.6f;
			local_8->btimer++;
			if (local_8->btimer == 0xa)
			{
				local_8->btimer = 0;
				local_8->mode = 0;
				local_8->value.f = 0.0f;
			}
		}
		EntryColliList(local_8);
	}
	displayToge(local_8);
}

// FUNCTION: SADX 0x008bc5e0
void FUN_008bc5e0(struct taskwk *param_1)
{
	short local_cg;
	short local_8g;

	local_cg = (short)param_1->scl.x;
	local_8g = (short)param_1->scl.z;
	param_1->timer.w[0] = local_cg < 1 ? 1 : local_cg;
	param_1->timer.w[1] = local_8g < 1 ? 1 : local_8g;
}

// FUNCTION: SADX 0x008bc650
void displayToge(struct taskwk *twp)
{
	int local_10;
	int local_ci;
	int *local_8g;

	local_8g = &DAT_05a82450;
	if (loop_count != 0)
	{
		return;
	}
	SaveConstantAttr();
	OffConstantAttr(0, 0x80000);
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &twp->pos);
	if (twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)twp->ang.y);
	}
	UNKNOWN_ROTATE_X_MACRO(0, (twp->ang.x & 0xc000));
	FUN_0067d830(0, -(twp->timer.w[0] - 1) * 7.5f, 0.0f, -(twp->timer.w[1] - 1) * 7.5f);
	npSetZCompareMode(3);
	npSetZCompare();
	for (local_ci = 0; local_ci < twp->timer.w[0]; local_ci++)
	{
		njPushMatrix(0);
		for (local_10 = 0; local_10 < twp->timer.w[1]; local_10++)
		{
			njPushMatrix(0);
			ds_DrawModelClip((struct NJS_MODEL *)local_8g[1], 1.0f);
			FUN_0067d830(0, 0.0f, (twp->value.f), 0.0f);
			ds_DrawModelClip((struct NJS_MODEL *)*(int *)((char *)local_8g[0xb] + 4), 1.0f);
			njPopMatrix(1);
			FUN_0067d830(0, 0.0f, 0.0f, 15.0f);
		}
		njPopMatrix(1);
		FUN_0067d830(0, 15.0f, 0.0f, 0.0f);
	}
	npSetZCompareMode(1);
	npSetZCompare();
	njPopMatrix(1);
	LoadConstantAttr();
}
