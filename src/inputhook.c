#include "decls.h"
#include <math.h>
void inputhook_end(struct task *task_p);
void FUN_0055fa50();
static void inputhook_exec(struct task *task_p);
int FUN_0055f9f0(struct task *param_1, struct hook_list **param_2);
extern struct hook_list *hook_list_p;
extern struct hook_list *hooking_list_p;

// FUNCTION: SADX 0x0055f530
struct task *InputHookInit()
{
	struct task *local_8;
	local_8 = CreateElementalTask(0, 0, inputhook_exec);
	hook_list_p = 0;
	hooking_list_p = 0;
	if (local_8 != 0)
	{
		local_8->dest = inputhook_end;
	}
	return local_8;
}

// FUNCTION: SADX 0x0055f580
long InputHookSet(struct task *hook_task_p, struct NJS_POINT3 *pos_p, long *ang_y_p, long *status_p, long type, float range)
{
	struct hook_list *local_8g;
	struct hook_list *local_cg;

	if (FUN_0055f9f0(hook_task_p, &local_8g) == 0)
	{
		local_cg = local_8g;
		local_8g = (struct hook_list *)MAlloc(0x20);
		if (local_8g == NULL)
		{
			return 0;
		}
		local_8g->prev_p = local_cg;
		if (local_cg != NULL)
		{
			local_cg->next_p = local_8g;
		}
		else
		{
			hook_list_p = local_8g;
		}
		local_8g->next_p = NULL;
	}
	local_8g->check_type = type;
	local_8g->pos_p = pos_p;
	local_8g->ang_y_p = ang_y_p;
	local_8g->status_p = status_p;
	local_8g->range = range;
	local_8g->task_p = hook_task_p;
	return 1;
}

// FUNCTION: SADX 0x0055f630
void InputHookRelease(void)
{
	if (hooking_list_p != 0)
	{
		*hooking_list_p->status_p = 0;
		hooking_list_p = 0;
	}
	PadReadOnP(0xff);
}

// FUNCTION: SADX 0x0055f670
void InputHookDelete(struct task *del_task_p)
{
	struct hook_list *local_8g;
	struct hook_list *local_cj;
	struct hook_list *local_10;

	if (FUN_0055f9f0(del_task_p, &local_8g))
	{
		local_cj = local_8g->prev_p;
		local_10 = local_8g->next_p;
		if (local_8g == hooking_list_p)
		{
			InputHookRelease();
		}
		if (local_cj)
		{
			local_cj->next_p = local_10;
		}
		else
		{
			hook_list_p = local_10;
		}
		if (local_10)
		{
			local_10->prev_p = local_cj;
		}
		Free(local_8g);
	}
}

// FUNCTION: SADX 0x0055f6f0
static void inputhook_exec(struct task *task_p)
{
	float local_58;
	float local_54;
	long local_50;
	int local_4cg;
	struct NJS_POINT3 local_48w;
	int local_3c;
	struct playerwk *local_38o;
	struct NJS_POINT3 local_34q;
	float local_28;
	struct hook_list *local_24;
	float local_20;
	struct hook_list *local_1c;
	long player_ang[3];
	struct hook_list *local_8g;

	if (UNKNOWN_CONDITION)
	{
		FUN_0055f9f0(task_p, &local_8g);
	}
	if (hook_list_p == 0 || (perG[0].press & hold_button) == 0 || hooking_list_p != 0)
	{
		return;
	}
	local_1c = hook_list_p;
	local_24 = 0;
	local_20 = 10000.0f;
	local_38o = GetPlayerWorkPointer(0);
	local_28 = local_38o != 0 ? local_38o->p.rad : 0.0f;
	GetPlayerPosition(0, 0, &local_34q, player_ang);
	do
	{
		if (local_1c->pos_p == 0)
		{
			if (local_24 == 0)
			{
				local_24 = local_1c;
			}
		}
		else
		{
			local_48w = local_34q;
			UNKNOWN_VECTOR_SUB_MACRO(local_48w, *local_1c->pos_p);
			local_50 = (long)(atan2((double)local_48w.x, (double)local_48w.z) * 65536.0 / 6.283184);
			local_4cg = (local_1c->check_type & 4) != 0 ? (short)(local_50 - (-0x4000 - player_ang[1])) : 0;
			local_3c = local_1c->ang_y_p != 0 ? (short)(local_50 + 0x4000 - *local_1c->ang_y_p) : 0;
			if (fabsf((double)local_4cg) < 7281.0f && fabsf((double)local_3c) < 14563.0f)
			{
				local_58 = (local_1c->range + local_28) * (local_1c->range + local_28);
				local_54 = local_48w.x * local_48w.x + local_48w.z * local_48w.z;
				if (((local_1c->check_type & 2) == 0 || fabsf((double)local_48w.y) < 10.0f) && local_54 < local_58 && local_54 < local_20)
				{
					local_20 = local_54;
					local_24 = local_1c;
				}
			}
		}
		local_1c = local_1c->next_p;
	} while (local_1c != 0);
	if (local_24 != 0)
	{
		FUN_0055f990(local_24);
	}
}

// FUNCTION: SADX 0x0055f990
void FUN_0055f990(struct hook_list *param_1)
{
	*param_1->status_p = 1;
	hooking_list_p = param_1;
	PadReadOffP(0xff);
	GetSwitchData();
	PClearSpeed(playermwp[0], GetPlayerWorkPointer(0));
}

// FUNCTION: SADX 0x0055f9e0
void inputhook_end(struct task *task_p)
{
	FUN_0055fa50();
}

// FUNCTION: SADX 0x0055f9f0
int FUN_0055f9f0(struct task *param_1, struct hook_list **param_2)
{
	struct hook_list *local_8 = hook_list_p;
	*param_2 = 0;
	for (local_8 = hook_list_p; local_8 != 0; local_8 = local_8->next_p)
	{
		*param_2 = local_8;
		if (local_8->task_p == param_1)
		{
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0055fa50
void FUN_0055fa50()
{
	struct hook_list *local_8g;
	struct hook_list *local_cg;

	local_8g = hook_list_p;
	while ((local_cg = local_8g) != 0)
	{
		local_8g = local_8g->next_p;
		Free(local_cg);
	}
	hook_list_p = 0;
}
