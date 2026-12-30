#include "decls.h"
struct CharMdlWk;
void FUN_0061e610(unsigned short param_1);
extern const unsigned short PlayerNoTbl[7];
void SetCharMdlsLocOut(struct CharMdlWk *wkp);
void charmdl_exec(struct task *tp);
void FUN_0061e5b0(struct task *param_1);
extern long perspective_value;
void FUN_0061e250(struct task *param_1);
extern struct task *CharMdlTp;
extern float CharAlpha;
void FUN_0061def0(struct task *param_1);
void charmdl_exec(struct task *tp);
void FUN_0061e570(struct task *param_1);

// FUNCTION: SADX 0x0061de70
struct task *FUN_0061de70(void)
{
	struct task *local_8g;
	struct anywk *local_cg;

	local_8g = CreateElementalTask(0, 3, charmdl_exec);
	CharMdlTp = local_8g;
	if (CharMdlTp != 0)
	{
		local_cg = (struct anywk *)CAlloc(1, 0x38);
		local_8g->awp = local_cg;
		FUN_0061def0(local_8g);
		local_8g->exec = charmdl_exec;
		local_8g->disp = charmdl_disp;
		local_8g->dest = FUN_0061e570;
		CharAlpha = 0.0;
	}
	return local_8g;
}

// FUNCTION: SADX 0x0061def0
void FUN_0061def0(struct task *param_1)
{
	struct anywk *local_8g;
	struct taskwk *local_cg;
	struct task *local_10g;

	local_8g = param_1->awp;
	___dsSetPalette(2);
	local_10g = CreateElementalTask(6, 0, ghAdvertiseCamera);
	*(struct task **)((char *)local_8g + 0x1c) = local_10g;
	if (local_10g != 0)
	{
		local_cg = ((struct task *)*(struct task **)((char *)local_8g + 0x1c))->twp;
		local_cg->ang.z = 0;
		local_cg->ang.y = 0;
		local_cg->ang.x = 0;
		local_cg->pos.z = 0.0;
		local_cg->pos.y = 0.0;
		local_cg->pos.x = 0.0;
	}
	InitCharMdls((struct CharMdlWk *)local_8g);
	*(char *)((char *)local_8g + 0x2c) = 0;
	*(char *)((char *)local_8g + 0x34) = 0;
}

// STUB: SADX 0x0061df90
void InitCharMdls(struct CharMdlWk *wkp)
{
}

// STUB: SADX 0x0061e0d0
void FUN_0061e0d0(int param_1)
{
}

// STUB: SADX 0x0061e160
void SetCharMdlsLocOut(struct CharMdlWk *wkp)
{
}

// FUNCTION: SADX 0x0061e200
void charmdl_exec(struct task *tp)
{
	struct anywk *local_8;

	local_8 = tp->awp;
	if ((signed char)local_8->work.sb[0x2c] < 2)
	{
		SetCharMdlsLocOut((struct CharMdlWk *)local_8);
		local_8->work.sb[0x2c]++;
	}
	else
	{
		FUN_0061e250((struct task *)local_8);
	}
}

// STUB: SADX 0x0061e250
void FUN_0061e250(struct task *param_1)
{
}

// FUNCTION: SADX 0x0061e2d0
void charmdl_disp(struct task *tp)
{
	struct anywk *local_8;

	local_8 = tp->awp;
	___njSetPerspective(0x31c7);
	perspective_value = 0x31c7;
	if ((signed char)local_8->work.sb[0x2c] >= 2)
	{
		DispCharMdls((struct CharMdlWk *)local_8);
	}
}

// FUNCTION: SADX 0x0061e570
void FUN_0061e570(struct task *param_1)
{
	struct task *local_8;
	local_8 = (struct task *)param_1->awp;
	if (local_8->ocp != (struct OBJ_CONDITION *)0x0)
	{
		DestroyTask((struct task *)local_8->ocp);
	}
	FUN_0061e5b0(local_8);
}

// FUNCTION: SADX 0x0061e5b0
void FUN_0061e5b0(struct task *param_1)
{
	int local_8;

	for (local_8 = 0; local_8 < 7; local_8++)
	{
		if (*(struct task **)((char *)param_1 + local_8 * 4) != NULL)
		{
			DestroyTask(*(struct task **)((char *)param_1 + local_8 * 4));
		}
		if (local_8 != 6)
		{
			FUN_0061e610(PlayerNoTbl[local_8]);
		}
	}
}

// FUNCTION: SADX 0x0061e690
void FreeAdvaCharMdlTask()
{
	if (CharMdlTp != 0)
	{
		DestroyTask(CharMdlTp);
	}
	CharMdlTp = 0;
}

// FUNCTION: SADX 0x0061e6c0
void SetCharMdlSelFlg(unsigned char flg)
{
	((unsigned char *)CharMdlTp->awp)[0x34] = flg;
}
