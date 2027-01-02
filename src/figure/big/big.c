#include "decls.h"
extern struct NJS_MOTION **___BIG_MOTIONS;
extern struct obj **___BIG_OBJECTS;
extern struct NJS_MODEL *h_list[2];
void FUN_0050ce80(char *param_1, int param_2, char *param_3);
long PAdjustHoldingPosition(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp);
long PCheckHoldObject(struct taskwk *twp);
long PCheckColliAngle(struct taskwk *twp, struct motionwk2 *mwp);
long FUN_0050aa70(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
extern struct taskwk *camera_twp;
extern struct taskwk *playertwp[8];
int dsPlay_oneshot(int tone, int id, int pri, int volofs);
long FUN_0050aa70(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
extern unsigned short Big_Fish_Flag;
void CameraReleaseCollisionCamera();
long FUN_0050aa70(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
extern short ssStageNumber;
extern short ssActNumber;
extern struct NJS_ACTION **___BIG_ACTIONS;
extern struct PL_ACTION big_action[];

// FUNCTION: SADX 0x00508980
void BigDestruct(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	PDestruct(local_8->counter.b[0]);
	dsStop_id((int)local_8);
	if ((((ssStageNumber << 8) | (short)ssActNumber) & 0xff00) == 0x1300)
	{
		late_ReleaseTexture(&texlist_big);
	}
	else
	{
		ReleasePlayersTexture(7);
	}
}

// STUB: SADX 0x005089f0
void BigResetPosition(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x005090e0
void BigChangeRunningMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x00509620
long BigCheckDamage(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x00509740
long BigCheckJump(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (PCheckJump(twp, pwp))
	{
		dsPlay_oneshot(0x51e, 0, 0, 0);
		if (twp->flag & 0x800)
		{
			if (pwp->htp && (pwp->htp->twp->flag & 0x1000))
			{
				twp->mode = 0x17;
				pwp->spd.y = pwp->p.jmp_y_spd;
				pwp->mj.reqaction = 0x25;
				twp->flag &= ~2;
				pwp->jumptimer = 0;
				dsPlay_oneshot(0x11, 0, 0, 0);
				return 1;
			}
			else
			{
				BigThrowTheObjectOut(twp, mwp, pwp);
			}
		}
		twp->mode = 4;
		pwp->spd.y = pwp->p.jmp_y_spd;
		if (pwp->ttp)
		{
			struct forcewk *local_8 = pwp->ttp->fwp;
			if (local_8)
			{
				SetAccelerationP(twp->counter.b[0], local_8->pos_spd.x, local_8->pos_spd.y, local_8->pos_spd.z);
			}
		}
		pwp->mj.reqaction = 0xf;
		twp->flag &= ~2;
		pwp->jumptimer = 0;
		dsPlay_oneshot(0x11, 0, 0, 0);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x005098c0
long BigCheckWater(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 v;

	if ((*(long *)((char *)pwp + 0x1e4) & 0x400002) != 0)
	{
		v.z = 0.0f;
		v.x = v.z;
		v.y = pwp->p.eyes_height;
		PConvertVector_P2G(twp, &v);
		njAddVector((NJS_VECTOR *)&v, (NJS_VECTOR *)&twp->pos);
		if (*(float *)((char *)pwp + 0x1ec) < v.y)
		{
			return 1;
		}
		return 0;
	}
	return 1;
}

// STUB: SADX 0x00509950
long BigCheckAtack(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x00509a00
long BigCheckAtack_W(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (BigCheckWater(twp, mwp, pwp) != 0 && (perG[twp->counter.b[0]].press & action_button) != 0)
	{
		pwp->mj.reqaction = 0x42;
		twp->mode = 0x28;
		return 1;
	}
	return 0;
}

// STUB: SADX 0x0050a9a0
long BigCheckFloat(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x0050aa30
long BigCheckBeInTheWater(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (FUN_0050aa70(twp, mwp, pwp) != 0)
	{
		twp->mode = 0x2f;
		pwp->mj.reqaction = 0x5c;
		return 1;
	}
	return 0;
}

// STUB: SADX 0x0050aa70
long FUN_0050aa70(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	return (long)0;
}

// FUNCTION: SADX 0x0050aaf0
long BigCheckBeInTheAir(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((((short)twp->flag | pwp->flag) & 3) == 0)
	{
		if ((twp->flag & 0x800) != 0)
		{
			if ((PCheckHoldObject(twp) & 0x200) != 0)
			{
				twp->mode = 0x16;
				pwp->mj.reqaction = 0x27;
				return 1;
			}
			BigThrowTheObjectOut(twp, mwp, pwp);
		}
		twp->mode = 8;
		pwp->mj.reqaction = 0xe;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0050ab80
long BigCheckStop(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (PCheckPower(twp, 0, 0) == 0 && pwp->spd.x == 0.0f)
	{
		if ((twp->flag & 0x800) != 0)
		{
			if (twp->mode == 0xa || twp->mode == 0x1c || twp->mode == 0x1a)
			{
				twp->mode = 0x12;
				pwp->mj.reqaction = 0x24;
			}
			else
			{
				twp->mode = 0x11;
				BigChangeWaitingMotion(twp, mwp, pwp);
			}
		}
		else
		{
			FUN_0050ce80((char *)twp, (int)mwp, (char *)pwp);
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0050ac30
long FUN_0050ac30(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	long local_8;

	PAdjustHoldingPosition(param_1, param_2, param_3);
	if (param_3->mj.nframe >= 6.0f)
	{
		local_8 = PCheckHoldObject(param_1);
		if (local_8)
		{
			switch (PCheckColliAngle(param_1, param_2))
			{
			case 4:
				if ((local_8 & 0x200) != 0)
				{
					param_1->mode = 0x34;
					return 1;
				}
				break;
			}
			FUN_0050ce80((char *)param_1, (int)param_2, (char *)param_3);
		}
	}
	return 0;
}

// STUB: SADX 0x0050acd0
long BigCheckHoldObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x0050ae10
long BigCheckPickObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_8;

	if (PAdjustHoldingPosition(twp, mwp, pwp) == 0)
	{
		FUN_0050ce80((char *)twp, (int)mwp, (char *)pwp);
		pwp->htp = 0;
		twp->flag = twp->flag & ~0x800;
		return 0;
	}
	if (pwp->mj.nframe >= 8.0f)
	{
		local_8 = PCheckHoldObject(twp);
		if (local_8)
		{
			switch (PCheckColliAngle(twp, mwp))
			{
			case 4:
				if ((local_8 & 0x200) != 0)
				{
					twp->mode = 0x11;
					dsPlay_oneshot(0x522, 0, 0, 0);
					pwp->htp = twp->cwp->hit_cwp->mytask;
					pwp->htp->twp->flag = pwp->htp->twp->flag | 0x1000;
					twp->flag = twp->flag | 0x800;
					twp->flag = twp->flag & ~0x8;
					return 1;
				}
				break;
			}
		}
		FUN_0050ce80((char *)twp, (int)mwp, (char *)pwp);
		pwp->htp = 0;
		twp->flag = twp->flag & ~0x800;
	}
	return 0;
}

// STUB: SADX 0x0050af80
long BigCheckThrowObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x0050b670
long BigCheckTouch(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x0050b7b0
void BigThrowTheObjectOut(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x0050bc80
void BigGetFloat(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x0050bd30
void FUN_0050bd30(struct task *param_1)
{
	struct motionwk *local_8;

	local_8 = (struct motionwk *)CAlloc(1, 0x20);
	if (local_8 == 0)
	{
		return;
	}
	param_1->mwp = local_8;
	*(long *)((char *)local_8 + 0x10) = *(long *)((char *)___BIG_OBJECTS + 0x68);
	*(long *)((char *)local_8 + 0x14) = *(long *)((char *)___BIG_OBJECTS + 0x6c);
	*(long *)((char *)local_8 + 0x18) = *(long *)((char *)___BIG_OBJECTS + 0x70);
	local_8->ang_aim.x = *(long *)___BIG_MOTIONS;
	param_1->dest = PlayerFaceMotionEnd;
	param_1->exec = PlayerFaceMotionExec;
}

// FUNCTION: SADX 0x0050c310
void BigEarsSwingEnd(struct task *tp)
{
	___BIG_OBJECTS[27]->model = h_list[1];
}

// FUNCTION: SADX 0x0050c330
long FUN_0050c330(long param_1, float *param_2)
{
	struct task *local_cg;
	void *local_8g;

	local_cg = CreateElementalTask(2, 2, BigDirectAhead);
	if (local_cg != (struct task *)0x0)
	{
		local_8g = MAlloc(0x88);
		if (local_8g == (void *)0x0)
		{
			FreeTask(local_cg);
			return 0;
		}
		local_cg->mwp = (struct motionwk *)local_8g;
		local_cg->twp->counter.b[0] = (char)param_1;
		*(int *)((char *)local_8g + 0x58) = *(int *)param_2;
		*(int *)((char *)local_8g + 0x5c) = *(int *)((char *)param_2 + 4);
		*(int *)((char *)local_8g + 0x60) = *(int *)((char *)param_2 + 8);
	}
	else
	{
		return 0;
	}
	return 1;
}

// STUB: SADX 0x0050c8b0
void BigDirectAheadEnd(struct task *tp)
{
}

// STUB: SADX 0x0050c950
void BigStareAt(struct pheadeyewk *phewp)
{
}

// FUNCTION: SADX 0x0050cb50
long ChkFishingThrowNow(struct task *tp)
{
	struct taskwk *local_cg;
	char *local_8g;

	local_cg = tp->twp;
	local_8g = (char *)playertwp[0];
	if (((*local_8g >= ' ') && (*local_8g <= '%')) || ((*local_8g >= '(') && (*local_8g <= '-')))
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x0050cbb0
int FUN_0050cbb0(char *param_1)
{
	if (((*param_1 >= '#') && (*param_1 <= '%')) || ((*param_1 >= '+') && (*param_1 <= '-')))
	{
		return 1;
	}
	return 0;
}

// STUB: SADX 0x0050cbf0
void FUN_0050cbf0(struct playerwk *param_1, int param_2, int param_3)
{
}

// FUNCTION: SADX 0x0050cd80
void bigActMissSet(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	CameraReleaseCollisionCamera();
	camera_twp->pos.y = playertwp[0]->pos.y + 10.0f;
	camera_twp->pos.x = (camera_twp->pos.x - playertwp[0]->pos.x) * 0.009999999776482582 + playertwp[0]->pos.x;
	camera_twp->pos.z = (camera_twp->pos.z - playertwp[0]->pos.z) * 0.009999999776482582 + playertwp[0]->pos.z;
	pwp->mj.reqaction = 0x3f;
	twp->mode = 0x27;
	dsPlay_oneshot(0x350, 0, 0, 0);
	dsPlay_oneshot(0x52a, 0, 0, 0);
}

// FUNCTION: SADX 0x0050ce30
void BigCameraSetFishingCamera()
{
	if (GM_CheckMode() == 1)
	{
		CameraSetEventCamera(8, 5);
	}
	else
	{
		CameraSetEventCameraFunc(CameraFishing, 3, 2);
	}
}

// FUNCTION: SADX 0x0050ce60
void FUN_0050ce60()
{
	if ((Big_Fish_Flag & 0x40) != 0)
	{
		CameraReleaseCollisionCamera();
	}
	else
	{
		CameraReleaseEventCamera();
	}
}

// FUNCTION: SADX 0x0050ce80
void FUN_0050ce80(char *param_1, int param_2, char *param_3)
{
	*param_1 = 1;
	*(short *)(param_3 + 0x124) = 0;
	*(short *)(param_3 + 0xe) = 0;
	*(short *)(param_3 + 0x120) = 1;
}

// FUNCTION: SADX 0x0050ceb0
long IsBigWhistling(struct taskwk *twp)
{
	if (twp->mode == 0x36)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0050ced0
long IsBigPutting(struct taskwk *twp)
{
	if (twp->mode == 0x10)
	{
		return 1;
	}
	return 0;
}

// STUB: SADX 0x0050d120
long checkturipoint2()
{
	return (long)0;
}

// FUNCTION: SADX 0x0050d320
void _bigmot_init()
{
	big_action[50].actptr = ___BIG_ACTIONS[4];
	big_action[51].actptr = ___BIG_ACTIONS[4];
	big_action[52].actptr = ___BIG_ACTIONS[29];
	big_action[54].actptr = ___BIG_ACTIONS[30];
	big_action[53].actptr = big_action[54].actptr;
}
