#include "decls.h"
void inputhook_end(struct task *task_p);
void FUN_0055fa50();
static void inputhook_exec(struct task *task_p);
int FUN_0055f9f0(struct task *param_1, struct hook_list **param_2);
extern struct hook_list *hook_list_p;
extern struct hook_list *hooking_list_p;
extern struct motionwk2 *playermwp[8];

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

// STUB: SADX 0x0055f6f0
static void inputhook_exec(struct task *task_p)
{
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
