#include "decls.h"
void StartPlayerPanelJump(struct taskwk *ptwp);
extern void AmyZanzoBody(struct task *tp);
extern unsigned long hammer_count;
extern struct PL_ACTION amy_action[];
struct amyhndlstr *AmyHndlGetInfoStrP();
extern struct PDS_PERIPHERAL perG[8];
extern long action_button;
extern struct NJS_MOTION **___AMY_MOTIONS;
extern struct obj **___AMY_OBJECTS;
long GetAmyMovableYButton(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp);
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
extern short ssStageNumber;
extern short ssActNumber;
void FUN_0051b800(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);

// STUB: SADX 0x0051aeb0
long GetAmyMovableYButton(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x0051afc0
void AmyDestruct(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	PDestruct(local_8->counter.b[0]);
	ReleasePlayersTexture(5);
}

// FUNCTION: SADX 0x0051b730
long FUN_0051b730(struct taskwk *param_1, int *param_2, float *param_3)
{
	struct eventwk *var1;
	int var2;
	int var3;

	var1 = param_1->ewp;
	if (var1 != 0)
	{
		var3 = *(int *)((char *)var1 + 0x40);
		var2 = *(int *)((char *)var1 + 0x44);
		if (var3 != 0)
		{
			if (var2 != 0 && *(unsigned char *)(var3 + 1) != 0)
			{
				*param_2 = var3 + 4;
				*param_3 = 0.0f;
			}
			else
			{
				*param_2 = var3 + 4;
				*param_3 = *(float *)((char *)var1 + 0x3c);
			}
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0051b7b0
void FUN_0051b7b0(int param_1)
{
	if (*(short *)(param_1 + 4) & 0x80)
	{
		*(int *)(*(int *)((char *)___AMY_OBJECTS + 0x90) + 0x30) = *(int *)((char *)___AMY_OBJECTS + 0x98);
	}
	else
	{
		*(int *)(*(int *)((char *)___AMY_OBJECTS + 0x90) + 0x30) = *(int *)((char *)___AMY_OBJECTS + 0x94);
	}
}

// FUNCTION: SADX 0x0051b800
void FUN_0051b800(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	param_1->mode = 1;
	param_3->waittimer = 0;
	AmyChangeWaitingMotion(param_1, param_2, param_3);
}

// STUB: SADX 0x0051bab0
void AmyChangeRunningMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x0051c5f0
long AmyCheckDamage(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (pwp != 0 && ((twp->flag & 4) != 0 || (pwp->attr & 0x10000) != 0))
	{
		if (twp->mode == 0x30)
		{
			return 0;
		}
		if (twp->mode == 0x11 || twp->mode == 0x12)
		{
			ADC_PutDrumCan(&twp->pos);
		}
		if (ssStageNumber == 3 && ssActNumber == 1 && twp->mode == 0xd && *(unsigned short *)((char *)pwp + 0x124) == 0x20)
		{
			return 0;
		}
		twp->mode = 0xb;
		*(unsigned short *)((char *)pwp + 0x124) = 0x18;
		twp->flag = twp->flag & ~0x4;
		*(float *)((char *)pwp + 0x3c) = *(float *)((char *)pwp + 0xb4);
		*(float *)((char *)pwp + 0x38) = -*(float *)((char *)pwp + 0xc4);
		twp->wtimer = 0x78;
		VibConvergence(twp->counter.b[0], 7, 0x3b, 6);
		PFaceChange(0, 8);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0051c710
long AmyCheckJump(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (pwp->free.sb[4] == 1)
	{
		return 0;
	}
	if (PCheckJump(twp, pwp) == 2)
	{
		if (twp->flag & 0x800)
		{
			AmyThrowTheObjectOut(twp, mwp, pwp);
		}
		StartPlayerPanelJump(twp);
		twp->mode = 0x2a;
		pwp->mj.reqaction = 0x49;
		twp->flag &= ~2;
		pwp->jumptimer = 0;
		dsPlay_oneshot(0x11, 0, 0, 0);
		dsPlay_oneshot(0x4ff, 0, 0, 0);
		return 1;
	}
	else if (PCheckJump(twp, pwp))
	{
		if (twp->flag & 0x800)
		{
			long local_8 = PCheckHoldObject(twp);
			if (local_8 & 0x200)
			{
				twp->mode = 0x1f;
				pwp->spd.y = pwp->p.jmp_y_spd;
				pwp->mj.reqaction = 0x3f;
				twp->flag &= ~2;
				pwp->jumptimer = 0;
				dsPlay_oneshot(0x11, 0, 0, 0);
				return 1;
			}
			else
			{
				AmyThrowTheObjectOut(twp, mwp, pwp);
			}
		}
		twp->mode = 5;
		if (pwp->ttp)
		{
			struct forcewk *local_c = pwp->ttp->fwp;
			if (local_c)
			{
				SetAccelerationP(twp->counter.b[0], local_c->pos_spd.x, local_c->pos_spd.y, local_c->pos_spd.z);
			}
		}
		pwp->spd.y = pwp->p.jmp_y_spd;
		pwp->mj.reqaction = 0xe;
		pwp->work.f = 1.2f;
		twp->flag &= ~2;
		twp->flag |= 0x500;
		pwp->jumptimer = 0;
		dsPlay_oneshot(0x11, 0, 0, 0);
		dsPlay_oneshot(0x4ff, 0, 0, 0);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0051c960
long AmyCheckFlyingHammer(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((perG[twp->counter.b[0]].press & action_button) != 0)
	{
		*(char *)((char *)pwp + 0x83) = 0;
		twp->mode = 0x16;
		*(short *)((char *)pwp + 0x124) = 0x63;
		dsPlay_oneshot(0x500, 0, 0, 0);
		VibShot(twp->counter.b[0], 0);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0051c9d0
long AmyCheckStartHandle(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct amyhndlstr *local_8;
	if ((((perG[twp->counter.b[0]].press & action_button) != 0) && ((pwp->free.sb[6] & 1) != 0)))
	{
		local_8 = AmyHndlGetInfoStrP();
		if (local_8 != 0)
		{
			twp->ang.y = (-(*(int *)((char *)local_8 + 0xc)) - 0x4000) & 0xffff;
			twp->pos.x = njSin(*(int *)((char *)local_8 + 0xc)) * 6.0 + *(float *)((char *)local_8 + 0x10);
			twp->pos.z = njCos(*(int *)((char *)local_8 + 0xc)) * 6.0 + *(float *)((char *)local_8 + 0x18);
		}
		twp->mode = 0xf;
		pwp->mj.reqaction = 0x21;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0051ca90
long FUN_0051ca90(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	if (((param_3->free.sb[6] & 1) == 0) || (perG[param_1->counter.b[0]].press & (jump_button | action_button)) != 0)
	{
		FUN_0051b800(param_1, param_2, param_3);
		return 1;
	}
	else
	{
		return 0;
	}
}

// STUB: SADX 0x0051caf0
long AmyCheckStartBalance(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x0051ce40
long AmyBalanceCheckBadStatus(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((twp->ang.x < -0x3800) || (twp->ang.x > 0x3800) || (twp->ang.z < -0x3800) || (twp->ang.z > 0x3800))
	{
		twp->pos.x += njSin(twp->ang.z) * -10.0f * njCos(twp->ang.x);
		twp->pos.y += -2.0f;
		twp->pos.z += njSin(twp->ang.x) * 10.0f;
		twp->mode = 8;
		pwp->mj.reqaction = 0x11;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0051e350
long FUN_0051e350(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	unsigned long local_8;

	PAdjustHoldingPosition(param_1, param_2, param_3);
	if (param_3->mj.nframe >= 6.0f)
	{
		local_8 = PCheckHoldObject(param_1);
		if (local_8 != 0)
		{
			switch (PCheckColliAngle(param_1, param_2))
			{
			case 4:
				if ((local_8 & 0x200) != 0)
				{
					param_1->mode = 0x32;
					return 1;
				}
				break;
			}
			FUN_0051b800(param_1, param_2, param_3);
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0051e530
long AmyCheckPickObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	unsigned long local_8;

	PAdjustHoldingPosition(twp, mwp, pwp);
	if (pwp->mj.nframe >= 12.0f)
	{
		local_8 = PCheckHoldObject(twp);
		if (local_8 != 0)
		{
			switch (PCheckColliAngle(twp, mwp))
			{
			case 4:
				if ((local_8 & 0x200) != 0)
				{
					twp->mode = 0x19;
					dsPlay_oneshot(0x503, 0, 0, 0);
					twp->flag |= 0x800;
					twp->flag &= ~0x8;
					if (twp->cwp->hit_cwp != NULL)
						pwp->htp = twp->cwp->hit_cwp->mytask;
					pwp->htp->twp->flag |= 0x1000;
					return 1;
				}
				break;
			}
		}
		FUN_0051b800(twp, mwp, pwp);
	}
	return 0;
}

// STUB: SADX 0x0051e650
long AmyCheckThrowObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x0051ed00
void AmyThrowTheObjectOut(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x0051f0a0
long AmyCheckBeInTheAir(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (((twp->flag & 3) == 0))
	{
		if ((twp->flag & 0x100) != 0)
		{
			twp->mode = 5;
			return 1;
		}
		else if ((0x800 & twp->flag) != 0)
		{
			if ((PCheckHoldObject(twp) & 0x200) != 0)
			{
				twp->mode = 0x1e;
				pwp->mj.reqaction = 0x41;
				return 1;
			}
			AmyThrowTheObjectOut(twp, mwp, pwp);
		}
		twp->mode = 8;
		pwp->mj.reqaction = 0x12;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0051f150
long AmyCheckStop(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (PCheckPower(twp, 0, 0) == 0 && pwp->spd.x == 0.0f)
	{
		if ((twp->flag & 0x800) != 0)
		{
			if ((PCheckHoldObject(twp) & 0xc00) != 0)
			{
				twp->mode = 0x1a;
				pwp->mj.reqaction = 0x3e;
			}
			else
			{
				twp->mode = 0x19;
				pwp->mj.reqaction = 0x2f;
			}
		}
		else
		{
			FUN_0051b800(twp, mwp, pwp);
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0051f1f0
long FUN_0051f1f0(struct taskwk *param_1, int param_2, int param_3)
{
	if ((perG[param_1->counter.b[0]].press & action_button) != 0)
	{
		param_1->mode = 0x15;
		*(short *)((char *)param_3 + 0x124) = 0x5d;
		dsPlay_oneshot(0x509, 0, 0, 0);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0051f240
long AmyCheckStartHammer(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (perG[twp->counter.b[0]].press & action_button)
	{
		amy_action[86].next = 0x58;
		pwp->spd.x = 0.0f;
		pwp->spd.z = 0.0f;
		*(char *)((char *)pwp + 0x7d) = 0;
		hammer_count = 0;
		twp->mode = 0x13;
		*(short *)((char *)pwp + 0x124) = 0x55;
		dsPlay_oneshot(0x508, 0, 0, 0);
		if ((twp->flag & 0x20) != 0)
		{
			*(float *)((char *)pwp->cstsp + 0x7c) = 0.0f;
		}
		return 1;
	}
	return 0;
}

// STUB: SADX 0x0051f2e0
long AmyCheckStartDrumCan(struct taskwk *twp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x0051f370
long AmyCheckEndDrumCan(struct taskwk *twp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x0051f990
void AmyPutHammerWave(struct task *tp)
{
}

// STUB: SADX 0x0051fa50
void AmyGetFrfrRotation(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x0051ff70
void AmyHeadSpikesShakeEnd(struct task *tp)
{
}

// STUB: SADX 0x005205f0
void AmySkirtShapeEnd(struct task *tp)
{
}

// FUNCTION: SADX 0x00520610
long FUN_00520610(long param_1, long *param_2)
{
	struct task *local_cg;
	struct motionwk *local_8g;

	local_cg = CreateElementalTask(2, 2, AmyDirectAhead);
	if (local_cg != (struct task *)0x0)
	{
		local_8g = (struct motionwk *)MAlloc(0x88);
		if (local_8g == (struct motionwk *)0x0)
		{
			FreeTask(local_cg);
			return 0;
		}
		local_cg->mwp = local_8g;
		local_cg->twp->counter.b[0] = (unsigned char)param_1;
		*(int *)((char *)local_8g + 0x58) = param_2[0];
		*(int *)(*(int *)param_2) = *(int *)(*(int *)param_2) & ~0x2;
		*(int *)((char *)local_8g + 0x5c) = param_2[1];
		*(int *)((char *)local_8g + 0x60) = param_2[2];
	}
	else
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x00520bd0
void AmyFaceMotion(struct task *tp)
{
	struct motionwk *local_8;

	local_8 = (struct motionwk *)CAlloc(1, 0x20);
	if (local_8 == 0)
	{
		return;
	}
	tp->mwp = local_8;
	*(long *)((char *)local_8 + 0x10) = *(long *)((char *)___AMY_OBJECTS + 0x78);
	*(long *)((char *)local_8 + 0x14) = *(long *)((char *)___AMY_OBJECTS + 0x7c);
	*(long *)((char *)local_8 + 0x18) = *(long *)((char *)___AMY_OBJECTS + 0x80);
	local_8->ang_aim.x = *(long *)___AMY_MOTIONS;
	tp->dest = PlayerFaceMotionEnd;
	tp->exec = PlayerFaceMotionExec;
}

// STUB: SADX 0x00520c50
long AmyDrumCanPutOnCheck(long plnmb)
{
	return (long)0;
}

// STUB: SADX 0x00520ca0
long Amy_Status(long plnmb)
{
	return (long)0;
}

// FUNCTION: SADX 0x00520f10
void AmyERobByenaraChecker(struct task *tp)
{
	struct taskwk *local_8g;
	struct taskwk *local_cg;

	local_8g = playertwp[0];
	if (local_8g == 0)
	{
		FreeTask(tp);
		return;
	}
	local_cg = tp->twp;
	if (njSqrt((local_8g->pos.x - local_cg->pos.x) * (local_8g->pos.x - local_cg->pos.x) +
	          (local_8g->pos.y - local_cg->pos.y) * (local_8g->pos.y - local_cg->pos.y) +
	          (local_8g->pos.z - local_cg->pos.z) * (local_8g->pos.z - local_cg->pos.z)) < local_cg->value.f)
	{
		ERobByenara();
		FreeTask(tp);
	}
}

// STUB: SADX 0x00520fd0
void AmyERobApperChecker(struct task *tp)
{
}

// FUNCTION: SADX 0x005210f0
void FUN_005210f0(void)
{
	if (((ssStageNumber << 8) | ssActNumber) == 0xc00)
		CreateElementalTask(2, 3, AmyBalanceGameStartChecker);
}

// STUB: SADX 0x00521120
void AmyBalanceGameStartChecker(struct task *tp)
{
}

// FUNCTION: SADX 0x00521550
long AmyForEventHammerScaleIm(unsigned char playernmb, float scale)
{
	struct playerwk *local_8;

	local_8 = GetPlayerWorkPointer(playernmb);
	if (local_8 == 0)
		return 0;
	if (scale <= 0.0)
	{
		local_8->free.ub[5] = 0;
	}
	else
	{
		local_8->free.ub[5] = 1;
		local_8->free.f[6] = scale;
		local_8->free.f[7] = scale;
	}
	return 1;
}

// FUNCTION: SADX 0x005215c0
long AmyHandleEntry()
{
	struct playerwk *local_8;

	local_8 = GetPlayerWorkPointer(0);
	if (local_8 == NULL)
		return 0;
	local_8->free.sb[6] |= 1;
	return 1;
}

// FUNCTION: SADX 0x00521600
long AmyBlindEntry()
{
	struct playerwk *local_8;

	local_8 = GetPlayerWorkPointer(0);
	if (local_8 == 0)
		return 0;
	local_8->free.sb[6] |= 4;
	return 1;
}

// FUNCTION: SADX 0x00521640
void FUN_00521640(struct taskwk *param_1, struct motionwk *param_2)
{
	struct task *local_8;

	local_8 = CreateElementalTask(2, 6, AmyZanzoBody);
	if (local_8 != NULL)
	{
		local_8->twp->pos = param_1->pos;
		local_8->twp->ang = param_1->ang;
		local_8->twp->wtimer = *(short *)((char *)param_2 + 0x124);
		local_8->twp->counter.f = *(float *)((char *)param_2 + 0x130);
		local_8->twp->value.f = *(float *)((char *)param_2 + 0x110);
		local_8->twp->timer.f = *(float *)((char *)param_2 + 0x98);
	}
}

// FUNCTION: SADX 0x00521a60
long IsAmyWhistling(struct taskwk *twp)
{
	if (twp->mode == 0x34)
		return 1;
	return 0;
}

// FUNCTION: SADX 0x00521a80
long IsAmyPutting(struct taskwk *twp)
{
	if (twp->mode == 0x18)
		return 1;
	return 0;
}

// FUNCTION: SADX 0x00521aa0
long IsAmyShakingTree(struct taskwk *twp)
{
	if (twp->mode == 0x24)
		return 1;
	return 0;
}
