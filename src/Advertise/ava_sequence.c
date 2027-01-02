#include "decls.h"
#include "../advertise.h"
#include <stddef.h>
struct FUN_0059d540_0
{
	enum AdvaModeEnum field_0x0;
	struct ModeSelPrmType field_0x4;
};
struct FUN_0059d540_1
{
	struct FUN_0059d540_0 *field_0x0;
	enum AdvaModeEnum field_0x4;
	enum AdvaModeEnum field_0x8;
	enum AdvaModeEnum field_0xc;
	int field_0x10;
	int field_0x14;
	enum AdvaModeEnum field_0x18;
	short field_0x1c;
	unsigned char field_0x1e;
	unsigned char field_0x1f;
	unsigned char field_0x20;
	unsigned char field_0x21;
};
extern struct FUN_0059d540_0 *DAT_026189f8[3];
extern struct task *(*DAT_02618a08[24])(struct ModeSelPrmType *);
extern struct task *SeqTp;
void FUN_0059da70(struct task *param_1);
void AvaReleaseTexForAll();
extern void (*DAT_02618a68[1])(void);
extern int FlagHiresoWaku;
void FUN_0059da10(int param_1);
void FUN_0059d700(struct FUN_0059d540_0 *param_1);
void FUN_0059d6b0(struct task *param_1);

// FUNCTION: SADX 0x0059d4b0
struct task *SetAdvaSequenceTask(struct SeqPrmType *prmp)
{
	struct task *local_8g;
	struct anywk *local_cg;

	if (SeqTp != 0)
	{
		while (1)
		{
		}
	}
	local_8g = CreateElementalTask(0, 3, sequence_exec);
	SeqTp = local_8g;
	if (SeqTp != 0)
	{
		local_cg = (struct anywk *)CAlloc(1, 0x24);
		local_8g->awp = local_cg;
		sequence_init(local_8g, prmp);
		local_8g->exec = sequence_exec;
		local_8g->dest = sequence_end;
	}
	return local_8g;
}

// FUNCTION: SADX 0x0059d540
void sequence_init(struct task *tp, struct SeqPrmType *prmp)
{
	struct FUN_0059d540_1 *local_8 = (struct FUN_0059d540_1 *)tp->awp;
	AvaLoadTexForCommon();
	InitAvaCmnPrm();
	local_8->field_0x8 = ADVA_MODE_NONE;
	local_8->field_0x10 = -1;
	local_8->field_0x14 = 0;
	local_8->field_0x1f = 0;
	local_8->field_0x20 = 1;
	local_8->field_0x21 = 1;
	if (prmp->Sequence == ADVA_FMD_TRIAL)
	{
		local_8->field_0x0 = DAT_026189f8[1];
	}
	else if (prmp->Sequence == ADVA_FMD_H2P)
	{
		local_8->field_0x0 = DAT_026189f8[2];
	}
	else
	{
		local_8->field_0x0 = DAT_026189f8[prmp->Sequence];
	}
	if (Magic::Base::App::Get("InitAdvaMode"))
	{
		local_8->field_0x4 = (enum AdvaModeEnum)(int)Magic::Base::App::Get("InitAdvaMode");
		local_8->field_0xc = (enum AdvaModeEnum)(int)Magic::Base::App::Get("InitAdvaMode");
		Magic::Base::App::Set("InitAdvaMode", 0);
	}
	else
	{
		local_8->field_0x4 = local_8->field_0x0->field_0x0;
		local_8->field_0xc = local_8->field_0x0->field_0x0;
	}
	FUN_0059d650(local_8->field_0x0);
	local_8->field_0x1e = 0;
	local_8->field_0x1c = 0;
	SetDialogTask();
}

// FUNCTION: SADX 0x0059d650
void FUN_0059d650(struct FUN_0059d540_0 *param_1)
{
	struct task *local_8g;
	struct anywk *local_cg;
	local_8g = CreateElementalTask(0, 3, FUN_0059d6b0);
	if (local_8g != 0)
	{
		local_cg = (struct anywk *)CAlloc(1, 8);
		local_8g->awp = local_cg;
		local_cg->work.ptr[0] = param_1;
		local_cg->work.ul[1] = 1;
		local_8g->exec = FUN_0059d6b0;
	}
	return;
}

// FUNCTION: SADX 0x0059d6b0
void FUN_0059d6b0(struct task *param_1)
{
	struct anywk *local_8 = param_1->awp;
	if (--local_8->work.sl[1] <= 0)
	{
		FUN_0059d700((struct FUN_0059d540_0 *)local_8->work.ptr[0]);
		DestroyTask(param_1);
	}
}

// FUNCTION: SADX 0x0059d700
void FUN_0059d700(struct FUN_0059d540_0 *param_1)
{
	struct ModeSelPrmType local_14;
	calcvsyncsyoriochi();
	loop_count = 0;
	while (param_1->field_0x0 != ADVA_MODE_NONE)
	{
		local_14.PrevMode = param_1->field_0x4.PrevMode;
		local_14.NextMode = param_1->field_0x4.NextMode;
		local_14.NextModeSub = param_1->field_0x4.NextModeSub;
		DAT_02618a08[param_1->field_0x0](&local_14);
		param_1++;
	}
}

// FUNCTION: SADX 0x0059d770
void sequence_exec(struct task *tp)
{
	struct FUN_0059d540_1 *local_8 = (struct FUN_0059d540_1 *)tp->awp;
	FlagHiresoWaku = 1;
	if (local_8->field_0x1e)
	{
		local_8->field_0x1c = 10;
		local_8->field_0x1e = 0;
	}
	if (local_8->field_0x1c)
	{
		local_8->field_0x1c--;
		if (local_8->field_0x1c <= 0)
		{
			if (local_8->field_0x18 == ADVA_MODE_NONE)
			{
				FUN_0059da70((struct task *)ADVA_MODE_VANISH);
			}
			else
			{
				FUN_0059da70((struct task *)local_8->field_0x18);
			}
		}
	}
	switch (local_8->field_0x4)
	{
	case ADVA_MODE_VANISH:
		if (local_8->field_0x1f == 1)
		{
			local_8->field_0x4 = ADVA_MODE_END;
		}
		break;
	case ADVA_MODE_END:
		switch (local_8->field_0x10)
		{
		case 1:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = 1;
			break;
		case 100:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = 100;
			break;
		case 101:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = 101;
			break;
		case 102:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = 102;
			break;
		case 103:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = 103;
			break;
		case 104:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = 104;
			break;
		case 106:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = 106;
			break;
		case 107:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = 107;
			SetEntranceNumber(0);
			break;
		case 109:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = 109;
			break;
		default:
			((struct FUN_0059d540_1 *)SeqTp->awp)->field_0x14 = -1;
			break;
		}
		AvaReleaseTexForAll();
		SetGblPlayerAndStage();
		local_8->field_0x4 = ADVA_MODE_END2;
		break;
	default:
		local_8->field_0x1f = 0;
		break;
	}
}

// FUNCTION: SADX 0x0059d9d0
void sequence_end(struct task *tp)
{
	struct anywk *local_8;

	local_8 = tp->awp;
	FlagHiresoWaku = 0;
	AvaReleaseTexForAll();
	FUN_0059da10(*(int *)local_8);
	FreeDialogTask();
}

// FUNCTION: SADX 0x0059da10
void FUN_0059da10(int param_1)
{
	while (*(int *)param_1 != 0)
	{
		DAT_02618a68[*(int *)param_1]();
		param_1 += 0x10;
	}
}

// FUNCTION: SADX 0x0059da40
void FreeAdvaSequenceTask()
{
	if (SeqTp != 0)
	{
		DestroyTask(SeqTp);
		SeqTp = 0;
	}
}

// FUNCTION: SADX 0x0059da70
void FUN_0059da70(struct task *param_1)
{
	if (SeqTp->awp->work.ptr[1] != param_1)
	{
		SeqTp->awp->work.ptr[2] = SeqTp->awp->work.ptr[1];
		SeqTp->awp->work.ptr[1] = param_1;
	}
}

// FUNCTION: SADX 0x0059dab0
void CharSelAdvaModeProcedure(enum AdvaModeEnum nextnext)
{
	ChgCharSelNextAdvaMode(nextnext);
	CmnAdvaModeProcedure(ADVA_MODE_CHAR_SEL);
}

// FUNCTION: SADX 0x0059dad0
void CmnAdvaModeProcedure(enum AdvaModeEnum mode)
{
	struct anywk *local_8;
	local_8 = SeqTp->awp;
	EndAdvaBGM();
	*(char *)((char *)local_8 + 0x1e) = 1;
	*(int *)((char *)local_8 + 0x18) = (int)mode;
}
