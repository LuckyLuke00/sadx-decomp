#include "decls.h"
void StartPlayerPanelJump(struct taskwk *ptwp);
struct playerwk;
struct taskwk;
struct NJS_POINT3;
	struct NJS_POINT3 b;
extern long action_button;
void FUN_0053e4f0(struct taskwk *param_1, int param_2, int param_3);
struct task;
extern struct NJS_TEXLIST texlist_m_sboard_snowboard;
extern struct NJS_MOTION **___MILES_MOTIONS;
extern struct obj **___MILES_OBJECTS;
extern struct NJS_MODEL **___MILES_MODELS;
void FUN_0053ba40(void);
extern long ulGlobalMode;
extern unsigned char DAT_05cd14e1;
void AddScore(long add);
void MilesSEControle(struct task *tp);

// FUNCTION: SADX 0x005360c0
long Board_AddScore(long score)
{
	if (ulGlobalMode == 9 && DAT_05cd14e1 == 1)
	{
		AddScore((int)score);
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x005360f0
void FUN_005360f0(struct taskwk *param_1, struct playerwk *param_2)
{
	param_1->mode = 1;
	param_2->waittimer = 0;
	MilesChangeWaitingMotion(param_1, param_2);
}

// FUNCTION: SADX 0x00536230
void MilesDestruct(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	FUN_0053ba40();
	PDestruct(local_8->counter.b[0]);
	dsStop_id((int)local_8);
	ReleasePlayersTexture(2);
}

// STUB: SADX 0x00536270
void FUN_00536270(struct task *param_1, void *param_2)
{
}

// STUB: SADX 0x005370b0
float GetUnitVector(struct NJS_POINT3 *vec)
{
	return (float)0;
}

// STUB: SADX 0x00537180
void MilesChangeRunningMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x00538070
void MilesSBoardSlideSECall(struct taskwk *twp, struct playerwk *pwp)
{
	if (pwp->spd.x < pwp->p.jog_speed)
		return;
	int local_8;
	if ((((ssStageNumber << 8) | ssActNumber) & 0xff00) == 0x800)
	{
		if (pwp->attr == 4)
		{
			local_8 = 0xe1;
		}
		else if (pwp->attr == 8)
		{
			local_8 = 0xe3;
		}
		else
		{
			local_8 = 0xe2;
		}
	}
	else
	{
		local_8 = 0x2d9;
	}
	PSetLoopSECallForTheMode((long)local_8, (unsigned char)twp->counter.b[0], (short)(signed char)twp->mode);
}

// STUB: SADX 0x00538110
long MilesCheckDamage(struct taskwk *twp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x00538270
long MilesCheckJump(struct taskwk *twp, struct playerwk *pwp)
{
	if (PCheckJump(twp, pwp) == 2)
	{
		if (twp->flag & 0x800)
		{
			MilesThrowTheObjectOut(twp, pwp);
		}
		StartPlayerPanelJump(twp);
		twp->mode = 0x28;
		pwp->mj.reqaction = 0x5f;
		twp->flag &= ~2;
		pwp->jumptimer = 0;
		FUN_0053e4f0(twp, 0x11, 0);
		return 1;
	}
	else if (PCheckJump(twp, pwp))
	{
		if (twp->flag & 0x800)
		{
			long local_8 = PCheckHoldObject(twp);
			if (local_8 & 0x200)
			{
				twp->mode = 0x1d;
				pwp->spd.y = pwp->p.jmp_y_spd;
				pwp->mj.reqaction = 0x3e;
				twp->flag &= ~2;
				pwp->jumptimer = 0;
				FUN_0053e4f0(twp, 0x11, 0);
				return 1;
			}
			else
			{
				MilesThrowTheObjectOut(twp, pwp);
			}
		}
		twp->mode = 6;
		pwp->spd.y = pwp->p.jmp_y_spd;
		if (pwp->ttp)
		{
			struct forcewk *local_c = pwp->ttp->fwp;
			if (local_c)
			{
				SetAccelerationP(twp->counter.b[0], local_c->pos_spd.x, local_c->pos_spd.y, local_c->pos_spd.z);
			}
		}
		pwp->mj.reqaction = 0xe;
		pwp->work.f = 2.0f;
		twp->flag &= ~2;
		twp->flag |= 0x500;
		pwp->jumptimer = 0;
		FUN_0053e4f0(twp, 0x11, 0);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x00538480
int FUN_00538480(void *param_1, void *param_2)
{
	if (perG[*(unsigned char *)((char *)param_1 + 8)].press & action_button)
	{
		*(char *)param_1 = 0xa;
		PClearSpeed(0, (struct playerwk *)param_2);
		*(short *)((char *)param_2 + 0x124) = 0x13;
		*(float *)param_2 = 0.0f;
		*(short *)((char *)param_1 + 4) &= ~0x500;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x005394e0
long MilesCheckAutoPilot(struct taskwk *twp)
{
	struct eventwk *local_8;

	local_8 = twp->ewp;
	switch (local_8->move.mode)
	{
	case 1:
	case 2:
	case 3:
	case 4:
		twp->flag |= 0x4000;
		break;
	case 6:
		SetAutoPilotForYRotationP(twp->counter.b[0], local_8->move.param.ang.y);
		break;
	case 5:
		SetAutoPilotForYRotationP(twp->counter.b[0], local_8->move.param.ang.y + 0x4000 - twp->ang.y);
		break;
	default:
		twp->flag &= ~0x4000;
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x0053a070
long MilesCheckInputInSnowBoard(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((twp->flag & 0x1000) == 0)
	{
		return 0;
	}
	switch (twp->smode)
	{
		case 24:
			twp->mode = 0xa;
			pwp->mj.reqaction = 0x13;
			pwp->p.height = 9.0f;
			pwp->p.center_height = pwp->p.height * 0.5;
			break;
		case 19:
			twp->mode = 0x3e;
			if (GetMRaceResult() == 1)
			{
				pwp->mj.reqaction = 0x36;
			}
			else
			{
				pwp->mj.reqaction = 0x38;
			}
			twp->ang.z = 0;
			twp->ang.x = 0;
			mwp->spd.z = 0.0f;
			mwp->spd.y = 0.0f;
			mwp->spd.x = 0.0f;
			pwp->spd.z = 0.0f;
			pwp->spd.y = 0.0f;
			pwp->spd.x = 0.0f;
			twp->timer.b[3] = twp->timer.b[3] | 8;
			CancelLookingAtP(0);
			break;
	}
	return 1;
}

// FUNCTION: SADX 0x0053a180
long MilesCheckBeInTheAir(struct taskwk *twp, struct playerwk *pwp)
{
	if (((twp->flag & 3) == 0))
	{
		if ((twp->flag & 0x100) != 0)
		{
			twp->mode = 6;
			return 1;
		}
		else if ((0x800 & twp->flag) != 0)
		{
			if ((PCheckHoldObject(twp) & 0x200) != 0)
			{
				twp->mode = 0x1c;
				pwp->mj.reqaction = 0x52;
				return 1;
			}
			MilesThrowTheObjectOut(twp, pwp);
		}
		twp->mode = 0xa;
		pwp->mj.reqaction = 0x13;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0053a220
long MilesCheckStop(struct taskwk *twp, struct playerwk *pwp)
{
	if (PCheckPower(twp, 0, 0) == 0 && pwp->spd.x == 0.0f)
	{
		if ((twp->flag & 0x800) != 0)
		{
			if ((PCheckHoldObject(twp) & 0xc00) != 0)
			{
				twp->mode = 0x18;
				pwp->mj.reqaction = 0x4f;
			}
			else
			{
				twp->mode = 0x17;
				pwp->mj.reqaction = 0x3e;
			}
		}
		else
		{
			FUN_005360f0(twp, pwp);
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0053a2c0
int FUN_0053a2c0(char *param_1, int param_2)
{
	if (*(float *)(param_2 + 0x38) < *(float *)(param_2 + 0xc4))
	{
		if (*(float *)(param_2 + 0x38) <= 0.0f)
		{
			*param_1 = 1;
			*(unsigned short *)(param_2 + 0x124) = 0x24;
		}
		else
		{
			*param_1 = 2;
			*(unsigned short *)(param_2 + 0x124) = 0x24;
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// STUB: SADX 0x0053a330
long MilesCheckHoldObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x0053a470
long MilesCheckPickObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_8;

	PAdjustHoldingPosition(twp, mwp, pwp);
	if (pwp->mj.nframe >= 12.0f)
	{
		local_8 = PCheckHoldObject(twp);
		if (local_8)
		{
			switch (PCheckColliAngle(twp, mwp))
			{
			case 4:
				if ((local_8 & 0x200) != 0)
				{
					twp->mode = 0x17;
					FUN_0053e4f0(twp, 0x4d8, 0);
					pwp->htp = twp->cwp->hit_cwp->mytask;
					pwp->htp->twp->flag = pwp->htp->twp->flag | 0x1000;
					twp->flag = twp->flag | 0x800;
					twp->flag = twp->flag & ~0x8;
					return 1;
				}
				break;
			}
		}
		FUN_005360f0(twp, pwp);
	}
	return 0;
}

// STUB: SADX 0x0053ac60
void MilesThrowTheObjectOut(struct taskwk *twp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x0053b090
void MilesHoldOnPillar(struct taskwk *twp, struct playerwk *pwp)
{
	int local_ci;
	int local_8g;
	float local_10;

	local_ci = *(int *)((char *)pwp->htp + 0x20);
	local_8g = *(int *)((char *)pwp->htp + 0x24);
	if (local_ci == 0)
	{
		twp->mode = 1;
	}
	else
	{
		if (local_8g == 0)
		{
			local_10 = 30.0f;
		}
		else
		{
			local_10 = *(float *)((char *)local_8g + 0x34);
		}
		twp->pos.x = *(float *)((char *)local_ci + 0x20) - njCos(twp->ang.y) * local_10;
		twp->pos.z = *(float *)((char *)local_ci + 0x28) - njSin(twp->ang.y) * local_10;
	}
}

// STUB: SADX 0x0053b120
int FUN_0053b120(struct task *param_1)
{
	return (int)0;
}

// FUNCTION: SADX 0x0053b210
long FUN_0053b210(struct taskwk *param_1, struct playerwk *param_2)
{
	if (perG[param_1->counter.b[0]].press & action_button)
	{
		param_1->mode = 4;
		param_2->mj.reqaction = 0xf;
		param_1->flag |= 0x500;
		param_2->work.f = param_2->spd.x;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0053b270
long MilesCheckStartTAttack(struct taskwk *twp, struct playerwk *pwp)
{
	struct PDS_PERIPHERAL *local_8;

	if ((perG[twp->counter.b[0]].press & action_button) != 0 && (twp->flag & 0x2000) == 0)
	{
		twp->mode = 0x14;
		*(short *)((char *)pwp + 0x124) = 0x2b;
		*(char *)((char *)twp + 0xe) = *(char *)((char *)twp + 0xe) | 2;
		*(float *)((char *)pwp + 0x7c) = 0.0f;
		*(float *)((char *)pwp + 0x80) = 0.0f;
		*(float *)((char *)pwp + 0x84) = 0.0f;
		*(float *)((char *)pwp + 0x88) = 0.0f;
		*(float *)((char *)pwp + 0x8c) = 0.0f;
		*(float *)((char *)pwp + 0x90) = 0.0f;
		local_8 = (struct PDS_PERIPHERAL *)*(int *)((char *)___MILES_OBJECTS + 0x40);
		local_8->release = 0;
		local_8 = (struct PDS_PERIPHERAL *)*(int *)((char *)___MILES_OBJECTS + 0x44);
		local_8->release = 0;
		FUN_0053e4f0(twp, 0x305, 0);
		return 1;
	}
	return 0;
}

// STUB: SADX 0x0053b850
void MilesReformTailDependOnX()
{
}

// FUNCTION: SADX 0x0053ba40
void FUN_0053ba40(void)
{
	*(int *)((char *)*(void **)((char *)___MILES_OBJECTS + 0x38) + 0x14) = 0;
	*(int *)((char *)*(void **)((char *)___MILES_OBJECTS + 0x3c) + 0x14) = 0;
	*(int *)((char *)*(void **)((char *)___MILES_OBJECTS + 0x30) + 4) = *(int *)((char *)___MILES_MODELS + 0x14);
	*(int *)((char *)*(void **)((char *)___MILES_OBJECTS + 0x34) + 4) = *(int *)((char *)___MILES_MODELS + 0x18);
}

// FUNCTION: SADX 0x0053be50
int FUN_0053be50(char param_1, struct NJS_POINT3 *param_2)
{
	struct task *local_cg;
	struct motionwk *local_8g;

	local_cg = CreateElementalTask(2, 2, MilesDirectAhead);
	if (local_cg != 0)
	{
		local_8g = (struct motionwk *)MAlloc(0x88);
		if (local_8g == 0)
		{
			FreeTask(local_cg);
			return 0;
		}
		local_cg->mwp = local_8g;
		local_cg->twp->counter.b[0] = param_1;
		*(long *)((char *)local_8g + 0x58) = *(long *)param_2;
		*(long *)((char *)local_8g + 0x5c) = *(long *)((char *)param_2 + 4);
		*(long *)((char *)local_8g + 0x60) = *(long *)((char *)param_2 + 8);
	}
	else
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x0053bee0
int FUN_0053bee0(unsigned char param_1, struct NJS_POINT3 *param_2)
{
	struct task *local_cg;
	struct motionwk *local_8g;

	local_cg = CreateElementalTask(2, 2, MilesDirectAhead2);
	if (local_cg != 0)
	{
		local_8g = (struct motionwk *)MAlloc(0x88);
		if (local_8g == 0)
		{
			FreeTask(local_cg);
			return 0;
		}
		local_cg->mwp = local_8g;
		local_cg->twp->counter.b[0] = param_1;
		*(long *)((char *)local_8g + 0x58) = *(long *)param_2;
		*(long *)((char *)local_8g + 0x5c) = *(long *)((char *)param_2 + 4);
		*(long *)((char *)local_8g + 0x60) = *(long *)((char *)param_2 + 8);
	}
	else
	{
		return 0;
	}
	return 1;
}

// STUB: SADX 0x0053cb70
void MilesStareAt(struct pheadeyewk *phewp)
{
}

// STUB: SADX 0x0053ddc0
void MilesHeadSpikesShakeEnd(struct task *tp)
{
}

// FUNCTION: SADX 0x0053ddf0
void MilesFaceMotion(struct task *tp)
{
	struct motionwk *local_8;

	local_8 = (struct motionwk *)CAlloc(1, 0x20);
	if (local_8 == 0)
	{
		return;
	}
	tp->mwp = local_8;
	*(long *)((char *)local_8 + 0x18) = *(long *)((char *)___MILES_OBJECTS + 0x118);
	local_8->ang_aim.x = *(long *)___MILES_MOTIONS;
	tp->dest = PlayerFaceMotionEnd;
	tp->exec = MilesFaceMotionExec;
}

// FUNCTION: SADX 0x0053de50
void MilesFaceMotionExec(struct task *tp)
{
	struct motionwk *local_cg;
	struct taskwk *local_8g;

	local_cg = tp->mwp;
	local_8g = playertwp[tp->twp->counter.b[0]];
	if (local_cg == (struct motionwk *)0x0 || local_8g == (struct taskwk *)0x0)
	{
		FreeTask(tp);
		return;
	}
	if (((local_8g->timer.b[3] & 0x20) == 0) || EV_CheckCansel() == 0)
	{
		*(void **)((char *)*(void **)((char *)___MILES_OBJECTS + 0x110) + 0x30) = *(void **)((char *)___MILES_OBJECTS + 0x114);
		*(int *)((char *)local_cg + 0x10) = *(int *)((char *)___MILES_OBJECTS + 0x108);
		*(int *)((char *)local_cg + 0x14) = *(int *)((char *)___MILES_OBJECTS + 0x10c);
	}
	else
	{
		*(void **)((char *)*(void **)((char *)___MILES_OBJECTS + 0x108) + 0x30) = *(void **)((char *)___MILES_OBJECTS + 0x10c);
		*(int *)((char *)local_cg + 0x10) = *(int *)((char *)___MILES_OBJECTS + 0x110);
		*(int *)((char *)local_cg + 0x14) = *(int *)((char *)___MILES_OBJECTS + 0x114);
	}
	PlayerFaceMotionExec(tp);
}

// FUNCTION: SADX 0x0053df40
void MilesSnowBoard(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	local_8->timer.ptr = *(void **)((char *)___MILES_OBJECTS + 0x11c);
	local_8->value.ptr = &texlist_m_sboard_snowboard;
	tp->mwp->weight = 0.02f;
	NeonuLoadTexture((struct NJS_TEXLIST *)local_8->value.ptr);
	tp->dest = DstrReleaseTexture;
	tp->exec = ExecuteMilesSnowBoard;
	tp->disp = DisplayMilesSnowBoard;
}

// STUB: SADX 0x0053dfb0
void ExecuteMilesSnowBoard(struct task *tp)
{
}

// STUB: SADX 0x0053e320
void SetMilesFinishAction()
{
}

// FUNCTION: SADX 0x0053e4f0
void FUN_0053e4f0(struct taskwk *param_1, int param_2, int param_3)
{
	if (param_1->counter.b[0] == 1)
		return;
	dsPlay_oneshot(param_2, 0, param_3, 0);
}

// FUNCTION: SADX 0x0053e520
void SetMilesSE_Push(struct taskwk *twp)
{
	if (!(1 != twp->counter.b[0] && PCheckHoldObject(twp) & 0x400))
		return;
	dsPlay_timer(0xf, (int)twp, 1, 0, 2);
}

// FUNCTION: SADX 0x0053e560
void FUN_0053e560(struct taskwk *param_1)
{
	if (param_1->counter.b[0] == 1)
		return;
	dsStop_num(0xf);
}

// FUNCTION: SADX 0x0053e580
void FUN_0053e580(int param_1)
{
	struct task *local_8;
	local_8 = CreateElementalTask(8, 1, MilesSEControle);
	if (local_8)
	{
		local_8->awp->work.sl[0] = 6;
		local_8->awp->work.sl[1] = param_1;
	}
}

// FUNCTION: SADX 0x0053e5c0
void MilesSEControle(struct task *tp)
{
	struct anywk *local_8;

	local_8 = tp->awp;
	local_8->work.sl[0] = local_8->work.sl[0] - 1;
	if (local_8->work.sl[0] <= 0)
	{
		Serif_Play(local_8->work.sl[1]);
		DestroyTask(tp);
	}
}

// FUNCTION: SADX 0x0053e610
long IsTailsWhistling(struct taskwk *twp)
{
	if (twp->mode == 0x42)
		return 1;
	return 0;
}

// FUNCTION: SADX 0x0054fc40
long IsTailsPutting(struct taskwk *twp)
{
	if (twp->mode == 0x16)
		return 1;
	return 0;
}

// FUNCTION: SADX 0x0054fc60
long IsTailsShakingTree(struct taskwk *twp)
{
	if (twp->mode == 0x22)
		return 1;
	return 0;
}
