#include "decls.h"
#include "unplaced/FUN_004fd8e0.h"
extern void (*DAT_00a34538[5])(struct task *);
extern struct task *tikal_boss_task_p;
extern void (*DAT_00a34568[4])(struct task *);
void HintMessageStart(const struct HintMessageMemory *data_p);

// FUNCTION: SADX 0x008b8fa0
void ObjectTikalHint(struct task *task_p)
{
	struct anywk *local_1cgh;
	struct NJS_POINT3 player_pos;
	struct taskwk *local_8g;

	local_8g = task_p->twp;
	if (UNKNOWN_CONDITION)
	{
		return;
	}
	if (CheckRangeOut(task_p) != 0)
	{
		return;
	}
	if (ulGlobalMode == 0xa)
	{
		return;
	}
	if (FUN_004c39c0(task_p) != 0 || HintMessageInit((long)local_8g->scl.z, (struct HintMessageMemory *)&local_8g->ang) != 0)
	{
		if (task_p->awp == 0)
		{
			task_p->awp = (struct anywk *)MAlloc(0xc);
		}
		if (task_p->awp != 0)
		{
			local_1cgh = task_p->awp;
			*(struct NJS_POINT3 *)local_1cgh = local_8g->pos;
		}
		GetPlayerPosition(0, 0, &player_pos, 0);
		if (FUN_004fd8e0(&player_pos.x, &local_8g->pos.x) < 115600.0f)
		{
			local_8g->counter.l = (unsigned long)TikalMake(task_p, (struct task **)&local_8g->counter, &local_8g->pos);
			local_8g->mode = 0;
			local_8g->smode = 0;
			local_8g->scl.x = 0.0f;
			local_8g->scl.y = 0.0f;
			local_8g->wtimer = 0x3c;
			TikalSetParameter((struct task *)local_8g->counter.l, local_8g->scl.x, local_8g->scl.y);
			task_p->exec = tikal_hint_exec;
			task_p->disp = 0;
			task_p->dest = tikal_hint_end;
			return;
		}
	}
	if (1 && ssEditorStatus != 0)
	{
		DispSphere(&local_8g->pos, 4.0f);
	}
}

// STUB: SADX 0x008b9160
struct task *ObjectTikalBoss(const struct HintMessageString *mes_p, const long adx_index)
{
	return (struct task *)0;
}

// FUNCTION: SADX 0x008b9290
void TikalBossKill()
{
	struct taskwk *local_8;
	if (tikal_boss_task_p != 0)
	{
		local_8 = tikal_boss_task_p->twp;
		switch (local_8->mode)
		{
			case 0:
				local_8->mode = 3;
				break;
			case 1:
				HintMessageStop();
				break;
		}
	}
}

// FUNCTION: SADX 0x008b92e0
void tikal_hint_calc_round(struct NJS_POINT3 *result_vec_p, long ang)
{
	float local_cg;
	float local_8g;
	GetPlayerPosition(0, 0, result_vec_p, 0);
	local_cg = njSin(ang);
	local_8g = njCos(ang);
	result_vec_p->x = local_cg * 15.0 + result_vec_p->x;
	result_vec_p->z = local_8g * 15.0 + result_vec_p->z;
	local_cg = njSin(ang);
	local_8g = njCos(ang);
	result_vec_p->y = (1.0f + local_cg * 0.5) * 5.0 + result_vec_p->y;
}

// FUNCTION: SADX 0x008b9380
void tikal_hint_exec(struct task *task_p)
{
	struct taskwk *local_8;

	local_8 = task_p->twp;
	if (FUN_004c39c0(task_p) != 0)
	{
		njPrintColor(0xffff0000);
		njPrintC(0x110010, "Don't EDIT!");
		njPrintC(0x110011, "Don't EDIT!");
		njPrintC(0x110012, "Don't EDIT!");
		njPrintC(0x110013, "Don't EDIT!");
		njPrintC(0x110014, "Don't EDIT!");
		njPrintColor(0xffc0c0c0);
		njPrintC(0x110015, "<-MessageID");
	}
	LoopTaskC(task_p);
	DAT_00a34538[local_8->mode](task_p);
}

// FUNCTION: SADX 0x008b9450
void tikal_hint_exec_appear(struct task *task_p)
{
	struct taskwk *local_8;

	local_8 = task_p->twp;
	if (CheckRangeOut(task_p) != 0)
	{
		return;
	}
	if ((short)--local_8->wtimer == 0)
	{
		local_8->scl.x = 4.0f;
		local_8->scl.y = 0.8f;
		local_8->mode++;
	}
	else
	{
		local_8->scl.x += 0.06666667f;
		local_8->scl.y += 0.013333334f;
		local_8->pos.y += 0.33333334f;
	}
	TikalSetParameter((struct task *)local_8->counter.l, local_8->scl.x, local_8->scl.y);
}

// FUNCTION: SADX 0x008b9520
void tikal_hint_exec_close(struct task *task_p)
{
	struct NJS_POINT3 player_pos;
	struct taskwk *local_8g;

	if (CheckRangeOut(task_p) != 0)
	{
		return;
	}
	if (FUN_004c39c0(task_p) == 0)
	{
		local_8g = task_p->twp;
		GetPlayerPosition(0, 0, &player_pos, 0);
		if (FUN_004fd8e0(&player_pos.x, &local_8g->pos.x) < 225.0f)
		{
			local_8g->scl.x = 4.0f;
			local_8g->scl.y = 1.0f;
			TikalSetParameter((struct task *)local_8g->counter.l, local_8g->scl.x, local_8g->scl.y);
			PClearSpeed((struct motionwk2 *)GetPlayerTaskPointer(0)->mwp, GetPlayerWorkPointer(0));
			SetLookingTaskP(0, task_p, 0);
			dsPlay_oneshot(6, 0, 0, 0);
			HintRegistStatusPointer((signed char *)&local_8g->btimer);
			HintMessageStart((struct HintMessageMemory *)&local_8g->ang);
			local_8g->mode = 2;
		}
	}
}

// FUNCTION: SADX 0x008b9650
void tikal_hint_exec_round(struct task *task_p)
{
	struct taskwk *local_18;
	struct NJS_POINT3 calc_vec;

	local_18 = task_p->twp;
	local_18->timer.l += 0x2b7;
	tikal_hint_calc_round(&calc_vec, local_18->timer.l);
	TikalGotoTarget(&local_18->pos, &calc_vec, 1.0f);
	if ((signed char)local_18->btimer == 0)
	{
		CancelLookingAtP(0);
		local_18->wtimer = 0xf0;
		local_18->value.f = 1.0f;
		local_18->mode++;
		dsPlay_oneshot_Dolby(0x2f8, (int)task_p, 1, 0, -1, task_p->twp);
	}
}

// FUNCTION: SADX 0x008b9710
void tikal_hint_exec_away(struct task *task_p)
{
	float local_2cg;
	float local_28;
	struct NJS_POINT3 local_24;
	struct taskwk *local_18;
	struct NJS_POINT3 local_14;

	local_18 = task_p->twp;
	GetPlayerPosition(0, 0, &local_24, 0);
	local_14.x = local_24.x;
	local_14.z = local_24.z;
	local_14.y = local_18->pos.y;
	local_18->value.f += 0.079166666f;
	local_18->timer.l = (int)(360.0 / (94.24776f / local_18->value.f) * 65536.0 / 360.0) + local_18->timer.l;
	local_2cg = njSin(local_18->timer.l);
	local_28 = njCos(local_18->timer.l);
	local_14.x = local_2cg * 15.0f + local_14.x;
	local_14.z = local_28 * 15.0f + local_14.z;
	local_14.y += 0.5f;
	TikalGotoTarget(&local_18->pos, &local_14, local_18->value.f);
	if (((short)local_18->wtimer & 1) == 0)
	{
		TikalSetIllusion((struct task *)local_18->counter.l);
	}
	if ((short)--local_18->wtimer == 0)
	{
		if (local_18->smode == 0)
		{
			dsStop_id((int)task_p);
			local_18->mode++;
			FreeTaskC(task_p);
			local_18->wtimer = 0x12c;
			return;
		}
		DestroyTask(task_p);
	}
}

// FUNCTION: SADX 0x008b98a0
void tikal_hint_exec_idle(struct task *task_p)
{
	struct taskwk *local_8;
	local_8 = task_p->twp;
	if ((short)local_8->wtimer <= 0)
	{
		if (task_p->awp != 0)
			local_8->pos = *(struct NJS_POINT3 *)task_p->awp;
		ObjectTikalHint(task_p);
	}
	else
	{
		local_8->wtimer--;
	}
}

// FUNCTION: SADX 0x008b9910
void tikal_hint_end(struct task *task_p)
{
	dsStop_id((int)task_p);
}

// FUNCTION: SADX 0x008b9930
void tikal_boss_exec(struct task *task_p)
{
	struct taskwk *local_8;
	local_8 = task_p->twp;
	LoopTaskC(task_p);
	(*DAT_00a34568[local_8->mode])(task_p);
}

// STUB: SADX 0x008b9970
void tikal_boss_disappear(struct task *task_p)
{
}

// STUB: SADX 0x008b9a50
void tikal_boss_appear(struct task *task_p)
{
}

// FUNCTION: SADX 0x008b9b60
void tikal_boss_end(struct task *task_p)
{
	tikal_boss_task_p = 0;
	dsStop_id((int)task_p);
}
