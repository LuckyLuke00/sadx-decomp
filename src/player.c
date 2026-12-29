#include "decls.h"
#include <math.h>
#include <stdlib.h>
void PGetAngleXZFromNormal(float x, float y, float z, long *ax, long *az);
void PLimitMaxSpeed(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp);
void PLimitMinSpeed(struct taskwk *twp, struct motionwk2 *mwp);
void PGetAccelerationAirAuto(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp);
void PAdjustAngleY(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, long angy);
long GetPlayerNumber();
extern long PCheckPushAngle(struct taskwk *twp, struct motionwk2 *mwp);
extern void PConvertVector_G2P(struct taskwk *twp, struct NJS_POINT3 *vp);
extern short ssStageNumber;
extern short ssActNumber;
void PConvertVector_P2G(struct taskwk *twp, struct NJS_POINT3 *vp);
extern long PCheckPower(struct taskwk *twp, long *angle, float *stroke);
extern struct NJS_POINT3 vG;
void PConvertVector_G2P(struct taskwk *twp, struct NJS_POINT3 *vp);
long PCheckPower(struct taskwk *twp, long *angle, float *stroke);
void PAdjustAngleYS(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, long angy);
long PCheckColliAngle(struct taskwk *twp, struct motionwk2 *mwp);
void PlayerFaceModelInterpolateSub(struct obj *objbufp, struct PL_FACE *pfp, short *ip);
void EffectBarrier(struct task *tp);
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
struct NP_PCHECKDATA {
};
void SetInputP(unsigned char pno, signed char mode);
void SetChangeGameMode(short mode);
unsigned long CheckEditMode();
void DisplayBreathCounterP(struct task *tp);
void DestructBreathCounterP(struct task *tp);
struct mtnjvwk;
void Free(void *mp);
void FUN_004f2630(void *param_1);
extern signed char PlayerHoldingItemID[8];
static void MomentMuteki(struct task *tp);
static void PlayerSpeedUp(struct task *tp);
static void LoopSECallForTheMode(struct task *tp);
extern long gMovableY[8];
extern void *pExecSave[8];
extern void *pDispSave[8];
void SetVelocityP(unsigned char pno, float x, float y, float z);
void SetFreeCameraMode(long sw);
void FreeTask(struct task *tp);
extern long SCPathPntnmbToOnpos(struct pathtag *tag, unsigned long pntnmb, float *onpos);
static void GamePlayerMissed(struct task *tp);
extern struct PDS_PERIPHERAL perG[8];
extern struct colaround around_enemy_list_p0[];
extern struct colaround around_enemy_list_p1[];
extern long jump_button;
extern struct taskwk *playertwp[8];
extern struct task *playertp[8];
extern struct motionwk2 *playermwp[8];
extern struct playerwk *playerpwp[8];

// FUNCTION: SADX 0x004da9a0
void SetUpPlayerWork()
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8++)
	{
		playertp[local_8] = 0;
		playertwp[local_8] = 0;
		playermwp[local_8] = 0;
		playerpwp[local_8] = 0;
	}
}

// FUNCTION: SADX 0x004dad90
void PDestruct(long num)
{
	struct taskwk *local_10;
	struct motionwk2 *local_8g;
	struct playerwk *local_cj;
	local_10 = playertwp[num];
	local_8g = playermwp[num];
	local_cj = playerpwp[num];
	playertp[num] = 0;
	playertwp[num] = 0;
	playermwp[num] = 0;
	playerpwp[num] = 0;
	if (local_cj->cstsp != 0)
	{
		Free(local_cj->cstsp);
		local_cj->cstsp = 0;
	}
	local_cj->mj.mtnmode = 0xe;
	if (local_cj->mj.actwkptr != 0)
	{
		PSetMotion(&local_cj->mj);
	}
	local_cj->mj.jvmode = 2;
	if (local_cj->mj.pljvptr != 0)
	{
		PJoinVertexes(local_10, local_8g, local_cj);
	}
	FUN_004f2630(local_cj);
	if (local_8g->work.ptr != 0)
	{
		Free(local_8g->work.ptr);
		local_8g->work.ptr = 0;
	}
}

// STUB: SADX 0x004daeb0
void PSetupInput(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x004db050
void FUN_004db050(unsigned char param_1)
{
}

// STUB: SADX 0x004db110
long PCheckHoldObject(struct taskwk *twp)
{
	return (long)0;
}

// FUNCTION: SADX 0x004db440
long PCheckHoldSwingableObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct colliwk *local_8;
	local_8 = twp->cwp->hit_cwp;
	if (local_8 == 0)
	{
		return 0;
	}
	if (local_8->mytask->twp->id != 7)
	{
		return 0;
	}
	return 1;
}

// STUB: SADX 0x004db480
void PShakeObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x004db5c0
long PAdjustHoldingPosition(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// STUB: SADX 0x004db790
long PCheckPower(struct taskwk *twp, long *angle, float *stroke)
{
	return (long)0;
}

// STUB: SADX 0x004db960
long PCheckBreak(struct taskwk *twp, struct motionwk2 *mwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x004dba30
long PCheckJump(struct taskwk *twp, struct playerwk *pwp)
{
	if (twp->flag & 0x4000)
	{
		return 0;
	}
	if ((perG[twp->counter.b[0]].press & jump_button) != 0)
	{
		if (CanIMakePanelJump(twp) > 0)
		{
			return 2;
		}
		else
		{
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004dba90
long PCheckJump2(struct taskwk *twp, struct playerwk *pwp)
{
	if ((twp->flag & 0x4000) != 0)
	{
		return 0;
	}
	if ((perG[twp->counter.b[0]].on & jump_button) != 0)
	{
		if (pwp->jumptimer++ < pwp->p.jump2_timer)
		{
			return 1;
		}
	}
	return 0;
}

// STUB: SADX 0x004dbb00
long PCheckColliAngle(struct taskwk *twp, struct motionwk2 *mwp)
{
	return (long)0;
}

// STUB: SADX 0x004dbbc0
long PCheckPushAngle(struct taskwk *twp, struct motionwk2 *mwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x004dbca0
long PCheckTargetEnemy(unsigned char pno)
{
	struct colaround *local_8;

	if (pno == 0)
		local_8 = around_enemy_list_p0;
	else
		local_8 = around_enemy_list_p1;

	if (local_8->twp == 0)
		return 0;
	else
		return 1;
}

// STUB: SADX 0x004dbce0
void PLockingOnTargetEnemy(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x004ddec0
void PGetAccelerationAir(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x004de880
void PGetAccelerationAirAuto(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x004dec40
void PGetAcceleration1D(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_18;
	struct NJS_POINT3 v;
	long local_1c;
	if ((twp->flag & 0x4000) != 0)
	{
		return;
	}
	v.x = v.y = v.z = 0.0f;
	v.x = vG.x * pwp->p.weight + v.x;
	v.y = vG.y * pwp->p.weight + v.y;
	v.z = vG.z * pwp->p.weight + v.z;
	PConvertVector_G2P(twp, &v);
	v.x = pwp->p.air_resist * pwp->spd.x + v.x;
	local_1c = PCheckPower(twp, 0, &local_18);
	if (local_1c == 0)
	{
		local_18 = pwp->p.slow_down;
	}
	else
	{
		local_18 = pwp->p.run_accel * local_18;
	}
	v.x = v.x + local_18;
	if (pwp->spd.x == 0.0f)
	{
		float local_20;
		local_20 = v.y * pwp->p.lim_frict;
		if (local_1c == 0)
		{
			if (v.x < local_20 && v.x > -local_20)
			{
				v.x = 0.0f;
			}
		}
	}
	pwp->acc = v;
}

// STUB: SADX 0x004ded90
void PGetAccelerationPushPull(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x004df220
void PGetAccelerationFly(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_20;
	float accel;
	struct NJS_POINT3 v;
	v = mwp->acc;
	if (twp->flag & 0x4000)
	{
		return;
	}
	v.x = vG.x * *(float *)((char *)pwp + 0x114) + v.x;
	v.y = vG.y * *(float *)((char *)pwp + 0x114) + v.y;
	v.z = vG.z * *(float *)((char *)pwp + 0x114) + v.z;
	PConvertVector_G2P(twp, &v);
	v.x = *(float *)((char *)pwp + 0xec) * pwp->spd.x + v.x;
	v.y = *(float *)((char *)pwp + 0xf4) * pwp->spd.y + v.y;
	v.z = *(float *)((char *)pwp + 0xf8) * pwp->spd.z + v.z;
	int local_1c;
	local_1c = PCheckPower(twp, &local_20, &accel);
	if (local_1c == 0)
	{
		accel = 0.0;
		mwp->ang_aim.y = twp->ang.y;
	}
	else
	{
		long local_24;
		local_24 = DiffAngle(twp->ang.y, local_20);
		if (pwp->spd.x > *(float *)((char *)pwp + 0xc4) && local_24 > 0x6000)
		{
			accel = *(float *)((char *)pwp + 0xe8) * accel;
		}
		else if (local_24 > 0x1000)
		{
			mwp->ang_aim.y = local_20;
			accel = 0.0;
		}
		else
		{
			mwp->ang_aim.y = local_20;
			accel = accel * 0.10000000149011612;
			if (pwp->equipment & 8)
			{
				accel = accel * 1.5;
			}
		}
		PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
	}
	v.x = v.x + accel;
	pwp->acc = v;
}

// FUNCTION: SADX 0x004df400
void PGetAccelerationGliK(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long angle;
	float accel;
	struct NJS_POINT3 v;
	if (twp->flag & 0x4000)
	{
		return;
	}
	mwp->acc.y = pwp->p.weight * 0.949999988079071;
	v = mwp->acc;
	v.x = vG.x * pwp->p.weight + v.x;
	v.y = vG.y * pwp->p.weight + v.y;
	v.z = vG.z * pwp->p.weight + v.z;
	PConvertVector_G2P(twp, &v);
	v.x = pwp->p.air_resist * 0.5 * pwp->spd.x + v.x;
	v.y = pwp->p.air_resist_y * 0.5 * pwp->spd.y + v.y;
	v.z = pwp->p.air_resist_z * 0.5 * pwp->spd.z + v.z;
	if (PCheckPower(twp, &angle, &accel) == 0)
	{
		accel = 0.0;
		mwp->ang_aim.y = twp->ang.y;
	}
	else
	{
		accel = pwp->p.air_accel * accel;
		mwp->ang_aim.y = angle;
		PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
	}
	v.x = v.x + accel;
	pwp->acc = v;
}

// STUB: SADX 0x004df580
void PGetPowerOfClimbing(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x004e0580
void FUN_004e0580(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
}

// STUB: SADX 0x004e16d0
void PGetInertia(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x004e1920
void PGetGravity(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 v;
	v = mwp->acc;
	if (twp->flag & 0x4000)
		return;
	v.x = vG.x * pwp->p.weight + v.x;
	v.y = vG.y * pwp->p.weight + v.y;
	v.z = vG.z * pwp->p.weight + v.z;
	PConvertVector_G2P(twp, &v);
	pwp->acc = v;
}

// STUB: SADX 0x004e1c60
void PRotatedByGravity(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x004e1e40
void PRotatedByGravityS(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x004e2010
void PRotatedByGravityAsPinball(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x004e22a0
void PResetAngle(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 v2;
	float local_18;
	v2 = pwp->spd;
	if ((pwp->equipment & 0x8000) == 0)
	{
		local_18 = v2.x * v2.x + v2.y * v2.y + v2.z * v2.z;
		if (pwp->p.dash_speed * pwp->p.dash_speed < local_18)
		{
			return;
		}
	}
	PConvertVector_P2G(twp, &v2);
	twp->ang.x = AdjustAngle(twp->ang.x, angGx, 0x800);
	twp->ang.z = AdjustAngle(twp->ang.z, angGz, 0x800);
	PConvertVector_G2P(twp, &v2);
	pwp->spd = v2;
}

// FUNCTION: SADX 0x004e23a0
void PResetAngleForBuilding(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 v2;
	float local_18;
	v2 = pwp->spd;
	local_18 = v2.x * v2.x + v2.y * v2.y + v2.z * v2.z;
	if (pwp->p.dash_speed * pwp->p.dash_speed < local_18)
	{
		return;
	}
	PConvertVector_P2G(twp, &v2);
	twp->ang.x = AdjustAngle(twp->ang.x, 0, 0x800);
	twp->ang.z = AdjustAngle(twp->ang.z, 0xc000, 0x800);
	PConvertVector_G2P(twp, &v2);
	pwp->spd = v2;
}

// FUNCTION: SADX 0x004e2480
void PAdjustAngleY(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, long angy)
{
	float local_18;
	struct NJS_POINT3 v2;
	long local_1c;
	v2 = pwp->spd;
	PConvertVector_P2G(twp, &v2);
	local_1c = DiffAngle(twp->ang.y, angy);
	if (local_1c > 0x2000)
	{
		twp->ang.y = AdjustAngle(twp->ang.y, angy, 0x800);
	}
	else if (local_1c > 0x1000)
	{
		local_1c >>= 2;
		twp->ang.y = AdjustAngle(twp->ang.y, angy, local_1c);
	}
	else
	{
		local_1c >>= 3;
		twp->ang.y = AdjustAngle(twp->ang.y, angy, local_1c);
	}
	PConvertVector_G2P(twp, &v2);
	if ((twp->flag & 3) == 0)
	{
		pwp->spd.x = pwp->spd.x * 0.10000000149011612 + v2.x * 0.8999999761581421;
		pwp->spd.y = pwp->spd.y * 0.10000000149011612 + v2.y * 0.8999999761581421;
		pwp->spd.z = pwp->spd.z * 0.10000000149011612 + v2.z * 0.8999999761581421;
	}
	else
	{
		if (0 == PCheckPower(twp, 0, 0))
		{
			local_18 = 0.05f;
			if (mwp->frict < 1.0f)
			{
				local_18 *= mwp->frict;
			}
			pwp->spd.x = pwp->spd.x * local_18 + v2.x * (1.0f - local_18);
			pwp->spd.y = pwp->spd.y * local_18 + v2.y * (1.0f - local_18);
			pwp->spd.z = pwp->spd.z * local_18 + v2.z * (1.0f - local_18);
		}
		else
		{
			if (pwp->dotp > 0.4000000059604645)
			{
				local_18 = 0.9900000095367432;
				if (mwp->frict < 1.0f)
				{
					local_18 *= mwp->frict;
				}
				pwp->spd.x = pwp->spd.x * local_18 + v2.x * (1.0f - local_18);
				pwp->spd.y = pwp->spd.y * local_18 + v2.y * (1.0f - local_18);
				pwp->spd.z = pwp->spd.z * local_18 + v2.z * (1.0f - local_18);
			}
			else
			{
				local_18 = 0.5;
				if (mwp->frict < 1.0f)
				{
					local_18 *= mwp->frict;
				}
				pwp->spd.x = pwp->spd.x * local_18 + v2.x * (1.0f - local_18);
				pwp->spd.y = pwp->spd.y * local_18 + v2.y * (1.0f - local_18);
				pwp->spd.z = pwp->spd.z * local_18 + v2.z * (1.0f - local_18);
			}
		}
	}
}

// FUNCTION: SADX 0x004e2770
void PAdjustAngleYQ(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, long angy)
{
	struct NJS_POINT3 v2;
	v2 = pwp->spd;
	PConvertVector_P2G(twp, &v2);
	twp->ang.y = AdjustAngle(twp->ang.y, angy, 0x2000);
	PConvertVector_G2P(twp, &v2);
	pwp->spd = v2;
}

// STUB: SADX 0x004e2800
void PAdjustAngleYS(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, long angy)
{
}

// STUB: SADX 0x004e2950
void PGetSpeed(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x004e2cb0
void PLimitMaxSpeed(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (twp->flag & 0x800)
	{
		if (pwp->p.lim_h_spd < mwp->spd.x)
		{
			mwp->spd.x = pwp->p.lim_h_spd;
		}
		if (mwp->spd.x < -pwp->p.lim_h_spd)
		{
			mwp->spd.x = -pwp->p.lim_h_spd;
		}
		if (pwp->p.lim_h_spd < mwp->spd.z)
		{
			mwp->spd.z = pwp->p.lim_h_spd;
		}
		if (mwp->spd.z < -pwp->p.lim_h_spd)
		{
			mwp->spd.z = -pwp->p.lim_h_spd;
		}
		if (pwp->p.lim_v_spd < mwp->spd.y)
		{
			mwp->spd.y = pwp->p.lim_v_spd;
		}
		if (mwp->spd.y < -pwp->p.lim_v_spd)
		{
			mwp->spd.y = -pwp->p.lim_v_spd;
		}
	}
	else
	{
		if (pwp->p.lim_h_spd < mwp->spd.x)
		{
			mwp->spd.x = pwp->p.lim_h_spd;
		}
		if (mwp->spd.x < -pwp->p.lim_h_spd)
		{
			mwp->spd.x = -pwp->p.lim_h_spd;
		}
		if (pwp->p.lim_h_spd < mwp->spd.z)
		{
			mwp->spd.z = pwp->p.lim_h_spd;
		}
		if (mwp->spd.z < -pwp->p.lim_h_spd)
		{
			mwp->spd.z = -pwp->p.lim_h_spd;
		}
		if (pwp->p.lim_v_spd < mwp->spd.y)
		{
			mwp->spd.y = pwp->p.lim_v_spd;
		}
		if (mwp->spd.y < -pwp->p.lim_v_spd)
		{
			mwp->spd.y = -pwp->p.lim_v_spd;
		}
	}
	return;
}

// STUB: SADX 0x004e2ec0
void PLimitMinSpeed(struct taskwk *twp, struct motionwk2 *mwp)
{
}

// FUNCTION: SADX 0x004e2f70
void PClearSpeed(struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (pwp != 0)
	{
		pwp->spd.z = 0.0f;
		pwp->spd.y = 0.0f;
		pwp->spd.x = 0.0f;
	}
	if (mwp != 0)
	{
		mwp->spd.z = 0.0f;
		mwp->spd.y = 0.0f;
		mwp->spd.x = 0.0f;
	}
}

// STUB: SADX 0x004e2fc0
void PGetSpeed1D(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x004e3110
void FUN_004e3110(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	PGetPushSpeed(param_1, param_2, param_3);
}

// STUB: SADX 0x004e3130
void PGetPushSpeed(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x004e3420
void FUN_004e3420(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	struct NJS_POINT3 local_14;
	param_3->spd = param_3->acc;
	local_14 = param_3->spd;
	PConvertVector_P2G(param_1, &local_14);
	param_2->spd = local_14;
	PLimitMaxSpeed(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x004e34b0
void PGetSpeedGliK(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 v;
	pwp->spd.x += pwp->acc.x;
	pwp->spd.y += pwp->acc.y;
	pwp->spd.z += pwp->acc.z;
	if (pwp->spd.x < 1.5f)
	{
		if (pwp->spd.x < 0.0f)
		{
			pwp->spd.x = 0.0f;
		}
		pwp->spd.x += 0.15f;
	}
	if (pwp->spd.x > 3.5f)
	{
		pwp->spd.x = 3.5f;
	}
	v = pwp->spd;
	PConvertVector_P2G(twp, &v);
	mwp->spd = v;
	PLimitMaxSpeed(twp, mwp, pwp);
}

// FUNCTION: SADX 0x004e4110
void FUN_004e4110(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	if (((ssStageNumber << 8) | ssActNumber) == 0x902 || ((ssStageNumber << 8) | ssActNumber) == 0x903)
	{
		PSGCollisionPinball(param_1, param_2, param_3);
		return;
	}
	else
	{
		PSGCollision(param_1, param_2, param_3);
	}
}

// STUB: SADX 0x004e60d0
long PSSGCollisionedWall(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *last_pos, struct NJS_POINT3 *center, long ret, long attr)
{
	return (long)0;
}

// STUB: SADX 0x004e64d0
void PSSGCollisionGetCenterAndError(struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *vp)
{
}

// STUB: SADX 0x004e67d0
void PSSGCollisionAdjustAngleXZ(struct taskwk *twp, struct playerwk *pwp, struct csts *cp)
{
}

// STUB: SADX 0x004e6a00
void PSSGCollisionForceWorkEffect(struct taskwk *twp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *vec)
{
}

// FUNCTION: SADX 0x004e6b90
void FUN_004e6b90(int param_1, int param_2, int param_3)
{
	*(float *)(param_1 + 0x20) = *(float *)(param_3 + 0x3c) * 3.0f + *(float *)(param_1 + 0x20);
	*(float *)(param_1 + 0x24) = *(float *)(param_3 + 0x40) * 3.0f + *(float *)(param_1 + 0x24);
	*(float *)(param_1 + 0x28) = *(float *)(param_3 + 0x44) * 3.0f + *(float *)(param_1 + 0x28);
	*(float *)(param_2 + 4) = *(float *)(param_3 + 0x3c) * 2.0f + *(float *)(param_2 + 4);
	*(float *)(param_2 + 0xc) = *(float *)(param_3 + 0x44) * 2.0f + *(float *)(param_2 + 0xc);
}

// STUB: SADX 0x004e6c10
void PSSGCollisionGetLandFriction(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, unsigned long attr)
{
}

// STUB: SADX 0x004e7240
long PSSGCollisionCheckGround(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp)
{
	return (long)0;
}

// STUB: SADX 0x004ea1a0
long PSSGCollisionedWallNoBrake(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *last_pos, struct NJS_POINT3 *center, long ret, long attr)
{
	return (long)0;
}

// STUB: SADX 0x004eadd0
void PSRunAlongWallForPinball(struct taskwk *twp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *vp)
{
}

// STUB: SADX 0x004eb550
long PSetPositionOn1D(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x004ebeb0
void PConvertVector_G2P(struct taskwk *twp, struct NJS_POINT3 *vp)
{
	struct NJS_POINT3 v;
	struct NJS_POINT3 *local_18;
	local_18 = vp;
	v.x = local_18->x;
	local_18 = (struct NJS_POINT3 *)((char *)local_18 + 4);
	v.y = local_18->x;
	local_18 = (struct NJS_POINT3 *)((char *)local_18 + 4);
	v.z = local_18->x;
	njPushMatrixEx();
	njUnitMatrix(0);
	if (twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)twp->ang.y);
	}
	if (-twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)(-twp->ang.x));
	}
	if (-twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)(-twp->ang.z));
	}
	njCalcVector(0, &v, vp);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x004ebf90
void PConvertVector_P2G(struct taskwk *twp, struct NJS_POINT3 *vp)
{
	struct NJS_POINT3 v;
	struct NJS_POINT3 *local_18;
	local_18 = vp;
	if (twp == 0)
		return;
	v.x = local_18->x;
	local_18 = (struct NJS_POINT3 *)((char *)local_18 + 4);
	v.y = local_18->x;
	local_18 = (struct NJS_POINT3 *)((char *)local_18 + 4);
	v.z = local_18->x;
	njPushMatrixEx();
	njUnitMatrix(0);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	if (-twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)(-twp->ang.y));
	}
	njCalcVector(0, &v, vp);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x004ec070
void PConvertVector_G2N(struct NJS_POINT3 *np, struct NJS_POINT3 *vp, long angy)
{
	struct NJS_POINT3 v;
	long local_20;
	long local_18;
	struct NJS_POINT3 *local_1c;
	local_1c = vp;
	v.x = local_1c->x;
	local_1c = (struct NJS_POINT3 *)((char *)local_1c + 4);
	v.y = local_1c->x;
	local_1c = (struct NJS_POINT3 *)((char *)local_1c + 4);
	v.z = local_1c->x;
	PGetAngleXZFromNormal(np->x, np->y, np->z, &local_18, &local_20);
	njPushMatrixEx();
	njUnitMatrix(0);
	if (angy != 0)
	{
		njRotateY(0, (unsigned short)angy);
	}
	if (-local_18 != 0)
	{
		njRotateX(0, (unsigned short)(-local_18));
	}
	if (-local_20 != 0)
	{
		njRotateZ(0, (unsigned short)(-local_20));
	}
	njCalcVector(0, &v, vp);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x004ec160
void PConvertVector_N2G(struct NJS_POINT3 *np, struct NJS_POINT3 *vp, long angy)
{
	long local_20;
	long local_18;
	struct NJS_POINT3 v;
	struct NJS_POINT3 *local_1c;
	local_1c = vp;
	v.x = local_1c->x;
	local_1c = (struct NJS_POINT3 *)((char *)local_1c + 4);
	v.y = local_1c->x;
	local_1c = (struct NJS_POINT3 *)((char *)local_1c + 4);
	v.z = local_1c->x;
	PGetAngleXZFromNormal(np->x, np->y, np->z, &local_18, &local_20);
	njPushMatrixEx();
	njUnitMatrix(0);
	if (local_20 != 0)
	{
		njRotateZ(0, (unsigned short)local_20);
	}
	if (local_18 != 0)
	{
		njRotateX(0, (unsigned short)local_18);
	}
	if (-angy != 0)
	{
		njRotateY(0, (unsigned short)(-angy));
	}
	njCalcVector(0, &v, vp);
	njPopMatrix(1);
}

// STUB: SADX 0x004ec250
void PResetPosition(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x004ec460
void PResetPositionForBuilding(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
}

// FUNCTION: SADX 0x004ed0e0
void PSetMotion_Next(struct mtnjvwk *mjp, unsigned short patno)
{
	mjp->reqaction = *(unsigned char *)((char *)mjp->plactptr + patno * 0x10 + 6);
	mjp->action = mjp->reqaction;
	*(short *)mjp = *(char *)((char *)mjp->plactptr + mjp->action * 0x10 + 5);
	mjp->nextaction = *(unsigned char *)((char *)mjp->plactptr + mjp->reqaction * 0x10 + 6);
	mjp->flag = mjp->flag | 1;
	PSetMotion_SetStartFrame(mjp);
}

// FUNCTION: SADX 0x004ed170
void PSetMotion_SetStartFrame(struct mtnjvwk *mjp)
{
	if (mjp->mtnmode == 6 || 7 == mjp->mtnmode)
	{
		mjp->nframe = (float)mjp->plactptr[mjp->action].actptr->motion->nbFrame - 1.0;
	}
	else if (!(!(mjp->mtnmode == 3 || mjp->mtnmode == 10 || mjp->mtnmode == 9 || mjp->mtnmode == 0xc)))
	{
		mjp->nframe = mjp->start_frame;
		mjp->start_frame = 0.0;
	}
	else
	{
		mjp->nframe = 0.0;
	}
}

// STUB: SADX 0x004ed210
void FUN_004ed210(struct mtnjvwk *param_1)
{
}

// STUB: SADX 0x004ee220
void PTerminateInterpolateMotion(struct mtnjvwk *mjp)
{
}

// FUNCTION: SADX 0x004eef80
void PAdjustAngleFacingTo(struct pheadeyewk *phewp)
{
	long local_8;
	local_8 = AdjustAngle(phewp->angy_ahead, phewp->angy_head, 0x1000);
	if (local_8 > 0x8000)
	{
		local_8 = local_8 | 0xffff0000;
	}
	if (local_8 > phewp->angy_head_max)
	{
		local_8 = phewp->angy_head_max;
	}
	else if (local_8 < phewp->angy_head_min)
	{
		local_8 = phewp->angy_head_min;
	}
	phewp->angy_ahead = local_8;
	phewp->headobjptr->ang[1] = phewp->angy_ahead & 0xffff;
	local_8 = AdjustAngle(phewp->angz_ahead, phewp->angz_head, 0x1000);
	if (local_8 > 0x8000)
	{
		local_8 = local_8 | 0xffff0000;
	}
	if (local_8 > phewp->angz_head_max)
	{
		local_8 = phewp->angz_head_max;
	}
	else if (local_8 < phewp->angz_head_min)
	{
		local_8 = phewp->angz_head_min;
	}
	phewp->angz_ahead = local_8;
	phewp->headobjptr->ang[2] = phewp->angz_ahead & 0xffff;
}

// FUNCTION: SADX 0x004ef080
void PAdjustAngleStaringEyes(struct pheadeyewk *phewp)
{
	long local_8;
	local_8 = AdjustAngle(phewp->angy_leye, phewp->angy_eye, 0x800);
	if (local_8 & 0x8000)
	{
		local_8 = local_8 | 0xffff0000;
	}
	if (local_8 > phewp->angy_leye_max)
	{
		local_8 = phewp->angy_leye_max;
	}
	else if (local_8 < phewp->angy_leye_min)
	{
		local_8 = phewp->angy_leye_min;
	}
	phewp->angy_leye = local_8;
	phewp->leyeobjptr->ang[1] = phewp->angy_leye;
	local_8 = AdjustAngle(phewp->angy_reye, phewp->angy_eye, 0x800);
	if (local_8 & 0x8000)
	{
		local_8 = local_8 | 0xffff0000;
	}
	if (local_8 < phewp->angy_reye_min)
	{
		local_8 = phewp->angy_reye_min;
	}
	else if (local_8 > phewp->angy_reye_max)
	{
		local_8 = phewp->angy_reye_max;
	}
	phewp->angy_reye = local_8;
	phewp->reyeobjptr->ang[1] = phewp->angy_reye;
	local_8 = AdjustAngle(phewp->angz_leye, phewp->angz_eye, 0x800);
	if (local_8 & 0x8000)
	{
		local_8 = local_8 | 0xffff0000;
	}
	if (local_8 < phewp->angz_reye_min)
	{
		local_8 = phewp->angz_reye_min;
	}
	else if (local_8 > phewp->angz_reye_max)
	{
		local_8 = phewp->angz_reye_max;
	}
	phewp->angz_leye = local_8;
	phewp->leyeobjptr->ang[2] = phewp->angz_leye;
	phewp->angz_reye = local_8;
	phewp->reyeobjptr->ang[2] = phewp->angz_reye;
}

// FUNCTION: SADX 0x004ef210
void PlayerFaceMotionEnd(struct task *tp)
{
	struct motionwk *local_8;
	local_8 = tp->mwp;
	if (local_8 != 0)
	{
		if (*(int *)((char *)local_8 + 0x10) != 0)
		{
			*(int *)(*(int *)((char *)local_8 + 0x10) + 0x30) = *(int *)((char *)local_8 + 0x14);
			*(int *)((char *)local_8 + 0xc) = 0;
		}
	}
}

// STUB: SADX 0x004ef550
void PlayerFaceModelInterpolateSub(struct obj *objbufp, struct PL_FACE *pfp, short *ip)
{
}

// FUNCTION: SADX 0x004ef640
void PFaceChange(unsigned char pno, long face)
{
	struct PL_FACE *local_8;
	if (playerpwp[pno] != 0)
	{
		local_8 = playerpwp[pno]->pfp;
		if (local_8 != 0)
		{
			*(int *)((char *)local_8 + 0xc) = *(int *)((char *)faceTbl + face * 4);
		}
	}
}

// FUNCTION: SADX 0x004ef680
void PFaceCancel(unsigned char pno)
{
	struct PL_FACE *local_8;
	if (playerpwp[pno] != 0)
	{
		local_8 = playerpwp[pno]->pfp;
		if (local_8 != 0)
		{
			*(int *)((char *)local_8 + 0xc) = 0;
		}
	}
}

// FUNCTION: SADX 0x004ef6c0
void PSetCrashEffect(struct taskwk *twp)
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 6, EffectCrash);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[0] = twp->counter.b[0];
	}
}

// STUB: SADX 0x004ef700
void PSetRippleEffect(unsigned char pno, struct NJS_POINT3 *pp, long *ap)
{
}

// STUB: SADX 0x004ef840
void PSetSplashEffect(struct taskwk *twp)
{
}

// FUNCTION: SADX 0x004efc80
void PSetLoopSECallForTheMode(long SE, unsigned char pno, short mode)
{
	struct task *local_8;
	local_8 = CreateElementalTask(8, 6, LoopSECallForTheMode);
	if (local_8)
	{
		*(long *)local_8->awp = SE;
		local_8->awp->work.ub[4] = pno;
		local_8->awp->work.sw[3] = mode;
	}
}

// STUB: SADX 0x004efcd0
static void LoopSECallForTheMode(struct task *tp)
{
}

// FUNCTION: SADX 0x004f0020
void KillHimP(unsigned char pno)
{
	short *local_8;
	local_8 = (short *)playertwp[pno];
	if (*(unsigned char *)((char *)local_8 + 8) == 1)
	{
		return;
	}
	if (CheckEditMode() == 0)
	{
		*(short *)((char *)local_8 + 4) = *(short *)((char *)local_8 + 4) | 0x1000;
		*(unsigned char *)((char *)local_8 + 1) = 0x32;
		playerpwp[pno]->item = playerpwp[pno]->item | 0x4000;
		CreateElementalTask(8, 0, GamePlayerMissed);
	}
}

// FUNCTION: SADX 0x004f00a0
static void GamePlayerMissed(struct task *tp)
{
	if (tp->awp->work.ul[0]++ > 0x78)
	{
		SetChangeGameMode(2);
		if (tp->ptp != NULL)
		{
			tp->ptp->twp->flag |= 4;
		}
		TempEraseSound();
		FreeTask(tp);
	}
	else
	{
		if (CheckEditMode() != 0)
		{
			FreeTask(tp);
		}
	}
}

// FUNCTION: SADX 0x004f0120
void KillHimByFallingDownP(unsigned char pno)
{
	struct task *local_8;

	local_8 = CreateElementalTask(8, 0, GamePlayerMissed);
	local_8->dest = (void (*)(struct task *))FUN_005b5aa0;
	ExecFallingDownP(pno);
}

// STUB: SADX 0x004f0160
void ExecFallingDownP(unsigned char pno)
{
}

// FUNCTION: SADX 0x004f02a0
void FUN_004f02a0(struct task *param_1, unsigned char param_2)
{
	struct task *local_8;
	local_8 = CreateChildTask(8, GamePlayerMissed, param_1);
	local_8->dest = (void (*)(struct task *))FUN_005b5aa0;
	ExecFallingDownP(param_2);
}

// STUB: SADX 0x004f02e0
void BreathCounterP(struct task *tp)
{
}

// STUB: SADX 0x004f04d0
void DisplayBreathCounterP(struct task *tp)
{
}

// FUNCTION: SADX 0x004f0610
void DestructBreathCounterP(struct task *tp)
{
	BGM_Replay();
}

// FUNCTION: SADX 0x004f0620
void RunAlongPathP(unsigned char pno, struct pathtag *pp)
{
	short *local_8;
	local_8 = (short *)playertwp[pno];
	*(short *)((char *)local_8 + 4) |= 0x1000;
	*(char *)((char *)local_8 + 1) = 1;
	*(struct pathtag **)((char *)local_8 + 0x10) = pp;
	playerpwp[pno]->spd.x += 5.0;
}

// FUNCTION: SADX 0x004f0680
void RunWithSeeingPathP(unsigned char pno, struct pathtag *pp)
{
	struct pathtag *local_8;

	local_8 = (struct pathtag *)playertwp[pno];
	if (local_8 == 0)
	{
		return;
	}
	*(short *)((char *)local_8 + 4) = *(short *)((char *)local_8 + 4) | 0x1000;
	*(unsigned char *)((char *)local_8 + 1) = 0x1a;
	*(void **)((char *)local_8 + 0x10) = pp;
	SCPathPntNearToOnpos(pp, (struct NJS_POINT3 *)((char *)local_8 + 0x20), 0, &playerpwp[pno]->hpos);
}

// FUNCTION: SADX 0x004f06f0
void HangDownFromPathP(unsigned char pno, struct pathtag *pp, long point)
{
	struct taskwk *local_cg;
	struct playerwk *local_8g;

	local_cg = playertwp[pno];
	local_8g = playerpwp[pno];
	local_cg->flag = local_cg->flag | 0x1000;
	local_cg->smode = 0x1d;
	local_cg->value.ptr = pp;
	local_8g->path_point = (short)point;
	SCPathPntnmbToOnpos(pp, point, &local_8g->hpos);
}

// FUNCTION: SADX 0x004f0760
void LadderingPathP(unsigned char pno, struct pathtag *pp, long point, struct Angle3 *ang)
{
	struct taskwk *local_cg;
	struct playerwk *local_8g;

	local_cg = playertwp[pno];
	local_8g = playerpwp[pno];
	local_cg->flag = local_cg->flag | 0x1000;
	local_cg->smode = 0x1f;
	local_cg->value.ptr = pp;
	local_8g->path_point = (short)point;
	SCPathPntnmbToOnpos(pp, point, &local_8g->hpos);
	SetRotationP(pno, ang->x, ang->y, ang->z);
}

// FUNCTION: SADX 0x004f07f0
int FUN_004f07f0(int param_1)
{
	int local_8g;
	short *local_cj;
	int local_10;

	local_10 = 0;
	for (local_8g = 0; local_8g < 2; local_8g++)
	{
		local_cj = (short *)playertwp[local_8g];
		if (local_cj != 0)
		{
			if (((*(short *)((char *)local_cj + 4)) & 0x2000) != 0)
			{
				if (*(int *)((char *)local_cj + 0x10) == param_1)
				{
					local_10 += local_8g + 1;
				}
			}
		}
	}
	return local_10;
}

// FUNCTION: SADX 0x004f0860
void SetAutoPilotForXZPositionP(unsigned char pno, float x, float z)
{
	if (playertwp[pno] == 0)
	{
		return;
	}
	int local_8;
	local_8 = (int)playertwp[pno]->ewp;
	*(unsigned char *)(local_8 + 0x24) = 2;
	*(float *)(local_8 + 0x28) = x;
	*(float *)(local_8 + 0x30) = z;
	*(float *)(local_8 + 0x34) = 0.0f;
	*(float *)(local_8 + 0x38) = 0.0f;
	playertwp[pno]->flag |= 0x4000;
}

// FUNCTION: SADX 0x004f08e0
void SetAutoPilotForBreakP(unsigned char pno)
{
	if (playertwp[pno] == 0)
	{
		return;
	}
	int local_8;
	local_8 = (int)playertwp[pno]->ewp;
	*(unsigned char *)(local_8 + 0x24) = 1;
	playertwp[pno]->flag |= 0x4000;
}

// FUNCTION: SADX 0x004f0940
void SetAutoPilotForYRotationP(unsigned char pno, long y)
{
	SetRotationP(pno, playertwp[pno]->ang.x, y, playertwp[pno]->ang.z);
	playertwp[pno]->ewp->move.mode = 0;
}

// FUNCTION: SADX 0x004f0990
void CancelAutoPilotP(unsigned char pno)
{
	playertwp[pno]->ewp->move.mode = 0;
}

// FUNCTION: SADX 0x004f09b0
void SetLookingTaskP(unsigned char pno, struct task *ttp, struct NJS_POINT3 *offset)
{
	int local_8;
	if (playertwp[pno] == 0)
	{
		return;
	}
	local_8 = (int)playertwp[pno]->ewp;
	*(unsigned char *)((char *)local_8 + 4) = 3;
	*(int *)((char *)local_8 + 0x20) = (int)ttp;
	if (offset != 0)
	{
		*(float *)((char *)local_8 + 0x14) = offset->x;
		*(float *)((char *)local_8 + 0x18) = offset->y;
		*(float *)((char *)local_8 + 0x1c) = offset->z;
	}
}

// FUNCTION: SADX 0x004f0a20
void SetLookingPointP(unsigned char pno, struct NJS_POINT3 *point)
{
	if (playertwp[pno] == 0)
		return;
	int local_8 = (int)playertwp[pno]->ewp;
	*(unsigned char *)((char *)local_8 + 4) = 2;
	if (point == 0)
		return;
	*(float *)((char *)local_8 + 0x14) = point->x;
	*(float *)((char *)local_8 + 0x18) = point->y;
	*(float *)((char *)local_8 + 0x1c) = point->z;
}

// FUNCTION: SADX 0x004f0a80
void SetLookingAngleP(unsigned char pno, long *ang)
{
	long *local_8;
	if (playertwp[pno] == 0)
		return;
	local_8 = (long *)playertwp[pno]->ewp;
	*(char *)(local_8 + 1) = 1;
	if (ang == 0)
		return;
	local_8[2] = ang[0];
	local_8[3] = ang[1];
	local_8[4] = ang[2];
}

// FUNCTION: SADX 0x004f0ae0
void CancelLookingAtP(unsigned char pno)
{
	if (playertwp[pno] == 0)
	{
		return;
	}
	int local_8;
	local_8 = (int)playertwp[pno]->ewp;
	*(unsigned char *)(local_8 + 4) = 0;
}

// FUNCTION: SADX 0x004f0b10
void KeepPlayersEyesOnTheTaskP(unsigned char pno, struct task *ttp, unsigned long count)
{
	struct NJS_POINT3 local_18m;
	struct task *local_8g;

	if (playertwp[pno] == 0)
	{
		return;
	}
	if (ttp == 0)
	{
		return;
	}
	local_8g = CreateElementalTask(8, 5, PlayerLookingAt);
	if (local_8g != 0)
	{
		local_18m.z = 0.0f;
		local_18m.y = local_18m.z;
		local_18m.x = local_18m.y;
		local_8g->dest = PlayerLookingAtDestructor;
		local_8g->awp->work.ub[0] = pno;
		local_8g->awp->work.ul[2] = count;
		SetLookingTaskP(pno, ttp, &local_18m);
	}
}

// FUNCTION: SADX 0x004f0bb0
void PlayerLookingAtDestructor(struct task *tp)
{
	CancelLookingAtP(*(unsigned char *)tp->awp);
}

// STUB: SADX 0x004f0bd0
void PlayerLookingAt(struct task *tp)
{
}

// FUNCTION: SADX 0x004f0c20
void KeepPlayersEyesOnThePointP(unsigned char pno, struct NJS_POINT3 *point, unsigned long count)
{
	struct task *local_8g;

	if (playertwp[pno] == 0)
	{
		return;
	}
	if (point == 0)
	{
		return;
	}
	local_8g = CreateElementalTask(8, 5, PlayerLookingAt);
	if (local_8g != 0)
	{
		local_8g->dest = PlayerLookingAtDestructor;
		local_8g->awp->work.ub[0] = pno;
		local_8g->awp->work.ul[2] = count;
		SetLookingPointP(pno, point);
	}
}

// FUNCTION: SADX 0x004f0c90
void HoldOnPillarP(unsigned char pno, struct task *ttp)
{
	short *local_8;

	local_8 = (short *)playertwp[pno];
	if ((local_8[2] & 0x800) == 0)
	{
		local_8[2] |= 0x1000;
		((char *)local_8)[1] = 0x20;
		playerpwp[pno]->htp = (struct task *)ttp;
	}
}

// FUNCTION: SADX 0x004f0ce0
void HoldOnIcicleP(unsigned char pno, struct task *ttp)
{
	char *local_8 = (char *)playertwp[pno];
	if ((*(short *)(local_8 + 4) & 0x800) == 0)
	{
		SetFreeCameraMode(0);
		*(short *)(local_8 + 4) |= 0x1000;
		*(char *)(local_8 + 1) = 0x1e;
		playerpwp[pno]->htp = (struct task *)ttp;
	}
}

// FUNCTION: SADX 0x004f0d40
void CrashPlayerP(unsigned char pno, float x, float y, float z)
{
	short *local_8;

	local_8 = (short *)playertwp[pno];
	*(short *)((char *)local_8 + 4) |= 0x1000;
	*(unsigned char *)((char *)local_8 + 1) = 0x23;
	SetRotationByVectorP(pno, -x, 0.0f, -z);
	SetVelocityP(pno, x, y, z);
}

// FUNCTION: SADX 0x004f0dc0
void SetInputP(unsigned char pno, signed char mode)
{
	short *local_8;
	local_8 = (short *)playertwp[pno];
	if (local_8 != 0)
	{
		*(short *)((char *)local_8 + 4) = *(short *)((char *)local_8 + 4) | 0x1000;
		*(char *)((char *)local_8 + 1) = (char)mode;
	}
}

// STUB: SADX 0x004f0e00
void SetVelocityP(unsigned char pno, float x, float y, float z)
{
}

// FUNCTION: SADX 0x004f0f00
void SetSpringVelocityP(unsigned char pno, float x, float y, float z)
{
	short *local_8;

	local_8 = (short *)playertwp[pno];
	local_8[2] |= 0x1000;
	((char *)local_8)[1] = 3;
	SetVelocityP(pno, x, y, z);
}

// FUNCTION: SADX 0x004f0f60
void SetTrampolineVelocityP(unsigned char pno, unsigned char time, float x, float y, float z)
{
	int local_8;

	local_8 = (int)playertwp[pno];
	*(short *)((char *)local_8 + 4) |= 0x1000;
	if (time == 3)
	{
		*(char *)((char *)local_8 + 1) = 8;
	}
	else if (time == 2)
	{
		*(char *)((char *)local_8 + 1) = 7;
	}
	else
	{
		*(char *)((char *)local_8 + 1) = 6;
	}
	SetVelocityP(pno, x, y, z);
}

// FUNCTION: SADX 0x004f0fe0
void SetVelocityYAndRotationAndNoconTimeP(unsigned char pno, float y, long *ang, long tm)
{
	struct NJS_POINT3 v;
	struct taskwk *local_20;
	struct motionwk2 *local_18;
	struct playerwk *local_1c;
	local_20 = playertwp[pno];
	local_18 = playermwp[pno];
	local_1c = playerpwp[pno];
	local_1c->nocontimer = tm;
	local_20->flag = local_20->flag | 0x1000;
	local_20->smode = 4;
	v.x = 0.0f;
	v.y = y;
	v.z = 0.0f;
	local_1c->spd = v;
	local_20->ang.x = ang[0];
	local_20->ang.y = 0x4000 - ang[1];
	local_18->ang_aim.y = local_20->ang.y;
	local_20->ang.z = ang[2];
	PConvertVector_P2G(local_20, &v);
	local_18->spd = v;
}

// STUB: SADX 0x004f10d0
void SetParabolicMotionP(unsigned char pno, float spd, struct NJS_POINT3 *v)
{
}

// FUNCTION: SADX 0x004f11f0
void SetVelocityAndRotationAndNoconTimeP(unsigned char pno, struct NJS_POINT3 *v, long *ang, long tm)
{
	struct NJS_POINT3 w;
	struct taskwk *local_20;
	struct motionwk2 *local_18;
	struct playerwk *local_1c;
	local_20 = playertwp[pno];
	local_18 = playermwp[pno];
	local_1c = playerpwp[pno];
	local_1c->nocontimer = (short)tm;
	local_1c->spd = *v;
	local_20->ang.x = ang[0];
	local_20->ang.y = 0x4000 - ang[1];
	local_18->ang_aim.y = local_20->ang.y;
	local_20->ang.z = ang[2];
	w = *v;
	PConvertVector_P2G(local_20, &w);
	local_18->spd = w;
}

// FUNCTION: SADX 0x004f12d0
void SetVelocityAndRotationAndNoconTimeWithSpinDashP(unsigned char pno, struct NJS_POINT3 *v, long *ang, long tm)
{
	struct NJS_POINT3 w;
	struct taskwk *local_20;
	struct playerwk *local_1c;
	struct motionwk2 *local_18;
	local_20 = playertwp[pno];
	local_18 = playermwp[pno];
	local_1c = playerpwp[pno];
	local_1c->nocontimer = (short)tm;
	local_20->flag = local_20->flag | 0x1000;
	local_20->smode = 0x19;
	local_1c->spd = *v;
	local_20->ang.x = *ang;
	local_20->ang.y = 0x4000 - ang[1];
	local_18->ang_aim.y = local_20->ang.y;
	local_20->ang.z = ang[2];
	w = *v;
	PConvertVector_P2G(local_20, &w);
	local_18->spd = w;
}

// FUNCTION: SADX 0x004f13d0
void SetRotationP(unsigned char pno, long angx, long angy, long angz)
{
	struct taskwk *local_cg;
	struct motionwk2 *local_8g;

	local_cg = playertwp[pno];
	local_8g = playermwp[pno];
	local_cg->ang.x = angx;
	local_cg->ang.y = 0x4000 - angy;
	local_8g->ang_aim.y = local_cg->ang.y;
	local_cg->ang.z = angz;
}

// STUB: SADX 0x004f1430
void SetRotationByVectorP(unsigned char pno, float x, float y, float z)
{
}

// FUNCTION: SADX 0x004f15e0
void SetAscendPowerP(unsigned char pno, float x, float y, float z)
{
	short *local_8;

	local_8 = (short *)playertwp[pno];
	*(short *)(local_8 + 2) |= 0x1000;
	*(unsigned char *)((char *)local_8 + 1) = 0xb;
	SetAccelerationP(pno, x, y, z);
}

// FUNCTION: SADX 0x004f1640
void SetPowerP(unsigned char pno, float x, float y, float z)
{
	struct playerwk *local_8;

	local_8 = playerpwp[pno];
	x = x / local_8->p.weight;
	y = y / local_8->p.weight;
	z = z / local_8->p.weight;
	SetAccelerationP(pno, x, y, z);
}

// FUNCTION: SADX 0x004f16b0
void SetAccelerationP(unsigned char pno, float x, float y, float z)
{
	struct motionwk2 *local_8 = playermwp[pno];
	local_8->acc.x = x;
	local_8->acc.y = y;
	local_8->acc.z = z;
}

// STUB: SADX 0x004f16f0
void SetPositionP(unsigned char pno, float x, float y, float z)
{
}

// FUNCTION: SADX 0x004f17a0
void ChangeModePlaceWithTrampolineP(unsigned char pno, unsigned char time)
{
	short *local_8 = (short *)playertwp[pno];
	*(short *)(local_8 + 2) = *(short *)(local_8 + 2) | 0x1000;
	if (time == 3)
	{
		*(char *)((char *)local_8 + 1) = 0xa;
	}
	else if (time == 2)
	{
		*(char *)((char *)local_8 + 1) = 9;
	}
	else
	{
		*(char *)((char *)local_8 + 1) = 0xc;
	}
}

// FUNCTION: SADX 0x004f1800
void GetOutOfCartP(unsigned char pno, float x, float y, float z)
{
	char *local_8;

	local_8 = (char *)playertwp[pno];
	*(short *)(local_8 + 4) |= 0x1000;
	*(char *)(local_8 + 1) = 0x1c;
	SetVelocityP(pno, x, y, z);
}

// STUB: SADX 0x004f1860
long CheckCollisionP(struct NJS_POINT3 *vp, float d)
{
	return (long)0;
}

// STUB: SADX 0x004f1980
long CheckCollisionCylinderP(struct NJS_POINT3 *vp, float r, float h)
{
	return (long)0;
}

// FUNCTION: SADX 0x004f1a60
long GetPlayerCharacterName(unsigned char pno)
{
	short *local_8;
	local_8 = (short *)playertwp[pno];
	if (local_8 == 0)
	{
		return GetPlayerNumber();
	}
	return *(unsigned char *)((char *)local_8 + 9);
}

// STUB: SADX 0x004f1a90
long GetPlayerRunningSpeed(unsigned char pno, float *v)
{
	return (long)0;
}

// STUB: SADX 0x004f1af0
long GetPlayerPosition(unsigned char pno, unsigned char frame, struct NJS_POINT3 *pos, long *ang)
{
	return (long)0;
}

// STUB: SADX 0x004f1bb0
long SetPlayerPosition(unsigned char pno, unsigned char frame, struct NJS_POINT3 *pos, long *ang)
{
	return (long)0;
}

// FUNCTION: SADX 0x004f1c70
struct task *GetPlayerTaskPointer(unsigned char pno)
{
	return playertp[pno];
}

// FUNCTION: SADX 0x004f1c80
int FUN_004f1c80(struct task *param_1)
{
	int local_cg;
	int local_8g;
	local_cg = -1;
	if (param_1 == 0)
	{
		return local_cg;
	}
	for (local_8g = 0; local_8g < 8; local_8g++)
	{
		if (playertp[local_8g] == param_1)
		{
			local_cg = param_1->twp->counter.b[1];
			break;
		}
	}
	return local_cg;
}

// FUNCTION: SADX 0x004f1ce0
struct playerwk *GetPlayerWorkPointer(unsigned char pno)
{
	return playerpwp[pno];
}

// FUNCTION: SADX 0x004f1cf0
long CountCharacters()
{
	int local_cg = 0;
	int local_8g = 0;
	for (; local_8g < 8; local_8g++)
	{
		if (playertp[local_8g])
		{
			local_cg++;
		}
	}
	return local_cg;
}

// STUB: SADX 0x004f1d40
long GetTheNearestPlayerNumber(struct NJS_POINT3 *pos)
{
	return (long)0;
}

// FUNCTION: SADX 0x004f1df0
long GetRivalPlayerNumber(unsigned char pno)
{
	int local_8g;
	int local_cg;

	if (playertwp[pno]->id == 3)
	{
		local_8g = 1;
	}
	else
	{
		local_8g = 3;
	}
	for (local_cg = 0; local_cg < 8; local_cg++)
	{
		if (playertwp[local_cg] != 0 && playertwp[local_cg]->id == local_8g)
		{
			return local_cg;
		}
	}
	return -1;
}

// FUNCTION: SADX 0x004f1e60
long CheckPlayerRideOnMobileLandObjectP(unsigned char pno, struct task *ttp)
{
	struct taskwk *local_cg;
	struct playerwk *local_8g;

	local_cg = playertwp[pno];
	local_8g = playerpwp[pno];
	if (local_8g == 0 || local_cg == 0)
	{
		return 0;
	}
	if ((local_cg->flag & 1) != 0 && local_8g->ttp == ttp)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004f1ec0
void PlayerDisable(unsigned char pno)
{
	struct task *local_8;
	local_8 = playertp[pno];
	if (local_8 == 0)
	{
		return;
	}
	pExecSave[pno] = local_8->exec;
	pDispSave[pno] = local_8->disp;
	local_8->exec = 0;
	local_8->disp = 0;
}

// FUNCTION: SADX 0x004f1f20
void PlayerEnable(unsigned char pno)
{
	struct task *local_8;
	local_8 = playertp[pno];
	if (local_8 == 0)
	{
		return;
	}
	local_8->exec = (void (*)(struct task *))pExecSave[pno];
	local_8->disp = (void (*)(struct task *))pDispSave[pno];
}

// FUNCTION: SADX 0x004f1f60
void GetSpeedUpP(unsigned char pno)
{
	struct task *local_8;

	if (pno >= 1 && (pno > 7 || playertwp[pno] == 0))
	{
		pno = 0;
	}
	local_8 = CreateElementalTask(8, 2, PlayerSpeedUp);
	if (local_8 != 0)
	{
		*(unsigned char *)(local_8->awp) = pno;
	}
}

// FUNCTION: SADX 0x004f1fc0
void PlayerSpeedUp(struct task *tp)
{
	struct playerwk *local_8;
	local_8 = playerpwp[tp->awp->work.ub[0]];
	if (local_8 == 0)
	{
		FreeTask(tp);
	}
	else
	{
		tp->awp->work.f[1] = local_8->p.run_accel;
		tp->awp->work.f[2] = local_8->p.max_x_spd;
		tp->awp->work.f[3] = local_8->p.lim_frict;
		local_8->p.run_accel = local_8->p.run_accel * 2.0f;
		local_8->p.max_x_spd = local_8->p.max_x_spd * 2.0f;
		local_8->p.lim_frict = local_8->p.lim_frict * 2.0f;
		if (((ssStageNumber << 8) | ssActNumber) != 0x401)
		{
			Jingle_Play(0x55);
		}
		tp->exec = PlayerSpeedUpMan;
		tp->dest = PlayerSpeedUpDest;
	}
}

// FUNCTION: SADX 0x004f20a0
void PlayerSpeedUpMan(struct task *tp)
{
	struct playerwk *local_8;

	local_8 = playerpwp[tp->awp->work.ub[0]];
	if (local_8 == 0 || tp->awp->work.uw[1]++ >= 0x258)
	{
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x004f2100
void PlayerSpeedUpDest(struct task *tp)
{
	struct playerwk *local_8;

	local_8 = playerpwp[tp->awp->work.ub[0]];
	if (local_8 != 0)
	{
		local_8->p.run_accel = tp->awp->work.f[1];
		local_8->p.max_x_spd = tp->awp->work.f[2];
		local_8->p.lim_frict = tp->awp->work.f[3];
	}
}

// FUNCTION: SADX 0x004f2160
void GetThunderBarrierP(unsigned char pno)
{
	struct task *local_cg;
	struct playerwk *local_8g;

	if (pno >= 1 && pno > 7 && playertwp[pno] == 0)
	{
		pno = 0;
	}
	local_8g = playerpwp[pno];
	if (local_8g == 0)
	{
		return;
	}
	if ((local_8g->item & 2) != 0)
	{
		return;
	}
	local_cg = CreateElementalTask(2, 2, EffectThunderBarrier);
	if (local_cg != 0)
	{
		local_cg->twp->counter.b[0] = pno;
		local_8g->item = local_8g->item & 0xfffffffc;
		local_8g->item = local_8g->item | 2;
	}
}

// FUNCTION: SADX 0x004f2200
void GetBarrierP(unsigned char pno)
{
	struct task *local_cg;
	struct playerwk *local_8g;

	if (pno >= 1 && pno > 7 && playertwp[pno] == 0)
	{
		pno = 0;
	}
	local_8g = playerpwp[pno];
	if (local_8g == 0)
	{
		return;
	}
	if ((local_8g->item & 1) != 0)
	{
		return;
	}
	local_cg = CreateElementalTask(2, 2, EffectBarrier);
	if (local_cg != 0)
	{
		local_cg->twp->counter.b[0] = pno;
		local_8g->item = local_8g->item & 0xfffffffc;
		local_8g->item = local_8g->item | 1;
	}
}

// FUNCTION: SADX 0x004f22a0
void GetInvincibleBodyP(unsigned char pno)
{
	struct task *local_cg;
	struct playerwk *local_8g;

	if (pno >= 1 && pno > 7 && playertwp[pno] == 0)
	{
		pno = 0;
	}
	local_8g = playerpwp[pno];
	if (local_8g == 0)
	{
		return;
	}
	if ((local_8g->item & 0x8000) != 0)
	{
		return;
	}
	local_cg = CreateElementalTask(2, 2, EffectMuteki);
	if (local_cg != 0)
	{
		local_cg->twp->counter.b[0] = pno;
		local_8g->item = local_8g->item | 0x8000;
		Jingle_Play(0x37);
	}
}

// FUNCTION: SADX 0x004f2340
void GetInvincibleBodyForAMomentP(unsigned char pno)
{
	struct task *local_8;

	if (pno >= 1 && pno > 7 && playertwp[pno] == 0)
	{
		pno = 0;
	}
	local_8 = CreateElementalTask(2, 0, MomentMuteki);
	if (local_8 != 0)
	{
		local_8->twp->counter.b[0] = pno;
	}
}

// STUB: SADX 0x004f23a0
static void MomentMuteki(struct task *tp)
{
}

// FUNCTION: SADX 0x004f2440
void SetHoldingItemIDP(unsigned char pno, long itemID)
{
	short *local_8;

	local_8 = (short *)playertwp[pno];
	PlayerHoldingItemID[*(unsigned char *)((char *)local_8 + 9)] = (char)itemID;
}

// STUB: SADX 0x004f2470
long GetHoldingItemIDP(unsigned char pno)
{
	return (long)0;
}

// FUNCTION: SADX 0x004f2530
void HoldTaskP(unsigned char pno, struct task *htp)
{
	struct taskwk *local_8;

	local_8 = playertwp[pno];
	local_8->flag = local_8->flag | 0x1000;
	local_8->smode = 0x25;
	local_8->value.ptr = htp;
}

// STUB: SADX 0x004f2570
void StopHoldingTaskP(unsigned char pno)
{
}

// FUNCTION: SADX 0x004f2610
void FUN_004f2610(void *param_1)
{
	*(void **)((char *)param_1 + 0x78) = CAlloc(0xf, 0x20);
	*(short *)((char *)param_1 + 0x12) = 0;
	return;
}

// FUNCTION: SADX 0x004f2630
void FUN_004f2630(void *param_1)
{
	if (*(void **)((char *)param_1 + 0x78) != 0)
	{
		Free(*(void **)((char *)param_1 + 0x78));
		*(void **)((char *)param_1 + 0x78) = 0;
	}
}

// FUNCTION: SADX 0x004f2660
void FUN_004f2660(int param_1)
{
	*(short *)((char *)param_1 + 0x12) = 0;
}

// STUB: SADX 0x004f2670
void EntryIslandForP(float x, float y, float z, float r)
{
}

// STUB: SADX 0x004f2dc0
void PPutHeldObject(struct taskwk *twp, struct taskwk *htwp, struct playerwk *pwp)
{
}

// STUB: SADX 0x004f2f70
void PPlayADXAsWaiting(struct taskwk *twp)
{
}

// FUNCTION: SADX 0x004f31c0
void PDisableDamage(unsigned char u8Pno)
{
	struct taskwk *local_cg = playertwp[u8Pno];
	struct playerwk *local_8g = playerpwp[u8Pno];
	if (local_cg == 0 || local_8g == 0)
	{
		return;
	}
	local_cg->flag = local_cg->flag & (short)0xfffffffb;
	local_cg->wtimer = 1;
	local_8g->spd.y = 0.0f;
	local_8g->spd.x = 0.0f;
	pdVibMxStop(0);
}

// STUB: SADX 0x004f3230
long NP_PCheckWhistle(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct NP_PCHECKDATA pdatatbl)
{
	return (long)0;
}

// STUB: SADX 0x004f3350
long NP_PCheckNade(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	return (long)0;
}

// FUNCTION: SADX 0x004f3440
void SetMovableYButtonP(unsigned char pno, long movable)
{
	gMovableY[pno] = movable;
}

// FUNCTION: SADX 0x004f3460
long GetMovableYButtonP(unsigned char pno)
{
	return gMovableY[pno];
}
