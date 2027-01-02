#include "decls.h"
void StartPlayerPanelJump(struct taskwk *ptwp);
long PCheckJump(struct taskwk *twp, struct playerwk *pwp);
extern "C" double atan2(double v, double u);
void FUN_00528530(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
void FUN_00528530(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
long FUN_0052aea0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
extern struct PL_ACTION knuckles_action[];
extern "C" int rand(void);
void FUN_00528530(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
extern long action_button;
void Knuckles_KakeraGamePutRadar0(struct taskwk *twp, long cnt, long level);
void FUN_00528530(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
long FUN_0052aea0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
void FUN_00528530(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
long FUN_0052aea0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
long FUN_0052aea0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
extern struct NJS_MODEL *headmdl_list[3];
extern struct obj **___KNUCKLES_OBJECTS;
void FUN_00528530(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
extern struct NJS_ACTION **___KNUCKLES_ACTIONS;

// FUNCTION: SADX 0x00527600
void KnucklesDestruct(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	PDestruct((long)local_8->counter.b[0]);
	ReleasePlayersTexture(3);
}

// FUNCTION: SADX 0x00528530
void FUN_00528530(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	param_1->mode = 1;
	param_3->waittimer = 0;
	KnucklesChangeWaitingMotion(param_1, param_2, param_3);
}

// STUB: SADX 0x00528810
void KnucklesChangeRunningMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x00529090
void FUN_00529090(int param_1, int param_2, int param_3)
{
	if (*(float *)((char *)param_3 + 0x38) <= *(float *)((char *)param_3 + 0xc4))
	{
		*(float *)((char *)param_3 + 0x38) = *(float *)((char *)param_3 + 0xc4);
	}
	*(float *)((char *)param_3 + 0x3c) = 0.0f;
	*(short *)((char *)param_3 + 0x82) = 0;
	dsPlay_oneshot(0x317, 0, 0, 0);
}

// STUB: SADX 0x005290f0
int FUN_005290f0(struct taskwk *param_1, int param_2, struct taskwk *param_3)
{
	return (int)0;
}

// FUNCTION: SADX 0x005291b0
long KnucklesCheckJump(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (PCheckJump(twp, pwp) == 2)
	{
		if (twp->flag & 0x800)
		{
			SonicThrowTheObjectOut(twp, mwp, pwp);
		}
		StartPlayerPanelJump(twp);
		twp->mode = 0x2e;
		pwp->mj.reqaction = 0x69;
		twp->flag &= ~2;
		pwp->jumptimer = 0;
		dsPlay_oneshot(0x11, 0, 0, 0);
		return 1;
	}
	else if (PCheckJump(twp, pwp))
	{
		if (twp->flag & 0x800)
		{
			long local_8 = PCheckHoldObject(twp);
			if (local_8 & 0x200)
			{
				twp->mode = 0x23;
				pwp->spd.y = pwp->p.jmp_y_spd;
				pwp->mj.reqaction = 0x5c;
				twp->flag &= ~2;
				pwp->jumptimer = 0;
				dsPlay_oneshot(0x11, 0, 0, 0);
				return 1;
			}
			else
			{
				SonicThrowTheObjectOut(twp, mwp, pwp);
			}
		}
		twp->mode = 6;
		if (pwp->ttp)
		{
			struct forcewk *local_c = pwp->ttp->fwp;
			if (local_c)
			{
				SetAccelerationP(twp->counter.b[0], local_c->pos_spd.x, local_c->pos_spd.y, local_c->pos_spd.z);
			}
		}
		if (pwp->free.sw[5] == 0x78)
		{
			return 0;
		}
		pwp->spd.y = pwp->p.jmp_y_spd;
		pwp->mj.reqaction = 0xe;
		pwp->work.f = 2.0f;
		twp->flag &= ~2;
		twp->flag |= 0x500;
		pwp->jumptimer = 0;
		dsPlay_oneshot(0x11, 0, 0, 0);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x005293e0
long FUN_005293e0(struct taskwk *param_1, char *param_2, struct playerwk *param_3)
{
	if (perG[param_1->counter.b[0]].press & action_button)
	{
		param_1->mode = 9;
		param_3->spd.z = 0.0f;
		param_3->spd.y = 0.0f;
		param_3->spd.x = 0.0f;
		param_3->mj.reqaction = 0x13;
		param_3->work.f = 0.0f;
		param_1->flag &= ~0x500;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x00529450
long KnucklesCheckKickWall(struct taskwk *twp, struct playerwk *pwp)
{
	struct NJS_POINT3 bkvec;
	if (PCheckJump(twp, pwp))
	{
		twp->mode = 6;
		pwp->spd.x = pwp->p.jmp_y_spd * 0.5324999690055847;
		pwp->spd.y = pwp->p.jmp_y_spd * 0.5324999690055847;
		pwp->spd.z = 0.0f;
		bkvec.z = 0.0f;
		bkvec.x = bkvec.z;
		bkvec.y = 1.0f;
		PConvertVector_P2G(twp, &bkvec);
		twp->pos.x += bkvec.x * 5.0f;
		twp->pos.y += bkvec.y * 5.0f;
		twp->pos.z += bkvec.z * 5.0f;
		twp->ang.x = 0;
		twp->ang.y = (long)(atan2(bkvec.z, bkvec.x) * 65536.0 / 6.283184);
		twp->ang.z = 0;
		bkvec.z = 0.0f;
		bkvec.x = bkvec.z;
		bkvec.y = 1.0f;
		PConvertVector_P2G(twp, &bkvec);
		twp->pos.x -= bkvec.x * 5.0f;
		twp->pos.y -= bkvec.y * 5.0f;
		twp->pos.z -= bkvec.z * 5.0f;
		pwp->mj.reqaction = 0xe;
		pwp->work.f = 2.0f;
		twp->flag |= 0x500;
		pwp->jumptimer = 0;
		dsPlay_oneshot(0x11, 0, 0, 0);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0052aea0
long FUN_0052aea0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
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
					param_1->mode = 0x36;
					return 1;
				}
				break;
			}
			FUN_00528530(param_1, param_2, param_3);
		}
	}
	return 0;
}

// STUB: SADX 0x0052af40
long KnucklesCheckHoldObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x0052b080
long KnucklesCheckPickObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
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
					twp->mode = 0x1d;
					dsPlay_oneshot(0x4e9, 0, 0, 0);
					pwp->htp = twp->cwp->hit_cwp->mytask;
					pwp->htp->twp->flag |= 0x1000;
					twp->flag |= 0x800;
					twp->flag &= ~0x8;
					return 1;
				}
				break;
			}
		}
		FUN_00528530(twp, mwp, pwp);
	}
	return 0;
}

// STUB: SADX 0x0052b190
long KnucklesCheckThrowObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x0052bb80
long KnucklesCheckBeInTheAir(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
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
				twp->mode = 0x22;
				pwp->mj.reqaction = 0x5e;
				return 1;
			}
			SonicThrowTheObjectOut(twp, mwp, pwp);
		}
		twp->mode = 9;
		pwp->mj.reqaction = 0x13;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0052bc30
long FUN_0052bc30(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	if ((PCheckPower(param_1, 0, 0) == 0) && (param_3->spd.x == 0.0f))
	{
		if ((param_1->flag & 0x800) != 0)
		{
			if ((PCheckHoldObject(param_1) & 0xc00) != 0)
			{
				param_1->mode = 0x1e;
				param_3->mj.reqaction = 0x5b;
			}
			else
			{
				param_1->mode = 0x1d;
				param_3->mj.reqaction = 0x4a;
			}
		}
		else
		{
			FUN_00528530(param_1, param_2, param_3);
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0052bcd0
long FUN_0052bcd0(struct taskwk *param_1, int param_2, struct taskwk *param_3)
{
	if (perG[param_1->counter.b[0]].press & action_button)
	{
		param_1->mode = 4;
		*(short *)((char *)param_3 + 0x124) = 0xf;
		param_1->flag |= 0x500;
		*(float *)((char *)param_3 + 0x0) = *(float *)((char *)param_3 + 0x38);
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0052bd30
long KnucklesCheckStartPunch(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((perG[twp->counter.b[0]].press & action_button) != 0)
	{
		knuckles_action[54].next = 0;
		knuckles_action[55].next = 0;
		knuckles_action[56].next = 0;
		twp->mode = 0x1a;
		pwp->mj.reqaction = 0x36;
		pwp->free.sw[5] = 0;
		dsStop_num(0x318);
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0052bda0
long FUN_0052bda0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	if (param_3->spd.x < *(float *)((char *)param_3 + 0xc4))
	{
		if (param_3->spd.x <= 0.0f)
		{
			FUN_00528530(param_1, param_2, param_3);
		}
		else
		{
			param_1->mode = 2;
			*(short *)((char *)param_3 + 0x124) = 9;
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0052c320
void KnucklesHeadSpikesShakeEnd(struct task *tp)
{
	___KNUCKLES_OBJECTS[49]->model = headmdl_list[1];
	___KNUCKLES_OBJECTS[50]->model = headmdl_list[2];
}

// FUNCTION: SADX 0x0052c350
void KnucklesChargeEffect(struct task *tp)
{
	tp->dest = (void (*)(struct task *))FUN_005b5aa0;
	tp->exec = KnucklesChargeEffectExe;
}

// STUB: SADX 0x0052c370
void KnucklesChargeEffectExe(struct task *tp)
{
}

// STUB: SADX 0x0052c440
void FUN_0052c440(int param_1, int param_2, int param_3)
{
}

// STUB: SADX 0x0052d120
long KnuckCheckOnWall(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x0052d2d0
void FUN_0052d2d0(struct task *param_1, int param_2)
{
}

// STUB: SADX 0x0052dd10
void KnucklesLaterSE(struct task *tp)
{
}

// FUNCTION: SADX 0x0052dd70
float FUN_0052dd70()
{
	int local_8g;
	float local_cg;
	local_8g = rand();
	local_cg = local_8g / 32768.0;
	return local_cg;
}

// FUNCTION: SADX 0x0052e120
int FUN_0052e120(unsigned char param_1, const int *param_2)
{
	struct task *local_cg;
	struct motionwk *local_8g;

	local_cg = CreateElementalTask(2, 2, KnucklesDirectAhead);
	if (local_cg != (struct task *)0x0)
	{
		local_8g = (struct motionwk *)MAlloc(0x88);
		if (local_8g == (struct motionwk *)0x0)
		{
			FreeTask(local_cg);
			return 0;
		}
		local_cg->mwp = local_8g;
		local_cg->twp->counter.b[0] = param_1;
		*(int *)((char *)local_8g + 0x58) = param_2[0];
		*(int *)((char *)local_8g + 0x5c) = param_2[1];
		*(int *)((char *)local_8g + 0x60) = param_2[2];
	}
	else
	{
		return 0;
	}
	return 1;
}

// STUB: SADX 0x0052e6c0
void KnucklesDirectAheadEnd(struct task *tp)
{
}

// FUNCTION: SADX 0x0052e760
long Knuckles_Status(long plnmb)
{
	struct taskwk *local_8;

	local_8 = playertwp[plnmb];
	if ((local_8 == 0) || (local_8->counter.b[1] != 3))
	{
		return 0;
	}
	if ((local_8->mode >= 0x13) && (local_8->mode <= 0x15))
	{
		return local_8->mode - 0x12;
	}
	if (local_8->mode == 0x1a)
	{
		return local_8->mode - 0x16;
	}
	if (local_8->mode == 0x18)
	{
		return 5;
	}
	if (local_8->mode == 0x19)
	{
		return 6;
	}
	if ((local_8->mode == 0xb) || (local_8->mode == 0xc))
	{
		return 7;
	}
	return 0;
}

// STUB: SADX 0x0052e890
struct taskwk *KnucklesGetNearEnemyTWP(struct taskwk *twp)
{
	return (struct taskwk *)0;
}

// FUNCTION: SADX 0x0052ea20
void KnucklesTouchWallInit(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	twp->flag |= 1;
	pwp->spd.x = 0.0f;
	pwp->spd.z = 0.0f;
	twp->ang.x = pwp->cstsp->angx;
	twp->ang.z = pwp->cstsp->angz;
	twp->pos.x = pwp->cstsp->onpoly.x;
	twp->pos.y = pwp->cstsp->onpoly.y;
	twp->pos.z = pwp->cstsp->onpoly.z;
	twp->flag &= ~0x400;
	twp->mode = 0x18;
	pwp->mj.reqaction = 0x34;
	dsStop_num(0x30c);
}

// STUB: SADX 0x0052ead0
long Knuckles_KakeraGameInit()
{
	return (long)0;
}

// STUB: SADX 0x0052ed90
void Knuckles_KakeraGame(struct task *tp)
{
}

// STUB: SADX 0x0052ee30
void Knuckles_KakeraGamePutRadar1(struct task *tp)
{
}

// STUB: SADX 0x0052ef10
void Knuckles_KakeraGamePutRadar1C(struct task *tp)
{
}

// STUB: SADX 0x0052f670
void Knuckles_KakeraGamePutRadar0(struct taskwk *twp, long cnt, long level)
{
}

// STUB: SADX 0x0052f7a0
void Knuckles_KakeraGameFinish(struct task *tp)
{
}

// STUB: SADX 0x0052f830
long Knuckles_KakeraGame_GetNearEmePos(struct NJS_POINT3 *chkpos, struct NJS_POINT3 *emepos, float *emedst)
{
	return (long)0;
}

// STUB: SADX 0x0052f9b0
long Knuckles_KakeraGame_InThereGroundEme(struct NJS_POINT3 *chkpos)
{
	return (long)0;
}

// STUB: SADX 0x0052faa0
long Knuckles_KakeraGame_Set_CheckEme(long emeid, struct NJS_POINT3 *emepos)
{
	return (long)0;
}

// STUB: SADX 0x0052feb0
void Knuckles_KakeraGamePutRadar0C(struct task *tp)
{
}

// STUB: SADX 0x0052ff80
long Knuckles_KakeraGame_Set_ContPos(long emeid, struct NJS_POINT3 *contpos)
{
	return (long)0;
}

// STUB: SADX 0x00530040
void Knuckles_KakeraPrintLapTime(struct task *tp)
{
}

// FUNCTION: SADX 0x00530110
long IsKnucklesWhistling(struct taskwk *twp)
{
	if (twp->mode == 0x38)
		return 1;
	return 0;
}

// FUNCTION: SADX 0x00530130
long IsKnucklesShakingTree(struct taskwk *twp)
{
	if (twp->mode == 0x28)
		return 1;
	return 0;
}

// FUNCTION: SADX 0x00530150
void _knucklesmot_init()
{
	knuckles_action[39].actptr = ___KNUCKLES_ACTIONS[40];
	knuckles_action[40].actptr = ___KNUCKLES_ACTIONS[41];
}
