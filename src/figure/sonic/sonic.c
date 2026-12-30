#include "decls.h"
void SonicThrowTheObjectOut(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp);
extern struct PDS_PERIPHERAL perG[8];
extern long action_button;
extern struct NJS_ACTION **___SONIC_ACTIONS;
struct playerwk;
void FUN_00547070(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3);
extern short ssStageNumber;
void PClearSpeed(struct motionwk2 *mwp, struct playerwk *pwp);
int FUN_0054f7b0(struct playerwk *param_1, int param_2);
extern int sonic_snowboard_design;
extern struct NJS_TEXLIST texlist_s_sboard;
extern struct NJS_TEXLIST texlist_sb[2];
void FUN_0054f850(struct playerwk *param_1);
extern struct obj **___SONIC_OBJECTS;
extern struct NJS_MOTION **___SONIC_MOTIONS;
void BlurManagerForMetalSonic(struct task *tp);
int FUN_0054f7b0(struct playerwk *param_1, int param_2);
extern unsigned char gu8flgPlayingMetalSonic;
long CreateBlurManagerForMetalSonic(long timer);
extern struct taskwk *playertwp[8];

// FUNCTION: SADX 0x00547070
void FUN_00547070(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	param_1->mode = 1;
	param_3->waittimer = 0;
	SonicChangeWaitingMotion(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x005471b0
void SonicDestruct(struct task *tp)
{
	struct taskwk *local_10;
	struct motionwk2 *local_8g;
	struct playerwk *local_cj;
	local_10 = tp->twp;
	local_8g = (struct motionwk2 *)tp->mwp;
	local_cj = (struct playerwk *)local_8g->work.ptr;
	local_cj->mj.reqaction = 0;
	SonicInterpolateFeetModel(local_10, local_8g, local_cj);
	PDestruct(local_10->counter.b[0]);
	dsStop_id((int)local_10);
	if (gu8flgPlayingMetalSonic != 0)
	{
		ReleasePlayersTexture(8);
	}
	ReleasePlayersTexture(0);
}

// STUB: SADX 0x00547230
void FUN_00547230(struct task *param_1, int param_2, int param_3)
{
}

// STUB: SADX 0x005478e0
void SonicChangeRunningMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x00547a80
void SonicChangeRunningMotionS(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x00547b40
void SonicChangeHangingMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x005488e0
void FUN_005488e0(char *param_1, char *param_2, char *param_3)
{
	if (*(float *)(param_3 + 0x38) < *(float *)(param_3 + 0xc0))
		return;
	int local_8;
	if ((((ssStageNumber << 8) | ssActNumber) & 0xff00) == 0x800)
	{
		if (*(int *)(param_3 + 0x5c) == 4)
		{
			local_8 = 0xe1;
		}
		else if (*(int *)(param_3 + 0x5c) == 8)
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
	PSetLoopSECallForTheMode((long)local_8, (unsigned char)param_1[8], (short)(signed char)*param_1);
}

// STUB: SADX 0x00548980
void FUN_00548980(struct taskwk *param_1)
{
}

// STUB: SADX 0x00548b90
void SonicHomeOnTarget(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x00549320
long SonicLSAOnTarget(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x00549660
void SonicHomingOnRings(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x00549970
long SonicCheckDamage(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x00549c60
long SonicCheckJump(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x00549ed0
long SonicCheckJumpCancel(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (perG[twp->counter.b[0]].press & action_button)
	{
		twp->mode = 0xc;
		PClearSpeed(0, pwp);
		pwp->mj.reqaction = 0x12;
		pwp->work.f = 0.0f;
		twp->flag &= ~0x500;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0054bdd0
long SonicCheckInputInSnowBoard(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((twp->flag & 0x1000) == 0)
	{
		return 0;
	}
	if (twp->smode == 0x18)
	{
		twp->mode = 0xc;
		pwp->mj.reqaction = 0x12;
		return 1;
	}
	else if (twp->smode == 0x13)
	{
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x4b;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag = twp->flag & ~0x2000;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0054c330
long SonicCheckBeInTheAir(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (((twp->flag & 3) == 0))
	{
		if ((twp->flag & 0x100) != 0)
		{
			twp->mode = 8;
			return 1;
		}
		else if ((0x800 & twp->flag) != 0)
		{
			if ((PCheckHoldObject(twp) & 0x200) != 0)
			{
				twp->mode = 0x1c;
				pwp->mj.reqaction = 0x39;
				return 1;
			}
			SonicThrowTheObjectOut(twp, mwp, pwp);
		}
		twp->mode = 0xc;
		pwp->mj.reqaction = 0x12;
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0054c3e0
long SonicCheckStop(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((PCheckPower(twp, 0, 0) == 0) && (pwp->spd.x == 0.0f))
	{
		if ((twp->flag & 0x800) != 0)
		{
			if ((PCheckHoldObject(twp) & 0xc00) != 0)
			{
				twp->mode = 0x18;
				pwp->mj.reqaction = 0x36;
			}
			else
			{
				twp->mode = 0x17;
				pwp->mj.reqaction = 0x25;
			}
		}
		else
		{
			FUN_00547070(twp, mwp, pwp);
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0054c480
long SonicCheckStartSpin(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (perG[twp->counter.b[0]].press & action_button)
	{
		twp->mode = 4;
		ChangeMotionSonicSpin(pwp);
		twp->flag |= 0x500;
		pwp->free.sw[1] = 0;
		if (pwp->spd.x > 2.0)
		{
			pwp->work.f = pwp->spd.x;
		}
		else
		{
			pwp->work.f = 2.0f;
		}
		dsPlay_timer(0x2ff, (int)twp, 1, 0, 2);
		return 1;
	}
	else
	{
		return 0;
	}
}

// STUB: SADX 0x0054c520
long SonicCheckStartLSDorLSA(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x0054c720
int FUN_0054c720(struct taskwk *param_1, int param_2, struct taskwk *param_3)
{
	return (int)0;
}

// FUNCTION: SADX 0x0054c9d0
int FUN_0054c9d0(unsigned char *param_1, int param_2, int param_3)
{
	if (*(float *)(param_3 + 0x38) < *(float *)(param_3 + 0xc4))
	{
		if (*(float *)(param_3 + 0x38) <= 0.0f)
		{
			*param_1 = 1;
			*(unsigned short *)(param_3 + 0xe) = 0;
			*(unsigned short *)(param_3 + 0x124) = 0x1d;
		}
		else
		{
			*param_1 = 2;
			*(unsigned short *)(0x124 + param_3) = 0x1d;
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x0054ca40
long FUN_0054ca40(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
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
					param_1->mode = 0x48;
					return 1;
				}
				break;
			}
			FUN_00547070(param_1, param_2, param_3);
		}
	}
	return 0;
}

// STUB: SADX 0x0054cae0
long SonicCheckHoldObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x0054cc20
long SonicCheckPickObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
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
					if (gu8flgPlayingMetalSonic == 0)
					{
						dsPlay_oneshot(0x4c8, 0, 0, 0);
					}
					pwp->htp = twp->cwp->hit_cwp->mytask;
					pwp->htp->twp->flag |= 0x1000;
					twp->flag |= 0x800;
					twp->flag &= ~0x8;
					return 1;
				}
				break;
			}
		}
		FUN_00547070(twp, mwp, pwp);
	}
	return 0;
}

// STUB: SADX 0x0054cd40
long SonicCheckThrowObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x0054d2d0
long SonicCheckTouch(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x0054d450
void SonicThrowTheObjectOut(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x0054d520
void SonicHoldObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x0054d870
void SonicHoldOnPillar(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	int local_8g;
	int local_cj;
	float local_10;

	local_cj = *(int *)((char *)pwp->htp + 0x20);
	local_8g = *(int *)((char *)pwp->htp + 0x24);
	if (local_8g == 0)
	{
		local_10 = 30.0f;
	}
	else
	{
		local_10 = *(float *)((char *)local_8g + 0x34);
	}
	twp->pos.x = *(float *)((char *)local_cj + 0x20) - njCos(twp->ang.y) * local_10;
	twp->pos.z = *(float *)((char *)local_cj + 0x28) - njSin(twp->ang.y) * local_10;
}

// STUB: SADX 0x0054d9e0
void SonicHoldOnIcicle(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x0054da60
void SonicInterpolateFeetModel(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x0054dce0
void SonicFaceMotion(struct task *tp)
{
	struct motionwk *local_8;

	local_8 = (struct motionwk *)CAlloc(1, 0x20);
	if (local_8 == 0)
	{
		return;
	}
	tp->mwp = local_8;
	*(long *)((char *)local_8 + 0x10) = *(long *)((char *)___SONIC_OBJECTS + 0xb4);
	*(long *)((char *)local_8 + 0x14) = *(long *)((char *)___SONIC_OBJECTS + 0xb8);
	*(long *)((char *)local_8 + 0x18) = *(long *)((char *)___SONIC_OBJECTS + 0xbc);
	local_8->ang_aim.x = *(long *)___SONIC_MOTIONS;
	tp->dest = PlayerFaceMotionEnd;
	tp->exec = PlayerFaceMotionExec;
}

// STUB: SADX 0x0054e460
void SonicHeadSpikesShakeEnd(struct task *tp)
{
}

// FUNCTION: SADX 0x0054e480
int FUN_0054e480(char param_1, float *param_2)
{
	struct task *local_cg;
	struct motionwk *local_8g;

	local_cg = CreateElementalTask(2, 2, SonicDirectAhead);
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
		*(int *)((char *)local_8g + 0x58) = *(int *)param_2;
		*(int *)((char *)local_8g + 0x5c) = *(int *)(param_2 + 1);
		*(int *)((char *)local_8g + 0x60) = *(int *)(param_2 + 2);
	}
	else
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x0054ea70
void PSetDashEffect(struct taskwk *twp)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 6, EffectDash);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[0] = twp->counter.b[0];
	}
}

// FUNCTION: SADX 0x0054eab0
void FUN_0054eab0(struct taskwk *param_1)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 6, EffectSSDash);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[0] = param_1->counter.b[0];
	}
}

// FUNCTION: SADX 0x0054eaf0
void FUN_0054eaf0(struct taskwk *param_1)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 5, EffectSpin);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[0] = param_1->counter.b[0];
	}
}

// FUNCTION: SADX 0x0054eb30
void PSetSpinDSEffect(struct taskwk *twp)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 5, EffectSpinDS);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[0] = twp->counter.b[0];
	}
}

// FUNCTION: SADX 0x0054eb70
void FUN_0054eb70(struct taskwk *param_1)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 5, EffectSSSpinDS);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[0] = param_1->counter.b[0];
	}
}

// FUNCTION: SADX 0x0054ebb0
void FUN_0054ebb0(struct taskwk *param_1)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 5, EffectStartHoming);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[0] = param_1->counter.b[0];
	}
}

// FUNCTION: SADX 0x0054ebf0
void FUN_0054ebf0(struct taskwk *param_1)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 5, EffectSSStartHoming);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[0] = param_1->counter.b[0];
	}
}

// FUNCTION: SADX 0x0054ec30
void FUN_0054ec30(struct taskwk *param_1, int param_2, struct taskwk *param_3)
{
	struct task *local_8;
	local_8 = CreateElementalTask(8, 0, ManageSonicLightSpinCharge);
	if (local_8)
	{
		*(struct taskwk **)(local_8->awp) = param_1;
		local_8->awp->work.sl[1] = (int)param_3;
		local_8->awp->work.f[2] = *(float *)((char *)param_3 + 0xac);
		*(float *)((char *)param_3 + 0xac) = 0.5f;
		local_8->dest = ManageSonicLightSpinChargeExit;
	}
}

// STUB: SADX 0x0054eca0
void ManageSonicLightSpinCharge(struct task *tp)
{
}

// FUNCTION: SADX 0x0054ed00
void ManageSonicLightSpinChargeExit(struct task *tp)
{
	struct _OBJ_EDITENTRY *local_8;
	local_8 = (struct _OBJ_EDITENTRY *)tp->awp->work.ptr[1];
	if (playertwp[0] != 0)
	{
		*(float *)((char *)local_8 + 0xac) = tp->awp->work.f[2];
	}
}

// FUNCTION: SADX 0x0054ed30
void SonicSnowBoard(struct task *tp)
{
	struct taskwk *local_8g;
	int local_cg;

	local_8g = tp->twp;
	local_8g->timer.ptr = *(void **)((char *)___SONIC_OBJECTS + 0x11c);
	local_cg = (int)(GetGlobalTime() % (unsigned long)(sonic_snowboard_design + 1));
	if (local_cg >= sonic_snowboard_design)
	{
		local_8g->value.ptr = &texlist_s_sboard;
	}
	else
	{
		local_8g->value.ptr = &texlist_sb[local_cg];
	}
	tp->mwp->weight = 0.02f;
	NeonuLoadTexture((struct NJS_TEXLIST *)local_8g->value.ptr);
	tp->dest = DstrReleaseTexture;
	tp->exec = ExecuteSonicSnowBoard;
	tp->disp = DisplaySonicSnowBoard;
}

// STUB: SADX 0x0054edd0
void ExecuteSonicSnowBoard(struct task *tp)
{
}

// STUB: SADX 0x0054ef10
void DisplaySonicSnowBoard(struct task *tp)
{
}

// FUNCTION: SADX 0x0054f150
void SuperSonicStatusManager(struct task *tp)
{
	struct anywk *local_10;
	struct playerwk *local_8g;
	unsigned char local_9;
	local_10 = tp->awp;
	local_9 = *(unsigned char *)local_10;
	local_8g = GetPlayerWorkPointer(local_9);
	if (local_8g == 0)
	{
		DestroyTask(tp);
	}
	else
	{
		local_10->work.f[1] = local_8g->p.air_resist;
		local_10->work.f[2] = local_8g->p.air_resist_air;
		local_10->work.f[3] = local_8g->p.air_accel;
		local_8g->p.air_resist = -0.001f;
		local_8g->p.air_resist_air = -0.002f;
		local_8g->p.air_accel = 0.05f;
		local_8g->p.center_height = 6.4f;
		tp->dest = SuperSonicStatusManagerDestructor;
		tp->exec = SuperSonicStatusManagerExecutor;
	}
}

// FUNCTION: SADX 0x0054f210
void SuperSonicStatusManagerDestructor(struct task *tp)
{
	struct anywk *local_10;
	unsigned char local_9;
	struct playerwk *local_8g;
	local_10 = tp->awp;
	local_9 = *(unsigned char *)local_10;
	local_8g = GetPlayerWorkPointer(local_9);
	if (local_8g == 0)
		return;
	local_8g->p.max_x_spd = local_10->work.f[1];
	local_8g->p.run_accel = local_10->work.f[2];
	local_8g->p.air_accel = local_10->work.f[3];
	local_8g->p.center_height = 5.4f;
}

// FUNCTION: SADX 0x0054f280
void SuperSonicStatusManagerExecutor(struct task *tp)
{
	struct anywk *local_10;
	struct playerwk *local_8g;
	unsigned char local_9;
	local_10 = tp->awp;
	local_9 = *(unsigned char *)local_10;
	local_8g = GetPlayerWorkPointer(local_9);
	if (local_8g == 0)
	{
		DestroyTask(tp);
	}
	else if ((local_8g->equipment & 0x8000) == 0)
	{
		DestroyTask(tp);
	}
}

// FUNCTION: SADX 0x0054f2e0
void SonicCanselSpinDashForIcecap(struct taskwk *twp, struct playerwk *pwp)
{
	if ((twp->flag & 0x100) != 0)
	{
		twp->mode = 2;
		pwp->mj.reqaction = 0x1d;
		twp->flag &= 0xfffffaff;
	}
}

// STUB: SADX 0x0054f320
void DrawSonicMotion(struct playerwk *pwp, unsigned long action)
{
}

// STUB: SADX 0x0054f570
void DrawSonicMotionLink(struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x0054f760
void ChangeMotionSonicRush(struct playerwk *pwp)
{
	if (gu8flgPlayingMetalSonic != 0)
	{
		if (FUN_0054f7b0(pwp, 0x92) == 0)
		{
			CreateBlurManagerForMetalSonic(5);
		}
		pwp->mj.reqaction = 0x92;
	}
	else
	{
		pwp->mj.reqaction = 0xc;
	}
}

// FUNCTION: SADX 0x0054f7b0
int FUN_0054f7b0(struct playerwk *param_1, int param_2)
{
	if (param_1->mj.reqaction == param_2)
		return 1;
	return 0;
}

// FUNCTION: SADX 0x0054f7d0
void ChangeMotionSonicLaunch(struct playerwk *pwp)
{
	if (gu8flgPlayingMetalSonic != 0)
	{
		if (FUN_0054f7b0(pwp, 0x10) == 0)
		{
			CreateBlurManagerForMetalSonic(0x14);
		}
	}
	pwp->mj.reqaction = 0x10;
}

// FUNCTION: SADX 0x0054f810
void ChangeMotionSonicRun(struct playerwk *pwp)
{
	if (gu8flgPlayingMetalSonic != 0)
	{
		if (FUN_0054f7b0(pwp, 0x92) != 0)
		{
			CreateBlurManagerForMetalSonic(5);
		}
	}
	pwp->mj.reqaction = 0xb;
}

// FUNCTION: SADX 0x0054f850
void FUN_0054f850(struct playerwk *param_1)
{
	if (gu8flgPlayingMetalSonic != 0)
	{
		if (FUN_0054f7b0(param_1, 0xd) == 0)
		{
			CreateBlurManagerForMetalSonic(0xa);
		}
	}
	param_1->mj.reqaction = 0xd;
}

// FUNCTION: SADX 0x0054f890
void ChangeMotionSonicSpin(struct playerwk *pwp)
{
	if (gu8flgPlayingMetalSonic != 0)
	{
		if (FUN_0054f7b0(pwp, 0xe) == 0)
		{
			CreateBlurManagerForMetalSonic(0xa);
		}
	}
	pwp->mj.reqaction = 0xe;
}

// FUNCTION: SADX 0x0054f8d0
void FUN_0054f8d0(struct playerwk *param_1)
{
	if (gu8flgPlayingMetalSonic != 0)
	{
		if (FUN_0054f7b0(param_1, 0x49) == 0)
		{
			CreateBlurManagerForMetalSonic(0x14);
		}
	}
	param_1->mj.reqaction = 0x49;
}

// FUNCTION: SADX 0x0054f910
void EnableMetalSonic()
{
	SeqSetFlag(0x59);
}

// FUNCTION: SADX 0x0054f920
long CreateBlurManagerForMetalSonic(long timer)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 3, BlurManagerForMetalSonic);
	if (local_8 == 0)
	{
		return 0;
	}
	local_8->twp->timer.l = timer;
	return 1;
}

// STUB: SADX 0x0054f960
void BlurManagerForMetalSonic(struct task *tp)
{
}

// FUNCTION: SADX 0x0054fa60
void BlurOfMetalSonic(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	DrawBlurOfMetalSonic(tp);
	local_8->counter.f -= 0.1f;
	if (local_8->counter.f <= 0.0f)
	{
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x0054fab0
void DrawBlurOfMetalSonic(struct task *tp)
{
	struct taskwk *local_cg;
	struct playerwk *local_8g;

	local_cg = tp->twp;
	local_8g = GetPlayerWorkPointer(0);
	if (local_8g == 0)
	{
		return;
	}
	if (dsCheckViewV(&local_cg->pos, 15.0f) == 0)
	{
		return;
	}
	SaveConstantAttr();
	OnConstantAttr(0, 0x100000);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 10);
	SetMaterial(local_cg->counter.f - 1.0, 1.0f, 1.0f, 1.0f);
	njPushMatrix(0);
	njTranslateV(0, &local_cg->pos);
	if (local_cg->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_cg->ang.z);
	}
	if (local_cg->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_cg->ang.x);
	}
	if (0x8000 - local_cg->ang.y != 0)
	{
		njRotateY(0, (unsigned short)(0x8000 - local_cg->ang.y));
	}
	DrawSonicMotion(local_8g, local_8g->mj.reqaction);
	njPopMatrix(1);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	ResetMaterial();
	LoadConstantAttr();
}

// FUNCTION: SADX 0x0054fc20
long IsSonicWhistling(struct taskwk *twp)
{
	if (twp->mode == 0x4a)
		return 1;
	return 0;
}

// FUNCTION: SADX 0x0054fc80
void _sonicmot_init()
{
	sonic_action[75].actptr = ___SONIC_ACTIONS[100];
	sonic_action[76].actptr = ___SONIC_ACTIONS[101];
}
