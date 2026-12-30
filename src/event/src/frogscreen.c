#include "decls.h"
extern struct MJOIN_VERTEX DAT_0317857c;
extern struct task *task_frog;

// FUNCTION: SADX 0x007da460
void frog_disp(struct task *tp)
{
	njPushMatrix(0);
	FUN_0067d830(0, 0.0, 140.0, -430.0);
	njRotateX(0, 0x1800);
	FUN_0067d2d0(0, 6.0, 6.0, 1.5);
	if (tp->twp->ang.y)
	{
		njRotateY(0, (Uint16)tp->twp->ang.y);
	}
	___njSetTexture(&texlist_frog);
	MJoinVertexes(_action_f_f0001_frog[0].object, _action_f_f0001_frog[0].motion, 0.0, &DAT_0317857c);
	ds_ActionClip((struct NJS_ACTION *)&_action_f_f0001_frog, 0.0, 6.0);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x007da530
void frog_exec(struct task *tp)
{
	tp->twp->ang.y = (tp->twp->ang.y + 0x200) & 0xffff;
	frog_disp(tp);
}

// FUNCTION: SADX 0x007da560
void frog_create(void)
{
	struct task *local_4;

	local_4 = CreateElementalTask(2, 5, 0);
	task_frog = local_4;
	if (local_4 != NULL)
	{
		local_4->exec = frog_exec;
		local_4->disp = frog_disp;
		local_4->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		local_4->twp->ang.y = 0;
	}
}

// FUNCTION: SADX 0x007da5a0
void frog_delete()
{
	if (task_frog)
	{
		FreeTask(task_frog);
		task_frog = 0;
	}
}
