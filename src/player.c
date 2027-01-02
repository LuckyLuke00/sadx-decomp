#include "decls.h"
#include <math.h>
#include <stdlib.h>
#include "___now/___draw.h"

// GLOBAL: SADX 0x025da36c
static struct particle_info pi_psnow;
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
extern signed char DAT_05ba32d8[];
extern NJS_MATRIX DAT_05baf3d0;
extern NJS_MATRIX DAT_05baf410;
extern NJS_MATRIX DAT_05baf450;
extern NJS_MATRIX DAT_05baf490;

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

// FUNCTION: SADX 0x004daa00
void PInitialize(long num, struct task *tp)
{
	struct task *local_14;
	struct taskwk *local_10;
	struct playerwk *local_ci;
	struct motionwk *local_8g;

	local_10 = tp->twp;
	local_8g = tp->mwp;
	local_ci = (struct playerwk *)CAlloc(1, 0x200);
	local_ci->p = playerwk_default[local_10->counter.b[1]];
	local_8g->work.l = (long)local_ci;
	SetEventWork(local_10);
	local_ci->cstsp = (struct csts *)CAlloc(1, 0x84);
	playertp[num] = tp;
	playertwp[num] = local_10;
	playermwp[num] = (struct motionwk2 *)local_8g;
	playerpwp[num] = local_ci;
	local_ci->mj.mtnmode = 0;
	local_ci->mj.jvmode = 0;
	local_ci->mj.spdp = &local_ci->spd.x;
	local_ci->mj.workp = (float *)local_ci;
	local_ci->shadow.scl = local_ci->p.rad * 0.2f;
	switch (local_10->counter.b[1])
	{
	case 0:
		if (SeqCheckFlag(0x8d) != 0)
		{
			local_ci->equipment |= 2;
		}
		if (SeqCheckFlag(0x8e) != 0)
		{
			local_ci->equipment |= 1;
		}
		if (SeqCheckFlag(0x9f) != 0)
		{
			local_ci->equipment |= 4;
		}
	case 2:
		if (SeqCheckFlag(0xcd) != 0)
		{
			local_ci->equipment |= 8;
		}
		if (SeqCheckFlag(0xdb) != 0)
		{
			local_ci->equipment |= 0x10;
		}
		break;
	case 3:
		if (SeqCheckFlag(0x119) != 0)
		{
			local_ci->equipment |= 0x40;
		}
		if (SeqCheckFlag(0x11a) != 0)
		{
			local_ci->equipment |= 0x20;
		}
		break;
	case 5:
		if (SeqCheckFlag(0x152) != 0)
		{
			local_ci->equipment |= 0x100;
		}
		if (SeqCheckFlag(0x15e) != 0)
		{
			local_ci->equipment |= 0x80;
		}
		break;
	case 6:
		if (SeqCheckFlag(0x189) != 0)
		{
			local_ci->equipment |= 0x400;
		}
		if (SeqCheckFlag(0x18a) != 0)
		{
			local_ci->equipment |= 0x200;
		}
	case 7:
		if (SeqCheckFlag(0x1d0) != 0)
		{
			local_ci->equipment |= 0x1000;
		}
		if (SeqCheckFlag(0x1d1) != 0)
		{
			local_ci->equipment |= 0x800;
		}
	}
	PClearSpeed(0, local_ci);
	local_8g->weight = 1.0f;
	if (local_10->id == 0)
	{
		local_10->id = 1;
	}
	FUN_004f2610(local_ci);
	local_10->scl.z = 1.0f;
	local_10->scl.y = 1.0f;
	local_10->scl.x = 1.0f;
	local_14 = CreateElementalTask(2, 2, ObjectMizuiki);
	local_14->twp->scl.z = num;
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

// FUNCTION: SADX 0x004daeb0
void PSetupInput(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct task *local_18;
	struct NJS_POINT3 v;

	twp->flag &= ~0x1038;
	mwp->acc.z = 0.0f;
	mwp->acc.y = 0.0f;
	mwp->acc.x = 0.0f;
	pwp->acc.z = 0.0f;
	pwp->acc.y = 0.0f;
	pwp->acc.x = 0.0f;
	pwp->eff.z = 0.0f;
	pwp->eff.y = 0.0f;
	pwp->eff.x = 0.0f;
	mwp->accel = 0.0f;
	if (pwp->nocontimer > 0)
	{
		pwp->nocontimer--;
	}
	else
	{
		pwp->nocontimer = 0;
	}
	FUN_004db050(twp->counter.b[0]);
	FUN_004f2660((int)pwp);
	if ((pwp->shadow._Attr_top & 0x400002) != 0)
	{
		v.z = 0.0f;
		v.x = v.z;
		v.y = pwp->p.eyes_height;
		PConvertVector_P2G(twp, &v);
		njAddVector(&v, &twp->pos);
		if (pwp->shadow.y_top >= v.y)
		{
			pwp->breathtimer++;
			if (pwp->breathtimer == 0x438)
			{
				local_18 = CreateElementalTask(8, 0, BreathCounterP);
				if (local_18 != 0)
				{
					local_18->awp->work.ub[0] = twp->counter.b[0];
				}
			}
		}
		else
		{
			pwp->breathtimer = 0;
		}
	}
	else
	{
		pwp->breathtimer = 0;
	}
	wall_check = 0;
}

// FUNCTION: SADX 0x004db050
void FUN_004db050(unsigned char param_1)
{
	struct taskwk *local_ch;
	unsigned char local_5;

	local_ch = playertwp[param_1];
	local_5 = ++DAT_05ba32d8[param_1];
	pos_history[local_5][param_1] = local_ch->pos;
	ang_history[local_5][param_1][0] = local_ch->ang.x;
	ang_history[local_5][param_1][1] = local_ch->ang.y;
	ang_history[local_5][param_1][2] = local_ch->ang.z;
}

// FUNCTION: SADX 0x004db110
long PCheckHoldObject(struct taskwk *twp)
{
	struct taskwk *local_28i;
	unsigned char local_21w;
	short local_20;
	struct colliwk *local_1c;
	struct task *local_18;
	unsigned char local_11;
	struct taskwk *local_10l;
	struct motionwk *local_ci;
	int local_8g;

	local_8g = 0;
	if ((twp->flag & 0x800) != 0)
	{
		local_18 = playerpwp[twp->counter.b[0]]->htp;
		if (local_18 == 0)
		{
			return local_8g;
		}
		if (local_18->exec == (void (*)( task *))DestroyTask || local_18->exec == 0)
		{
			return local_8g;
		}
		local_ci = local_18->mwp;
		if (local_ci == 0)
		{
			return local_8g;
		}
		local_10l = local_18->twp;
		if (local_10l == 0)
		{
			return local_8g;
		}
		if (local_10l->cwp == 0)
		{
			return local_8g;
		}
		local_11 = local_10l->id;
		switch (twp->counter.b[1])
		{
		case 0:
		case 2:
		case 3:
		case 5:
		case 6:
			if (local_11 == 4)
			{
				local_8g |= 0x200;
			}
			else if (local_11 == 5)
			{
				local_8g |= 0x400;
			}
			else if (local_11 == 6)
			{
				local_8g = 0;
			}
			else if (local_11 == 7)
			{
				local_8g |= 0x800;
			}
			break;
		case 7:
			if (local_11 == 4)
			{
				local_8g |= 0x200;
				break;
			}
			if (local_11 == 5)
			{
				local_8g |= 0x600;
				break;
			}
			if (local_11 == 6)
			{
				local_8g |= 0x600;
				break;
			}
			if (local_11 == 7)
			{
				local_8g |= 0x800;
			}
		}
	}
	else if ((twp->cwp->flag & 1) != 0 && (twp->flag & 4) == 0 && (twp->cwp->flag & 4) != 0 && (local_1c = twp->cwp->hit_cwp) != 0 && (local_1c->mytask->twp->flag & 0x40) != 0)
	{
		local_28i = local_1c->mytask->twp;
		local_21w = local_28i->id;
		local_20 = local_28i->flag;
		if ((local_20 & 0x1000) != 0)
		{
			return local_8g;
		}
		switch (twp->counter.b[1])
		{
		case 0:
		case 2:
		case 3:
		case 5:
		case 6:
			if (local_21w == 4)
			{
				local_8g |= 0x200;
			}
			else if (local_21w == 5)
			{
				local_8g |= 0x400;
			}
			else if (local_21w == 6)
			{
				local_8g = 0;
			}
			else if (local_21w == 7)
			{
				local_8g |= 0x800;
			}
			break;
		case 7:
			if (local_21w == 4)
			{
				local_8g |= 0x200;
				break;
			}
			if (local_21w == 5)
			{
				local_8g |= 0x600;
				break;
			}
			if (local_21w == 6)
			{
				local_8g |= 0x600;
				break;
			}
			if (local_21w == 7)
			{
				local_8g |= 0x800;
			}
		}
	}
	return local_8g;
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

// FUNCTION: SADX 0x004db480
void PShakeObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_20;
	struct mtnjvwk *local_1c;
	float local_18;
	struct NJS_POINT3 v;

	if (PCheckHoldSwingableObject(twp, mwp, pwp) == 0)
	{
		return;
	}
	if (CCL_GetHitFaceNormal(twp, &v) == 0)
	{
		return;
	}
	v.y = 0.0f;
	if (njScalor(&v) != 0.0f)
	{
		___njUnitVector(&v);
	}
	local_1c = &pwp->mj;
	local_18 = local_1c->plactptr[local_1c->action].actptr->motion->nbFrame;
	if (local_18 * 0.5f >= local_1c->nframe)
	{
		local_20 = local_1c->nframe / (local_18 * 0.5f);
	}
	else
	{
		local_20 = (local_18 - local_1c->nframe) / (local_18 * 0.5f);
	}
	v.x = -v.x * local_20;
	v.y = -v.y * local_20;
	v.z = -v.z * local_20;
	twp->cwp->hit_cwp->mytask->mwp->acc = v;
}

// FUNCTION: SADX 0x004db5c0
long PAdjustHoldingPosition(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_34l;
	float *local_30j;
	struct NJS_POINT3 local_2cg;
	struct taskwk *local_20;
	struct colliwk *local_1c;
	long local_18;
	struct NJS_POINT3 local_14;

	if (CCL_GetHitFaceNormal(twp, &local_14) == 0)
	{
		return 0;
	}
	local_18 = (long)(atan2((double)-local_14.z, (double)-local_14.x) * 65536.0 / 6.283184);
	mwp->ang_aim.y = AdjustAngle(mwp->ang_aim.y, local_18, 0x800);
	twp->ang.y = AdjustAngle(twp->ang.y, mwp->ang_aim.y, 0xc00);
	local_1c = twp->cwp->hit_cwp;
	if (local_1c != 0)
	{
		local_20 = local_1c->mytask->twp;
		local_2cg = local_20->pos;
		local_30j = &twp->cwp->info->center.x;
		local_2cg.x -= *local_30j;
		local_2cg.y = 0.0f;
		local_2cg.z -= local_30j[2];
		switch (local_20->id)
		{
		case 4:
			local_34l = 2.22f;
			break;
		case 5:
			local_34l = 7.5f;
			break;
		case 6:
			local_34l = 27.5f;
			break;
		default:
			return 0;
		}
		local_34l += twp->cwp->info->a;
		if (njScalor(&local_2cg) >= local_34l)
		{
			twp->pos.x -= local_14.x;
			twp->pos.y -= local_14.y;
			twp->pos.z -= local_14.z;
			wall_check = 1;
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x004db790
long PCheckPower(struct taskwk *twp, long *angle, float *stroke)
{
	if ((twp->flag & 0x4000) != 0)
	{
		if (twp->ewp->move.mode != 0)
		{
			return 1;
		}
		return 0;
	}
	if ((twp->flag & 0x2000) != 0 && ((ssStageNumber == 2 && ssActNumber == 2) || (ssStageNumber == 4 && ssActNumber == 0)) && GetPlayerNumber() == 0)
	{
		if (angle != 0)
		{
			*angle = (int)(atan2(-127.0, 0.0) * 65536.0 / 6.283184) - camera_twp->ang.y;
		}
		if (stroke != 0)
		{
			*stroke = 1.0f;
		}
		return 1;
	}
	if (input_dataG[twp->counter.b[0]].stroke != 0.0f)
	{
		if ((twp->flag & 0x2000) != 0 || playerpwp[twp->counter.b[0]]->nocontimer == 0)
		{
			if (angle != 0)
			{
				*angle = input_dataG[twp->counter.b[0]].angle;
			}
			if (stroke != 0)
			{
				*stroke = input_dataG[twp->counter.b[0]].stroke;
			}
		}
		else
		{
			return 0;
		}
		return 1;
	}
	else if (twp->counter.b[1] == 0 && (twp->flag & 0x100) != 0 && ((ssStageNumber << 8 | ssActNumber) == 0x902 || (ssStageNumber << 8 | ssActNumber) == 0x903))
	{
		if (angle != 0)
		{
			*angle = twp->ang.y;
		}
		if (stroke != 0)
		{
			*stroke = 0.0f;
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x004db960
long PCheckBreak(struct taskwk *twp, struct motionwk2 *mwp)
{
	struct playerwk *local_10;
	long local_ci;
	long local_8g;

	if ((twp->flag & 0x4000) != 0)
	{
		if (twp->ewp->move.mode == 1)
		{
			local_10 = playerpwp[twp->counter.b[0]];
			PClearSpeed(0, local_10);
			twp->ewp->move.mode = 0;
			twp->flag &= ~0x4000;
			return 1;
		}
		return 0;
	}
	else if ((twp->flag & 0x2000) != 0)
	{
		return 0;
	}
	if (PCheckPower(twp, &local_ci, 0) == 0)
	{
		return 0;
	}
	local_8g = DiffAngle(twp->ang.y, local_ci);
	if (local_8g > 0x6000)
	{
		return 1;
	}
	else
	{
		return 0;
	}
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

// FUNCTION: SADX 0x004dbb00
long PCheckColliAngle(struct taskwk *twp, struct motionwk2 *mwp)
{
	long local_20;
	long local_1c;
	long local_18;
	struct NJS_POINT3 v;

	local_20 = twp->ang.y;
	CCL_GetHitFaceNormal(twp, &v);
	local_18 = (long)(atan2((double)-v.z, (double)-v.x) * 65536.0 / 6.283184);
	local_1c = DiffAngle(local_20, local_18);
	if (local_1c > 0x6000)
	{
		return 1;
	}
	if (local_1c > 0x3400)
	{
		return 2;
	}
	if (local_1c > 0x1c00)
	{
		return 3;
	}
	return 4;
}

// FUNCTION: SADX 0x004dbbc0
long PCheckPushAngle(struct taskwk *twp, struct motionwk2 *mwp)
{
	long local_20;
	long local_1c;
	long local_18;
	struct NJS_POINT3 v;

	if ((twp->flag & 0x4000) != 0)
	{
		return 0;
	}
	if (PCheckPower(twp, &local_20, 0) == 0)
	{
		return 0;
	}
	CCL_GetHitFaceNormal(twp, &v);
	local_18 = (long)(atan2((double)-v.z, (double)-v.x) * 65536.0 / 6.283184);
	local_1c = DiffAngle(local_20, local_18);
	if (local_1c > 0x6000)
	{
		return 1;
	}
	if (local_1c > 0x3400)
	{
		return 2;
	}
	if (local_1c > 0x1400)
	{
		return 3;
	}
	return 4;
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

// FUNCTION: SADX 0x004dbce0
void PLockingOnTargetEnemy(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct taskwk *local_30i;
	float local_2cg;
	struct CCL_INFO *local_28;
	void *local_24;
	int local_20;
	int local_1c;
	struct NJS_POINT3 local_18;
	struct colaround *local_8g;

	if (twp->counter.b[0] == 0)
	{
		local_8g = around_enemy_list_p0;
	}
	else
	{
		local_8g = around_enemy_list_p1;
	}
	if (local_8g->twp == 0)
	{
		PGetRotation(twp, mwp, pwp);
		return;
	}
	local_30i = local_8g->twp;
	local_2cg = local_8g->dist;
	for (local_1c = 0; local_8g->twp != 0; local_1c++)
	{
		if (local_8g->dist < local_2cg)
		{
			local_2cg = local_8g->dist;
			local_30i = local_8g->twp;
		}
		local_8g++;
	}
	local_28 = twp->cwp->info;
	local_24 = local_30i->cwp->info;
	local_18.x = local_30i->pos.x + *(float *)((char *)local_24 + 8) - local_28->center.x;
	local_18.y = local_30i->pos.y + *(float *)((char *)local_24 + 0xc) - local_28->center.y;
	local_18.z = local_30i->pos.z + *(float *)((char *)local_24 + 0x10) - local_28->center.z;
	local_20 = (int)(atan2((double)local_18.z, (double)local_18.x) * 65536.0 / 6.283184) & 0xffff;
	mwp->ang_aim.y = local_20;
	twp->ang.y = AdjustAngle(twp->ang.y, local_20, 0x1000);
}

// FUNCTION: SADX 0x004dbe50
void PGetAcceleration(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_4cg;
	long local_40;
	struct NJS_POINT3 local_3cl;
	long local_30g;
	float local_2c;
	long local_28g;
	struct NJS_POINT3 local_24g;
	struct NJS_POINT3 local_18;
	float local_8g;

	if ((twp->flag & 0x4000) != 0)
	{
		PGetAccelerationAuto(twp, mwp, pwp);
		return;
	}
	if ((pwp->attr & 0x20000) != 0)
	{
		PGetAccelerationTube(twp, mwp, pwp);
		return;
	}
	else if ((pwp->attr & 0x4000) != 0)
	{
		PGetAccelerationStair(twp, mwp, pwp);
		return;
	}
	local_18 = mwp->acc;
	local_24g.z = 0.0f;
	local_24g.y = local_24g.z;
	local_24g.x = local_24g.y;
	local_18.x = vG.x * pwp->p.weight + local_18.x;
	local_18.y = vG.y * pwp->p.weight + local_18.y;
	local_18.z = vG.z * pwp->p.weight + local_18.z;
	PConvertVector_G2P(twp, &local_18);
	local_28g = PCheckPower(twp, &local_30g, &local_8g);
	FUN_0067e0b0(&pwp->cstsp->tnorm, &mwp->spd, &local_3cl);
	if (pwp->dotp < 0.1f && fabs(local_3cl.y) > 0.6f && pwp->spd.x > 1.16f)
	{
		local_18.z = 0.0f;
		local_18.y = local_18.z;
		local_18.x = local_18.y;
		local_18.y -= pwp->p.weight * 1.0f;
	}
	else if (pwp->dotp < -0.4f && pwp->spd.x > 1.16f)
	{
		local_18.y -= pwp->p.weight * 5.0f;
	}
	else if (pwp->dotp < -0.3f && pwp->spd.x > 1.16f)
	{
		local_18.y -= pwp->p.weight * 0.8f;
	}
	else if (pwp->dotp < -0.1f && pwp->spd.x > 1.16f)
	{
		local_18.y -= pwp->p.weight * 0.4f;
	}
	else if (pwp->dotp < 0.5f && pwp->spd.x < pwp->p.run_speed && -pwp->p.run_speed < pwp->spd.x)
	{
		local_18.x *= 4.225f;
		local_18.z *= 4.225f;
	}
	else if (pwp->dotp < 0.7f && pwp->spd.x < pwp->p.run_speed && -pwp->p.run_speed < pwp->spd.x)
	{
		local_18.x *= 1.0f;
		local_18.z *= 2.0f;
	}
	else if (pwp->dotp < 0.87f && pwp->spd.x < pwp->p.jog_speed && -pwp->p.run_speed < pwp->spd.x)
	{
		local_18.x *= 1.0f;
		local_18.z *= 1.4f;
	}
	if (local_28g == 0 && pwp->spd.x > pwp->p.run_speed)
	{
		local_18.x = pwp->p.air_resist * pwp->spd.x + local_18.x;
	}
	else if (local_28g != 0 && pwp->spd.x > pwp->p.max_x_spd && pwp->dotp > 0.96f)
	{
		local_18.x = pwp->p.air_resist * 1.7f * (pwp->spd.x - pwp->p.max_x_spd) + local_18.x;
	}
	else if (pwp->spd.x > pwp->p.max_x_spd)
	{
		local_18.x = (pwp->spd.x - pwp->p.max_x_spd) * pwp->p.air_resist + local_18.x;
	}
	else if (pwp->spd.x < 0.0f)
	{
		local_18.x = pwp->p.air_resist * pwp->spd.x + local_18.x;
	}
	local_18.y = pwp->p.air_resist_y * pwp->spd.y + local_18.y;
	local_18.z = pwp->p.air_resist_z * pwp->spd.z + local_18.z;
	if (local_28g == 0)
	{
		if (pwp->dotp < 0.71f)
		{
			PRotatedByGravity(twp, mwp, pwp);
		}
		else if (pwp->spd.x > 0.0f)
		{
			local_24g.x = pwp->p.slow_down;
		}
		else if (pwp->spd.x < 0.0f)
		{
			local_24g.x = -pwp->p.slow_down;
		}
		mwp->force = 0.0f;
	}
	else
	{
		if ((twp->flag & 0x2000) != 0)
		{
			PGetRotationYAlongThePath(twp, mwp, pwp);
			local_30g = mwp->ang_aim.y;
			local_24g.y -= 0.8f;
		}
		else if (pwp->dotp < 0.94f && (pwp->attr & 0x800000) != 0)
		{
			PRotatedByGravityS(twp, mwp, pwp);
		}
		if (pwp->spd.x < pwp->p.max_x_spd)
		{
			if (pwp->spd.x < pwp->p.jog_speed)
			{
				if (local_8g > 0.5f)
				{
					local_8g *= pwp->p.run_accel;
				}
				else if (pwp->p.jog_speed * 0.4f > pwp->spd.x)
				{
					local_8g *= pwp->p.run_accel;
				}
				else
				{
					local_8g = 0.0f;
				}
			}
			else if (pwp->spd.x < pwp->p.run_speed)
			{
				if (local_8g > 0.7f)
				{
					local_8g *= pwp->p.run_accel;
				}
				else if ((pwp->p.run_speed + pwp->p.run_speed) * 0.5f > pwp->spd.x)
				{
					local_8g *= pwp->p.run_accel;
				}
				else
				{
					local_8g = 0.0f;
				}
			}
			else if (pwp->spd.x < pwp->p.rush_speed)
			{
				if (local_8g > 0.9f)
				{
					local_8g *= pwp->p.run_accel;
				}
				else
				{
					local_8g = pwp->p.run_accel * 0.3f * local_8g;
				}
			}
			else
			{
				local_8g *= pwp->p.run_accel;
			}
		}
		else if (pwp->spd.x >= pwp->p.max_x_spd && pwp->dotp < 0.0f)
		{
			local_8g *= pwp->p.run_accel;
		}
		else
		{
			local_8g = pwp->p.run_accel * 0.4f * local_8g;
		}
		local_40 = DiffAngle(twp->ang.y, local_30g);
		if (pwp->spd.x == 0.0f && local_40 > 0x1000)
		{
			mwp->ang_aim.y = local_30g;
			local_8g = 0.0f;
			PAdjustAngleYQ(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else if ((pwp->p.jog_speed + pwp->p.run_speed) * 0.5f <= pwp->spd.x && local_40 > 0x1000)
		{
			mwp->ang_aim.y = local_30g;
			local_8g = pwp->p.slow_down;
			PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else if (pwp->spd.x >= pwp->p.jog_speed && local_40 < 0x1000)
		{
			mwp->ang_aim.y = local_30g;
			PAdjustAngleYS(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else if (pwp->spd.x >= pwp->p.dash_speed && (pwp->attr & 0x800000) != 0)
		{
			mwp->ang_aim.y = local_30g;
			PAdjustAngleYS(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else if (pwp->spd.x >= pwp->p.jog_speed && pwp->spd.x <= pwp->p.rush_speed && local_40 > 0x2000)
		{
			mwp->ang_aim.y = local_30g;
			local_8g *= 0.8f;
			PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else
		{
			mwp->ang_aim.y = local_30g;
			PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
		}
		mwp->force = local_8g;
		local_24g.x = local_8g;
	}
	if (pwp->dotp < 0.71f && pwp->spd.x < pwp->p.jog_speed && -pwp->p.jog_speed < pwp->spd.x && local_28g == 0)
	{
		local_18.x *= 10.0f;
		local_18.z *= 10.0f;
	}
	else if (pwp->spd.x == 0.0f)
	{
		local_2c = local_18.y * pwp->p.lim_frict * mwp->frict;
		local_18.x += local_24g.x;
		if (local_28g == 0 && local_18.x < local_2c && -local_2c < local_18.x)
		{
			local_18.x = 0.0f;
		}
		if (local_28g == 0 && local_18.x < 0.051f && local_18.x > -0.051f)
		{
			local_18.x = 0.0f;
		}
	}
	else if (local_24g.x < 0.0f)
	{
		if ((pwp->attr & 4) != 0)
		{
			if (local_18.y < 0.0f)
			{
				local_2c = local_18.y * pwp->p.grd_frict * mwp->frict;
			}
			else
			{
				local_2c = 0.0f;
			}
			if (local_2c > 0.0f && -local_24g.x > local_2c)
			{
				local_4cg.z = local_24g.x + local_18.x;
				if (local_4cg.z < 0.0f && -local_2c > local_4cg.z)
				{
					mwp->accel = local_4cg.z - local_2c;
					local_4cg.z = -local_2c;
				}
				else if (local_4cg.z > 0.0f && local_4cg.z > local_2c)
				{
					mwp->accel = local_4cg.z - local_2c;
					local_4cg.z = local_2c;
				}
				local_18.x = local_4cg.z;
			}
			else if (local_28g == 0 && pwp->spd.x <= pwp->p.jog_speed && local_18.x < 0.051f && local_18.x > -0.051f)
			{
				local_18.x = 0.0f;
			}
			else
			{
				local_18.x += local_24g.x;
			}
		}
		else
		{
			if (pwp->spd.x > 0.0f)
			{
				local_2c = local_18.x + local_24g.x;
				if (local_2c * local_24g.x < 0.0f)
				{
					local_2c = 0.0f;
				}
			}
			else if (local_28g == 0 && pwp->spd.x <= pwp->p.jog_speed && local_18.x < 0.051f && local_18.x > -0.051f)
			{
				local_2c = 0.0f;
			}
			else
			{
				local_2c = local_18.y * pwp->p.lim_frict * mwp->frict;
				local_2c += local_24g.x;
				if (local_2c >= 0.0f)
				{
					local_2c = 0.0f;
				}
			}
			local_18.x = local_2c;
		}
	}
	else
	{
		local_2c = local_18.y * pwp->p.lim_frict * mwp->frict;
		if (pwp->spd.x < 0.0f && local_18.x < 0.051f && local_18.x > -0.051f)
		{
			local_18.x += local_24g.x;
			if (local_18.x * local_24g.x < 0.0f)
			{
				local_18.x = 0.0f;
			}
		}
		else if (local_2c > 0.0f && local_2c < local_24g.x)
		{
			local_4cg.y = local_24g.x + local_18.x;
			if (local_4cg.y > local_2c)
			{
				mwp->accel = local_4cg.y - local_2c;
				local_4cg.y = local_2c;
			}
			local_18.x = local_4cg.y;
		}
		else if (local_28g == 0 && pwp->spd.x <= pwp->p.jog_speed && local_18.x < 0.051f && local_18.x > -0.051f)
		{
			local_18.x = 0.0f;
		}
		else
		{
			local_18.x += local_24g.x;
		}
	}
	if (pwp->spd.z == 0.0f)
	{
		local_2c = local_18.y * pwp->p.lim_frict * mwp->frict;
		if (local_18.z < local_2c && -local_2c < local_18.z)
		{
			local_18.z = 0.0f;
		}
	}
	else
	{
		if (local_18.y < 0.0f)
		{
			local_2c = local_18.y * pwp->p.grd_frict_z * mwp->frict;
		}
		else
		{
			local_2c = 0.0f;
		}
		if ((pwp->attr & 4) != 0)
		{
			local_4cg.x = local_24g.z + local_18.z;
			if (local_4cg.x > 0.0f)
			{
				local_4cg.x -= local_2c;
				if (local_4cg.x < 0.0f)
				{
					local_4cg.x = 0.0f;
				}
			}
			else if (local_4cg.x < 0.0f)
			{
				local_4cg.x += local_2c;
				if (local_4cg.x > 0.0f)
				{
					local_4cg.x = 0.0f;
				}
			}
			local_18.z = local_4cg.x;
		}
		else
		{
			if (local_18.z > 0.0f)
			{
				local_24g.z -= local_2c;
			}
			else if (local_18.z < 0.0f)
			{
				local_24g.z += local_2c;
			}
			else
			{
				local_2c = 0.0f;
			}
			local_2c = local_18.z + local_24g.z;
			if (local_18.z != 0.0f && local_24g.z != 0.0f && local_2c * local_18.z < 0.0f)
			{
				local_2c = 0.0f;
			}
			local_18.z = local_2c;
		}
	}
	local_18.y += local_24g.y;
	pwp->acc = local_18;
}

// FUNCTION: SADX 0x004dcd30
void PGetAccelerationTube(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_68k;
	struct NJS_POINT3 local_5c;
	struct NJS_POINT3 local_50k;
	struct NJS_POINT3 local_44;
	struct Angle3 local_38l;
	float local_2ck;
	long angle;
	struct NJS_POINT3 local_24g;
	struct NJS_POINT3 local_18;
	float local_8g;

	local_18 = mwp->acc;
	local_24g.z = 0.0f;
	local_24g.y = local_24g.z;
	local_24g.x = local_24g.y;
	local_18.x -= pwp->floor_normal.x * pwp->p.weight;
	local_18.y -= pwp->floor_normal.y * pwp->p.weight;
	local_18.z -= pwp->floor_normal.z * pwp->p.weight;
	PConvertVector_G2P(twp, &local_18);
	angle = PCheckPower(twp, &local_38l.z, &local_8g);
	if (angle == 0 && pwp->spd.x > pwp->p.run_speed)
	{
		local_18.x = pwp->p.air_resist * pwp->spd.x + local_18.x;
	}
	else if (angle != 0 && pwp->spd.x > pwp->p.max_x_spd && pwp->dotp > 0.96f)
	{
		local_18.x = pwp->p.air_resist * 1.7f * (pwp->spd.x - pwp->p.max_x_spd) + local_18.x;
	}
	else if (pwp->spd.x > pwp->p.max_x_spd)
	{
		local_18.x = (pwp->spd.x - pwp->p.max_x_spd) * pwp->p.air_resist + local_18.x;
	}
	else if (pwp->spd.x < 0.0f)
	{
		local_18.x = pwp->p.air_resist * pwp->spd.x + local_18.x;
	}
	local_18.y = pwp->p.air_resist_y * pwp->spd.y + local_18.y;
	local_18.z = pwp->p.air_resist_z * pwp->spd.z + local_18.z;
	if (angle == 0)
	{
		if (pwp->dotp < 0.71f)
		{
			PRotatedByGravity(twp, mwp, pwp);
		}
		else if (pwp->spd.x > 0.0f)
		{
			local_24g.x = pwp->p.slow_down;
		}
		else if (pwp->spd.x < 0.0f)
		{
			local_24g.x = -pwp->p.slow_down;
		}
		mwp->force = 0.0f;
	}
	else
	{
		if ((twp->flag & 0x2000) != 0)
		{
			PGetRotationYAlongThePath(twp, mwp, pwp);
			local_38l.z = mwp->ang_aim.y;
			local_24g.y -= 0.8f;
		}
		if (pwp->spd.x < pwp->p.max_x_spd)
		{
			if (pwp->spd.x < pwp->p.jog_speed)
			{
				if (local_8g > 0.5f)
				{
					local_8g *= pwp->p.run_accel;
				}
				else if (pwp->p.jog_speed * 0.4f > pwp->spd.x)
				{
					local_8g *= pwp->p.run_accel;
				}
				else
				{
					local_8g = 0.0f;
				}
			}
			else if (pwp->spd.x < pwp->p.run_speed)
			{
				if (local_8g > 0.7f)
				{
					local_8g *= pwp->p.run_accel;
				}
				else if ((pwp->p.run_speed + pwp->p.run_speed) * 0.5f > pwp->spd.x)
				{
					local_8g *= pwp->p.run_accel;
				}
				else
				{
					local_8g = 0.0f;
				}
			}
			else if (pwp->spd.x < pwp->p.rush_speed)
			{
				if (local_8g > 0.9f)
				{
					local_8g *= pwp->p.run_accel;
				}
				else
				{
					local_8g = pwp->p.run_accel * 0.3f * local_8g;
				}
			}
			else
			{
				local_8g *= pwp->p.run_accel;
			}
		}
		else if (pwp->spd.x >= pwp->p.max_x_spd && pwp->dotp < 0.0f)
		{
			local_8g *= pwp->p.run_accel;
		}
		else
		{
			local_8g = pwp->p.run_accel * 0.4f * local_8g;
		}
		local_38l.y = DiffAngle(twp->ang.y, local_38l.z);
		if (pwp->spd.x == 0.0f && local_38l.y > 0x1000)
		{
			mwp->ang_aim.y = local_38l.z;
			local_8g = 0.0f;
			PAdjustAngleYQ(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else
		{
			local_38l.x = (long)(atan2((double)(perG[twp->counter.b[0]].x1 << 8), (double)(perG[twp->counter.b[0]].y1 << 8)) * 65536.0 / 6.283184);
			local_44.x = 0.0f;
			local_44.y = 0.0f;
			local_44.z = -1.0f;
			njPushMatrixEx();
			njUnitMatrix(0);
			if (camera_twp->ang.y != 0)
			{
				njRotateY(0, (unsigned short)camera_twp->ang.y);
			}
			if (camera_twp->ang.x != 0)
			{
				njRotateX(0, (unsigned short)camera_twp->ang.x);
			}
			njCalcVector(0, &local_44, &local_5c);
			njPopMatrix(1);
			njPushMatrixEx();
			njUnitMatrix(0);
			njRotate(0, &pwp->floor_normal, local_38l.x);
			njCalcVector(0, &local_5c, &local_50k);
			njPopMatrix(1);
			local_44.x = 1.0f;
			local_44.y = 0.0f;
			local_44.z = 0.0f;
			PConvertVector_P2G(twp, &local_44);
			local_38l.x = VectorAngle(&local_44, &local_50k, &pwp->floor_normal);
			mwp->ang_aim.y = twp->ang.y + local_38l.x & 0xffff;
			PAdjustAngleYS(twp, mwp, pwp, mwp->ang_aim.y);
		}
		mwp->force = local_8g;
		local_24g.x = local_8g;
	}
	if (pwp->spd.x == 0.0f)
	{
		local_2ck = local_18.y * pwp->p.lim_frict * mwp->frict;
		local_18.x += local_24g.x;
		if (angle == 0 && local_18.x < local_2ck && -local_2ck < local_18.x)
		{
			local_18.x = 0.0f;
		}
		if (angle == 0 && local_18.x < 0.051f && local_18.x > -0.051f)
		{
			local_18.x = 0.0f;
		}
	}
	else if (local_24g.x < 0.0f)
	{
		if ((pwp->attr & 4) != 0)
		{
			if (local_18.y < 0.0f)
			{
				local_2ck = local_18.y * pwp->p.grd_frict * mwp->frict;
			}
			else
			{
				local_2ck = 0.0f;
			}
			if (local_2ck > 0.0f && -local_24g.x > local_2ck)
			{
				local_68k.z = local_24g.x + local_18.x;
				if (local_68k.z < 0.0f && -local_2ck > local_68k.z)
				{
					mwp->accel = local_68k.z - local_2ck;
					local_68k.z = -local_2ck;
				}
				else if (local_68k.z > 0.0f && local_68k.z > local_2ck)
				{
					mwp->accel = local_68k.z - local_2ck;
					local_68k.z = local_2ck;
				}
				local_18.x = local_68k.z;
			}
			else if (angle == 0 && pwp->spd.x <= pwp->p.jog_speed && local_18.x < 0.051f && local_18.x > -0.051f)
			{
				local_18.x = 0.0f;
			}
			else
			{
				local_18.x += local_24g.x;
			}
		}
		else
		{
			if (pwp->spd.x > 0.0f)
			{
				local_2ck = local_18.x + local_24g.x;
				if (local_2ck * local_24g.x < 0.0f)
				{
					local_2ck = 0.0f;
				}
			}
			else if (angle == 0 && pwp->spd.x <= pwp->p.jog_speed && local_18.x < 0.051f && local_18.x > -0.051f)
			{
				local_2ck = 0.0f;
			}
			else
			{
				local_2ck = local_18.y * pwp->p.lim_frict * mwp->frict;
				local_2ck += local_24g.x;
				if (local_2ck >= 0.0f)
				{
					local_2ck = 0.0f;
				}
			}
			local_18.x = local_2ck;
		}
	}
	else
	{
		local_2ck = local_18.y * pwp->p.lim_frict * mwp->frict;
		if (pwp->spd.x < 0.0f && local_18.x < 0.051f && local_18.x > -0.051f)
		{
			local_18.x += local_24g.x;
			if (local_18.x * local_24g.x < 0.0f)
			{
				local_18.x = 0.0f;
			}
		}
		else if (local_2ck > 0.0f && local_2ck < local_24g.x)
		{
			local_68k.y = local_24g.x + local_18.x;
			if (local_68k.y > local_2ck)
			{
				mwp->accel = local_68k.y - local_2ck;
				local_68k.y = local_2ck;
			}
			local_18.x = local_68k.y;
		}
		else if (angle == 0 && pwp->spd.x <= pwp->p.jog_speed && local_18.x < 0.051f && local_18.x > -0.051f)
		{
			local_18.x = 0.0f;
		}
		else
		{
			local_18.x += local_24g.x;
		}
	}
	if (pwp->spd.z == 0.0f)
	{
		local_2ck = local_18.y * pwp->p.lim_frict * mwp->frict;
		if (local_18.z < local_2ck && -local_2ck < local_18.z)
		{
			local_18.z = 0.0f;
		}
	}
	else
	{
		if (local_18.y < 0.0f)
		{
			local_2ck = local_18.y * pwp->p.grd_frict_z * mwp->frict;
		}
		else
		{
			local_2ck = 0.0f;
		}
		if ((pwp->attr & 4) != 0)
		{
			local_68k.x = local_24g.z + local_18.z;
			if (local_68k.x > 0.0f)
			{
				local_68k.x -= local_2ck;
				if (local_68k.x < 0.0f)
				{
					local_68k.x = 0.0f;
				}
			}
			else if (local_68k.x < 0.0f)
			{
				local_68k.x += local_2ck;
				if (local_68k.x > 0.0f)
				{
					local_68k.x = 0.0f;
				}
			}
			local_18.z = local_68k.x;
		}
		else
		{
			if (local_18.z > 0.0f)
			{
				local_24g.z -= local_2ck;
			}
			else if (local_18.z < 0.0f)
			{
				local_24g.z += local_2ck;
			}
			else
			{
				local_2ck = 0.0f;
			}
			local_2ck = local_18.z + local_24g.z;
			if (local_18.z != 0.0f && local_24g.z != 0.0f && local_2ck * local_18.z < 0.0f)
			{
				local_2ck = 0.0f;
			}
			local_18.z = local_2ck;
		}
	}
	local_18.y += local_24g.y;
	pwp->acc = local_18;
}

// FUNCTION: SADX 0x004dd880
void PGetAccelerationStair(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_38g;
	long local_34l;
	long local_30j;
	float local_2cg;
	long local_28;
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	float local_8g;

	local_18 = mwp->acc;
	local_24.z = 0.0f;
	local_24.y = local_24.z;
	local_24.x = local_24.y;
	local_18.x = vG.x * pwp->p.weight + local_18.x;
	local_18.y = vG.y * pwp->p.weight + local_18.y;
	local_18.z = vG.z * pwp->p.weight + local_18.z;
	local_28 = PCheckPower(twp, &local_30j, &local_8g);
	if (local_28 == 0 && pwp->spd.x > pwp->p.run_speed)
	{
		local_18.x = pwp->p.air_resist * pwp->spd.x + local_18.x;
	}
	else if (pwp->spd.x > pwp->p.rush_speed)
	{
		local_18.x = (pwp->spd.x - pwp->p.rush_speed) * pwp->p.air_resist + local_18.x;
	}
	else if (pwp->spd.x < 0.0f)
	{
		local_18.x = pwp->p.air_resist * pwp->spd.x + local_18.x;
	}
	local_18.y = pwp->p.air_resist_y * pwp->spd.y + local_18.y;
	local_18.z = pwp->p.air_resist_z * pwp->spd.z + local_18.z;
	if (local_28 == 0)
	{
		if (pwp->spd.x > 0.0f)
		{
			local_24.x = pwp->p.slow_down;
		}
		else if (pwp->spd.x < 0.0f)
		{
			local_24.x = -pwp->p.slow_down;
		}
		mwp->force = 0.0f;
	}
	else
	{
		if (pwp->p.run_speed > pwp->spd.x)
		{
			local_8g *= pwp->p.run_accel;
		}
		else
		{
			local_8g = pwp->p.run_accel * 0.4f * local_8g;
		}
		local_34l = DiffAngle(twp->ang.y, local_30j);
		if (pwp->spd.x == 0.0f && local_34l > 0x1000)
		{
			mwp->ang_aim.y = local_30j;
			local_8g = 0.0f;
			PAdjustAngleYQ(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else if ((pwp->p.jog_speed + pwp->p.run_speed) * 0.5f <= pwp->spd.x && local_34l > 0x1000)
		{
			mwp->ang_aim.y = local_30j;
			local_8g = pwp->p.slow_down;
			PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else if (pwp->spd.x >= pwp->p.jog_speed && local_34l < 0x1000)
		{
			mwp->ang_aim.y = local_30j;
			PAdjustAngleYS(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else if (pwp->spd.x >= pwp->p.jog_speed && pwp->spd.x <= pwp->p.rush_speed && local_34l > 0x2000)
		{
			mwp->ang_aim.y = local_30j;
			local_8g *= 0.8f;
			PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else
		{
			mwp->ang_aim.y = local_30j;
			PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
		}
		mwp->force = local_8g;
		local_24.x = local_8g;
	}
	if (pwp->spd.x == 0.0f)
	{
		local_2cg = local_18.y * pwp->p.lim_frict * mwp->frict;
		local_18.x += local_24.x;
		if (local_28 == 0 && local_18.x < local_2cg && -local_2cg < local_18.x)
		{
			local_18.x = 0.0f;
		}
	}
	else if (local_24.x < 0.0f)
	{
		if (pwp->spd.x > 0.0f)
		{
			local_2cg = local_18.x + local_24.x;
			if (local_2cg * local_24.x < 0.0f)
			{
				local_2cg = 0.0f;
			}
		}
		else
		{
			local_2cg = local_18.y * pwp->p.lim_frict * mwp->frict;
			local_2cg = local_24.x + local_18.x + local_2cg;
			if (local_2cg >= 0.0f)
			{
				local_2cg = 0.0f;
			}
		}
		local_18.x = local_2cg;
	}
	else
	{
		local_2cg = local_18.y * pwp->p.lim_frict * mwp->frict;
		if (pwp->spd.x < 0.0f)
		{
			local_18.x += local_24.x;
			if (local_18.x * local_24.x < 0.0f)
			{
				local_18.x = 0.0f;
			}
		}
		else if (local_2cg > 0.0f && local_2cg < local_24.x)
		{
			local_38g = local_24.x + local_18.x;
			if (local_38g > local_2cg)
			{
				mwp->accel = local_38g - local_2cg;
				local_38g = local_2cg;
			}
			local_18.x = local_38g;
		}
		else
		{
			local_18.x += local_24.x;
		}
	}
	if (pwp->spd.z == 0.0f)
	{
		local_2cg = local_18.y * pwp->p.lim_frict * mwp->frict;
		if (local_18.z < local_2cg && -local_2cg < local_18.z)
		{
			local_18.z = 0.0f;
		}
	}
	else
	{
		if (local_18.y < 0.0f)
		{
			local_2cg = local_18.y * pwp->p.grd_frict_z * mwp->frict;
		}
		else
		{
			local_2cg = 0.0f;
		}
		if (local_18.z > 0.0f)
		{
			local_24.z -= local_2cg;
		}
		else if (local_18.z < 0.0f)
		{
			local_24.z += local_2cg;
		}
		else
		{
			local_2cg = 0.0f;
		}
		local_2cg = local_18.z + local_24.z;
		if (local_18.z != 0.0f && local_24.z != 0.0f && local_2cg * local_18.z < 0.0f)
		{
			local_2cg = 0.0f;
		}
		local_18.z = local_2cg;
	}
	local_18.y += local_24.y;
	pwp->acc = local_18;
}

// FUNCTION: SADX 0x004ddec0
void PGetAccelerationAir(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_24;
	long local_20;
	long local_1c;
	float accel;
	struct NJS_POINT3 v;

	if ((twp->flag & 0x4000) != 0)
	{
		PGetAccelerationAirAuto(twp, mwp, pwp);
		return;
	}
	v = mwp->acc;
	v.x = vG.x * pwp->p.weight + v.x;
	v.y = vG.y * pwp->p.weight + v.y;
	v.z = vG.z * pwp->p.weight + v.z;
	PConvertVector_G2P(twp, &v);
	v.x = pwp->p.air_resist_air * pwp->spd.x + v.x;
	v.y = pwp->p.air_resist_y * pwp->spd.y + v.y;
	v.z = pwp->p.air_resist_z * pwp->spd.z + v.z;
	local_1c = PCheckPower(twp, &local_20, &accel);
	if (local_1c == 0)
	{
		accel = 0.0f;
		mwp->ang_aim.y = twp->ang.y;
	}
	else
	{
		local_24 = DiffAngle(twp->ang.y, local_20);
		if (pwp->spd.x > pwp->p.run_speed && local_24 > 0x6000)
		{
			accel = pwp->p.air_break * accel;
		}
		else if (local_24 > 0x1000)
		{
			mwp->ang_aim.y = local_20;
			accel = 0.0f;
		}
		else
		{
			mwp->ang_aim.y = local_20;
			if (mwp->spd.y < 0.0f)
			{
				accel = pwp->p.air_accel * accel * 2.0f;
			}
			else
			{
				accel = pwp->p.air_accel * accel;
			}
		}
		PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
	}
	v.x += accel;
	pwp->acc = v;
}

// FUNCTION: SADX 0x004de0c0
void PGetAccelerationAuto(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_40m;
	struct eventwk *local_34l;
	float local_30j;
	float local_2cg;
	float local_28;
	float local_24;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	local_34l = twp->ewp;
	local_14 = mwp->acc;
	local_24 = 0.0f;
	local_28 = local_24;
	local_2cg = local_28;
	local_14.x = vG.x * pwp->p.weight + local_14.x;
	local_14.y = vG.y * pwp->p.weight + local_14.y;
	local_14.z = vG.z * pwp->p.weight + local_14.z;
	switch (local_34l->move.mode)
	{
	case 2:
		local_20 = *&local_34l->move.param.pos;
		njSubVector(&local_20, &twp->pos);
		local_20.y = 0.0f;
		local_30j = njScalor(&local_20);
		if (local_30j <= 1.0f)
		{
			PClearSpeed(0, pwp);
			local_34l->move.mode = 1;
			break;
		}
		mwp->ang_aim.y = (int)(atan2((double)local_20.z, (double)local_20.x) * 65536.0 / 6.283184) & 0xffff;
		local_40m.y = local_34l->move.run_speed;
		if (local_40m.y == 0.0f)
		{
			local_40m.y = pwp->p.run_speed;
		}
		local_40m.z = local_34l->move.run_accel;
		if (local_40m.z == 0.0f)
		{
			local_40m.z = pwp->p.run_accel;
		}
		local_2cg = local_40m.y - pwp->spd.x;
		if (local_2cg > 0.0f)
		{
			if (local_2cg > local_40m.z)
			{
				local_2cg = local_40m.z;
			}
		}
		else
		{
			local_2cg = 0.0f;
		}
		break;
	case 3:
		local_20 = *&local_34l->move.param.pos;
		local_20.y = 0.0f;
		local_30j = njScalor(&local_20);
		if (local_30j == 0.0f)
		{
			PClearSpeed(0, pwp);
			local_34l->move.mode = 1;
			break;
		}
		mwp->ang_aim.y = (int)(atan2((double)local_20.z, (double)local_20.x) * 65536.0 / 6.283184) & 0xffff;
		local_2cg = local_30j - pwp->spd.x;
		if (local_2cg > 0.0f)
		{
			if (local_2cg > pwp->p.run_accel)
			{
				local_2cg = pwp->p.run_accel;
			}
		}
		else
		{
			local_2cg = 0.0f;
		}
		break;
	case 4:
		local_20 = *&local_34l->move.param.pos;
		local_20.y = 0.0f;
		local_30j = njScalor(&local_20);
		if (local_30j == 0.0f)
		{
			PClearSpeed(0, pwp);
			local_34l->move.mode = 1;
			break;
		}
		mwp->ang_aim.y = (int)(atan2((double)local_20.z, (double)local_20.x) * 65536.0 / 6.283184) & 0xffff;
		njAddVector(&local_14, &local_20);
		break;
	case 1:
		break;
	default:
		twp->flag &= ~0x4000;
	}
	PConvertVector_G2P(twp, &local_14);
	if (pwp->spd.x > pwp->p.max_x_spd)
	{
		local_14.x = (pwp->spd.x - pwp->p.max_x_spd) * pwp->p.air_resist + local_14.x;
	}
	else if (pwp->spd.x < 0.0f)
	{
		local_14.x = pwp->p.air_resist * pwp->spd.x + local_14.x;
	}
	local_14.y = pwp->p.air_resist_y * pwp->spd.y + local_14.y;
	local_14.z = pwp->p.air_resist_z * pwp->spd.z + local_14.z;
	PAdjustAngleYQ(twp, mwp, pwp, mwp->ang_aim.y);
	if (pwp->spd.x == 0.0f)
	{
		local_30j = local_14.y * pwp->p.lim_frict * mwp->frict;
		local_14.x += local_2cg;
		if (local_2cg == 0.0f && local_14.x < local_30j && -local_30j < local_14.x)
		{
			local_14.x = 0.0f;
		}
		if (local_2cg == 0.0f && local_14.x < 0.051f && local_14.x > -0.051f)
		{
			local_14.x = 0.0f;
		}
	}
	else if (local_2cg < 0.0f)
	{
		if (pwp->spd.x > 0.0f)
		{
			local_30j = local_14.x + local_2cg;
			if (local_30j * local_2cg < 0.0f)
			{
				local_30j = 0.0f;
			}
		}
		else if (local_2cg == 0.0f && pwp->spd.x <= pwp->p.jog_speed && local_14.x < 0.051f && local_14.x > -0.051f)
		{
			local_30j = 0.0f;
		}
		else
		{
			local_30j = local_14.y * pwp->p.lim_frict * mwp->frict;
			local_30j += local_2cg;
			if (local_30j >= 0.0f)
			{
				local_30j = 0.0f;
			}
		}
		local_14.x = local_30j;
	}
	else
	{
		local_30j = local_14.y * pwp->p.lim_frict * mwp->frict;
		if (pwp->spd.x < 0.0f && local_14.x < 0.051f && local_14.x > -0.051f)
		{
			local_14.x += local_2cg;
			if (local_14.x * local_2cg < 0.0f)
			{
				local_14.x = 0.0f;
			}
		}
		else if (local_30j > 0.0f && local_30j < local_2cg)
		{
			local_40m.x = local_2cg + local_14.x;
			if (local_40m.x > local_30j)
			{
				mwp->accel = local_40m.x - local_30j;
				local_40m.x = local_30j;
			}
			local_14.x = local_40m.x;
		}
		else if (local_2cg == 0.0f && pwp->spd.x <= pwp->p.jog_speed && local_14.x < 0.051f && local_14.x > -0.051f)
		{
			local_14.x = 0.0f;
		}
		else
		{
			local_14.x += local_2cg;
		}
	}
	if (pwp->spd.z == 0.0f)
	{
		local_30j = local_14.y * pwp->p.lim_frict * mwp->frict;
		if (local_14.z < local_30j && -local_30j < local_14.z)
		{
			local_14.z = 0.0f;
		}
	}
	else
	{
		if (local_14.y < 0.0f)
		{
			local_30j = local_14.y * pwp->p.grd_frict_z * mwp->frict;
		}
		else
		{
			local_30j = 0.0f;
		}
		if (local_14.z > 0.0f)
		{
			local_24 -= local_30j;
		}
		else if (local_14.z < 0.0f)
		{
			local_24 += local_30j;
		}
		else
		{
			local_30j = 0.0f;
		}
		local_30j = local_14.z + local_24;
		if (local_14.z != 0.0f && local_24 != 0.0f && local_30j * local_14.z < 0.0f)
		{
			local_30j = 0.0f;
		}
		local_14.z = local_30j;
	}
	pwp->acc = local_14;
}

// FUNCTION: SADX 0x004de880
void PGetAccelerationAirAuto(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct eventwk *local_34l;
	float local_30j;
	float local_2cg;
	float local_28;
	float local_24;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	local_34l = twp->ewp;
	local_14 = mwp->acc;
	local_24 = 0.0f;
	local_28 = local_24;
	local_2cg = local_28;
	local_14.x = vG.x * pwp->p.weight + local_14.x;
	local_14.y = vG.y * pwp->p.weight + local_14.y;
	local_14.z = vG.z * pwp->p.weight + local_14.z;
	switch (local_34l->move.mode)
	{
	case 2:
		local_20 = *&local_34l->move.param.pos;
		njSubVector(&local_20, &twp->pos);
		local_20.y = 0.0f;
		local_30j = njScalor(&local_20);
		if (local_30j <= 1.0f)
		{
			PClearSpeed(0, pwp);
			local_34l->move.mode = 1;
			break;
		}
		mwp->ang_aim.y = (int)(atan2((double)local_20.z, (double)local_20.x) * 65536.0 / 6.283184) & 0xffff;
		local_2cg = pwp->p.run_speed - pwp->spd.x;
		if (local_2cg > 0.0f)
		{
			if (local_2cg > pwp->p.run_accel)
			{
				local_2cg = pwp->p.run_accel;
			}
		}
		else
		{
			local_2cg = 0.0f;
		}
		break;
	case 3:
		local_20 = *&local_34l->move.param.pos;
		local_20.y = 0.0f;
		local_30j = njScalor(&local_20);
		if (local_30j == 0.0f)
		{
			PClearSpeed(0, pwp);
			local_34l->move.mode = 1;
			break;
		}
		mwp->ang_aim.y = (int)(atan2((double)local_20.z, (double)local_20.x) * 65536.0 / 6.283184) & 0xffff;
		local_2cg = local_30j - pwp->spd.x;
		if (local_2cg > 0.0f)
		{
			if (local_2cg > pwp->p.run_accel)
			{
				local_2cg = pwp->p.run_accel;
			}
		}
		else
		{
			local_2cg = 0.0f;
		}
		break;
	case 4:
		local_20 = *&local_34l->move.param.pos;
		local_20.y = 0.0f;
		local_30j = njScalor(&local_20);
		if (local_30j == 0.0f)
		{
			PClearSpeed(0, pwp);
			local_34l->move.mode = 1;
			break;
		}
		mwp->ang_aim.y = (int)(atan2((double)local_20.z, (double)local_20.x) * 65536.0 / 6.283184) & 0xffff;
		njAddVector(&local_14, &local_20);
		break;
	case 1:
		break;
	default:
		twp->flag &= ~0x4000;
	}
	PConvertVector_G2P(twp, &local_14);
	local_14.x = pwp->p.air_resist_air * pwp->spd.x + local_14.x;
	local_14.y = pwp->p.air_resist_y * pwp->spd.y + local_14.y;
	local_14.z = pwp->p.air_resist_z * pwp->spd.z + local_14.z;
	PAdjustAngleYQ(twp, mwp, pwp, mwp->ang_aim.y);
	local_14.x += local_2cg;
	pwp->acc = local_14;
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

// FUNCTION: SADX 0x004ded90
void PGetAccelerationPushPull(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_20;
	long local_1c;
	struct NJS_POINT3 v;
	float local_8g;

	if ((twp->flag & 0x4000) != 0)
	{
		return;
	}
	local_1c = PCheckPushAngle(twp, mwp);
	if (local_1c >= 4)
	{
		local_1c = 1;
	}
	else if (local_1c == 1)
	{
		local_1c = -1;
	}
	else
	{
		local_1c = 0;
	}
	CCL_GetHitFaceNormal(twp, &v);
	mwp->ang_aim.y = (int)(atan2((double)-v.z, (double)-v.x) * 65536.0 / 6.283184) & 0xffff;
	twp->ang.y = mwp->ang_aim.y;
	v.z = 0.0f;
	v.y = v.z;
	v.x = v.y;
	v.x = vG.x * pwp->p.weight + v.x;
	v.y = vG.y * pwp->p.weight + v.y;
	v.z = vG.z * pwp->p.weight + v.z;
	PConvertVector_G2P(twp, &v);
	v.x = pwp->p.air_resist * pwp->spd.x + v.x;
	if (local_1c == 0)
	{
		local_8g = pwp->p.slow_down;
	}
	else
	{
		if (PCheckPower(twp, 0, &local_8g) == 0)
		{
			local_8g = 0.0f;
		}
		local_8g = pwp->p.run_accel * local_8g;
	}
	v.x += local_8g;
	if (pwp->spd.x == 0.0f)
	{
		local_20 = v.y * pwp->p.lim_frict;
		if (local_1c == 0 && v.x < local_20 && -local_20 < v.x)
		{
			v.x = 0.0f;
		}
	}
	if (local_1c > 0)
	{
		pwp->acc.x = v.x;
		return;
	}
	if (local_1c < 0)
	{
		pwp->acc.x = -v.x;
		return;
	}
	v.x = fabs(v.x);
	if (pwp->spd.x > 0.0f)
	{
		pwp->acc.x = -v.x;
		return;
	}
	if (pwp->spd.x < 0.0f)
	{
		pwp->acc.x = v.x;
	}
}

// FUNCTION: SADX 0x004defe0
void PGetRotationYAlongThePath(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_LINE pl;
	struct NJS_POINT3 local_84g;
	struct NJS_POINT3 local_78p;
	struct NJS_POINT3 local_6ct;
	int local_60w;
	struct pathinfo pi;

	if (pwp->spd.x < pwp->p.dash_speed && PCheckPower(twp, 0, 0) != 0)
	{
		pwp->spd.x = pwp->p.dash_speed;
	}
	pwp->hpos += pwp->spd.x;
	pi.onpathpos = pwp->hpos;
	if (GetStatusOnPath((struct pathtag *)twp->value.l, &pi) != 0)
	{
		pl.vx = pwp->cstsp->tnorm.x;
		pl.vy = pwp->cstsp->tnorm.y;
		pl.vz = pwp->cstsp->tnorm.z;
		pl.pz = 0.0f;
		pl.py = pl.pz;
		pl.px = pl.py;
		local_6ct.x = pi.xpos - twp->pos.x;
		local_6ct.y = pi.ypos - twp->pos.y;
		local_6ct.z = pi.zpos - twp->pos.z;
		njDistanceP2PL(&local_6ct, &pl, &local_84g);
		local_6ct = mwp->spd;
		njDistanceP2PL(&local_6ct, &pl, &local_78p);
		if (njScalor(&local_78p) == 0.0f || njScalor(&local_84g) == 0.0f)
		{
			twp->flag &= ~0x2000;
			return;
		}
		___njUnitVector(&local_84g);
		___njUnitVector(&local_78p);
		local_60w = VectorAngle(&local_84g, &local_78p, &pwp->cstsp->tnorm);
		local_60w = twp->ang.y + local_60w & 0xffff;
		if (DiffAngle(local_60w, mwp->ang_aim.y) > 0x4000)
		{
			local_60w = 0x8000 - local_60w & 0xffff;
		}
		mwp->ang_aim.y = local_60w;
		twp->ang.y = local_60w;
		return;
	}
	twp->flag &= ~0x2000;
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

// FUNCTION: SADX 0x004df660
void PGetAccelerationForBuilding(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_40m;
	long local_3cq;
	int local_38g;
	float local_34l;
	float local_30j;
	float local_2cg;
	float local_28;
	long local_24;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	local_14 = mwp->acc;
	local_20.z = 0.0f;
	local_20.y = local_20.z;
	local_20.x = local_20.y;
	if ((twp->flag & 0x4000) != 0)
	{
		return;
	}
	local_14.y = -pwp->p.weight + local_14.y;
	local_14.x = -pwp->p.weight + local_14.x;
	PConvertVector_G2P(twp, &local_14);
	local_24 = PCheckPower(twp, 0, 0);
	if ((twp->flag & 1) == 0 && pwp->spd.x > pwp->p.max_x_spd)
	{
		local_14.x = pwp->p.air_resist * pwp->spd.x + local_14.x;
	}
	else if (twp->counter.b[1] == 0 && (twp->flag & 0x100) != 0 && pwp->p.max_x_spd * 1.2f < pwp->spd.x)
	{
		local_14.x = (pwp->spd.x - pwp->p.max_x_spd * 1.2f) * pwp->p.air_resist + local_14.x;
	}
	else if ((twp->flag & 0x100) == 0 && pwp->spd.x > pwp->p.max_x_spd)
	{
		local_14.x = (pwp->spd.x - pwp->p.max_x_spd) * pwp->p.air_resist + local_14.x;
	}
	local_14.y = pwp->p.air_resist_y * pwp->spd.y + local_14.y;
	local_14.z = pwp->p.air_resist_z * pwp->spd.z + local_14.z;
	if ((twp->flag & 1) != 0 && pwp->spd.x < pwp->p.max_x_spd)
	{
		local_2cg = pwp->p.run_accel;
	}
	else
	{
		local_2cg = pwp->p.run_accel * 0.3f;
	}
	mwp->force = local_2cg;
	local_20.x = local_2cg;
	if (local_24 == 0)
	{
		mwp->ang_aim.y = 0;
		PAdjustAngleYQ(twp, mwp, pwp, mwp->ang_aim.y);
	}
	else
	{
		local_34l = perG[twp->counter.b[0]].x1 << 8;
		local_30j = perG[twp->counter.b[0]].y1 << 8;
		if (local_34l >= 0.0f)
		{
			local_34l -= 3072.0f;
		}
		else
		{
			local_34l += 3072.0f;
		}
		if (local_30j >= 0.0f)
		{
			local_30j -= 3072.0f;
		}
		else
		{
			local_30j += 3072.0f;
		}
		local_38g = (long)(atan2((double)local_30j, (double)local_34l) * 65536.0 / 6.283184);
		if (camera_twp->ang.z >= 0x4000)
		{
			local_38g -= camera_twp->ang.y;
		}
		else
		{
			local_38g = 0x8000 - local_38g - camera_twp->ang.y;
		}
		local_3cq = SubAngle(local_38g, 0);
		if (local_3cq > 0x800)
		{
			if ((twp->flag & 0x100) != 0)
			{
				local_38g = 0x400;
			}
			else
			{
				local_38g = 0x800;
			}
		}
		else if (local_3cq < -0x800)
		{
			if ((twp->flag & 0x100) != 0)
			{
				local_38g = -0x400;
			}
			else
			{
				local_38g = -0x800;
			}
		}
		mwp->ang_aim.y = local_38g & 0xffff;
		PAdjustAngleYS(twp, mwp, pwp, mwp->ang_aim.y);
	}
	local_28 = local_14.y * pwp->p.lim_frict * mwp->frict;
	if ((twp->flag & 1) == 0)
	{
		local_14.x += local_20.x;
	}
	else if (local_28 > 0.0f && local_28 < local_20.x)
	{
		local_40m = local_20.x + local_14.x;
		if (local_40m > local_28)
		{
			mwp->accel = local_40m - local_28;
			local_40m = local_28;
		}
		local_14.x = local_40m;
	}
	else
	{
		local_14.x += local_20.x;
	}
	if (pwp->spd.z == 0.0f)
	{
		local_28 = local_14.y * pwp->p.lim_frict * mwp->frict;
		if (local_14.z < local_28 && -local_28 < local_14.z)
		{
			local_14.z = 0.0f;
		}
	}
	else
	{
		if (local_14.y < 0.0f)
		{
			local_28 = local_14.y * pwp->p.grd_frict_z * mwp->frict;
		}
		else
		{
			local_28 = 0.0f;
		}
		if (local_14.z > 0.0f)
		{
			local_20.z -= local_28;
		}
		else if (local_14.z < 0.0f)
		{
			local_20.z += local_28;
		}
		else
		{
			local_28 = 0.0f;
		}
		local_28 = local_14.z + local_20.z;
		if (local_14.z != 0.0f && local_20.z != 0.0f && local_28 * local_14.z < 0.0f)
		{
			local_28 = 0.0f;
		}
		local_14.z = local_28;
	}
	pwp->acc = local_14;
}

// FUNCTION: SADX 0x004dfba0
void PGetAccelerationSnowBoard(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, float Max_Speed)
{
	struct NJS_POINT3 local_50;
	int local_44h;
	long local_40m;
	float local_3c;
	long local_38o;
	struct NJS_POINT3 local_34q;
	struct NJS_POINT3 local_28;
	long local_1c;
	struct NJS_POINT3 local_18;
	float local_8g;

	local_18 = mwp->acc;
	local_34q.z = 0.0f;
	local_34q.y = local_34q.z;
	local_34q.x = local_34q.y;
	if ((twp->flag & 0x4000) != 0)
	{
		return;
	}
	local_18.y = -pwp->p.weight + local_18.y;
	PConvertVector_G2P(twp, &local_18);
	local_38o = PCheckPower(twp, &local_40m, &local_8g);
	if (pwp->spd.x > Max_Speed)
	{
		local_18.x = pwp->p.air_resist * pwp->spd.x + local_18.x;
		local_18.z = pwp->p.air_resist * pwp->spd.z * 1.5f + local_18.z;
	}
	else if (pwp->spd.x < 0.0f)
	{
		local_18.x = pwp->p.air_resist * pwp->spd.x * 1.5f + local_18.x;
		local_18.z = pwp->p.air_resist * pwp->spd.z * 2.0f + local_18.z;
	}
	local_18.y = pwp->p.air_resist_y * pwp->spd.y + local_18.y;
	local_28.z = 0.0f;
	local_28.x = local_28.z;
	local_28.y = -1.0f;
	PConvertVector_G2P(twp, &local_28);
	if (local_28.x * local_28.x + local_28.z * local_28.z > 0.01f)
	{
		local_1c = (int)(atan2((double)local_28.z, (double)local_28.x) * 65536.0 / 6.283184) + twp->ang.y;
	}
	else
	{
		local_1c = twp->ang.y;
	}
	if (local_38o == 0)
	{
		UNKNOWN_NO_CODE();
	}
	else
	{
		local_44h = DiffAngle(twp->ang.y, local_40m);
		if (pwp->spd.x == 0.0f && local_44h > 0x1000)
		{
			mwp->ang_aim.y = local_40m;
			PAdjustAngleYQ(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else
		{
			local_44h = SubAngle(0xc000 - camera_twp->ang.y, local_40m);
			if (camera_twp->smode != 0)
			{
				local_44h = 0x10000 - local_44h;
			}
			mwp->force = njSin(local_44h) * local_8g;
			if (pwp->mj.mtnmode == 0xc)
			{
				local_50.z = pwp->mj.nframe / pwp->mj.plactptr->actptr->motion->nbFrame;
				local_8g *= 0.5f;
				local_8g = local_50.z * 0.005f + local_8g;
			}
			local_50.z = njSin(local_44h) * local_8g;
			local_44h = 0x200 - (int)((pwp->spd.x - 9.2f) * 256.0f / 9.2f);
			if (local_44h < 0x120)
			{
				local_44h = 0x120;
			}
			else if (local_44h > 0x280)
			{
				local_44h = 0x280;
			}
			local_44h = (int)(local_44h * local_50.z) + twp->ang.y;
			mwp->ang_aim.y = local_44h;
			local_40m = DiffAngle(twp->ang.y, mwp->ang_aim.y) >> 4;
			twp->ang.y = AdjustAngle(twp->ang.y, mwp->ang_aim.y, local_40m + 0x100);
		}
		if (pwp->spd.x < pwp->p.max_x_spd)
		{
			local_8g *= pwp->p.run_accel;
		}
		else
		{
			local_8g = pwp->p.run_accel * 0.4f * local_8g;
		}
		if (pwp->spd.x <= pwp->p.jog_speed)
		{
			local_34q.x = local_8g;
		}
	}
	local_28.x = njSqrt(pwp->spd.x * pwp->spd.x + pwp->spd.z * pwp->spd.z);
	local_28.y = pwp->spd.y;
	local_28.z = 0.0f;
	if (pwp->spd.x < 0.0f)
	{
		local_28.x = -local_28.x;
	}
	if (pwp->spd.x < 4.6f)
	{
		local_50.y = 0.6f;
		local_50.x = 0.4f;
	}
	else if (pwp->spd.x < 9.2f)
	{
		local_50.y = (pwp->spd.x - 4.6f) * 0.3f / 4.6f + 0.6f;
		local_50.x = 1.0f - local_50.y;
	}
	else
	{
		local_50.y = 0.9f;
		local_50.x = 0.1f;
	}
	pwp->spd.x = pwp->spd.x * local_50.y + local_28.x * local_50.x;
	pwp->spd.y = pwp->spd.y * local_50.y + local_28.y * local_50.x;
	pwp->spd.z = pwp->spd.z * local_50.y + local_28.z * local_50.x;
	if (local_34q.x < 0.0f)
	{
		if (pwp->spd.x > 0.0f)
		{
			local_3c = local_18.x + local_34q.x;
			if (local_3c * local_34q.x < 0.0f)
			{
				local_3c = 0.0f;
			}
		}
		else
		{
			if (local_18.y < 0.0f)
			{
				local_3c = local_18.y * pwp->p.lim_frict * mwp->frict;
			}
			else
			{
				local_3c = 0.0f;
			}
			local_3c += local_34q.x;
			if (local_3c >= 0.0f)
			{
				local_3c = 0.0f;
			}
		}
		local_18.x = local_3c;
	}
	else
	{
		if (local_18.y < 0.0f)
		{
			local_3c = local_18.y * pwp->p.lim_frict * mwp->frict;
		}
		else
		{
			local_3c = 0.0f;
		}
		local_18.x += local_34q.x;
		if (local_18.x > 0.0f)
		{
			if (local_18.x < local_3c)
			{
				local_18.x = 0.0f;
			}
			else
			{
				local_18.x -= local_3c;
			}
		}
		else if (local_18.x < 0.0f)
		{
			if (-local_3c < local_18.x)
			{
				local_18.x = 0.0f;
			}
			else
			{
				local_18.x += local_3c;
			}
		}
	}
	if (pwp->spd.z == 0.0f)
	{
		local_3c = local_18.y * pwp->p.lim_frict * mwp->frict;
		if (local_3c < 0.0f)
		{
			local_3c = 0.0f;
		}
		local_18.z += local_34q.z;
		if (local_18.z < local_3c && -local_3c < local_18.z)
		{
			local_18.z = 0.0f;
		}
	}
	else
	{
		local_3c = local_18.y * pwp->p.grd_frict_z * mwp->frict;
		if (local_3c < 0.0f)
		{
			local_3c = 0.0f;
		}
		local_18.z += local_34q.z;
		if (local_18.z > 0.0f)
		{
			if (local_18.z < local_3c)
			{
				local_18.z = 0.0f;
			}
			else
			{
				local_18.z -= local_3c;
			}
		}
		else if (local_18.z < 0.0f)
		{
			if (-local_3c < local_18.z)
			{
				local_18.z = 0.0f;
			}
			else
			{
				local_18.z += local_3c;
			}
		}
	}
	pwp->acc = local_18;
}

// FUNCTION: SADX 0x004e02d0
void FUN_004e02d0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	long local_34l;
	long local_30j;
	struct NJS_POINT3 local_2cg;
	long local_20;
	long local_1c;
	float local_18;
	struct NJS_POINT3 local_14;

	if ((param_1->flag & 0x4000) != 0)
	{
		PGetAccelerationAirAuto(param_1, param_2, param_3);
		return;
	}
	local_14 = param_2->acc;
	local_14.y = -param_3->p.weight + local_14.y;
	PConvertVector_G2P(param_1, &local_14);
	local_14.x = param_3->p.air_resist_air * param_3->spd.x + local_14.x;
	local_14.y = param_3->p.air_resist_y * param_3->spd.y + local_14.y;
	local_14.z = param_3->p.air_resist_z * param_3->spd.z + local_14.z;
	local_1c = PCheckPower(param_1, &local_20, &local_18);
	if (local_1c == 0)
	{
		local_18 = 0.0f;
		if (param_3->spd.x <= param_3->p.jog_speed)
		{
			local_2cg.x = 0.0f;
			local_2cg.y = 1.0f;
			local_2cg.z = 0.0f;
			njPushMatrixEx();
			njUnitMatrix(0);
			if (param_3->shadow.angz != 0)
			{
				njRotateZ(0, (unsigned short)param_3->shadow.angz);
			}
			if (param_3->shadow.angx != 0)
			{
				njRotateX(0, (unsigned short)param_3->shadow.angx);
			}
			njCalcVector(0, &local_2cg, &local_2cg);
			njPopMatrix(1);
			local_2cg.y = 0.0f;
			if (njScalor(&local_2cg) > 0.01f)
			{
				local_30j = (long)(atan2((double)local_2cg.z, (double)local_2cg.x) * 65536.0 / 6.283184);
				param_2->ang_aim.y = AdjustAngle(param_1->ang.y, local_30j, 0x200);
				PAdjustAngleYQ(param_1, param_2, param_3, param_2->ang_aim.y);
			}
		}
		else
		{
			param_2->ang_aim.y = param_1->ang.y;
		}
	}
	else
	{
		local_34l = DiffAngle(param_1->ang.y, local_20);
		if (param_3->spd.x > param_3->p.run_speed && local_34l > 0x6000)
		{
			local_18 = param_3->p.air_break * local_18;
		}
		else
		{
			param_2->ang_aim.y = local_20;
			local_18 = param_3->p.air_accel * local_18;
		}
		PAdjustAngleYS(param_1, param_2, param_3, param_2->ang_aim.y);
	}
	local_14.x += local_18;
	param_3->acc = local_14;
}

// FUNCTION: SADX 0x004e0580
void FUN_004e0580(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	long local_24;
	long local_20;
	long local_1c;
	float local_18;
	struct NJS_POINT3 local_14;

	if ((param_1->flag & 0x4000) != 0)
	{
		PGetAccelerationAirAuto(param_1, param_2, param_3);
		return;
	}
	local_14 = param_2->acc;
	local_14.y = -param_3->p.weight - 0.05f + local_14.y;
	PConvertVector_G2P(param_1, &local_14);
	local_14.y = param_3->p.air_resist_y * param_3->spd.y + local_14.y;
	local_14.z = param_3->p.air_resist_z * param_3->spd.z + local_14.z;
	local_1c = PCheckPower(param_1, &local_20, &local_18);
	if (local_1c == 0)
	{
		local_18 = 0.0f;
		param_2->ang_aim.y = param_1->ang.y;
	}
	else
	{
		local_24 = DiffAngle(param_1->ang.y, local_20);
		if (param_3->spd.x > param_3->p.run_speed && local_24 > 0x6000)
		{
			local_18 = param_3->p.air_break * local_18;
		}
		else
		{
			local_18 = param_3->p.air_accel * local_18;
		}
		PAdjustAngleYS(param_1, param_2, param_3, param_2->ang_aim.y);
	}
	local_14.x += local_18;
	param_3->acc = local_14;
}

// FUNCTION: SADX 0x004e06f0
void FUN_004e06f0(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	struct NJS_POINT3 local_5c;
	struct NJS_POINT3 local_50g;
	long local_44;
	long local_40;
	float local_3cl;
	long local_38i;
	struct NJS_POINT3 local_34m;
	struct NJS_POINT3 local_28g;
	int local_1cm;
	struct NJS_POINT3 local_18;
	float local_8g;

	local_18 = param_2->acc;
	local_34m.z = 0.0f;
	local_34m.y = local_34m.z;
	local_34m.x = local_34m.y;
	if ((param_1->flag & 0x4000) != 0)
	{
		return;
	}
	local_18.y = -param_3->p.weight + local_18.y;
	PConvertVector_G2P(param_1, &local_18);
	local_38i = PCheckPower(param_1, &local_40, &local_8g);
	if (param_3->spd.x > 8.28f)
	{
		local_18.x = param_3->p.air_resist * param_3->spd.x + local_18.x;
		local_18.z = param_3->p.air_resist * param_3->spd.z * 1.5f + local_18.z;
	}
	else if (param_3->spd.x < 0.0f)
	{
		local_18.x = param_3->p.air_resist * param_3->spd.x * 1.5f + local_18.x;
		local_18.z = param_3->p.air_resist * param_3->spd.z * 2.0f + local_18.z;
	}
	local_18.y = param_3->p.air_resist_y * param_3->spd.y + local_18.y;
	local_28g.z = 0.0f;
	local_28g.x = local_28g.z;
	local_28g.y = -1.0f;
	PConvertVector_G2P(param_1, &local_28g);
	local_1cm = (int)(atan2((double)local_28g.z, (double)local_28g.x) * 65536.0 / 6.283184) + param_1->ang.y;
	local_28g = param_3->spd;
	PConvertVector_P2G(param_1, &local_28g);
	param_2->ang_aim.y = (int)(atan2((double)local_28g.z, (double)local_28g.x) * 65536.0 / 6.283184) & 0xffff;
	param_1->ang.y = AdjustAngle(param_1->ang.y, param_2->ang_aim.y, 0x200);
	PConvertVector_G2P(param_1, &local_28g);
	param_3->spd = local_28g;
	if (local_38i == 0)
	{
		local_28g = param_3->spd;
		PConvertVector_P2G(param_1, &local_28g);
		param_2->ang_aim.y = local_1cm;
		param_1->ang.y = AdjustAngle(param_1->ang.y, param_2->ang_aim.y, 0x400);
		PConvertVector_G2P(param_1, &local_28g);
		param_3->spd.x = param_3->spd.x * 0.8f + local_28g.x * 0.19999999f;
		param_3->spd.y = param_3->spd.y * 0.8f + local_28g.y * 0.19999999f;
		param_3->spd.z = param_3->spd.z * 0.8f + local_28g.z * 0.19999999f;
	}
	else
	{
		local_44 = SubAngle(0xc000 - camera_twp->ang.y, local_40);
		if (param_3->spd.x < 2.76f)
		{
			local_50g.y = local_8g * 1.5f;
			param_2->force = local_50g.y;
		}
		else
		{
			local_50g.y = local_8g * 0.1f;
			param_2->force = local_50g.y;
		}
		local_28g = param_3->spd;
		PConvertVector_P2G(param_1, &local_28g);
		local_44 = param_1->ang.y - (int)(local_50g.y * 1024.0f);
		local_5c.x = local_28g.x;
		local_5c.y = local_28g.y;
		local_5c.z = local_28g.z;
		njPushMatrixEx();
		njUnitMatrix(0);
		if (local_44 != 0)
		{
			njRotateY(0, (unsigned short)local_44);
		}
		if (-param_1->ang.x != 0)
		{
			njRotateX(0, (unsigned short)-param_1->ang.x);
		}
		if (-param_1->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)-param_1->ang.z);
		}
		njCalcVector(0, &local_5c, &local_28g);
		njPopMatrix(1);
		local_50g.z = 0.5f;
		local_50g.x = 0.5f;
		param_3->spd.x = param_3->spd.x * local_50g.z + local_28g.x * local_50g.x;
		param_3->spd.y = param_3->spd.y * local_50g.z + local_28g.y * local_50g.x;
		param_3->spd.z = param_3->spd.z * local_50g.z + local_28g.z * local_50g.x;
		if (param_3->spd.x < param_3->p.max_x_spd)
		{
			local_8g = -param_3->p.run_accel * local_8g;
		}
		else
		{
			local_8g = -param_3->p.run_accel * 0.4f * local_8g;
		}
		local_34m.x = local_8g;
	}
	if (local_34m.x < 0.0f)
	{
		if (param_3->spd.x > 0.0f)
		{
			local_3cl = local_18.x + local_34m.x;
			if (local_3cl * local_34m.x < 0.0f)
			{
				local_3cl = 0.0f;
			}
		}
		else
		{
			if (local_18.y < 0.0f)
			{
				local_3cl = local_18.y * param_3->p.lim_frict * param_2->frict;
			}
			else
			{
				local_3cl = 0.0f;
			}
			local_3cl += local_34m.x;
			if (local_3cl >= 0.0f)
			{
				local_3cl = 0.0f;
			}
		}
		local_18.x = local_3cl;
	}
	else
	{
		if (local_18.y < 0.0f)
		{
			local_3cl = local_18.y * param_3->p.lim_frict * param_2->frict;
		}
		else
		{
			local_3cl = 0.0f;
		}
		local_18.x += local_34m.x;
		if (local_18.x > 0.0f)
		{
			if (local_18.x < local_3cl)
			{
				local_18.x = 0.0f;
			}
			else
			{
				local_18.x -= local_3cl;
			}
		}
		else if (local_18.x < 0.0f)
		{
			if (-local_3cl < local_18.x)
			{
				local_18.x = 0.0f;
			}
			else
			{
				local_18.x += local_3cl;
			}
		}
	}
	if (param_3->spd.z == 0.0f)
	{
		local_3cl = local_18.y * param_3->p.lim_frict * param_2->frict;
		if (local_3cl < 0.0f)
		{
			local_3cl = 0.0f;
		}
		local_18.z += local_34m.z;
		if (local_18.z < local_3cl && -local_3cl < local_18.z)
		{
			local_18.z = 0.0f;
		}
	}
	else
	{
		local_3cl = local_18.y * param_3->p.grd_frict_z * param_2->frict;
		if (local_3cl < 0.0f)
		{
			local_3cl = 0.0f;
		}
		local_18.z += local_34m.z;
		if (local_18.z > 0.0f)
		{
			if (local_18.z < local_3cl)
			{
				local_18.z = 0.0f;
			}
			else
			{
				local_18.z -= local_3cl;
			}
		}
		else if (local_18.z < 0.0f)
		{
			if (-local_3cl < local_18.z)
			{
				local_18.z = 0.0f;
			}
			else
			{
				local_18.z += local_3cl;
			}
		}
	}
	param_3->acc = local_18;
}

// FUNCTION: SADX 0x004e0e10
void PGetBreak(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	struct NJS_POINT3 v;

	v = mwp->acc;
	local_18 = 0.0f;
	local_1c = local_18;
	local_20 = local_1c;
	if ((twp->flag & 0x4000) != 0)
	{
		return;
	}
	if (UNKNOWN_CONDITION)
	{
		v.x -= pwp->floor_normal.x * pwp->p.weight;
		v.y -= pwp->floor_normal.y * pwp->p.weight;
		v.z -= pwp->floor_normal.z * pwp->p.weight;
	}
	else
	{
		v.x = vG.x * pwp->p.weight + v.x;
		v.y = vG.y * pwp->p.weight + v.y;
		v.z = vG.z * pwp->p.weight + v.z;
	}
	PConvertVector_G2P(twp, &v);
	v.x = pwp->p.air_resist * pwp->spd.x + v.x;
	v.y = pwp->p.air_resist_y * pwp->spd.y + v.y;
	v.z = pwp->p.air_resist_z * pwp->spd.z + v.z;
	if (pwp->spd.x > 0.0f)
	{
		local_20 = pwp->p.run_break * mwp->frict + local_20;
	}
	else if (pwp->spd.x < 0.0f)
	{
		local_20 -= pwp->p.run_break * mwp->frict;
	}
	if (pwp->spd.z > 0.0f)
	{
		local_18 = pwp->p.run_break * mwp->frict + local_18;
	}
	else if (pwp->spd.z < 0.0f)
	{
		local_18 -= pwp->p.run_break * mwp->frict;
	}
	if ((twp->flag & 3) != 0)
	{
		if (pwp->spd.x == 0.0f)
		{
			local_24 = v.y * pwp->p.lim_frict * mwp->frict;
			if (v.x < local_24 && -local_24 < v.x)
			{
				v.x = 0.0f;
			}
		}
		else
		{
			if (v.y < 0.0f)
			{
				local_24 = v.y * pwp->p.grd_frict * mwp->frict;
			}
			else
			{
				local_24 = 0.0f;
			}
			local_28 = v.x + local_20;
			if (local_28 > 0.0f)
			{
				local_28 -= local_24;
				if (local_28 < 0.0f)
				{
					local_28 = 0.0f;
				}
			}
			else if (local_28 < 0.0f)
			{
				local_28 += local_24;
				if (local_28 > 0.0f)
				{
					local_28 = 0.0f;
				}
			}
			v.x = local_28;
			if (pwp->spd.x > 0.0f && -v.x > pwp->spd.x)
			{
				v.x = -pwp->spd.x;
			}
			else if (pwp->spd.x < 0.0f && -v.x < pwp->spd.x)
			{
				v.x = -pwp->spd.x;
			}
		}
		if (pwp->spd.z == 0.0f)
		{
			local_24 = v.y * pwp->p.lim_frict * mwp->frict;
			if (v.z < local_24 && -local_24 < v.z)
			{
				v.z = 0.0f;
			}
		}
		else
		{
			if (v.y < 0.0f)
			{
				local_24 = v.y * pwp->p.grd_frict_z * mwp->frict;
			}
			else
			{
				local_24 = 0.0f;
			}
			if (v.z > 0.0f)
			{
				local_18 -= local_24;
			}
			else if (v.z < 0.0f)
			{
				local_18 += local_24;
			}
			v.z += local_18;
			if (pwp->spd.z > 0.0f && -v.z > pwp->spd.z)
			{
				v.z = -pwp->spd.z;
			}
			else if (pwp->spd.z < 0.0f && -v.z < pwp->spd.z)
			{
				v.z = -pwp->spd.z;
			}
		}
	}
	PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
	pwp->acc = v;
}

// FUNCTION: SADX 0x004e12a0
void PGetFriction(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_34l;
	struct csts *local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	struct NJS_POINT3 local_14;

	local_14 = mwp->acc;
	local_18 = 0.0f;
	local_1c = local_18;
	local_20 = local_1c;
	if ((twp->flag & 0x4000) != 0)
	{
		return;
	}
	if (UNKNOWN_CONDITION)
	{
		local_14.x -= pwp->floor_normal.x * pwp->p.weight;
		local_14.y -= pwp->floor_normal.y * pwp->p.weight;
		local_14.z -= pwp->floor_normal.z * pwp->p.weight;
	}
	else
	{
		local_14.x = vG.x * pwp->p.weight + local_14.x;
		local_14.y = vG.y * pwp->p.weight + local_14.y;
		local_14.z = vG.z * pwp->p.weight + local_14.z;
	}
	PConvertVector_G2P(twp, &local_14);
	if ((twp->flag & 3) != 0)
	{
		local_28 = pwp->cstsp;
		local_24 = pwp->p.max_x_spd / (pwp->p.weight / 1.4f);
		local_34l.x = local_28->anaspdv.x / local_24;
		local_34l.y = local_28->anaspdv.y / local_24;
		local_34l.z = local_28->anaspdv.z / local_24;
		local_28->anaspdv.y = 0.0f;
		local_28->anaspdv.x = 0.0f;
		local_28->anaspdv.z = 0.0f;
		PConvertVector_G2P(twp, &local_34l);
		local_14.y += local_34l.y;
		local_14.z += local_34l.z;
	}
	local_14.x = pwp->p.air_resist * pwp->spd.x + local_14.x;
	local_14.y = pwp->p.air_resist_y * pwp->spd.y + local_14.y;
	local_14.z = pwp->p.air_resist_z * pwp->spd.z + local_14.z;
	if ((twp->flag & 3) != 0)
	{
		if (pwp->spd.x == 0.0f)
		{
			local_24 = local_14.y * pwp->p.lim_frict * mwp->frict;
			if (local_14.x < local_24 && -local_24 < local_14.x)
			{
				local_14.x = 0.0f;
			}
		}
		else
		{
			if (local_14.y < 0.0f)
			{
				local_24 = local_14.y * pwp->p.grd_frict * mwp->frict;
			}
			else
			{
				local_24 = 0.0f;
			}
			if (local_14.x > 0.0f)
			{
				local_20 -= local_24;
			}
			else if (local_14.x < 0.0f)
			{
				local_20 += local_24;
			}
			local_14.x += local_20;
			if (pwp->spd.x > 0.0f && -local_14.x > pwp->spd.x)
			{
				local_14.x = -pwp->spd.x;
			}
			else if (pwp->spd.x < 0.0f && -local_14.x < pwp->spd.x)
			{
				local_14.x = -pwp->spd.x;
			}
		}
		if (pwp->spd.z == 0.0f)
		{
			local_24 = local_14.y * pwp->p.lim_frict * mwp->frict;
			if (local_14.z < local_24 && -local_24 < local_14.z)
			{
				local_14.z = 0.0f;
			}
		}
		else
		{
			if (local_14.y < 0.0f)
			{
				local_24 = local_14.y * pwp->p.grd_frict_z * mwp->frict;
			}
			else
			{
				local_24 = 0.0f;
			}
			if (local_14.z > 0.0f)
			{
				local_18 -= local_24;
			}
			else if (local_14.z < 0.0f)
			{
				local_18 += local_24;
			}
			local_14.z += local_18;
			if (pwp->spd.z > 0.0f && -local_14.z > pwp->spd.z)
			{
				local_14.z = -pwp->spd.z;
			}
			else if (pwp->spd.z < 0.0f && -local_14.z < pwp->spd.z)
			{
				local_14.z = -pwp->spd.z;
			}
		}
	}
	pwp->acc = local_14;
}

// FUNCTION: SADX 0x004e16d0
void PGetInertia(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_28;
	float local_1c;
	struct csts *local_18;
	struct NJS_POINT3 local_14;

	local_14 = mwp->acc;
	if ((twp->flag & 0x4000) != 0)
	{
		return;
	}
	if (UNKNOWN_CONDITION)
	{
		local_14.x -= pwp->floor_normal.x * pwp->p.weight;
		local_14.y -= pwp->floor_normal.y * pwp->p.weight;
		local_14.z -= pwp->floor_normal.z * pwp->p.weight;
	}
	else
	{
		local_14.x = vG.x * pwp->p.weight + local_14.x;
		local_14.y = vG.y * pwp->p.weight + local_14.y;
		local_14.z = vG.z * pwp->p.weight + local_14.z;
	}
	PConvertVector_G2P(twp, &local_14);
	if (pwp->spd.x > pwp->p.run_speed && pwp->dotp < -0.0f)
	{
		local_14.y *= -8.0f;
	}
	if ((twp->flag & 3) != 0)
	{
		local_18 = pwp->cstsp;
		local_1c = pwp->p.max_x_spd / (pwp->p.weight / 1.4f);
		local_28.x = local_18->anaspdv.x / local_1c;
		local_28.y = local_18->anaspdv.y / local_1c;
		local_28.z = local_18->anaspdv.z / local_1c;
		local_18->anaspdv.y = 0.0f;
		local_18->anaspdv.x = 0.0f;
		local_18->anaspdv.z = 0.0f;
		PConvertVector_G2P(twp, &local_28);
		local_14.y += local_28.y;
		local_14.z += local_28.z;
	}
	if ((twp->flag & 0x100) != 0)
	{
		if (pwp->dotp > 0.98)
		{
			local_14.x = pwp->p.air_resist * pwp->spd.x + local_14.x;
		}
		else
		{
			local_14.x = pwp->spd.x * -0.0002f + local_14.x;
		}
	}
	else
	{
		local_14.x = pwp->p.air_resist * pwp->spd.x + local_14.x;
	}
	local_14.y = pwp->p.air_resist_y * pwp->spd.y + local_14.y;
	local_14.z = pwp->p.air_resist_z * pwp->spd.z + local_14.z;
	pwp->acc = local_14;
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

// FUNCTION: SADX 0x004e19d0
void PGetRotation(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_38g;
	struct NJS_POINT3 local_2c;
	struct NJS_POINT3 local_20r;
	long local_10;
	long local_ci;
	long local_8g;

	if ((twp->flag & 0x4000) != 0)
	{
		return;
	}
	if ((twp->flag & 0x2000) != 0)
	{
		PGetRotationYAlongThePath(twp, mwp, pwp);
	}
	else
	{
		local_8g = PCheckPower(twp, &local_ci, 0);
		if (local_8g == 0)
		{
			if ((twp->flag & 3) != 0)
			{
				if (pwp->spd.x > 2.0f)
				{
					PRotatedByGravity(twp, mwp, pwp);
				}
				else
				{
					PRotatedByGravity(twp, mwp, pwp);
				}
				return;
			}
			else
			{
				mwp->ang_aim.y = twp->ang.y;
			}
		}
		else if ((pwp->attr & 0x20000) != 0)
		{
			local_10 = (long)(atan2((double)(perG[twp->counter.b[0]].x1 << 8), (double)(perG[twp->counter.b[0]].y1 << 8)) * 65536.0 / 6.283184);
			local_20r.x = 0.0f;
			local_20r.y = 0.0f;
			local_20r.z = -1.0f;
			njPushMatrixEx();
			njUnitMatrix(0);
			if (camera_twp->ang.y != 0)
			{
				njRotateY(0, (unsigned short)camera_twp->ang.y);
			}
			if (camera_twp->ang.x != 0)
			{
				njRotateX(0, (unsigned short)camera_twp->ang.x);
			}
			njCalcVector(0, &local_20r, &local_38g);
			njPopMatrix(1);
			njPushMatrixEx();
			njUnitMatrix(0);
			njRotate(0, &pwp->floor_normal, local_10);
			njCalcVector(0, &local_38g, &local_2c);
			njPopMatrix(1);
			local_20r.x = 1.0f;
			local_20r.y = 0.0f;
			local_20r.z = 0.0f;
			PConvertVector_P2G(twp, &local_20r);
			local_10 = VectorAngle(&local_20r, &local_2c, &pwp->floor_normal);
			mwp->ang_aim.y = twp->ang.y + local_10 & 0xffff;
			PAdjustAngleYS(twp, mwp, pwp, mwp->ang_aim.y);
		}
		else
		{
			mwp->ang_aim.y = local_ci;
		}
	}
	PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
}

// FUNCTION: SADX 0x004e1c60
void PRotatedByGravity(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_28;
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	int local_8g;

	if (pwp->nocontimer != 0)
	{
		return;
	}
	if ((pwp->attr & 0x4000) != 0)
	{
		return;
	}
	local_24 = vG;
	local_18 = mwp->spd;
	if (njScalor(&local_18) > pwp->p.jog_speed)
	{
		___njUnitVector(&local_18);
		if (njInnerProduct(&vG, &local_18) < -0.86)
		{
			return;
		}
	}
	PConvertVector_G2P(twp, &local_24);
	if (local_24.y < 0.0f && local_24.y > -0.87f)
	{
		if (local_24.x < 0.0f)
		{
			local_24.x = -local_24.x;
		}
		local_8g = (int)(atan2((double)local_24.z, (double)local_24.x) * 65536.0 / 6.283184) + twp->ang.y;
		if (local_24.z < 0.0f)
		{
			local_24.z = -local_24.z;
		}
		if ((twp->flag & 0x100) != 0)
		{
			local_28 = (long)(local_24.z * 3072.0f);
		}
		else
		{
			local_28 = (long)(local_24.z * 1536.0f);
		}
		mwp->ang_aim.y = AdjustAngle(mwp->ang_aim.y, local_8g, local_28);
	}
	else
	{
		mwp->ang_aim.y = twp->ang.y;
	}
	PAdjustAngleY(twp, mwp, pwp, mwp->ang_aim.y);
}

// FUNCTION: SADX 0x004e1e40
void PRotatedByGravityS(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_28;
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	int local_8g;

	if (pwp->nocontimer != 0)
	{
		return;
	}
	local_24 = vG;
	local_18 = mwp->spd;
	if (njScalor(&local_18) > pwp->p.jog_speed)
	{
		___njUnitVector(&local_18);
		if (njInnerProduct(&vG, &local_18) < -0.86)
		{
			return;
		}
	}
	else
	{
		return;
	}
	PConvertVector_G2P(twp, &local_24);
	if (local_24.y > -0.87f)
	{
		if (local_24.x < 0.0f)
		{
			local_24.x = -local_24.x;
		}
		local_8g = (int)(atan2((double)local_24.z, (double)local_24.x) * 65536.0 / 6.283184) + twp->ang.y;
		if (local_24.z < 0.0f)
		{
			local_24.z = -local_24.z;
		}
		if ((twp->flag & 0x100) != 0)
		{
			local_28 = (long)(local_24.z * 4096.0f * pwp->spd.x / pwp->p.jog_speed);
		}
		else
		{
			local_28 = (long)(local_24.z * 2048.0f);
		}
		mwp->ang_aim.y = AdjustAngle(mwp->ang_aim.y, local_8g, local_28);
	}
	else
	{
		mwp->ang_aim.y = twp->ang.y;
	}
	PAdjustAngleYQ(twp, mwp, pwp, mwp->ang_aim.y);
}

// FUNCTION: SADX 0x004e2010
void PRotatedByGravityAsPinball(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_LINE pl;
	struct NJS_POINT3 v;
	long local_8g;

	if (pwp->nocontimer != 0)
	{
		return;
	}
	v = vG;
	if ((twp->flag & 1) != 0)
	{
		pl.pz = 0.0f;
		pl.py = pl.pz;
		pl.px = pl.py;
		pl.vx = pwp->floor_normal.x;
		pl.vy = pwp->floor_normal.y;
		pl.vz = pwp->floor_normal.z;
		njDistanceP2PL(&vG, &pl, &v);
		if (njScalor(&v) != 0.0f)
		{
			___njUnitVector(&v);
		}
		else
		{
			v = vG;
		}
	}
	v.x = pwp->p.weight * 0.4f * v.x;
	v.y = pwp->p.weight * 0.4f * v.y;
	v.z = pwp->p.weight * 0.4f * v.z;
	njAddVector(&v, &mwp->acc);
	njAddVector(&mwp->spd, &v);
	v = mwp->spd;
	v.x *= pwp->p.air_resist;
	v.y *= pwp->p.air_resist;
	v.z *= pwp->p.air_resist;
	njAddVector(&mwp->spd, &v);
	v = mwp->spd;
	PConvertVector_G2P(twp, &v);
	pwp->spd = v;
	njAddVector(&mwp->spd, &pwp->eff);
	PLimitMaxSpeed(twp, mwp, pwp);
	PLimitMinSpeed(twp, mwp);
	v = mwp->spd;
	if (njScalor(&v) == 0.0f)
	{
		return;
	}
	___njUnitVector(&v);
	local_8g = (long)(atan2((double)v.z, (double)v.x) * 65536.0 / 6.283184);
	mwp->ang_aim.y = local_8g;
	twp->ang.y = local_8g;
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

// FUNCTION: SADX 0x004e2800
void PAdjustAngleYS(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, long angy)
{
	float local_20;
	int local_1c;
	struct NJS_POINT3 v2;
	float local_8g;

	v2 = pwp->spd;
	PConvertVector_P2G(twp, &v2);
	local_1c = 0x100;
	if (pwp->spd.x > pwp->p.dash_speed)
	{
		local_1c -= (long)(njSqrt((pwp->spd.x - pwp->p.dash_speed) / 16.0f) * 256.0f);
	}
	twp->ang.y = AdjustAngle(twp->ang.y, angy, local_1c);
	PConvertVector_G2P(twp, &v2);
	if (pwp->dotp > 0.4f)
	{
		local_8g = 0.99f;
		local_20 = 1.0f - local_8g;
	}
	else
	{
		local_8g = 0.5f;
		local_20 = 1.0f - local_8g;
	}
	pwp->spd.x = pwp->spd.x * local_8g + v2.x * local_20;
	pwp->spd.y = pwp->spd.y * local_8g + v2.y * local_20;
	pwp->spd.z = pwp->spd.z * local_8g + v2.z * local_20;
}

// FUNCTION: SADX 0x004e2950
void PGetSpeed(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_1c;
	float local_18;
	struct NJS_POINT3 v;

	local_18 = pwp->spd.x;
	pwp->spd.x += pwp->acc.x;
	local_1c = pwp->p.jog_speed * 0.87f;
	if (local_18 > 0.0f)
	{
		if (pwp->spd.x < 0.0f)
		{
			pwp->spd.x = 0.0f;
		}
		else if (PCheckPower(twp, 0, 0) == 0 && pwp->spd.x < local_1c && pwp->dotp > 0.7f)
		{
			pwp->spd.x = 0.0f;
		}
	}
	else if (local_18 < 0.0f)
	{
		if (pwp->spd.x > -0.0f)
		{
			pwp->spd.x = 0.0f;
		}
		else if (PCheckPower(twp, 0, 0) == 0 && -local_1c < pwp->spd.x && pwp->dotp > 0.7f)
		{
			pwp->spd.x = 0.0f;
		}
	}
	pwp->spd.y += pwp->acc.y;
	local_18 = pwp->spd.z;
	pwp->spd.z += pwp->acc.z;
	if (local_18 > 0.0f)
	{
		if (local_18 < local_1c && local_18 == pwp->spd.z)
		{
			pwp->spd.z = 0.0f;
		}
		else if (local_18 >= local_1c && pwp->spd.z < local_1c)
		{
			pwp->spd.z = 0.0f;
		}
	}
	else if (local_18 < 0.0f)
	{
		if (-local_1c < local_18 && local_18 == pwp->spd.z)
		{
			pwp->spd.z = 0.0f;
		}
		else if (-local_1c >= local_18 && -local_1c < pwp->spd.z)
		{
			pwp->spd.z = 0.0f;
		}
	}
	if ((pwp->shadow.Attr_top & 0x400000) != 0)
	{
		if (pwp->p.jog_speed * 0.8f <= pwp->spd.x)
		{
			pwp->spd.x += pwp->p.run_break;
		}
	}
	else if ((pwp->shadow.Attr_top & 0x400002) != 0 && (pwp->p.run_speed + pwp->p.jog_speed) * 0.5f <= pwp->spd.x)
	{
		pwp->spd.x += pwp->p.run_break;
	}
	v = pwp->spd;
	if ((pwp->attr & 0x4000) != 0)
	{
		PConvertVector_N2G(&pwp->floor_normal, &v, twp->ang.y);
	}
	else
	{
		PConvertVector_P2G(twp, &v);
	}
	mwp->spd = v;
	njAddVector(&mwp->spd, &pwp->eff);
	PLimitMaxSpeed(twp, mwp, pwp);
	PLimitMinSpeed(twp, mwp);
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

// FUNCTION: SADX 0x004e2ec0
void PLimitMinSpeed(struct taskwk *twp, struct motionwk2 *mwp)
{
	if (PCheckPower(twp, 0, 0) == 0)
	{
		if (mwp->spd.x < 0.02f && mwp->spd.x > -0.02f)
		{
			mwp->spd.x = 0.0f;
		}
		if (mwp->spd.y < 0.02f && mwp->spd.y > -0.02f)
		{
			mwp->spd.y = 0.0f;
		}
		if (mwp->spd.z < 0.02f && mwp->spd.z > -0.02f)
		{
			mwp->spd.z = 0.0f;
		}
	}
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

// FUNCTION: SADX 0x004e2fc0
void PGetSpeed1D(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_18;
	struct NJS_POINT3 v;

	local_18 = pwp->spd.x;
	pwp->spd.x += pwp->acc.x;
	if (local_18 > 0.0f)
	{
		if (pwp->spd.x < 0.0f)
		{
			pwp->spd.x = 0.0f;
		}
		else if (local_18 >= 0.1f && pwp->spd.x < 0.1f)
		{
			pwp->spd.x = 0.0f;
		}
	}
	else if (local_18 < 0.0f)
	{
		if (pwp->spd.x > -0.0f)
		{
			pwp->spd.x = 0.0f;
		}
		else if (local_18 <= -0.1f && pwp->spd.x > -0.1f)
		{
			pwp->spd.x = 0.0f;
		}
	}
	pwp->spd.y = 0.0f;
	pwp->spd.z = 0.0f;
	v = pwp->spd;
	PConvertVector_P2G(twp, &v);
	mwp->spd = v;
	PLimitMaxSpeed(twp, mwp, pwp);
}

// FUNCTION: SADX 0x004e3110
void FUN_004e3110(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	PGetPushSpeed(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x004e3130
void PGetPushSpeed(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct motionwk *local_20;
	float local_1c;
	struct task *local_18;
	struct NJS_POINT3 v;

	if (pwp->htp == 0)
	{
		local_18 = twp->cwp->hit_cwp->mytask;
	}
	else
	{
		local_18 = pwp->htp;
	}
	local_20 = local_18->mwp;
	if ((PCheckHoldObject(twp) & 0x400) == 0)
	{
		PClearSpeed(mwp, pwp);
		return;
	}
	local_1c = pwp->spd.x;
	pwp->spd.x += pwp->acc.x;
	if (local_1c > 0.0f)
	{
		if (pwp->spd.x < 0.0f)
		{
			pwp->spd.x = 0.0f;
		}
		else if (local_1c >= 0.1f && pwp->spd.x < 0.1f)
		{
			pwp->spd.x = 0.0f;
		}
	}
	else if (local_1c < 0.0f)
	{
		if (pwp->spd.x > -0.0f)
		{
			pwp->spd.x = 0.0f;
		}
		else if (local_1c <= -0.1f && pwp->spd.x > -0.1f)
		{
			pwp->spd.x = 0.0f;
		}
	}
	if (pwp->p.max_psh_spd < pwp->spd.x)
	{
		pwp->spd.x = pwp->p.max_psh_spd;
	}
	if (-pwp->p.max_psh_spd > pwp->spd.x)
	{
		pwp->spd.x = -pwp->p.max_psh_spd;
	}
	pwp->spd.y += pwp->acc.y;
	local_1c = pwp->spd.z;
	pwp->spd.z += pwp->acc.z;
	if (local_1c > 0.0f)
	{
		if (pwp->spd.z < 0.0f)
		{
			pwp->spd.z = 0.0f;
		}
		else if (local_1c >= 0.1f && pwp->spd.z < 0.1f)
		{
			pwp->spd.z = 0.0f;
		}
	}
	else if (local_1c < 0.0f)
	{
		if (pwp->spd.z > -0.0f)
		{
			pwp->spd.z = 0.0f;
		}
		else if (local_1c <= -0.1f && pwp->spd.z > -0.1f)
		{
			pwp->spd.z = 0.0f;
		}
	}
	v = pwp->spd;
	PConvertVector_P2G(twp, &v);
	mwp->spd = v;
	if (local_20 != 0)
	{
		local_20->acc.x = v.x;
		local_20->acc.y = 0.0f;
		local_20->acc.z = v.z;
	}
	PLimitMaxSpeed(twp, mwp, pwp);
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

// FUNCTION: SADX 0x004e35c0
long PSetPosition(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	int local_5c;
	int local_58p;
	struct taskwk *local_54i;
	struct colliwk *local_50k;
	float local_4cq;
	float local_48;
	struct taskwk *local_44;
	int local_40;
	struct CCL_INFO *local_3cm;
	struct CCL_INFO *local_38n;
	float local_34m;
	long local_30g;
	long local_2c;
	struct colliwk *local_28g;
	long local_24g;
	struct NJS_POINT3 local_20r;
	struct NJS_POINT3 local_14;

	local_24g = 0;
	pwp->wall_normal.z = 0.0f;
	pwp->wall_normal.y = 0.0f;
	pwp->wall_normal.x = 0.0f;
	pwp->last_attr = pwp->attr;
	pwp->attr = 0;
	if ((twp->cwp->flag & 0x10) != 0 && (twp->flag & 4) == 0 && (twp->cwp->flag & 4) != 0 && (twp->cwp->hit_cwp->info[twp->cwp->hit_num].push & 7) != 0)
	{
		local_3cm = twp->cwp->info;
		local_28g = twp->cwp->hit_cwp;
		local_44 = local_28g->mytask->twp;
		local_38n = local_28g->info + twp->cwp->hit_num;
		local_20r = mwp->spd;
		CCL_GetHitFaceNormal(twp, &local_14);
		pwp->wall_normal = local_14;
		if (njScalor(&local_14) == 0.0f)
		{
			local_14.x = 0.0f;
			local_14.y = 0.0f;
			local_14.z = 0.0f;
		}
		else
		{
			___njUnitVector(&local_14);
		}
		if (njScalor(&local_20r) == 0.0f)
		{
			local_20r.x = 0.0f;
			local_20r.y = 0.0f;
			local_20r.z = 0.0f;
		}
		else
		{
			___njUnitVector(&local_20r);
		}
		local_34m = njInnerProduct(&local_20r, &local_14);
		if (pwp->spd.x >= 15.0f)
		{
			local_24g = 2;
			PClearSpeed(mwp, pwp);
		}
		else if (pwp->spd.x >= pwp->p.crash_speed && local_34m < -0.98f)
		{
			local_24g = 2;
			mwp->spd.z = 0.0f;
			mwp->spd.x = 0.0f;
		}
		else if (pwp->spd.x >= pwp->p.run_speed && local_34m < 0.0f)
		{
			local_24g = 1;
			if ((FUN_004da420((int)twp, twp->cwp->hit_num) == 0 || FUN_004da420((int)twp, twp->cwp->hit_num) == 1) && local_38n->a > local_3cm->a && (local_38n->damage & 3) <= (local_3cm->damage & 0xc) >> 2)
			{
				local_4cq = local_3cm->a + local_38n->a;
				local_48 = njSqrt(local_20r.x * local_20r.x + local_20r.z * local_20r.z);
				local_2c = (long)(acos((double)(local_48 / local_4cq)) * 65536.0 / 6.283184);
				local_40 = (int)(atan2((double)local_14.z, (double)local_14.x) * 65536.0 / 6.283184) + 0x8000;
				local_30g = (long)(atan2((double)local_20r.z, (double)local_20r.x) * 65536.0 / 6.283184);
				if (SubAngle(local_40, local_30g) < 0)
				{
					local_2c = 0x10000 - local_2c;
				}
				njPushMatrixEx();
				njUnitMatrix(0);
				if (-local_2c != 0)
				{
					njRotateY(0, (unsigned short)-local_2c);
				}
				local_20r = mwp->spd;
				njCalcVector(0, &local_20r, &local_14);
				njPopMatrix(1);
				twp->ang.y += local_2c;
				mwp->spd.x = local_14.x;
				mwp->spd.z = local_14.z;
			}
			else if (FUN_004da420((int)twp, twp->cwp->hit_num) == 3 && FUN_004da420((int)twp, twp->cwp->hit_num) == 4)
			{
				if ((twp->cwp->flag & 0x10) != 0 && (twp->flag & 4) == 0 && (twp->cwp->hit_cwp->info[twp->cwp->hit_num].attr & 0x2000) == 0 && (twp->cwp->flag & 4) != 0)
				{
					mwp->spd.z = 0.0f;
					mwp->spd.x = 0.0f;
				}
				else
				{
					RunAlongCCollisionP(twp, mwp, pwp);
				}
			}
		}
		else
		{
			local_24g = 1;
			if (local_34m < 0.0f)
			{
				if ((PCheckHoldObject(twp) & 0x400) != 0)
				{
					mwp->spd.x = -pwp->spd.x * local_14.x;
					mwp->spd.z = -pwp->spd.x * local_14.z;
				}
				else if ((twp->cwp->flag & 0x10) != 0 && (twp->flag & 4) == 0 && (twp->cwp->hit_cwp->info[twp->cwp->hit_num].attr & 0x2000) == 0 && (twp->cwp->flag & 4) != 0)
				{
					local_20r.x += local_14.x;
					local_20r.y = 0.0f;
					local_20r.z += local_14.z;
					if (njScalor(&local_20r) != 0.0f)
					{
						___njUnitVector(&local_20r);
						mwp->spd.x = pwp->spd.x * local_20r.x;
						mwp->spd.z = pwp->spd.x * local_20r.z;
					}
					else
					{
						mwp->spd.x = 0.0f;
						mwp->spd.z = 0.0f;
					}
				}
				else
				{
					RunAlongCCollisionP(twp, mwp, pwp);
				}
			}
		}
	}
	else if ((twp->cwp->flag & 1) != 0)
	{
		do
		{
			if (twp == 0 || twp->cwp == 0)
			{
				break;
			}
			local_50k = twp->cwp->hit_cwp;
			if (local_50k == 0 || local_50k->mytask == 0)
			{
				break;
			}
			if (local_50k->nbHit == 0)
			{
				break;
			}
			if ((unsigned char)IsSafeTask(local_50k->mytask) == 0)
			{
				break;
			}
			local_54i = local_50k->mytask->twp;
			if (local_54i == 0 || local_54i->id != 0xc)
			{
				break;
			}
			if ((twp->flag & 1) == 0 || pwp->spd.y > 0.0f || (pwp->spd.x < pwp->p.run_speed && (twp->flag & 0x100) == 0))
			{
				break;
			}
			if (DiffAngle(0x4000 - twp->ang.y, local_54i->ang.y) < 0x3000)
			{
				local_24g = 3;
				PClearSpeed(mwp, pwp);
			}
		} while (0);
	}
	if ((twp->flag & 2) != 0)
	{
		local_58p = FUN_004e4110(twp, mwp, pwp);
		if (local_24g == 0)
		{
			local_24g = local_58p;
		}
		if ((twp->flag & 1) == 0)
		{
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
				njRotateY(0, (unsigned short)-twp->ang.y);
			}
			local_20r.z = 0.0f;
			local_20r.x = local_20r.z;
			local_20r.y = 1.0f;
			njCalcVector(0, &local_20r, &local_14);
			pwp->floor_normal = local_14;
			local_20r.z = 0.0f;
			local_20r.x = local_20r.z;
			local_20r.y = -0.5f;
			njCalcVector(0, &local_20r, &local_14);
			njPopMatrix(1);
			twp->pos.y += local_14.y;
			mwp->spd.y = 0.0f;
			return local_24g;
		}
	}
	else
	{
		local_5c = FUN_004e4110(twp, mwp, pwp);
		if (local_24g == 0)
		{
			local_24g = local_5c;
		}
	}
	return local_24g;
}

// FUNCTION: SADX 0x004e3e70
void RunAlongCCollisionP(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_84;
	float local_78;
	struct NJS_POINT3 local_74;
	struct NJS_POINT3 local_68n;
	struct NJS_LINE local_5c;
	struct NJS_LINE local_44;
	struct NJS_LINE local_2c;
	struct NJS_POINT3 local_14;

	if ((twp->flag & 3) == 0)
	{
		return;
	}
	if (njScalor(&mwp->spd) < 1.0f)
	{
		return;
	}
	if ((twp->cwp->flag & 0x10) != 0 && (twp->flag & 4) == 0 && (twp->cwp->flag & 4) != 0)
	{
		CCL_GetHitFaceNormal(twp, &local_14);
		pwp->wall_normal = local_14;
		if (njScalor(&local_14) == 0.0f)
		{
			local_14.x = 0.0f;
			local_14.y = 0.0f;
			local_14.z = 0.0f;
		}
		else
		{
			___njUnitVector(&local_14);
		}
		local_2c.px = 0.0f;
		local_2c.py = 0.0f;
		local_2c.pz = 0.0f;
		local_2c.vx = pwp->wall_normal.x;
		local_2c.vy = pwp->wall_normal.y;
		local_2c.vz = pwp->wall_normal.z;
		local_5c.px = 0.0f;
		local_5c.py = 0.0f;
		local_5c.pz = 0.0f;
		local_5c.vx = pwp->floor_normal.x;
		local_5c.vy = pwp->floor_normal.y;
		local_5c.vz = pwp->floor_normal.z;
		njDistancePL2PL(&local_2c, &local_5c, &local_44);
		local_68n = mwp->spd;
		if (njScalor(&local_68n) != 0.0f)
		{
			___njUnitVector(&local_68n);
		}
		if (njInnerProduct((struct NJS_POINT3 *)&local_44.vx, &local_68n) < 0.0f)
		{
			local_44.vx = -local_44.vx;
			local_44.vy = -local_44.vy;
			local_44.vz = -local_44.vz;
		}
		local_78 = njScalor(&mwp->spd);
		local_84 = mwp->spd;
		mwp->spd.x = local_78 * local_44.vx;
		mwp->spd.y = local_78 * local_44.vy;
		mwp->spd.z = local_78 * local_44.vz;
		local_74 = mwp->spd;
		___njUnitVector(&local_84);
		___njUnitVector(&local_74);
		twp->ang.y -= VectorAngle(&local_84, &local_74, &pwp->floor_normal);
		if (DiffAngle(mwp->ang_aim.y, twp->ang.y) > 0x6000)
		{
			twp->ang.y += 0x8000;
		}
		mwp->ang_aim.y = twp->ang.y;
	}
}

// FUNCTION: SADX 0x004e4110
int FUN_004e4110(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	if (((ssStageNumber << 8) | ssActNumber) == 0x902 || ((ssStageNumber << 8) | ssActNumber) == 0x903)
	{
		return PSGCollisionPinball(param_1, param_2, param_3);
	}
	else
	{
		return PSGCollision(param_1, param_2, param_3);
	}
}

// FUNCTION: SADX 0x004e4180
long PSGCollision(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_700j;
	float local_6fcg;
	struct _OBJ_LANDCOLL local_6f8j;
	float local_6ecg;
	float local_6e8p;
	struct coliparapool *local_6e4g;
	struct NJS_LINE local_6e0j;
	struct NJS_POINT3 local_6c8k;
	float local_6bcg;
	struct Angle3 local_6b8h;
	int local_6acm;
	int local_6a8n;
	long local_6a4k;
	long local_6a0o;
	struct NJS_POINT3 local_69c;
	struct NJS_POINT3 local_690q;
	float local_684h;
	float local_680k;
	long local_67cl;
	struct _OBJ_LANDCOLL *local_678h;
	int local_674p;
	struct task *local_670p;
	struct Angle3 local_66cl;
	int local_660j;
	struct _OBJ_LANDCOLL local_65ch[64];
	int local_358o;
	struct _OBJ_LANDCOLL local_354k[64];
	struct obj *local_54q;
	long local_50t;
	struct NJS_POINT3 local_4c;
	struct _OBJ_LANDCOLL *local_40g;
	struct NJS_POINT3 local_3ci;
	struct Angle3 local_30;
	struct csts *local_24s;
	struct NJS_POINT3 local_20h;
	struct NJS_POINT3 local_14m;

	local_24s = pwp->cstsp;
	local_50t = 0;
	kaidan = 0;
	local_30.y = pwp->flag;
	pwp->flag = twp->flag;
	twp->flag &= ~1;
	local_24s->tnorm.z = 0.0f;
	local_24s->tnorm.x = 0.0f;
	local_24s->tnorm.y = 1.0f;
	local_24s->angx = twp->ang.x;
	local_24s->angz = twp->ang.z;
	local_20h.z = 0.0f;
	local_20h.x = local_20h.z;
	local_20h.y = pwp->p.height / 2.0f;
	local_3ci = local_20h;
	if ((pwp->last_attr & 0x4000) != 0)
	{
		PConvertVector_N2G(&pwp->floor_normal, &local_24s->tnorm, twp->ang.y);
		PConvertVector_N2G(&pwp->floor_normal, &local_20h, twp->ang.y);
		PSSGCollisionGetCenterAndError(mwp, pwp, local_24s, &local_3ci);
		PConvertVector_N2G(&pwp->floor_normal, &local_3ci, twp->ang.y);
	}
	else
	{
		PConvertVector_P2G(twp, &local_24s->tnorm);
		PConvertVector_P2G(twp, &local_20h);
		PSSGCollisionGetCenterAndError(mwp, pwp, local_24s, &local_3ci);
		PConvertVector_P2G(twp, &local_3ci);
	}
	local_24s->pos.x = twp->pos.x + local_3ci.x;
	local_24s->pos.y = twp->pos.y + local_3ci.y;
	local_24s->pos.z = twp->pos.z + local_3ci.z;
	local_24s->radius = pwp->p.height * 0.5f;
	local_24s->spd = mwp->spd;
	local_4c = twp->pos;
	CL_ColPolListUpNear(local_24s);
	if (numLandCollList == 0)
	{
		twp->pos.x += mwp->spd.x;
		twp->pos.y += mwp->spd.y;
		twp->pos.z += mwp->spd.z;
		PSSGCollisionGetLandFriction(twp, mwp, pwp, 0);
		pwp->ttp = 0;
		pwp->lclop = 0;
		return local_50t;
	}
	local_358o = 0;
	local_660j = 0;
	local_40g = LandCollList;
	local_54q = 0;
	local_66cl.z = 0;
	local_30.z = 0;
	for (local_30.x = 0; local_30.x < numLandCollList; local_30.x++, local_40g++)
	{
		if ((local_40g->slAttribute & 0x400002) != 0 && twp->counter.b[1] != 6)
		{
			continue;
		}
		else if (local_40g->pTask == 0 || local_40g->pTask->twp == 0 || (local_40g->pTask->twp->flag & 0x100) != 0)
		{
			if (CL_ColPolCheckTouchRe(local_24s, local_40g->pObject, local_40g->slAttribute) != 0)
			{
				if ((pwp->flag & 3) != 0)
				{
					if (PSSGCollisionCheckWall(twp, mwp, pwp, local_24s, local_40g->slAttribute) == 1)
					{
						local_660j = 1;
						local_66cl.z = local_30.z;
					}
				}
				else if (PSSGCollisionCheckGround(twp, mwp, pwp, local_24s) == 1)
				{
					local_660j = 1;
					local_66cl.z = local_30.z;
				}
			}
			local_354k[local_30.z] = *local_40g;
			local_30.z++;
			if ((local_40g->slAttribute & 0x4000) != 0)
			{
				kaidan = 1;
			}
		}
	}
	if (local_30.z == 0)
	{
		twp->pos.x += mwp->spd.x;
		twp->pos.y += mwp->spd.y;
		twp->pos.z += mwp->spd.z;
		PSSGCollisionGetLandFriction(twp, mwp, pwp, 0);
		pwp->ttp = 0;
		pwp->lclop = 0;
		return local_50t;
	}
	if (EV_CheckCansel() != 0)
	{
		kaidan = 0;
	}
	local_30.x = 0;
	if (local_660j == 1)
	{
		local_65ch[0] = local_354k[local_66cl.z];
		local_30.x++;
	}
	if (pwp->ttp != 0)
	{
		for (local_66cl.y = 0; local_66cl.y < local_30.z; local_66cl.y++)
		{
			if (local_660j == 1 && local_66cl.y == local_66cl.z)
			{
				local_660j = 0;
			}
			else if (pwp->lclop == local_354k[local_66cl.y].pObject)
			{
				local_65ch[local_30.z - 1] = local_354k[local_66cl.y];
			}
			else
			{
				local_65ch[local_30.x] = local_354k[local_66cl.y];
				local_30.x++;
			}
		}
	}
	else
	{
		for (local_66cl.x = local_30.z - 1; local_66cl.x >= 0; local_66cl.x--)
		{
			if (local_660j == 1 && local_66cl.x == local_66cl.z)
			{
				local_660j = 0;
			}
			else if (pwp->lclop == local_354k[local_66cl.x].pObject)
			{
				local_65ch[local_30.z - 1] = local_354k[local_66cl.x];
			}
			else
			{
				local_65ch[local_30.x] = local_354k[local_66cl.x];
				local_30.x++;
			}
		}
	}
	local_24s->pos.x = twp->pos.x + local_3ci.x;
	local_24s->pos.y = twp->pos.y + local_3ci.y;
	local_24s->pos.z = twp->pos.z + local_3ci.z;
	local_24s->spd = mwp->spd;
	pwp->ttp = 0;
	local_40g = local_65ch;
	for (local_30.x = 0; local_30.x < local_30.z; local_30.x++)
	{
		local_678h = local_40g + local_30.x;
		local_670p = local_678h->pTask;
		if (CL_ColPolCheckTouchRe(local_24s, local_678h->pObject, local_678h->slAttribute) == 0)
		{
			continue;
		}
		local_674p = 1;
		if ((twp->flag & 1) != 0 && local_54q != local_678h->pObject)
		{
			if (kaidan == 1)
			{
				local_14m.x = local_24s->onpoly.x + local_24s->anaspdh.x - twp->pos.x;
				local_14m.y = local_24s->onpoly.y + local_24s->anaspdh.y - twp->pos.y;
				local_14m.z = local_24s->onpoly.z + local_24s->anaspdh.z - twp->pos.z;
			}
			else
			{
				local_14m.x = local_24s->pshbk.x + local_24s->anaspdh.x - local_20h.x - twp->pos.x;
				local_14m.y = local_24s->pshbk.y + local_24s->anaspdh.y - local_20h.y - twp->pos.y;
				local_14m.z = local_24s->pshbk.z + local_24s->anaspdh.z - local_20h.z - twp->pos.z;
			}
			local_680k = njScalor(&local_14m);
			if (local_680k != 0.0f)
			{
				___njUnitVector(&local_14m);
				local_684h = njInnerProduct(&local_14m, &local_24s->normal2);
				if (local_684h < -0.2f || local_680k > pwp->p.height)
				{
					local_674p = 0;
				}
			}
		}
		local_674p |= 4;
		do
		{
			if ((twp->flag & 3) == 0 || (twp->flag & 0x2000) != 0)
			{
				break;
			}
			local_690q.x = local_24s->onpoly.x + local_24s->anaspdh.x - local_24s->pos.x;
			if (kaidan != 0)
			{
				local_690q.y = 0.0f;
			}
			else
			{
				local_690q.y = local_24s->onpoly.y + local_24s->anaspdh.y - local_24s->pos.y;
			}
			local_690q.z = local_24s->onpoly.z + local_24s->anaspdh.z - local_24s->pos.z;
			if (njScalor(&local_690q) != 0.0f)
			{
				___njUnitVector(&local_690q);
			}
			else
			{
				break;
			}
			if (pwp->spd.x >= 0.0f)
			{
				local_69c.x = 1.0f;
			}
			else
			{
				local_69c.x = -1.0f;
			}
			local_69c.y = 0.0f;
			local_69c.z = 0.0f;
			PConvertVector_P2G(twp, &local_69c);
			if (kaidan != 0 && fabs(local_69c.y) == 1.0f)
			{
				break;
			}
			___njUnitVector(&local_69c);
			if (njInnerProduct(&local_690q, &local_69c) < -0.4f)
			{
				local_674p &= ~4;
			}
		} while (0);
		local_67cl = VectorAngle(&local_24s->tnorm, &local_24s->normal2, 0);
		if (local_67cl > 0x2c00)
		{
			PSSGCheckFloorCollision(twp, local_24s, local_678h);
			local_67cl = VectorAngle(&local_24s->tnorm, &local_24s->normal2, 0);
			local_674p |= 2;
		}
		if ((twp->flag & 2) == 0 && (local_678h->slAttribute & 0x200040) == 0 && ((local_67cl <= 0x2c00 && (local_674p & 5) == 5) || njInnerProduct(&vG, &local_24s->tnorm) > njInnerProduct(&vG, &local_24s->normal2) || ((local_678h->slAttribute & 0x4000) != 0 && (local_674p & 5) == 5)) && ((local_30.y & 3) == 0 || (pwp->flag & 3) != 0) && (!(njInnerProduct(&vG, &local_24s->normal2) > 0.0f) || (pwp->flag & 3) != 0) && ((local_674p & 2) != 0 || PSSGCheckFloorCollision(twp, local_24s, local_678h) != 0) && (twp->counter.b[1] != 7 || twp->mode != 0x30))
		{
			if (njScalor(&mwp->spd) >= pwp->p.run_speed && (local_678h->slAttribute & 0x4000) == 0)
			{
				local_14m = mwp->spd;
				___njUnitVector(&local_14m);
				if (njInnerProduct(&local_14m, &local_24s->normal2) > 0.52f)
				{
					local_50t = PSSGCollisionedWall(twp, mwp, pwp, local_24s, &local_4c, &local_20h, local_50t, local_678h->slAttribute);
					continue;
				}
			}
			if (pwp->spd.y <= 0.0f || (pwp->spd.y > 0.0f && (pwp->flag & 3) == 0))
			{
				local_358o = 1;
				local_54q = local_678h->pObject;
				local_6a0o = PSSGCollisionGetAngleAlongWall(twp, mwp, pwp, local_24s, local_678h->slAttribute);
				if (local_6a0o != 0)
				{
					if (local_50t == 0)
					{
						local_50t = local_6a0o;
					}
					else if (local_6a0o == 2)
					{
						local_50t = local_6a0o;
					}
				}
				if ((local_678h->slAttribute & 0x4000) != 0)
				{
					twp->ang.z = 0;
					twp->ang.x = 0;
				}
				else if ((local_678h->slAttribute & 0x2001c) != 0 || (pwp->flag & 0x2000) != 0)
				{
					PGetAngleXZFromNormal(local_24s->normal2.x, local_24s->normal2.y, local_24s->normal2.z, &local_24s->angx, &local_24s->angz);
					if (mwp->spd.x != 0.0f || mwp->spd.z != 0.0f || (pwp->flag & 1) == 0 || njInnerProduct(&vG, &local_24s->normal2) < njInnerProduct(&vG, &local_24s->tnorm))
					{
						PSSGCollisionAdjustAngleXZ(twp, pwp, local_24s);
					}
				}
				else
				{
					local_24s->angx = (long)(asin((double)local_24s->normal2.z) * 65536.0 / 6.283184);
					if (local_24s->normal2.y >= 0.0f)
					{
						local_24s->angz = -((int)(asin((double)local_24s->normal2.x) * 65536.0 / 6.283184));
					}
					else
					{
						local_24s->angz = (int)(asin((double)local_24s->normal2.x) * 65536.0 / 6.283184) + 0x8000;
					}
					if (mwp->spd.x != 0.0f || mwp->spd.z != 0.0f || (pwp->flag & 1) == 0 || njInnerProduct(&vG, &local_24s->normal2) < njInnerProduct(&vG, &local_24s->tnorm))
					{
						local_6a4k = (long)(asin((double)local_24s->normal2.z) * 65536.0 / 6.283184);
						local_6a8n = -((int)(asin((double)local_24s->normal2.x) * 65536.0 / 6.283184));
						if (local_24s->normal2.y < 0.0f)
						{
							local_6acm = 0x8000 - local_6a4k;
							local_6b8h.y = 0x8000 - local_6a8n;
							local_6b8h.z = DiffAngle(twp->ang.x, local_6acm);
							local_6b8h.x = DiffAngle(twp->ang.z, local_6b8h.y);
							if (local_6b8h.z < local_6b8h.x)
							{
								local_24s->angx = local_6acm;
								local_24s->angz = local_6a8n;
							}
							else
							{
								local_24s->angx = local_6a4k;
								local_24s->angz = local_6b8h.y;
							}
						}
						PSSGCollisionAdjustAngleXZ(twp, pwp, local_24s);
					}
				}
				if (local_50t == 0)
				{
					local_24s->tnorm.z = 0.0f;
					local_24s->tnorm.x = 0.0f;
					local_24s->tnorm.y = 1.0f;
					local_24s->angx = twp->ang.x;
					local_24s->angz = twp->ang.z;
					if ((local_678h->slAttribute & 0x4000) != 0)
					{
						PConvertVector_N2G(&local_24s->normal2, &local_24s->tnorm, twp->ang.y);
					}
					else
					{
						PConvertVector_P2G(twp, &local_24s->tnorm);
					}
					local_20h.z = 0.0f;
					local_20h.x = local_20h.z;
					local_20h.y = pwp->p.height / 2.0f;
					local_3ci = local_20h;
					if ((local_678h->slAttribute & 0x4000) != 0)
					{
						PConvertVector_N2G(&local_24s->normal2, &local_20h, twp->ang.y);
					}
					else
					{
						PConvertVector_P2G(twp, &local_20h);
					}
					PSSGCollisionGetCenterAndError(mwp, pwp, local_24s, &local_3ci);
					if ((local_678h->slAttribute & 0x4000) != 0)
					{
						PConvertVector_N2G(&local_24s->normal2, &local_3ci, twp->ang.y);
					}
					else
					{
						PConvertVector_P2G(twp, &local_3ci);
					}
				}
				mwp->ang_aim.x = local_24s->angx;
				mwp->ang_aim.z = local_24s->angz;
				pwp->floor_normal = local_24s->normal2;
				if ((local_678h->slAttribute & 0x4000) != 0)
				{
					local_14m = local_24s->anaspdh;
					if (njScalor(&local_14m) != 0.0f)
					{
						local_6bcg = njScalor(&local_24s->spd);
						___njUnitVector(&local_14m);
						local_24s->anaspdh.x = local_14m.x * local_6bcg;
						local_24s->anaspdh.y = local_14m.y * local_6bcg;
						local_24s->anaspdh.z = local_14m.z * local_6bcg;
					}
				}
				if (UNKNOWN_CONDITION)
				{
					___njUnitVector(&local_24s->anaspdh);
					local_6e8p = njScalor(&local_24s->spd);
					local_6ecg = local_6e8p - 2.1f;
					local_24s->spd.x = local_24s->anaspdh.x * local_6ecg;
					local_24s->spd.y = local_24s->anaspdh.y * local_6ecg;
					local_24s->spd.z = local_24s->anaspdh.z * local_6ecg;
					local_6e8p = 2.1f;
					local_24s->anaspdh.x *= local_6e8p;
					local_24s->anaspdh.y *= local_6e8p;
					local_24s->anaspdh.z *= local_6e8p;
					local_6f8j = local_40g[local_30.z - 1];
					local_40g[local_30.z - 1] = local_40g[local_30.x];
					local_40g[local_30.x] = local_6f8j;
					local_30.x = -1;
				}
				else
				{
					local_24s->spd.z = 0.0f;
					local_24s->spd.y = 0.0f;
					local_24s->spd.x = 0.0f;
				}
				local_24s->pos.x = local_24s->pshbk.x + local_24s->anaspdh.x;
				local_24s->pos.y = local_24s->pshbk.y + local_24s->anaspdh.y;
				local_24s->pos.z = local_24s->pshbk.z + local_24s->anaspdh.z;
				local_6e4g = &colihitdat[local_24s->selected_nmb];
				local_6e0j.vx = local_24s->tnorm.x;
				local_6e0j.vy = local_24s->tnorm.y;
				local_6e0j.vz = local_24s->tnorm.z;
				local_6e0j.px = local_6e4g->paras.onpoly.x;
				local_6e0j.py = local_6e4g->paras.onpoly.y;
				local_6e0j.pz = local_6e4g->paras.onpoly.z;
				njDistanceP2PL(&local_24s->pos, &local_6e0j, &local_6c8k);
				local_24s->pos.x = local_20h.x + local_6c8k.x;
				local_24s->pos.y = local_20h.y + local_6c8k.y;
				local_24s->pos.z = local_20h.z + local_6c8k.z;
				if (local_670p != 0)
				{
					pwp->ttp = local_670p;
					PSSGCollisionForceWorkEffect(twp, pwp, local_24s, &local_20h);
				}
				else
				{
					pwp->ttp = 0;
				}
				local_14m.x = local_24s->pos.x - local_20h.x;
				local_14m.y = local_24s->pos.y - local_20h.y;
				local_14m.z = local_24s->pos.z - local_20h.z;
				local_6fcg = njSqrt((twp->pos.x - local_14m.x) * (twp->pos.x - local_14m.x) + (twp->pos.y - local_14m.y) * (twp->pos.y - local_14m.y) + (twp->pos.z - local_14m.z) * (twp->pos.z - local_14m.z));
				if ((local_670p != 0 || pwp->spd.x != 0.0f || pwp->spd.z != 0.0f || local_6fcg > 1.0f || wall_check != 0) && (local_6fcg > 0.0001f || wall_check != 0))
				{
					twp->pos = local_14m;
				}
				if (pwp->spd.x >= 1.85f || pwp->spd.x <= -1.85f || njInnerProduct(&vG, &local_24s->tnorm) < -0.34f || (local_678h->slAttribute & 0x4000) != 0)
				{
					twp->flag |= 1;
					PSSGCollisionGetLandFriction(twp, mwp, pwp, local_678h->slAttribute);
				}
				else if ((pwp->spd.x >= 1.16f || pwp->spd.x <= -1.16f) && njInnerProduct(&vG, &local_24s->tnorm) < -0.34f)
				{
					twp->flag |= 1;
					PSSGCollisionGetLandFriction(twp, mwp, pwp, local_678h->slAttribute);
				}
				else
				{
					PSSGCollisionGetLandFriction(twp, mwp, pwp, 0);
					if (pwp->spd.x > 0.0f)
					{
						FUN_004e6b90((int)twp, (int)mwp, (int)local_24s);
					}
				}
			}
			else
			{
				local_50t = PSSGCollisionedWall(twp, mwp, pwp, local_24s, &local_4c, &local_20h, local_50t, local_678h->slAttribute);
				continue;
			}
		}
		else
		{
			local_50t = PSSGCollisionedWall(twp, mwp, pwp, local_24s, &local_4c, &local_20h, local_50t, local_678h->slAttribute);
		}
	}
	if (local_358o != 1)
	{
		local_700j = 0.0f;
		if ((pwp->flag & 1) != 0 && (pwp->flag & 0x4000) == 0 && (PCheckPower(twp, 0, &local_700j) == 0 || (local_700j <= 0.9f && pwp->nocontimer == 0)) && pwp->spd.y <= 0.0f && pwp->spd.x <= pwp->p.run_speed && (pwp->last_attr & 0x1c) == 0 && pwp->dotp > 0.7f)
		{
			twp->pos.x -= mwp->spd.x * 0.5f;
			twp->pos.y -= mwp->spd.y * 0.5f;
			twp->pos.z -= mwp->spd.z * 0.5f;
			mwp->spd.x = 0.0f;
			mwp->spd.y = 0.0f;
			mwp->spd.z = 0.0f;
		}
		else
		{
			twp->pos.x += local_24s->spd.x;
			twp->pos.y += local_24s->spd.y;
			twp->pos.z += local_24s->spd.z;
		}
		PSSGCollisionGetLandFriction(twp, mwp, pwp, 0);
	}
	else
	{
		pwp->lclop = local_54q;
		twp->pos.x += local_24s->spd.x;
		twp->pos.y += local_24s->spd.y;
		twp->pos.z += local_24s->spd.z;
	}
	return local_50t;
}

// FUNCTION: SADX 0x004e5a70
long PSSGCheckFloorCollision(struct taskwk *twp, struct csts *cp, struct _OBJ_LANDCOLL *clp)
{
	float local_c8;
	struct playerwk *local_c4;
	long local_c0;
	struct csts c_buff;
	struct NJS_POINT3 local_30;
	struct motionwk2 *local_24s;
	struct NJS_POINT3 local_20h;
	struct NJS_POINT3 local_14m;

	local_24s = playermwp[twp->counter.b[0]];
	local_c4 = playerpwp[twp->counter.b[0]];
	c_buff = *cp;
	local_30.z = 0.0f;
	local_30.x = local_30.z;
	local_30.y = 4.0f;
	if (kaidan != 0 && twp->counter.b[0] == 5)
	{
		local_30.y = AMYCENTER;
	}
	PSSGCollisionGetCenterAndError(local_24s, local_c4, cp, &local_30);
	if (kaidan == 0 || (twp->flag & 0x2000) != 0)
	{
		PConvertVector_P2G(twp, &local_30);
	}
	else
	{
		PConvertVector_N2G(&cp->normal2, &local_30, twp->ang.y);
	}
	local_20h.z = 0.0f;
	local_20h.x = local_20h.z;
	local_20h.y = cp->radius;
	if (kaidan != 0 && twp->counter.b[0] == 5)
	{
		local_20h.y = AMYRADIUS;
	}
	if (kaidan == 0 || (twp->flag & 0x2000) != 0)
	{
		PConvertVector_P2G(twp, &local_20h);
	}
	else
	{
		PConvertVector_N2G(&cp->normal2, &local_20h, twp->ang.y);
	}
	if (kaidan == 0 || (twp->flag & 0x2000) != 0)
	{
		if (twp->counter.b[0] == 7)
		{
			cp->pos.x = cp->onpoly.x + local_30.x;
			cp->pos.y = cp->onpoly.y + local_30.y;
			cp->pos.z = cp->onpoly.z + local_30.z;
		}
		else
		{
			cp->pos.x = cp->pshbk.x - cp->pos.x + twp->pos.x + local_30.x;
			cp->pos.y = cp->pshbk.y - cp->pos.y + twp->pos.y + local_30.y;
			cp->pos.z = cp->pshbk.z - cp->pos.z + twp->pos.z + local_30.z;
		}
	}
	else if ((clp->slAttribute & 0x4000) != 0)
	{
		cp->pos.x = cp->anaspdh.x + cp->pshbk.x - local_20h.x + local_30.x;
		cp->pos.y = cp->anaspdh.y + cp->pshbk.y - local_20h.y + local_30.y;
		cp->pos.z = cp->anaspdh.z + cp->pshbk.z - local_20h.z + local_30.z;
		cp->spd.z = 0.0f;
		cp->spd.y = 0.0f;
		cp->spd.x = 0.0f;
	}
	else
	{
		cp->pos.x = cp->pshbk.x - local_20h.x + local_30.x;
		cp->pos.y = cp->pshbk.y - local_20h.y + local_30.y;
		cp->pos.z = cp->pshbk.z - local_20h.z + local_30.z;
		local_c0 = VectorAngle(&cp->tnorm, &cp->normal2, 0);
		if (local_c0 >= 0x2c00)
		{
			local_14m = cp->anaspdh;
			if (njScalor(&local_14m) >= 1.0f)
			{
				___njUnitVector(&local_14m);
				local_c8 = njScalor(&cp->spd);
				cp->spd.x = local_14m.x * local_c8;
				cp->spd.y = local_14m.y * local_c8;
				cp->spd.z = local_14m.z * local_c8;
			}
		}
	}
	if (local_c4->spd.x >= local_c4->p.dash_speed || (local_c4->last_attr & 0x4000) != 0 || (local_c4->spd.y <= 0.0f && (clp->slAttribute & 0x4000) != 0))
	{
		cp->radius = 5.1f;
	}
	else if (local_c4->spd.x >= local_c4->p.jog_speed && local_c4->spd.x <= local_c4->p.dash_speed)
	{
		cp->radius = (local_c4->spd.x - local_c4->p.jog_speed) / (local_c4->p.dash_speed - local_c4->p.jog_speed) + 4.1f;
	}
	else if (local_c4->spd.x < local_c4->p.jog_speed)
	{
		cp->radius = 4.1f;
	}
	else
	{
		cp->radius = 4.1f;
	}
	if (twp->counter.b[0] == 7)
	{
		cp->radius += 0.3f;
	}
	if (debug_c_colli >= 0)
	{
		njPushMatrix(0);
		FUN_0067d830(0, cp->pos.x, cp->pos.y, cp->pos.z);
		SetMaterial(0.1f, 1.0f, 0.4f, 0.8f);
		FUN_0067d2d0(0, 0.41f, 0.41f, 0.41f);
		___dsDrawObject(object_sphere01);
		ResetMaterial();
		njPopMatrix(1);
	}
	if (CL_ColPolCheckTouchRe(cp, clp->pObject, clp->slAttribute) == 0)
	{
		*cp = c_buff;
		return 0;
	}
	local_c0 = VectorAngle(&cp->tnorm, &cp->normal2, 0);
	if ((local_c0 <= 0x2c00 || njInnerProduct(&vG, &cp->tnorm) > njInnerProduct(&vG, &cp->normal2) || (clp->slAttribute & 0x4000) != 0) && (!(njInnerProduct(&vG, &cp->normal2) > 0.0f) || (local_c4->flag & 3) != 0))
	{
		cp->radius = c_buff.radius;
		cp->spd = c_buff.spd;
	}
	else
	{
		*cp = c_buff;
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x004e60d0
long PSSGCollisionedWall(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *last_pos, struct NJS_POINT3 *center, long ret, long attr)
{
	float local_20;
	float local_1c;
	long local_18;
	struct NJS_POINT3 w;

	pwp->wall_normal = cp->normal2;
	if ((twp->flag & 1) != 0)
	{
		w.x = last_pos->x - twp->pos.x;
		w.y = last_pos->y - twp->pos.y;
		w.z = last_pos->z - twp->pos.z;
		if (njScalor(&w) != 0.0f)
		{
			___njUnitVector(&w);
			local_18 = VectorAngle(&w, &cp->normal2, 0);
			if ((attr & 0x200000) != 0)
			{
				if (local_18 <= 0x4000)
				{
					ret = 1;
					PSRunAlongWall(twp, pwp, cp, &w);
				}
				else
				{
					return ret;
				}
			}
			else if (pwp->spd.x >= 15.0f)
			{
				ret = 2;
				cp->anaspdh.z = 0.0f;
				cp->anaspdh.y = 0.0f;
				cp->anaspdh.x = 0.0f;
				PClearSpeed(0, pwp);
			}
			else if (local_18 <= 0x1000)
			{
				if (pwp->spd.x >= pwp->p.crash_speed)
				{
					ret = 2;
				}
				else
				{
					ret = 1;
					PSRunAlongWall(twp, pwp, cp, &w);
				}
			}
			else if (local_18 <= 0x4000)
			{
				ret = 1;
				PSRunAlongWall(twp, pwp, cp, &w);
			}
		}
	}
	else
	{
		local_20 = 4.0f;
		if (wall_check != 0)
		{
			w.x = -1.0f;
			w.y = 0.0f;
			w.z = w.y;
			PConvertVector_P2G(twp, &w);
		}
		else
		{
			w.x = -mwp->spd.x;
			w.y = -mwp->spd.y;
			w.z = -mwp->spd.z;
		}
		if (njScalor(&w) != 0.0f)
		{
			___njUnitVector(&w);
			local_18 = VectorAngle(&w, &cp->normal2, 0);
			local_1c = njInnerProduct(&w, &cp->normal2);
			if ((attr & 0x200000) != 0)
			{
				if (local_18 <= 0x4000)
				{
					ret = 1;
					PSRunAlongWall(twp, pwp, cp, &w);
				}
				else
				{
					return ret;
				}
			}
			else if (pwp->spd.x >= 15.0f && local_1c >= local_20)
			{
				ret = 2;
				cp->anaspdh.z = 0.0f;
				cp->anaspdh.y = 0.0f;
				cp->anaspdh.x = 0.0f;
				PClearSpeed(0, pwp);
			}
			else if (local_1c >= local_20)
			{
				if (pwp->spd.x >= pwp->p.crash_speed)
				{
					ret = 2;
				}
				else
				{
					ret = 1;
				}
			}
			else if (twp->counter.b[1] == 3 && local_18 <= 0x3400 && (attr & 0x201000) == 0)
			{
				ret = 1;
			}
			else if (local_18 >= 0x4000)
			{
				return ret;
			}
			else
			{
				PSRunAlongWall(twp, pwp, cp, &w);
			}
		}
	}
	cp->pos = cp->pshbk;
	twp->pos.x = cp->pshbk.x - center->x;
	twp->pos.y = cp->pshbk.y - center->y;
	twp->pos.z = cp->pshbk.z - center->z;
	cp->spd = cp->anaspdh;
	return ret;
}

// FUNCTION: SADX 0x004e64d0
void PSSGCollisionGetCenterAndError(struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *vp)
{
	struct NJS_POINT3 v;
	float local_ci;
	float local_8g;

	local_8g = pwp->p.pos_error;
	vp->z = 0.0f;
	vp->x = 0.0f;
	if ((pwp->last_attr & 0x4000) != 0 && mwp->spd.y <= 0.0f)
	{
		vp->y -= local_8g * 0.6f;
		return;
	}
	if ((pwp->last_attr & 0x4000) != 0 && mwp->spd.y > 0.0f)
	{
		vp->y -= local_8g * 0.2f;
		return;
	}
	if ((pwp->last_attr & 0x20000) != 0)
	{
		vp->y -= local_8g;
		return;
	}
	if (pwp->spd.y <= 0.0f)
	{
		if ((pwp->last_attr & 8) != 0)
		{
			if ((pwp->flag & 3) != 0)
			{
				local_8g *= 0.3f;
			}
			else
			{
				local_8g *= 0.3f;
			}
		}
		else
		{
			local_ci = -njInnerProduct(&vG, &cp->tnorm);
			if ((pwp->flag & 0x2000) != 0)
			{
				if (local_ci <= -0.6f)
				{
					local_8g *= 1.8f;
				}
				else if (local_ci <= 0.05f)
				{
					local_8g *= 1.65f;
				}
				else
				{
					local_8g *= 1.4f;
				}
			}
			else if (pwp->spd.x >= pwp->p.dash_speed && (pwp->flag & 3) != 0)
			{
				UNKNOWN_NO_CODE();
			}
			else if (local_ci <= -0.1f)
			{
				UNKNOWN_NO_CODE();
			}
			else if (local_ci > -0.1f && local_ci < 0.2f)
			{
				v = mwp->spd;
				if (njScalor(&v) == 0.0f)
				{
					v.y = 0.0f;
				}
				else
				{
					___njUnitVector(&v);
				}
				if (fabs(v.y) < 0.25f)
				{
					local_8g *= 1.5f;
				}
				else
				{
					local_8g *= 0.3f;
				}
			}
			else if (pwp->spd.x <= pwp->p.run_speed)
			{
				local_8g *= 0.5f;
			}
			else if ((pwp->flag & 3) != 0)
			{
				local_8g = pwp->spd.x / pwp->p.dash_speed * local_8g;
			}
		}
		vp->y -= local_8g;
		return;
	}
	if ((pwp->flag & 0x2000) != 0)
	{
		vp->y -= local_8g;
	}
}

// FUNCTION: SADX 0x004e67d0
void PSSGCollisionAdjustAngleXZ(struct taskwk *twp, struct playerwk *pwp, struct csts *cp)
{
	long local_18;
	struct NJS_POINT3 v;

	if (njInnerProduct(&vG, &cp->tnorm) > njInnerProduct(&vG, &cp->normal2) || (pwp->flag & 1) == 0 || (pwp->flag & 0x2000) != 0)
	{
		twp->ang.x = cp->angx;
		twp->ang.z = cp->angz;
		return;
	}
	v = cp->normal2;
	PConvertVector_G2P(twp, &v);
	v.x = njSqrt(v.z * v.z + v.x * v.x);
	v.z = 0.0f;
	local_18 = (int)(atan2((double)v.x, (double)v.y) * 65536.0 / 6.283184) & 0xffff;
	if (local_18 > 0x8000)
	{
		local_18 = 0x10000 - local_18;
	}
	if ((twp->flag & 0x2000) != 0)
	{
		local_18 = local_18;
	}
	else if (pwp->spd.x >= pwp->p.dash_speed)
	{
		local_18 = local_18;
	}
	else if (pwp->spd.x >= pwp->p.rush_speed)
	{
		if (local_18 > 0x2000)
		{
			local_18 = 0x2000;
		}
	}
	else if (pwp->spd.x >= pwp->p.run_speed)
	{
		if (local_18 > 0x1500)
		{
			local_18 = 0x1500;
		}
	}
	else if (pwp->spd.x >= pwp->p.jog_speed)
	{
		if (local_18 > 0x1000)
		{
			local_18 = 0x1000;
		}
	}
	else
	{
		local_18 = 0x400;
	}
	twp->ang.x = AdjustAngle(twp->ang.x, cp->angx, local_18);
	twp->ang.z = AdjustAngle(twp->ang.z, cp->angz, local_18);
}

// FUNCTION: SADX 0x004e6a00
void PSSGCollisionForceWorkEffect(struct taskwk *twp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *vec)
{
	struct NJS_POINT3 local_18;
	struct forcewk *local_8g;

	local_8g = pwp->ttp->fwp;
	if (local_8g == 0)
	{
		return;
	}
	if (twp->counter.b[0] != 0)
	{
		local_8g++;
	}
	if (njScalor(&pwp->spd) == 0.0f)
	{
		cp->pos.x = twp->pos.x + vec->x;
		cp->pos.y = twp->pos.y + vec->y;
		cp->pos.z = twp->pos.z + vec->z;
	}
	if (local_8g->call_back != 0)
	{
		local_18 = twp->pos;
		twp->pos = cp->pos;
		local_8g->call_back(playertp[twp->counter.b[0]], twp, local_8g);
		twp->pos = local_18;
	}
	cp->pos.x += local_8g->pos_spd.x;
	cp->pos.y += local_8g->pos_spd.y;
	cp->pos.z += local_8g->pos_spd.z;
	twp->ang.x = twp->ang.x + local_8g->ang_spd.x & 0xffff;
	twp->ang.y = twp->ang.y + local_8g->ang_spd.y & 0xffff;
	twp->ang.z = twp->ang.z + local_8g->ang_spd.z & 0xffff;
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

// FUNCTION: SADX 0x004e6c10
void PSSGCollisionGetLandFriction(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, unsigned long attr)
{
	pwp->attr |= attr;
	if ((pwp->shadow.Attr_top & 2) != 0)
	{
		if (twp->counter.b[1] == 5)
		{
			pwp->p.weight = playerwk_default[twp->counter.b[1]].weight * 0.5f;
		}
		else
		{
			pwp->p.weight = playerwk_default[twp->counter.b[1]].weight * 0.45f;
		}
		pwp->p.air_resist_y = playerwk_default[twp->counter.b[1]].air_resist_y * 1.5f;
		pwp->p.run_accel = playerwk_default[twp->counter.b[1]].run_accel * 0.65f;
	}
	else if ((pwp->shadow.Attr_top & 0x400000) != 0)
	{
		pwp->p.weight = playerwk_default[twp->counter.b[1]].weight * 0.6f;
		pwp->p.air_resist_y = playerwk_default[twp->counter.b[1]].air_resist_y * 2.0f;
		pwp->p.run_accel = playerwk_default[twp->counter.b[1]].run_accel * 0.45f;
	}
	else if ((pwp->shadow.Attr_top & 2) == 0)
	{
		pwp->p.weight = playerwk_default[twp->counter.b[1]].weight;
		pwp->p.air_resist_y = playerwk_default[twp->counter.b[1]].air_resist_y;
		pwp->p.run_accel = playerwk_default[twp->counter.b[1]].run_accel;
	}
	if ((attr & 8) != 0)
	{
		mwp->frict = 0.15f;
		return;
	}
	if ((attr & 4) != 0)
	{
		mwp->frict = 0.1f;
		return;
	}
	if ((attr & 0x10) != 0)
	{
		mwp->frict = 0.5f;
		return;
	}
	if ((attr & 0x80) != 0)
	{
		mwp->frict = 1.5f;
		return;
	}
	mwp->frict = 1.0f;
}

// FUNCTION: SADX 0x004e6e10
long PSSGCollisionCheckWall(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, long attr)
{
	float local_d4g;
	float local_d0j;
	float local_cck;
	float local_c8p;
	struct NJS_POINT3 local_c4i;
	long local_b8j;
	struct NJS_POINT3 local_b4gp;
	int local_a8k;
	float dist[16];
	struct coliparapool *local_60i;
	float local_5ct;
	struct Angle3 local_58h;
	long sts[16];

	local_58h.x = 0;
	local_a8k = 0;
	local_58h.z = -1;
	local_5ct = 1000.0f;
	local_b4gp.z = 0.0f;
	local_b4gp.y = local_b4gp.z;
	local_b4gp.x = local_b4gp.y;
	for (local_58h.y = 0; local_58h.y < cp->find_count; local_58h.y++)
	{
		local_60i = &colihitdat[local_58h.y];
		dist[local_58h.y] = njSqrt((local_60i->paras.pshbk.x - cp->pos.x) * (local_60i->paras.pshbk.x - cp->pos.x) + (local_60i->paras.pshbk.y - cp->pos.y) * (local_60i->paras.pshbk.y - cp->pos.y) + (local_60i->paras.pshbk.z - cp->pos.z) * (local_60i->paras.pshbk.z - cp->pos.z));
		sts[local_58h.y] = 0;
		local_b8j = VectorAngle(&cp->tnorm, &local_60i->paras.normal2, 0);
		if (local_b8j <= 0x2c00 || njInnerProduct(&vG, &cp->tnorm) > njInnerProduct(&vG, &local_60i->paras.normal2))
		{
			sts[local_58h.y] |= 2;
			local_a8k++;
		}
		else
		{
			local_c4i = cp->spd;
			if (njScalor(&local_c4i) != 0.0f)
			{
				___njUnitVector(&local_c4i);
			}
			local_c8p = njInnerProduct(&local_c4i, &local_60i->paras.normal2);
			if (local_c8p < 0.0f)
			{
				sts[local_58h.y] |= 8;
				local_58h.x++;
				if (local_5ct > dist[local_58h.y])
				{
					local_5ct = dist[local_58h.y];
					local_58h.z = local_58h.y;
				}
				if ((attr & 0x800000) == 0)
				{
					if (-njCos(0x600) > local_c8p)
					{
						mwp->spd.z = 0.0f;
						mwp->spd.y = 0.0f;
						mwp->spd.x = 0.0f;
					}
					local_cck = njInnerProduct(&cp->spd, &local_60i->paras.normal2);
					if (local_cck < -4.5f)
					{
						local_d0j = pwp->p.run_speed;
						if (njScalor(&mwp->spd) > local_d0j)
						{
							___njUnitVector(&mwp->spd);
							mwp->spd.x *= local_d0j;
							mwp->spd.y *= local_d0j;
							mwp->spd.z *= local_d0j;
						}
					}
				}
				njAddVector(&local_b4gp, &local_60i->paras.normal2);
			}
		}
	}
	if (local_58h.x > 0)
	{
		local_d4g = njScalor(&cp->spd);
		if (dist[local_58h.z] < local_d4g)
		{
			if (njScalor(&cp->spd) == 0.0f)
			{
				cp->spd.z = 0.0f;
				cp->spd.y = 0.0f;
				cp->spd.x = 0.0f;
			}
			else
			{
				___njUnitVector(&cp->spd);
				cp->spd.x *= dist[local_58h.z];
				cp->spd.y *= dist[local_58h.z];
				cp->spd.z *= dist[local_58h.z];
			}
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004e7240
long PSSGCollisionCheckGround(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp)
{
	float local_b8;
	struct NJS_POINT3 local_b4;
	struct Angle3 local_a8;
	float local_9ch[16];
	struct coliparapool *local_5cl;
	float local_58h;
	int local_54l;
	int local_50x;
	long local_4cz[16];

	local_54l = 0;
	local_a8.z = 0;
	local_a8.y = -1;
	local_58h = 1000.0f;
	for (local_50x = 0; local_50x < cp->find_count; local_50x++)
	{
		local_5cl = &colihitdat[local_50x];
		local_9ch[local_50x] = njSqrt((local_5cl->paras.pshbk.x - cp->pos.x) * (local_5cl->paras.pshbk.x - cp->pos.x) + (local_5cl->paras.pshbk.y - cp->pos.y) * (local_5cl->paras.pshbk.y - cp->pos.y) + (local_5cl->paras.pshbk.z - cp->pos.z) * (local_5cl->paras.pshbk.z - cp->pos.z));
		local_4cz[local_50x] = 0;
		local_a8.x = VectorAngle(&cp->tnorm, &local_5cl->paras.normal2, 0);
		if (local_a8.x <= 0x2c00 || njInnerProduct(&vG, &cp->tnorm) > njInnerProduct(&vG, &local_5cl->paras.normal2))
		{
			local_4cz[local_50x] |= 2;
			local_a8.z++;
			if (local_58h > local_9ch[local_50x])
			{
				local_58h = local_9ch[local_50x];
				local_a8.y = local_50x;
			}
		}
		else
		{
			local_b4 = cp->spd;
			if (njScalor(&local_b4) != 0.0f)
			{
				___njUnitVector(&local_b4);
			}
			if (njInnerProduct(&local_b4, &local_5cl->paras.normal2) < -0.2f)
			{
				local_4cz[local_50x] |= 8;
				local_54l++;
			}
		}
	}
	if (local_a8.z > 0)
	{
		local_b8 = njScalor(&cp->spd);
		if (local_9ch[local_a8.y] < local_b8)
		{
			if (njScalor(&cp->spd) == 0.0f)
			{
				cp->spd.z = 0.0f;
				cp->spd.y = 0.0f;
				cp->spd.x = 0.0f;
			}
			else
			{
				___njUnitVector(&cp->spd);
				cp->spd.x *= local_9ch[local_a8.y];
				cp->spd.y *= local_9ch[local_a8.y];
				cp->spd.z *= local_9ch[local_a8.y];
			}
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004e7560
long PSSGCollisionGetAngleAlongWall(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, long attr)
{
	struct NJS_POINT3 local_150h;
	struct NJS_POINT3 local_144h;
	struct NJS_POINT3 local_138n;
	long local_12cv;
	struct NJS_LINE local_128m;
	float local_110m;
	struct NJS_LINE local_10ck;
	struct NJS_POINT3 local_f4l;
	int local_e8q;
	float dist[16];
	struct coliparapool *local_a0i;
	float local_9cn;
	long local_98;
	int local_94;
	struct NJS_POINT3 local_90;
	struct NJS_POINT3 local_84l;
	int local_78l;
	struct NJS_LINE local_74g;
	struct NJS_POINT3 local_5ct;
	long local_50x;
	long sts[16];

	local_94 = 0;
	local_e8q = 0;
	local_50x = -1;
	local_9cn = 1000.0f;
	local_f4l.z = 0.0f;
	local_f4l.y = local_f4l.z;
	local_f4l.x = local_f4l.y;
	local_90 = local_f4l;
	for (local_78l = 0; local_78l < cp->find_count; local_78l++)
	{
		local_a0i = &colihitdat[local_78l];
		dist[local_78l] = njSqrt((local_a0i->paras.pshbk.x - cp->pos.x) * (local_a0i->paras.pshbk.x - cp->pos.x) + (local_a0i->paras.pshbk.y - cp->pos.y) * (local_a0i->paras.pshbk.y - cp->pos.y) + (local_a0i->paras.pshbk.z - cp->pos.z) * (local_a0i->paras.pshbk.z - cp->pos.z));
		sts[local_78l] = 0;
		local_12cv = VectorAngle(&cp->tnorm, &local_a0i->paras.normal2, 0);
		if (local_12cv <= 0x2c00 || njInnerProduct(&vG, &cp->tnorm) > njInnerProduct(&vG, &local_a0i->paras.normal2) || (attr & 0x4000) != 0)
		{
			sts[local_78l] |= 2;
			local_e8q++;
		}
		else
		{
			local_138n = cp->spd;
			if (njScalor(&local_138n) != 0.0f)
			{
				___njUnitVector(&local_138n);
			}
			local_144h.z = njInnerProduct(&local_138n, &local_a0i->paras.normal2);
			if (local_144h.z < 0.0f)
			{
				local_144h.y = njInnerProduct(&cp->spd, &local_a0i->paras.normal2);
				if (-njCos(0x600) > local_144h.z || local_144h.y < -4.5f)
				{
					sts[local_78l] |= 8;
					local_94++;
					if (local_9cn > dist[local_78l])
					{
						local_9cn = dist[local_78l];
						local_50x = local_78l;
					}
				}
				njAddVector(&local_f4l, &local_a0i->paras.normal2);
			}
		}
	}
	if (local_94 > 0)
	{
		local_144h.x = njScalor(&cp->spd);
		if (dist[local_50x] < local_144h.x && (pwp->last_attr & 0x4000) == 0)
		{
			if (njScalor(&cp->anaspdh) == 0.0f)
			{
				cp->anaspdh.z = 0.0f;
				cp->anaspdh.y = 0.0f;
				cp->anaspdh.x = 0.0f;
				return 0;
			}
			else
			{
				___njUnitVector(&cp->anaspdh);
				cp->anaspdh.x *= dist[local_50x];
				cp->anaspdh.y *= dist[local_50x];
				cp->anaspdh.z *= dist[local_50x];
			}
		}
		else
		{
			return 0;
		}
	}
	else
	{
		return 0;
	}
	local_a0i = &colihitdat[local_50x];
	pwp->wall_normal = local_a0i->paras.normal2;
	local_5ct.x = -mwp->spd.x;
	local_5ct.y = -mwp->spd.y;
	local_5ct.z = -mwp->spd.z;
	if (njScalor(&local_5ct) == 0.0f)
	{
		return 0;
	}
	___njUnitVector(&local_5ct);
	local_98 = VectorAngle(&local_5ct, &pwp->wall_normal, 0);
	if (local_98 <= 0x1000)
	{
		if (pwp->spd.x >= pwp->p.crash_speed)
		{
			cp->anaspdh.z = 0.0f;
			cp->anaspdh.y = 0.0f;
			cp->anaspdh.x = 0.0f;
			return 2;
		}
		else
		{
			if (pwp->spd.x > pwp->p.jog_speed)
			{
				local_110m = pwp->p.jog_speed * 0.2f;
				___njUnitVector(&mwp->spd);
				mwp->spd.x *= local_110m;
				mwp->spd.y *= local_110m;
				mwp->spd.z *= local_110m;
			}
			return 1;
		}
	}
	FUN_0067e0b0(&cp->anaspdh, &pwp->wall_normal, &local_84l);
	if (njScalor(&local_84l) == 0.0f)
	{
		local_84l = cp->tnorm;
	}
	else
	{
		___njUnitVector(&local_84l);
	}
	local_74g.px = local_a0i->paras.onpoly.x;
	local_74g.py = local_a0i->paras.onpoly.y;
	local_74g.pz = local_a0i->paras.onpoly.z;
	local_74g.vx = pwp->wall_normal.x;
	local_74g.vy = pwp->wall_normal.y;
	local_74g.vz = pwp->wall_normal.z;
	local_128m.px = cp->pshbk.x;
	local_128m.py = cp->pshbk.y;
	local_128m.pz = cp->pshbk.z;
	if (UNKNOWN_CONDITION)
	{
		local_128m.vx = cp->normal2.x;
		local_128m.vy = cp->normal2.y;
		local_128m.vz = cp->normal2.z;
	}
	else
	{
		local_128m.vx = local_84l.x;
		local_128m.vy = local_84l.y;
		local_128m.vz = local_84l.z;
	}
	njDistancePL2PL(&local_74g, &local_128m, &local_10ck);
	local_150h = cp->anaspdh;
	if (njScalor(&local_150h) != 0.0f)
	{
		___njUnitVector(&local_150h);
	}
	if (njInnerProduct((struct NJS_POINT3 *)&local_10ck.vx, &local_150h) < 0.0f)
	{
		local_10ck.vx = -local_10ck.vx;
		local_10ck.vy = -local_10ck.vy;
		local_10ck.vz = -local_10ck.vz;
	}
	local_110m = njScalor(&mwp->spd);
	mwp->spd.x = local_10ck.vx * local_110m;
	mwp->spd.y = local_10ck.vy * local_110m;
	mwp->spd.z = local_10ck.vz * local_110m;
	if (!UNKNOWN_CONDITION)
	{
		cp->anaspdh = mwp->spd;
	}
	twp->ang.y = (int)(atan2((double)local_10ck.vz, (double)local_10ck.vx) * 65536.0 / 6.283184) & 0xffff;
	if (DiffAngle(mwp->ang_aim.y, twp->ang.y) > 0x6000)
	{
		twp->ang.y += 0x8000;
	}
	mwp->ang_aim.y = twp->ang.y;
	return -1;
}

// FUNCTION: SADX 0x004e7d80
void PSRunAlongWall(struct taskwk *twp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *vp)
{
	struct NJS_POINT3 local_88;
	struct NJS_POINT3 local_7cu;
	struct motionwk2 *local_70;
	float local_6c;
	struct NJS_POINT3 local_68i;
	struct NJS_LINE local_5cr;
	struct NJS_LINE local_44;
	struct NJS_POINT3 local_2c;
	struct NJS_LINE local_20h;

	if ((pwp->flag & 3) == 0 && njScalor(&pwp->spd) <= pwp->p.jog_speed)
	{
		return;
	}
	if (FUN_0067e0b0(vp, &cp->normal2, &local_2c) == 0.0f)
	{
		return;
	}
	if (njScalor(&local_2c) <= 0.15f)
	{
		local_2c = cp->tnorm;
	}
	else
	{
		___njUnitVector(&local_2c);
	}
	local_20h.px = cp->onpoly.x;
	local_20h.py = cp->onpoly.y;
	local_20h.pz = cp->onpoly.z;
	local_20h.vx = cp->normal2.x;
	local_20h.vy = cp->normal2.y;
	local_20h.vz = cp->normal2.z;
	local_5cr.px = cp->pos.x;
	local_5cr.py = cp->pos.y;
	local_5cr.pz = cp->pos.z;
	if (UNKNOWN_CONDITION)
	{
		local_5cr.vx = pwp->floor_normal.x;
		local_5cr.vy = pwp->floor_normal.y;
		local_5cr.vz = pwp->floor_normal.z;
	}
	else
	{
		local_5cr.vx = local_2c.x;
		local_5cr.vy = local_2c.y;
		local_5cr.vz = local_2c.z;
	}
	njDistancePL2PL(&local_20h, &local_5cr, &local_44);
	local_68i = *vp;
	if (njScalor(&local_68i) != 0.0f)
	{
		___njUnitVector(&local_68i);
	}
	if (njInnerProduct((struct NJS_POINT3 *)&local_44.vx, &local_68i) > 0.0f)
	{
		local_44.vx = -local_44.vx;
		local_44.vy = -local_44.vy;
		local_44.vz = -local_44.vz;
	}
	if ((pwp->flag & 3) == 0)
	{
		local_6c = njScalor(&cp->anaspdh);
		cp->anaspdh.x = local_6c * local_44.vx;
		cp->anaspdh.y = local_6c * local_44.vy;
		cp->anaspdh.z = local_6c * local_44.vz;
	}
	else
	{
		local_6c = njScalor(&cp->spd);
		cp->anaspdh.x = local_6c * local_44.vx;
		cp->anaspdh.y = local_6c * local_44.vy;
		cp->anaspdh.z = local_6c * local_44.vz;
	}
	if ((pwp->last_attr & 0x800000) != 0)
	{
		local_70 = playermwp[twp->counter.b[0]];
		local_6c = njScalor(&local_70->spd);
		local_70->spd.x = local_6c * local_44.vx;
		local_70->spd.y = local_6c * local_44.vy;
		local_70->spd.z = local_6c * local_44.vz;
	}
	local_88 = cp->spd;
	if (njScalor(&local_88) > 0.2f)
	{
		local_7cu = cp->anaspdh;
		if (njScalor(&local_7cu) > 0.2f)
		{
			___njUnitVector(&local_88);
			___njUnitVector(&local_7cu);
			twp->ang.y -= VectorAngle(&local_88, &local_7cu, &cp->tnorm);
		}
	}
	if (DiffAngle(playermwp[twp->counter.b[0]]->ang_aim.y, twp->ang.y) > 0x6000)
	{
		twp->ang.y += 0x8000;
	}
	playermwp[twp->counter.b[0]]->ang_aim.y = twp->ang.y;
}

// FUNCTION: SADX 0x004e9170
long PSGCollisionPinball(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_3c0m;
	float local_3bc;
	struct _OBJ_LANDCOLL local_3b8g;
	float local_3acp;
	float local_3a8t;
	struct coliparapool *local_3a4i;
	struct NJS_LINE local_3a0k;
	struct NJS_POINT3 local_388t;
	long local_37cv;
	long local_378;
	struct _OBJ_LANDCOLL *local_374;
	struct task *local_370o;
	struct Angle3 local_36c;
	int local_360;
	struct _OBJ_LANDCOLL local_35cm[32];
	int local_1d8k;
	struct _OBJ_LANDCOLL local_1d4g[32];
	struct obj *local_54g;
	long local_50j;
	struct NJS_POINT3 local_4c;
	struct _OBJ_LANDCOLL *local_40g;
	struct NJS_POINT3 local_3ci;
	struct Angle3 local_30;
	struct csts *local_24s;
	struct NJS_POINT3 local_20h;
	struct NJS_POINT3 local_14m;

	local_24s = pwp->cstsp;
	local_50j = 0;
	local_30.y = pwp->flag;
	pwp->flag = twp->flag;
	twp->flag &= ~1;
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
		njRotateY(0, (unsigned short)-twp->ang.y);
	}
	local_14m.z = 0.0f;
	local_14m.x = local_14m.z;
	local_14m.y = 1.0f;
	local_24s->angx = twp->ang.x;
	local_24s->angz = twp->ang.z;
	njCalcVector(0, &local_14m, &local_24s->tnorm);
	local_14m.z = 0.0f;
	local_14m.x = local_14m.z;
	local_14m.y = pwp->p.height / 2.0f;
	njCalcVector(0, &local_14m, &local_20h);
	PSSGCollisionGetCenterAndError(mwp, pwp, local_24s, &local_14m);
	njCalcVector(0, &local_14m, &local_3ci);
	njPopMatrix(1);
	local_24s->pos.x = twp->pos.x + local_3ci.x;
	local_24s->pos.y = twp->pos.y + local_3ci.y;
	local_24s->pos.z = twp->pos.z + local_3ci.z;
	local_24s->radius = pwp->p.height * 0.5f;
	local_24s->spd = mwp->spd;
	local_4c = twp->pos;
	CL_ColPolListUpNear(local_24s);
	if (numLandCollList == 0)
	{
		twp->pos.x += mwp->spd.x;
		twp->pos.y += mwp->spd.y;
		twp->pos.z += mwp->spd.z;
		PSSGCollisionGetLandFriction(twp, mwp, pwp, 0);
		pwp->ttp = 0;
		pwp->lclop = 0;
		return local_50j;
	}
	local_1d8k = 0;
	local_360 = 0;
	local_40g = LandCollList;
	local_54g = 0;
	local_36c.z = 0;
	local_30.z = 0;
	for (local_30.x = 0; local_30.x < numLandCollList; local_30.x++, local_40g++)
	{
		if ((local_40g->slAttribute & 0x400002) != 0 && twp->counter.b[1] != 6)
		{
			continue;
		}
		else if (local_40g->pTask == 0 || (local_40g->pTask->twp->flag & 0x100) != 0)
		{
			if (CL_ColPolCheckTouchRe(local_24s, local_40g->pObject, local_40g->slAttribute) != 0)
			{
				if ((pwp->flag & 3) != 0)
				{
					if (PSSGCollisionCheckWallNoBrake(twp, mwp, pwp, local_24s, local_40g->slAttribute) == 1)
					{
						local_360 = 1;
						local_36c.z = local_30.z;
					}
				}
				else if (PSSGCollisionCheckGround(twp, mwp, pwp, local_24s) == 1)
				{
					local_360 = 1;
					local_36c.z = local_30.z;
				}
			}
			local_1d4g[local_30.z] = *local_40g;
			local_30.z++;
		}
	}
	if (local_30.z == 0)
	{
		twp->pos.x += mwp->spd.x;
		twp->pos.y += mwp->spd.y;
		twp->pos.z += mwp->spd.z;
		PSSGCollisionGetLandFriction(twp, mwp, pwp, 0);
		pwp->ttp = 0;
		pwp->lclop = 0;
		return local_50j;
	}
	local_30.x = 0;
	if (local_360 == 1)
	{
		local_35cm[0] = local_1d4g[local_36c.z];
		local_30.x++;
	}
	if (pwp->ttp != 0)
	{
		for (local_36c.y = 0; local_36c.y < local_30.z; local_36c.y++)
		{
			if (local_360 == 1 && local_36c.y == local_36c.z)
			{
				local_360 = 0;
			}
			else if (pwp->lclop == local_1d4g[local_36c.y].pObject)
			{
				local_35cm[local_30.z - 1] = local_1d4g[local_36c.y];
			}
			else
			{
				local_35cm[local_30.x] = local_1d4g[local_36c.y];
				local_30.x++;
			}
		}
	}
	else
	{
		for (local_36c.x = local_30.z - 1; local_36c.x >= 0; local_36c.x--)
		{
			if (local_360 == 1 && local_36c.x == local_36c.z)
			{
				local_360 = 0;
			}
			else if (pwp->lclop == local_1d4g[local_36c.x].pObject)
			{
				local_35cm[local_30.z - 1] = local_1d4g[local_36c.x];
			}
			else
			{
				local_35cm[local_30.x] = local_1d4g[local_36c.x];
				local_30.x++;
			}
		}
	}
	local_24s->pos.x = twp->pos.x + local_3ci.x;
	local_24s->pos.y = twp->pos.y + local_3ci.y;
	local_24s->pos.z = twp->pos.z + local_3ci.z;
	local_24s->spd = mwp->spd;
	pwp->ttp = 0;
	local_40g = local_35cm;
	for (local_30.x = 0; local_30.x < local_30.z; local_30.x++)
	{
		local_374 = local_40g + local_30.x;
		local_370o = local_374->pTask;
		if (CL_ColPolCheckTouchRe(local_24s, local_374->pObject, local_374->slAttribute) == 0)
		{
			continue;
		}
		local_378 = VectorAngle(&local_24s->tnorm, &local_24s->normal2, 0);
		if ((twp->flag & 2) == 0 && ((local_374->slAttribute & 0x200040) == 0 || ((local_374->slAttribute & 0x200000) != 0 && ((ssStageNumber << 8 | ssActNumber) & 0xff) == 3 && local_24s->normal2.y > 0.99f)) && (local_378 <= 0x2c00 || local_24s->tnorm.y < local_24s->normal2.y) && ((local_30.y & 3) == 0 || (pwp->flag & 3) != 0) && (!(njInnerProduct(&vG, &local_24s->normal2) > 0.0f) || (pwp->flag & 3) != 0))
		{
			if (pwp->spd.y <= 0.0f || (pwp->spd.y > 0.0f && (pwp->flag & 3) == 0))
			{
				local_1d8k = 1;
				local_54g = local_374->pObject;
				local_37cv = PSSGCollisionGetAngleAlongWallNoBrake(twp, mwp, pwp, local_24s, local_374->slAttribute);
				if (local_37cv != 0)
				{
					if (local_50j == 0)
					{
						local_50j = local_37cv;
					}
					else if (local_37cv == 2)
					{
						local_50j = local_37cv;
					}
				}
				PGetAngleXZFromNormal(local_24s->normal2.x, local_24s->normal2.y, local_24s->normal2.z, &local_24s->angx, &local_24s->angz);
				if (mwp->spd.x != 0.0f || mwp->spd.z != 0.0f || (pwp->flag & 1) == 0 || njInnerProduct(&vG, &local_24s->normal2) < njInnerProduct(&vG, &local_24s->tnorm))
				{
					PSSGCollisionAdjustAngleXZ(twp, pwp, local_24s);
				}
				if (local_50j == 0)
				{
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
						njRotateY(0, (unsigned short)-twp->ang.y);
					}
					local_14m.z = 0.0f;
					local_14m.x = local_14m.z;
					local_14m.y = 1.0f;
					local_24s->angx = twp->ang.x;
					local_24s->angz = twp->ang.z;
					njCalcVector(0, &local_14m, &local_24s->tnorm);
					local_14m.z = 0.0f;
					local_14m.x = local_14m.z;
					local_14m.y = pwp->p.height / 2.0f;
					njCalcVector(0, &local_14m, &local_20h);
					PSSGCollisionGetCenterAndError(mwp, pwp, local_24s, &local_14m);
					njCalcVector(0, &local_14m, &local_3ci);
					njPopMatrix(1);
				}
				mwp->ang_aim.x = local_24s->angx;
				mwp->ang_aim.z = local_24s->angz;
				pwp->floor_normal = local_24s->normal2;
				local_3a8t = njScalor(&local_24s->anaspdh);
				if (local_3a8t > 4.1f)
				{
					___njUnitVector(&local_24s->anaspdh);
					local_3a8t = njScalor(&local_24s->spd);
					local_3acp = local_3a8t - 4.1f;
					local_24s->spd.x = local_24s->anaspdh.x * local_3acp;
					local_24s->spd.y = local_24s->anaspdh.y * local_3acp;
					local_24s->spd.z = local_24s->anaspdh.z * local_3acp;
					local_3a8t = 4.1f;
					local_24s->anaspdh.x *= local_3a8t;
					local_24s->anaspdh.y *= local_3a8t;
					local_24s->anaspdh.z *= local_3a8t;
					local_3b8g = local_40g[local_30.z - 1];
					local_40g[local_30.z - 1] = local_40g[local_30.x];
					local_40g[local_30.x] = local_3b8g;
					local_30.x = -1;
				}
				else
				{
					local_24s->spd.z = 0.0f;
					local_24s->spd.y = 0.0f;
					local_24s->spd.x = 0.0f;
				}
				local_24s->pos.x = local_24s->pshbk.x + local_24s->anaspdh.x;
				local_24s->pos.y = local_24s->pshbk.y + local_24s->anaspdh.y;
				local_24s->pos.z = local_24s->pshbk.z + local_24s->anaspdh.z;
				local_3a4i = &colihitdat[local_24s->selected_nmb];
				local_3a0k.vx = local_24s->tnorm.x;
				local_3a0k.vy = local_24s->tnorm.y;
				local_3a0k.vz = local_24s->tnorm.z;
				local_3a0k.px = local_3a4i->paras.onpoly.x;
				local_3a0k.py = local_3a4i->paras.onpoly.y;
				local_3a0k.pz = local_3a4i->paras.onpoly.z;
				njDistanceP2PL(&local_24s->pos, &local_3a0k, &local_388t);
				local_24s->pos.x = local_20h.x + local_388t.x;
				local_24s->pos.y = local_20h.y + local_388t.y;
				local_24s->pos.z = local_20h.z + local_388t.z;
				if (local_370o != 0)
				{
					pwp->ttp = local_370o;
					PSSGCollisionForceWorkEffect(twp, pwp, local_24s, &local_20h);
				}
				else
				{
					pwp->ttp = 0;
				}
				local_14m.x = local_24s->pos.x - local_20h.x;
				local_14m.y = local_24s->pos.y - local_20h.y;
				local_14m.z = local_24s->pos.z - local_20h.z;
				local_3bc = njSqrt((twp->pos.x - local_14m.x) * (twp->pos.x - local_14m.x) + (twp->pos.y - local_14m.y) * (twp->pos.y - local_14m.y) + (twp->pos.z - local_14m.z) * (twp->pos.z - local_14m.z));
				if ((local_370o != 0 || pwp->spd.x != 0.0f || pwp->spd.z != 0.0f || local_3bc > 1.0f) && local_3bc > 0.0001f)
				{
					twp->pos = local_14m;
				}
				twp->flag |= 1;
				PSSGCollisionGetLandFriction(twp, mwp, pwp, local_374->slAttribute);
			}
			else
			{
				local_50j = PSSGCollisionedWallNoBrake(twp, mwp, pwp, local_24s, &local_4c, &local_20h, local_50j, local_374->slAttribute);
				continue;
			}
		}
		else
		{
			local_50j = PSSGCollisionedWallNoBrake(twp, mwp, pwp, local_24s, &local_4c, &local_20h, local_50j, local_374->slAttribute);
		}
	}
	if (local_1d8k != 1)
	{
		local_3c0m = 0.0f;
		if ((pwp->flag & 1) != 0 && (pwp->flag & 0x4000) == 0 && (PCheckPower(twp, 0, &local_3c0m) == 0 || (local_3c0m <= 0.9f && pwp->nocontimer == 0)) && pwp->spd.y <= 0.0f && pwp->spd.x <= pwp->p.run_speed && pwp->dotp > 0.7f)
		{
			twp->pos.x -= mwp->spd.x * 0.5f;
			twp->pos.y -= mwp->spd.y * 0.5f;
			twp->pos.z -= mwp->spd.z * 0.5f;
			mwp->spd.x = 0.0f;
			mwp->spd.y = 0.0f;
			mwp->spd.z = 0.0f;
		}
		else
		{
			twp->pos.x += local_24s->spd.x;
			twp->pos.y += local_24s->spd.y;
			twp->pos.z += local_24s->spd.z;
		}
		PSSGCollisionGetLandFriction(twp, mwp, pwp, 0);
	}
	else
	{
		pwp->lclop = local_54g;
		twp->pos.x += local_24s->spd.x;
		twp->pos.y += local_24s->spd.y;
		twp->pos.z += local_24s->spd.z;
	}
	return local_50j;
}

// FUNCTION: SADX 0x004ea1a0
long PSSGCollisionedWallNoBrake(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *last_pos, struct NJS_POINT3 *center, long ret, long attr)
{
	float local_20;
	float local_1c;
	long local_18;
	struct NJS_POINT3 w;

	pwp->wall_normal = cp->normal2;
	if ((twp->flag & 1) != 0)
	{
		w.x = last_pos->x - twp->pos.x;
		w.y = last_pos->y - twp->pos.y;
		w.z = last_pos->z - twp->pos.z;
		if (njScalor(&w) != 0.0f)
		{
			___njUnitVector(&w);
			local_18 = VectorAngle(&w, &cp->normal2, 0);
			if (local_18 < 0x4000)
			{
				ret = 1;
				PSRunAlongWallForPinball(twp, pwp, cp, &w);
			}
			else
			{
				return ret;
			}
		}
		else
		{
			w.x = -mwp->spd.x;
			w.y = -mwp->spd.y;
			w.z = -mwp->spd.z;
			if (njScalor(&w) != 0.0f)
			{
				___njUnitVector(&w);
				local_18 = VectorAngle(&w, &cp->normal2, 0);
				if (local_18 < 0x4000)
				{
					ret = 1;
					PSRunAlongWallForPinball(twp, pwp, cp, &w);
				}
				else
				{
					return ret;
				}
			}
			else
			{
				return ret;
			}
		}
	}
	else
	{
		local_20 = 4.0f;
		w.x = -mwp->spd.x;
		w.y = -mwp->spd.y;
		w.z = -mwp->spd.z;
		if (njScalor(&w) != 0.0f)
		{
			___njUnitVector(&w);
			local_18 = VectorAngle(&w, &cp->normal2, 0);
			local_1c = njInnerProduct(&w, &cp->normal2);
			if ((attr & 0x200000) != 0)
			{
				if (local_18 < 0x4000)
				{
					ret = 1;
					PSRunAlongWallForPinball(twp, pwp, cp, &w);
				}
				else
				{
					return ret;
				}
			}
			else if (local_18 >= 0x4000)
			{
				return ret;
			}
			else
			{
				PSRunAlongWallForPinball(twp, pwp, cp, &w);
			}
		}
	}
	cp->pos = cp->pshbk;
	twp->pos.x = cp->pshbk.x - center->x;
	twp->pos.y = cp->pshbk.y - center->y;
	twp->pos.z = cp->pshbk.z - center->z;
	cp->spd = cp->anaspdh;
	return ret;
}

// FUNCTION: SADX 0x004ea490
long PSSGCollisionCheckWallNoBrake(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, long attr)
{
	float local_c0;
	float local_bch;
	struct NJS_POINT3 local_b8;
	long local_ac;
	int local_a8;
	float local_a4[16];
	struct coliparapool *local_60i;
	float local_5ct;
	struct Angle3 local_58h;
	long local_4cz[16];

	local_58h.x = 0;
	local_a8 = 0;
	local_58h.z = -1;
	local_5ct = 1000.0f;
	for (local_58h.y = 0; local_58h.y < cp->find_count; local_58h.y++)
	{
		local_60i = &colihitdat[local_58h.y];
		local_a4[local_58h.y] = njSqrt((local_60i->paras.pshbk.x - cp->pos.x) * (local_60i->paras.pshbk.x - cp->pos.x) + (local_60i->paras.pshbk.y - cp->pos.y) * (local_60i->paras.pshbk.y - cp->pos.y) + (local_60i->paras.pshbk.z - cp->pos.z) * (local_60i->paras.pshbk.z - cp->pos.z));
		local_4cz[local_58h.y] = 0;
		local_ac = VectorAngle(&cp->tnorm, &local_60i->paras.normal2, 0);
		if (local_ac <= 0x2c00 || njInnerProduct(&vG, &cp->tnorm) > njInnerProduct(&vG, &local_60i->paras.normal2))
		{
			local_4cz[local_58h.y] |= 2;
			local_a8++;
		}
		else
		{
			local_b8 = cp->spd;
			if (njScalor(&local_b8) != 0.0f)
			{
				___njUnitVector(&local_b8);
			}
			if (local_ac >= 0x7000)
			{
				continue;
			}
			local_bch = njInnerProduct(&local_b8, &local_60i->paras.normal2);
			if (local_bch < 0.0f)
			{
				local_4cz[local_58h.y] |= 8;
				local_58h.x++;
				if (local_5ct > local_a4[local_58h.y])
				{
					local_5ct = local_a4[local_58h.y];
					local_58h.z = local_58h.y;
				}
			}
		}
	}
	if (local_58h.x > 0)
	{
		local_c0 = njScalor(&cp->spd);
		if (local_a4[local_58h.z] < local_c0)
		{
			if (njScalor(&cp->spd) == 0.0f)
			{
				cp->spd.z = 0.0f;
				cp->spd.y = 0.0f;
				cp->spd.x = 0.0f;
			}
			else
			{
				___njUnitVector(&cp->spd);
				cp->spd.x *= local_a4[local_58h.z];
				cp->spd.y *= local_a4[local_58h.z];
				cp->spd.z *= local_a4[local_58h.z];
			}
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004ea7b0
long PSSGCollisionGetAngleAlongWallNoBrake(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct csts *cp, long attr)
{
	struct NJS_POINT3 local_134;
	struct NJS_POINT3 local_128s;
	struct NJS_POINT3 local_11cx;
	long local_110m;
	struct NJS_LINE local_10ck;
	float local_f4l;
	struct NJS_LINE local_f0m;
	int local_d8g;
	float dist[16];
	struct coliparapool *local_90;
	float local_8c;
	int local_88q;
	struct NJS_POINT3 local_84l;
	int local_78l;
	struct NJS_LINE local_74g;
	struct NJS_POINT3 local_5ct;
	long local_50x;
	long sts[16];

	local_88q = 0;
	local_d8g = 0;
	local_50x = -1;
	local_8c = 1000.0f;
	for (local_78l = 0; local_78l < cp->find_count; local_78l++)
	{
		local_90 = &colihitdat[local_78l];
		dist[local_78l] = njSqrt((local_90->paras.pshbk.x - cp->pos.x) * (local_90->paras.pshbk.x - cp->pos.x) + (local_90->paras.pshbk.y - cp->pos.y) * (local_90->paras.pshbk.y - cp->pos.y) + (local_90->paras.pshbk.z - cp->pos.z) * (local_90->paras.pshbk.z - cp->pos.z));
		sts[local_78l] = 0;
		local_110m = VectorAngle(&cp->tnorm, &local_90->paras.normal2, 0);
		if (local_110m <= 0x2c00 || cp->tnorm.y < local_90->paras.normal2.y)
		{
			sts[local_78l] |= 2;
			local_d8g++;
		}
		else
		{
			local_11cx = cp->spd;
			if (njScalor(&local_11cx) != 0.0f)
			{
				___njUnitVector(&local_11cx);
			}
			if (local_110m >= 0x7000)
			{
				continue;
			}
			local_128s.z = njInnerProduct(&local_11cx, &local_90->paras.normal2);
			if (local_128s.z < 0.0f)
			{
				local_128s.y = njInnerProduct(&cp->spd, &local_90->paras.normal2);
				if (-njCos(0x600) > local_128s.z || local_128s.y < -4.5f)
				{
					sts[local_78l] |= 8;
					local_88q++;
					if (local_8c > dist[local_78l])
					{
						local_8c = dist[local_78l];
						local_50x = local_78l;
					}
				}
			}
		}
	}
	if (local_88q > 0)
	{
		local_128s.x = njScalor(&cp->spd);
		if (dist[local_50x] < local_128s.x && (pwp->last_attr & 0x4000) == 0)
		{
			if (njScalor(&cp->anaspdh) == 0.0f)
			{
				cp->anaspdh.z = 0.0f;
				cp->anaspdh.y = 0.0f;
				cp->anaspdh.x = 0.0f;
				return 0;
			}
			else
			{
				cp->anaspdh.x += cp->anaspdv.x;
				cp->anaspdh.y += cp->anaspdv.y;
				cp->anaspdh.z += cp->anaspdv.z;
			}
		}
		else
		{
			return 0;
		}
	}
	else
	{
		return 0;
	}
	local_90 = &colihitdat[local_50x];
	pwp->wall_normal = local_90->paras.normal2;
	local_5ct.x = -mwp->spd.x;
	local_5ct.y = -mwp->spd.y;
	local_5ct.z = -mwp->spd.z;
	if (njScalor(&local_5ct) == 0.0f)
	{
		return 0;
	}
	FUN_0067e0b0(&cp->anaspdh, &pwp->wall_normal, &local_84l);
	if (njScalor(&local_84l) == 0.0f)
	{
		local_84l = cp->tnorm;
	}
	else
	{
		___njUnitVector(&local_84l);
	}
	local_74g.px = local_90->paras.onpoly.x;
	local_74g.py = local_90->paras.onpoly.y;
	local_74g.pz = local_90->paras.onpoly.z;
	local_74g.vx = local_90->paras.normal2.x;
	local_74g.vy = local_90->paras.normal2.y;
	local_74g.vz = local_90->paras.normal2.z;
	local_10ck.px = cp->pshbk.x;
	local_10ck.py = cp->pshbk.y;
	local_10ck.pz = cp->pshbk.z;
	if (UNKNOWN_CONDITION)
	{
		local_10ck.vx = cp->normal2.x;
		local_10ck.vy = cp->normal2.y;
		local_10ck.vz = cp->normal2.z;
	}
	else
	{
		local_10ck.vx = local_84l.x;
		local_10ck.vy = local_84l.y;
		local_10ck.vz = local_84l.z;
	}
	njDistancePL2PL(&local_74g, &local_10ck, &local_f0m);
	local_134 = cp->anaspdh;
	if (njScalor(&local_134) != 0.0f)
	{
		___njUnitVector(&local_134);
	}
	if (njInnerProduct((struct NJS_POINT3 *)&local_f0m.vx, &local_134) < 0.0f)
	{
		local_f0m.vx = -local_f0m.vx;
		local_f0m.vy = -local_f0m.vy;
		local_f0m.vz = -local_f0m.vz;
	}
	local_f4l = njScalor(&mwp->spd);
	mwp->spd.x = local_f0m.vx * local_f4l;
	mwp->spd.y = local_f0m.vy * local_f4l;
	mwp->spd.z = local_f0m.vz * local_f4l;
	cp->anaspdh = mwp->spd;
	return -1;
}

// FUNCTION: SADX 0x004eadd0
void PSRunAlongWallForPinball(struct taskwk *twp, struct playerwk *pwp, struct csts *cp, struct NJS_POINT3 *vp)
{
	float local_34;
	struct motionwk2 *local_30;
	struct NJS_POINT3 local_2cj;
	struct NJS_POINT3 local_20h;
	struct NJS_POINT3 local_14m;

	if ((pwp->flag & 3) == 0 && njScalor(&pwp->spd) <= pwp->p.jog_speed)
	{
		return;
	}
	if (FUN_0067e0b0(vp, &cp->normal2, &local_14m) == 0.0f)
	{
		return;
	}
	local_2cj = cp->spd;
	local_20h = cp->anaspdh;
	if (njScalor(&local_20h) == 0.0f)
	{
		return;
	}
	___njUnitVector(&local_2cj);
	___njUnitVector(&local_20h);
	twp->ang.y -= VectorAngle(&local_2cj, &local_20h, &cp->tnorm);
	if (DiffAngle(playermwp[twp->counter.b[0]]->ang_aim.y, twp->ang.y) > 0x6000)
	{
		twp->ang.y += 0x8000;
	}
	playermwp[twp->counter.b[0]]->ang_aim.y = twp->ang.y;
	local_14m = cp->anaspdh;
	if (njScalor(&local_14m) >= 0.4f)
	{
		local_30 = playermwp[twp->counter.b[0]];
		local_34 = njScalor(&local_30->spd);
		if (local_34 > 0.6f)
		{
			local_34 *= 0.96f;
		}
		___njUnitVector(&local_14m);
		local_30->spd.x = local_14m.x * local_34;
		local_30->spd.y = local_14m.y * local_34;
		local_30->spd.z = local_14m.z * local_34;
	}
}

// FUNCTION: SADX 0x004eafd0
void PSetPosition1D(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_74;
	struct NJS_POINT3 local_68h;
	struct pathinfo pi;
	long local_8g;

	twp->flag &= ~0x2003;
	pi.onpathpos = pwp->hpos;
	if (GetStatusOnPath((struct pathtag *)twp->value.l, &pi) != 0)
	{
		local_8g = (long)(atan2((double)pi.front.z, (double)pi.front.x) * 65536.0 / 6.283184);
		if (DiffAngle(mwp->ang_aim.y, local_8g) > 0x4000)
		{
			pwp->hpos -= pwp->spd.x;
		}
		else
		{
			pwp->hpos += pwp->spd.x;
		}
	}
	else
	{
		twp->pos.x += mwp->spd.x;
		twp->pos.y += mwp->spd.y;
		twp->pos.z += mwp->spd.z;
		return;
	}
	pi.onpathpos = pwp->hpos;
	if (GetStatusOnPath((struct pathtag *)twp->value.l, &pi) != 0)
	{
		local_8g = (long)(atan2((double)pi.front.z, (double)pi.front.x) * 65536.0 / 6.283184);
		local_74.z = 0.0f;
		local_74.x = local_74.z;
		local_74.y = 1.0f;
		njPushMatrixEx();
		njUnitMatrix(0);
		if (pi.slangaz != 0)
		{
			njRotateZ(0, (unsigned short)pi.slangaz);
		}
		if (pi.slangax != 0)
		{
			njRotateX(0, (unsigned short)pi.slangax);
		}
		njCalcVector(0, &local_74, &local_68h);
		njPopMatrix(1);
		if (local_68h.y < 0.0f)
		{
			local_8g = 0x8000 - local_8g & 0xffff;
		}
		if (DiffAngle(mwp->ang_aim.y, local_8g) > 0x4000)
		{
			local_8g += 0x8000;
		}
		mwp->ang_aim.y = local_8g;
		twp->ang.y = AdjustAngle(twp->ang.y, local_8g, 0x800);
		twp->ang.x = pi.slangax;
		twp->ang.z = pi.slangaz;
		twp->pos.x = pi.xpos;
		twp->pos.y = pi.ypos;
		twp->pos.z = pi.zpos;
		twp->flag |= 0x2001;
		return;
	}
	twp->pos.x += mwp->spd.x;
	twp->pos.y += mwp->spd.y;
	twp->pos.z += mwp->spd.z;
}

// FUNCTION: SADX 0x004eb270
long PSetPositionIn1D(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_7c;
	struct NJS_POINT3 local_70;
	struct pathinfo pi;
	struct pathtag *local_ci;
	long local_8g;

	local_ci = (struct pathtag *)twp->value.l;
	mwp->force = 0.0f;
	pi.onpathpos = pwp->hpos;
	if (GetStatusOnPath(local_ci, &pi) != 0)
	{
		local_8g = (long)(atan2((double)pi.front.z, (double)pi.front.x) * 65536.0 / 6.283184);
		if (DiffAngle(mwp->ang_aim.y, local_8g) > 0x4000)
		{
			pwp->hpos -= pwp->spd.x;
		}
		else
		{
			pwp->hpos += pwp->spd.x;
		}
		mwp->force = 1.0f;
	}
	else
	{
		twp->pos.x += mwp->spd.x;
		twp->pos.y += mwp->spd.y;
		twp->pos.z += mwp->spd.z;
		mwp->force = 0.0f;
		return 0;
	}
	if (local_ci->points == 1)
	{
		pwp->hpos = 0.0f;
		mwp->force = 0.0f;
	}
	else if (local_ci->totallen <= pwp->hpos)
	{
		pwp->hpos = local_ci->totallen - 0.01f;
		mwp->force = 0.0f;
	}
	else if (pwp->hpos <= 0.0f)
	{
		pwp->hpos = 0.01f;
		mwp->force = 0.0f;
	}
	pi.onpathpos = pwp->hpos;
	if (GetStatusOnPath(local_ci, &pi) != 0)
	{
		local_8g = (long)(atan2((double)pi.front.z, (double)pi.front.x) * 65536.0 / 6.283184);
		local_7c.z = 0.0f;
		local_7c.x = local_7c.z;
		local_7c.y = 1.0f;
		njPushMatrixEx();
		njUnitMatrix(0);
		if (pi.slangaz != 0)
		{
			njRotateZ(0, (unsigned short)pi.slangaz);
		}
		if (pi.slangax != 0)
		{
			njRotateX(0, (unsigned short)pi.slangax);
		}
		njCalcVector(0, &local_7c, &local_70);
		njPopMatrix(1);
		if (local_70.y < 0.0f)
		{
			local_8g = 0x8000 - local_8g & 0xffff;
		}
		if (DiffAngle(mwp->ang_aim.y, local_8g) > 0x4000)
		{
			local_8g += 0x8000;
		}
		mwp->ang_aim.y = local_8g;
		twp->ang.y = AdjustAngle(twp->ang.y, local_8g, 0x800);
		twp->ang.x = pi.slangax;
		twp->ang.z = pi.slangaz;
		twp->pos.x = pi.xpos;
		twp->pos.y = pi.ypos;
		twp->pos.z = pi.zpos;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004eb550
long PSetPositionOn1D(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct pathinfo pi;
	struct pathtag *local_8g;

	local_8g = (struct pathtag *)twp->value.l;
	mwp->force = 0.0f;
	pi.onpathpos = pwp->hpos;
	if (GetStatusOnPath(local_8g, &pi) != 0)
	{
		pwp->hpos += pwp->spd.x;
		mwp->force = 1.0f;
	}
	else
	{
		twp->pos.x += mwp->spd.x;
		twp->pos.y += mwp->spd.y;
		twp->pos.z += mwp->spd.z;
		mwp->force = 0.0f;
		return 0;
	}
	if (local_8g->points == 1)
	{
		pwp->hpos = 0.0f;
		mwp->force = 0.0f;
	}
	else if (local_8g->totallen <= pwp->hpos)
	{
		pwp->hpos = local_8g->totallen - 0.01f;
		mwp->force = 0.0f;
	}
	else if (pwp->hpos <= 0.0f)
	{
		pwp->hpos = 0.01f;
		mwp->force = 0.0f;
	}
	pi.onpathpos = pwp->hpos;
	if (GetStatusOnPath(local_8g, &pi) != 0)
	{
		twp->pos.x = pi.xpos;
		twp->pos.y = pi.ypos;
		twp->pos.z = pi.zpos;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004eb6c0
long PSetPositionForBuilding(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 local_94j;
	float local_88;
	struct NJS_POINT3 local_84;
	struct Angle3 local_78r;
	int local_6cn;
	int local_68k;
	long local_64v;
	struct task *local_60m;
	long local_5c;
	float local_58p;
	struct NJS_POINT3 local_54i;
	unsigned char local_45h;
	struct obj *local_44;
	short local_40;
	int local_3cl;
	struct _OBJ_LANDCOLL *local_38i;
	struct NJS_POINT3 local_34m;
	unsigned short local_28g;
	struct csts *local_24g;
	struct NJS_POINT3 local_20r;
	struct NJS_POINT3 local_14;

	local_3cl = 0;
	if ((twp->cwp->flag & 0x10) != 0 && (twp->flag & 4) == 0 && (twp->cwp->flag & 4) != 0 && (twp->cwp->hit_cwp->info[twp->cwp->hit_num].push & 7) != 0)
	{
		CCL_GetHitFaceNormal(twp, &local_20r);
		local_54i = mwp->spd;
		if (njScalor(&local_54i) != 0.0f)
		{
			___njUnitVector(&local_54i);
		}
		local_58p = njInnerProduct(&local_20r, &local_54i);
		if (local_58p < 0.0f)
		{
			mwp->spd.x = 0.0f;
			mwp->spd.z = 0.0f;
		}
		if (pwp->spd.x >= pwp->p.run_speed)
		{
			local_3cl = 2;
		}
		else
		{
			local_3cl = 1;
		}
	}
	if ((twp->flag & 2) != 0)
	{
		twp->flag &= ~3;
		twp->pos.x += mwp->spd.x;
		twp->pos.z += mwp->spd.z;
		return local_3cl;
	}
	local_40 = twp->flag;
	twp->flag &= ~3;
	local_45h = 0;
	local_38i = LandCollList;
	local_44 = 0;
	local_24g = pwp->cstsp;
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
		njRotateY(0, (unsigned short)-twp->ang.y);
	}
	local_14.z = 0.0f;
	local_14.x = local_14.z;
	local_14.y = 1.0f;
	local_24g->angx = twp->ang.x;
	local_24g->angz = twp->ang.z;
	njCalcVector(0, &local_14, &local_24g->tnorm);
	local_14.z = 0.0f;
	local_14.x = local_14.z;
	local_14.y = pwp->p.height / 2.0f;
	njCalcVector(0, &local_14, &local_34m);
	local_14.z = 0.0f;
	local_14.x = local_14.z;
	local_14.y = pwp->p.height / 2.0f - pwp->p.pos_error * 0.5f;
	njCalcVector(0, &local_14, &local_20r);
	njPopMatrix(1);
	local_24g->radius = pwp->p.height / 2.0f;
	local_24g->pos.x = twp->pos.x + local_20r.x;
	local_24g->pos.y = twp->pos.y + local_20r.y;
	local_24g->pos.z = twp->pos.z + local_20r.z;
	local_24g->spd = mwp->spd;
	CL_ColPolListUpNear(local_24g);
	for (local_28g = 0; local_28g < numLandCollList; local_28g++)
	{
		if (CL_ColPolCheckTouchRe(local_24g, local_38i[local_28g].pObject, local_38i[local_28g].slAttribute) != 0)
		{
			local_14.x = 1.0f;
			local_14.z = 0.0f;
			local_14.y = local_14.z;
			local_5c = VectorAngle(&local_14, &local_24g->normal2, 0);
			if (local_5c <= 0x2c00)
			{
				if (pwp->spd.y <= 0.0f || (pwp->spd.y > 0.0f && (local_40 & 3) == 0))
				{
					local_45h = 1;
					local_44 = local_38i[local_28g].pObject;
					if (mwp->spd.x != 0.0f || mwp->spd.z != 0.0f)
					{
						local_64v = (long)(asin((double)local_24g->normal2.z) * 65536.0 / 6.283184);
						local_68k = -((int)(asin((double)local_24g->normal2.x) * 65536.0 / 6.283184));
						if (local_24g->normal2.y < 0.0f)
						{
							local_6cn = 0x8000 - local_64v & 0xffff;
							local_78r.y = 0x8000 - local_68k & 0xffff;
							local_78r.z = DiffAngle(twp->ang.x, local_6cn);
							local_78r.x = DiffAngle(twp->ang.z, local_78r.y);
							if (local_78r.z < local_78r.x)
							{
								local_24g->angx = local_6cn;
								local_24g->angz = local_68k;
							}
							else
							{
								local_24g->angx = local_64v;
								local_24g->angz = local_78r.y;
							}
						}
						twp->ang.x = AdjustAngle(twp->ang.x, local_24g->angx, 0x1000);
						twp->ang.z = AdjustAngle(twp->ang.z, local_24g->angz, 0x1000);
					}
					mwp->ang_aim.x = local_24g->angx;
					mwp->ang_aim.z = local_24g->angz;
					local_24g->pos.x = local_24g->pshbk.x + local_24g->anaspdh.x;
					local_24g->pos.y = local_24g->pshbk.y + local_24g->anaspdh.y;
					local_24g->pos.z = local_24g->pshbk.z + local_24g->anaspdh.z;
					local_60m = local_38i[local_28g].pTask;
					if (local_60m != 0)
					{
						pwp->ttp = local_60m;
						PSSGCollisionForceWorkEffect(twp, pwp, local_24g, &local_34m);
					}
					local_14.x = local_24g->pos.x - local_34m.x;
					local_14.y = local_24g->pos.y - local_34m.y;
					local_14.z = local_24g->pos.z - local_34m.z;
					local_88 = twp->pos.x - local_14.x;
					local_84.x = twp->pos.y - local_14.y;
					local_84.y = twp->pos.z - local_14.z;
					local_84.z = local_88 * local_88 + local_84.x * local_84.x + local_84.y * local_84.y;
					if (local_84.z > 0.0001f)
					{
						twp->pos = local_14;
					}
					local_24g->spd.z = 0.0f;
					local_24g->spd.y = 0.0f;
					local_24g->spd.x = 0.0f;
					twp->flag |= 1;
				}
			}
			else
			{
				local_94j.x = -mwp->spd.x;
				local_94j.y = -mwp->spd.y;
				local_94j.z = -mwp->spd.z;
				if (njScalor(&local_94j) != 0.0f)
				{
					___njUnitVector(&local_94j);
					local_5c = VectorAngle(&local_94j, &local_24g->normal2, 0);
					if (local_5c <= 0x2c00)
					{
						if (pwp->spd.x >= pwp->p.crash_speed)
						{
							local_3cl = 2;
						}
						else
						{
							local_3cl = 1;
						}
					}
				}
				local_24g->pos = local_24g->pshbk;
				twp->pos.x = local_24g->pshbk.x - local_34m.x;
				twp->pos.y = local_24g->pshbk.y - local_34m.y;
				twp->pos.z = local_24g->pshbk.z - local_34m.z;
				local_24g->spd = local_24g->anaspdh;
			}
		}
	}
	if (local_45h != 1)
	{
		twp->pos.x += mwp->spd.x;
		twp->pos.y += mwp->spd.y;
		twp->pos.z += mwp->spd.z;
	}
	return local_3cl;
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

// FUNCTION: SADX 0x004ec250
void PResetPosition(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	int local_1c;
	float local_18;
	struct NJS_POINT3 v;

	v = mwp->spd;
	if ((twp->flag & 3) != 0 && (pwp->attr & 0x4000) != 0)
	{
		PConvertVector_G2N(&pwp->floor_normal, &v, twp->ang.y);
	}
	else
	{
		PConvertVector_G2P(twp, &v);
	}
	if ((twp->flag & 3) != 0)
	{
		v.y = 0.0f;
	}
	if ((twp->flag & 3) != 0)
	{
		if ((pwp->last_attr & 0xc) == 0)
		{
			local_18 = pwp->p.run_accel * 0.9f;
			if (v.x < 0.01f && v.x > -0.01f)
			{
				v.x = 0.0f;
			}
			if (v.z <= local_18 && -local_18 <= v.z)
			{
				v.z = 0.0f;
			}
		}
	}
	else
	{
		if (v.x <= 0.001f && v.x >= -0.001f)
		{
			v.x = 0.0f;
		}
		if (v.z <= 0.001f && v.z >= -0.001f)
		{
			v.z = 0.0f;
		}
	}
	pwp->spd = v;
	local_1c = 0xffff;
	twp->ang.x &= local_1c;
	twp->ang.y &= local_1c;
	twp->ang.z &= local_1c;
	mwp->ang_aim.x &= local_1c;
	mwp->ang_aim.y &= local_1c;
	mwp->ang_aim.z &= local_1c;
	if ((twp->flag & 3) != 0 && (pwp->attr & 0x4000) == 0)
	{
		pwp->dotp = -njInnerProduct(&vG, &pwp->floor_normal);
		return;
	}
	pwp->dotp = 1.0f;
}

// FUNCTION: SADX 0x004ec460
void PResetPositionForBuilding(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_18;
	struct NJS_POINT3 v;

	v = mwp->spd;
	PConvertVector_G2P(twp, &v);
	if (v.x <= 0.001f && v.x >= -0.001f)
	{
		v.x = 0.0f;
	}
	if (v.y <= 0.001f && v.y >= -0.001f)
	{
		v.y = 0.0f;
	}
	if (v.z <= 0.001f && v.z >= -0.001f)
	{
		v.z = 0.0f;
	}
	pwp->spd = v;
	if ((twp->flag & 1) != 0)
	{
		pwp->spd.y = 0.0f;
	}
	if (twp->pos.y > -18400.0f)
	{
		if (twp->pos.z < -160.0f)
		{
			twp->pos.z = -160.0f;
		}
		if (twp->pos.z > 160.0f)
		{
			twp->pos.z = 160.0f;
		}
		if (twp->pos.x < -20.0f)
		{
			twp->pos.x = -20.0f;
		}
		if (twp->pos.x > 300.0f)
		{
			twp->pos.x = 300.0f;
		}
		return;
	}
	if (twp->pos.y > -18845.0f)
	{
		local_18 = (-18400.0f - twp->pos.y) * 50.0f / 445.0f + 160.0f;
		if (-local_18 > twp->pos.z)
		{
			twp->pos.z = -local_18;
		}
		if (twp->pos.z > local_18)
		{
			twp->pos.z = local_18;
		}
		local_18 = (-18400.0f - twp->pos.y) * 140.0f / 445.0f + -20.0f;
		if (twp->pos.x < local_18)
		{
			twp->pos.x = local_18;
		}
		if (twp->pos.x > 300.0f)
		{
			twp->pos.x = 300.0f;
		}
		return;
	}
	if (twp->pos.y > -19000.0f)
	{
		if (twp->pos.z < -110.0f)
		{
			twp->pos.z = -110.0f;
		}
		if (twp->pos.z > 110.0f)
		{
			twp->pos.z = 110.0f;
		}
		if (twp->pos.x < 115.0f)
		{
			twp->pos.x = 115.0f;
		}
		if (twp->pos.x > 300.0f)
		{
			twp->pos.x = 300.0f;
		}
	}
}

// FUNCTION: SADX 0x004ec740
void PSetMotion(struct mtnjvwk *mjp)
{
	struct NJS_ACTION *local_cg;
	unsigned short local_8g;

	local_8g = mjp->reqaction;
	mjp->lastaction = mjp->action;
	mjp->flag = 0;
	if (mjp->action != mjp->reqaction && mjp->mtnmode != 2 && mjp->mtnmode != 0 && mjp->mtnmode != 0xe)
	{
		mjp->mtnmode = 1;
		mjp->acttimer = 0;
	}
	else
	{
		mjp->acttimer++;
	}
	switch (mjp->mtnmode)
	{
	case 0:
		mjp->nframe = 0.0f;
		mjp->action = local_8g;
		mjp->mtnmode = 1;
		mjp->start_frame = 0.0f;
		mjp->nframe = 0.0f;
		mjp->actwkptr = (struct NJS_ACTION *)MAlloc(8);
		mjp->actwkptr->object = mjp->plactptr[local_8g].actptr->object;
		mjp->actwkptr->motion = (struct NJS_MOTION *)MAlloc(0xc);
		mjp->actwkptr->motion->nbFrame = 2;
		mjp->actwkptr->motion->type = 3;
		mjp->actwkptr->motion->inp_fn = 2;
		mjp->actwkptr->motion->mdata = CAlloc(0x6f, 0x18);
		return;
	case 1:
		if (mjp->plactptr[local_8g].frame != 1.0f && mjp->plactptr[local_8g].actptr->object == mjp->plactptr[mjp->action].actptr->object)
		{
			FUN_004ed210(mjp);
			mjp->nframe = 0.0f;
		}
		else
		{
			mjp->nframe = 1.0f;
		}
		mjp->action = local_8g;
		mjp->mtnmode = 2;
		mjp->nextaction = (unsigned char)mjp->plactptr[local_8g].next;
	case 2:
		mjp->nframe += mjp->plactptr[local_8g].frame;
		if (mjp->nframe >= 1.0f)
		{
			mjp->mtnmode = mjp->plactptr[local_8g].mtnmode;
			PTerminateInterpolateMotion(mjp);
			PSetMotion_SetStartFrame(mjp);
		}
		return;
	case 3:
		local_cg = mjp->plactptr[local_8g].actptr;
		mjp->nframe += mjp->plactptr[local_8g].racio;
		while (local_cg->motion->nbFrame <= mjp->nframe)
		{
			mjp->nframe -= local_cg->motion->nbFrame;
		}
		while (mjp->nframe < 0.0f)
		{
			mjp->nframe = local_cg->motion->nbFrame + mjp->nframe;
		}
		break;
	case 9:
		local_cg = mjp->plactptr[local_8g].actptr;
		mjp->nframe = *mjp->spdp * mjp->plactptr[local_8g].racio + mjp->nframe;
		while (local_cg->motion->nbFrame <= mjp->nframe)
		{
			mjp->nframe -= local_cg->motion->nbFrame;
		}
		while (mjp->nframe < 0.0f)
		{
			mjp->nframe = local_cg->motion->nbFrame + mjp->nframe;
		}
		break;
	case 0xa:
		local_cg = mjp->plactptr[local_8g].actptr;
		mjp->nframe = *mjp->workp * mjp->plactptr[local_8g].racio + mjp->nframe;
		while (local_cg->motion->nbFrame <= mjp->nframe)
		{
			mjp->nframe -= local_cg->motion->nbFrame;
		}
		while (mjp->nframe < 0.0f)
		{
			mjp->nframe = local_cg->motion->nbFrame + mjp->nframe;
		}
		break;
	case 0xb:
		local_cg = mjp->plactptr[local_8g].actptr;
		mjp->nframe += *mjp->workp;
		if (local_cg->motion->nbFrame - 1.0f <= mjp->nframe)
		{
			PSetMotion_Next(mjp, local_8g);
		}
		return;
	case 4:
		local_cg = mjp->plactptr[local_8g].actptr;
		mjp->nframe += mjp->plactptr[local_8g].racio;
		if (local_cg->motion->nbFrame - 1.0f <= mjp->nframe)
		{
			PSetMotion_Next(mjp, local_8g);
		}
		return;
	case 6:
		local_cg = mjp->plactptr[local_8g].actptr;
		mjp->nframe -= mjp->plactptr[local_8g].racio;
		if (mjp->nframe < 0.0f)
		{
			PSetMotion_Next(mjp, local_8g);
		}
		return;
	case 8:
		local_cg = mjp->plactptr[local_8g].actptr;
		mjp->nframe += mjp->plactptr[local_8g].racio;
		if (local_cg->motion->nbFrame - 1.0f <= mjp->nframe)
		{
			mjp->acttimer = 0;
			if (mjp->plactptr[local_8g].frame != 1.0f && mjp->plactptr[local_8g].actptr->object == mjp->plactptr[mjp->nextaction].actptr->object)
			{
				local_8g = mjp->nextaction;
				mjp->reqaction = (unsigned char)local_8g;
				FUN_004ed210(mjp);
				mjp->nframe = 0.0f;
			}
			else
			{
				mjp->nframe = 1.0f;
			}
			mjp->action = local_8g;
			mjp->nextaction = (unsigned char)mjp->plactptr[local_8g].next;
			mjp->mtnmode = 2;
			mjp->nframe += mjp->plactptr[local_8g].frame;
			if (mjp->nframe >= 1.0f)
			{
				mjp->mtnmode = mjp->plactptr[local_8g].mtnmode;
				PTerminateInterpolateMotion(mjp);
				PSetMotion_SetStartFrame(mjp);
			}
		}
		return;
	case 5:
		local_cg = mjp->plactptr[local_8g].actptr;
		mjp->nframe += mjp->plactptr[local_8g].racio;
		if (local_cg->motion->nbFrame - 1.0f <= mjp->nframe)
		{
			mjp->nframe = local_cg->motion->nbFrame - 1.0f;
			mjp->flag |= 1;
		}
		return;
	case 7:
		local_cg = mjp->plactptr[local_8g].actptr;
		mjp->nframe -= mjp->plactptr[local_8g].racio;
		if (mjp->nframe < 0.0f)
		{
			mjp->nframe = 0.0f;
			mjp->flag |= 1;
		}
		return;
	case 0xc:
		local_cg = mjp->plactptr[local_8g].actptr;
		while (local_cg->motion->nbFrame <= mjp->nframe)
		{
			mjp->nframe -= local_cg->motion->nbFrame;
		}
		while (mjp->nframe < 0.0f)
		{
			mjp->nframe = local_cg->motion->nbFrame + mjp->nframe;
		}
		break;
	default:
		PTerminateInterpolateMotion(mjp);
		if (mjp->actwkptr != 0)
		{
			if (mjp->actwkptr->motion->mdata != 0)
			{
				Free(mjp->actwkptr->motion->mdata);
				mjp->actwkptr->motion->mdata = 0;
			}
			if (mjp->actwkptr->motion != 0)
			{
				Free(mjp->actwkptr->motion);
				mjp->actwkptr->motion = 0;
			}
			Free(mjp->actwkptr);
			mjp->actwkptr = 0;
		}
	}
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

// FUNCTION: SADX 0x004ed210
void FUN_004ed210(struct mtnjvwk *param_1)
{
	unsigned short local_1c;
	struct NJS_MOTION *local_18;
	unsigned short local_14;
	unsigned short local_10;
	struct NJS_MOTION *local_ci;
	unsigned short local_8g;

	local_1c = param_1->reqaction;
	local_14 = param_1->action;
	local_18 = param_1->plactptr[local_1c].actptr->motion;
	local_ci = param_1->plactptr[local_14].actptr->motion;
	if ((local_18->type & 4) != 0)
	{
		local_8g = 3;
	}
	else
	{
		local_8g = 2;
	}
	if ((local_ci->type & 4) != 0)
	{
		local_10 = 3;
	}
	else
	{
		local_10 = 2;
	}
	if (local_8g == 3 || local_10 == 3)
	{
		PInitializeInterpolateMotion2(param_1);
		return;
	}
	PInitializeInterpolateMotion2(param_1);
}

// FUNCTION: SADX 0x004ed2d0
void PInitializeInterpolateMotion2(struct mtnjvwk *mjp)
{
	void *local_244g;
	unsigned int local_240h;
	int local_23cg;
	void *local_238l;
	char *local_234t;
	char *local_230h;
	char *local_22ck;
	short local_228k;
	void *local_224k;
	unsigned int local_220g;
	int local_21c;
	void *local_218p;
	unsigned int local_214;
	int local_210r;
	void *local_20cs;
	void *local_208j;
	char *local_204p;
	unsigned int local_200;
	unsigned short local_1fcm;
	char *local_1f8h;
	unsigned long local_1f4i;
	char *local_1f0s;
	struct NJS_MOTION *local_1ec;
	unsigned short local_1e8u;
	unsigned short local_1e4i;
	struct NJS_MOTION *local_1e0k;
	struct obj *objlist[111];
	int local_18o;
	float local_14s;
	unsigned short local_10l;
	struct obj *local_ci;
	unsigned int local_8g;

	local_1fcm = mjp->reqaction;
	local_1e8u = mjp->action;
	local_ci = mjp->plactptr[local_1fcm].actptr->object;
	mjp->actwkptr->object = local_ci;
	FUN_004ccc20((int)local_ci, (int)objlist);
	local_1ec = mjp->plactptr[local_1fcm].actptr->motion;
	local_1e0k = mjp->plactptr[local_1e8u].actptr->motion;
	if ((local_1ec->type & 4) != 0)
	{
		local_10l = 3;
	}
	else
	{
		local_10l = 2;
	}
	if ((local_1e0k->type & 4) != 0)
	{
		local_1e4i = 3;
	}
	else
	{
		local_1e4i = 2;
	}
	local_1f8h = (char *)local_1ec->mdata;
	local_1f0s = (char *)local_1e0k->mdata;
	local_204p = (char *)mjp->actwkptr->motion->mdata;
	for (local_8g = 0; local_8g < mjp->plactptr[local_1fcm].objnum; local_8g++)
	{
		local_ci = objlist[local_8g];
		if ((*(int *)local_1f8h != 0 || *(int *)local_1f0s != 0) && (local_20cs = MAlloc(0x20)) != 0)
		{
			*(int *)local_204p = (int)local_20cs;
			*(int *)local_20cs = 0;
			if (*(int *)local_1f0s != 0)
			{
				local_210r = *(int *)local_1f0s;
				local_18o = *(int *)(local_1f0s + 8);
				local_1f4i = 0;
				for (local_200 = 0; (unsigned int)*(int *)((char *)local_210r + local_200 * 0x10) < mjp->nframe; local_200++)
				{
					if (local_200 >= local_18o - 1)
					{
						local_200 = 0;
						local_1f4i = local_18o - 1;
						break;
					}
					local_1f4i = local_200;
				}
				*(float *)((char *)local_20cs + 4) = *(float *)((char *)local_210r + local_1f4i * 0x10 + 4);
				*(float *)((char *)local_20cs + 8) = *(float *)((char *)local_210r + local_1f4i * 0x10 + 8);
				*(float *)((char *)local_20cs + 0xc) = *(float *)((char *)local_210r + local_1f4i * 0x10 + 0xc);
				if (local_200 != local_1f4i)
				{
					local_214 = *(int *)((char *)local_210r + local_200 * 0x10) - *(int *)((char *)local_210r + local_1f4i * 0x10);
					if (local_200 < local_1f4i)
					{
						local_214 += local_1e0k->nbFrame;
					}
					local_14s = (mjp->nframe - (unsigned int)*(int *)((char *)local_210r + local_1f4i * 0x10)) / local_214;
					*(float *)((char *)local_20cs + 4) = (*(float *)((char *)local_210r + local_200 * 0x10 + 4) - *(float *)((char *)local_210r + local_1f4i * 0x10 + 4)) * local_14s + *(float *)((char *)local_20cs + 4);
					*(float *)((char *)local_20cs + 8) = (*(float *)((char *)local_210r + local_200 * 0x10 + 8) - *(float *)((char *)local_210r + local_1f4i * 0x10 + 8)) * local_14s + *(float *)((char *)local_20cs + 8);
					*(float *)((char *)local_20cs + 0xc) = (*(float *)((char *)local_210r + local_200 * 0x10 + 0xc) - *(float *)((char *)local_210r + local_1f4i * 0x10 + 0xc)) * local_14s + *(float *)((char *)local_20cs + 0xc);
				}
			}
			else
			{
				*(float *)((char *)local_20cs + 4) = local_ci->pos[0];
				*(float *)((char *)local_20cs + 8) = local_ci->pos[1];
				*(float *)((char *)local_20cs + 0xc) = local_ci->pos[2];
			}
			*(int *)((char *)local_20cs + 0x10) = 1;
			if (*(int *)local_1f8h != 0)
			{
				local_218p = (void *)*(int *)local_1f8h;
				*(float *)((char *)local_20cs + 0x14) = *(float *)((char *)local_218p + 4);
				*(float *)((char *)local_20cs + 0x18) = *(float *)((char *)local_218p + 8);
				*(float *)((char *)local_20cs + 0x1c) = *(float *)((char *)local_218p + 0xc);
			}
			else
			{
				*(float *)((char *)local_20cs + 0x14) = local_ci->pos[0];
				*(float *)((char *)local_20cs + 0x18) = local_ci->pos[1];
				*(float *)((char *)local_20cs + 0x1c) = local_ci->pos[2];
			}
			*(int *)(local_204p + 8) = 2;
		}
		else
		{
			*(int *)local_204p = 0;
			*(int *)(local_204p + 8) = 0;
		}
		if ((*(int *)(local_1f8h + 4) != 0 || *(int *)(local_1f0s + 4) != 0) && (local_208j = MAlloc(0x20)) != 0)
		{
			*(int *)(local_204p + 4) = (int)local_208j;
			*(int *)local_208j = 0;
			if (*(int *)(local_1f0s + 4) != 0)
			{
				local_21c = *(int *)(local_1f0s + 4);
				local_1f4i = 0;
				local_18o = *(int *)(local_1f0s + 0xc);
				for (local_200 = 0; (unsigned int)*(int *)((char *)local_21c + local_200 * 0x10) < mjp->nframe; local_200++)
				{
					if (local_200 >= local_18o - 1)
					{
						local_200 = 0;
						local_1f4i = local_18o - 1;
						break;
					}
					local_1f4i = local_200;
				}
				*(int *)((char *)local_208j + 4) = *(int *)((char *)local_21c + local_1f4i * 0x10 + 4);
				*(int *)((char *)local_208j + 8) = *(int *)((char *)local_21c + local_1f4i * 0x10 + 8);
				*(int *)((char *)local_208j + 0xc) = *(int *)((char *)local_21c + local_1f4i * 0x10 + 0xc);
				if (local_200 != local_1f4i)
				{
					local_220g = *(int *)((char *)local_21c + local_200 * 0x10) - *(int *)((char *)local_21c + local_1f4i * 0x10);
					if (local_200 < local_1f4i)
					{
						local_220g += local_1e0k->nbFrame;
					}
					local_14s = (mjp->nframe - (unsigned int)*(int *)((char *)local_21c + local_1f4i * 0x10)) / local_220g;
					*(int *)((char *)local_208j + 4) = (int)(SubAngle(*(int *)((char *)local_21c + local_1f4i * 0x10 + 4), *(int *)((char *)local_21c + local_200 * 0x10 + 4)) * local_14s) + *(int *)((char *)local_208j + 4);
					*(int *)((char *)local_208j + 8) = (int)(SubAngle(*(int *)((char *)local_21c + local_1f4i * 0x10 + 8), *(int *)((char *)local_21c + local_200 * 0x10 + 8)) * local_14s) + *(int *)((char *)local_208j + 8);
					*(int *)((char *)local_208j + 0xc) = (int)(SubAngle(*(int *)((char *)local_21c + local_1f4i * 0x10 + 0xc), *(int *)((char *)local_21c + local_200 * 0x10 + 0xc)) * local_14s) + *(int *)((char *)local_208j + 0xc);
				}
			}
			else
			{
				*(int *)((char *)local_208j + 4) = local_ci->ang[0];
				*(int *)((char *)local_208j + 8) = local_ci->ang[1];
				*(int *)((char *)local_208j + 0xc) = local_ci->ang[2];
			}
			*(int *)((char *)local_208j + 0x10) = 1;
			if (*(int *)(local_1f8h + 4) != 0)
			{
				local_224k = (void *)*(int *)(local_1f8h + 4);
				*(int *)((char *)local_208j + 0x14) = *(int *)((char *)local_224k + 4);
				*(int *)((char *)local_208j + 0x18) = *(int *)((char *)local_224k + 8);
				*(int *)((char *)local_208j + 0x1c) = *(int *)((char *)local_224k + 0xc);
			}
			else
			{
				*(int *)((char *)local_208j + 0x14) = local_ci->ang[0];
				*(int *)((char *)local_208j + 0x18) = local_ci->ang[1];
				*(int *)((char *)local_208j + 0x1c) = local_ci->ang[2];
			}
			local_228k = *(short *)((char *)local_208j + 4);
			*(int *)((char *)local_208j + 4) = local_228k;
			local_228k = *(short *)((char *)local_208j + 8);
			*(int *)((char *)local_208j + 8) = local_228k;
			local_228k = *(short *)((char *)local_208j + 0xc);
			*(int *)((char *)local_208j + 0xc) = local_228k;
			local_228k = *(short *)((char *)local_208j + 0x14);
			*(int *)((char *)local_208j + 0x14) = local_228k;
			local_228k = *(short *)((char *)local_208j + 0x18);
			*(int *)((char *)local_208j + 0x18) = local_228k;
			local_228k = *(short *)((char *)local_208j + 0x1c);
			*(int *)((char *)local_208j + 0x1c) = local_228k;
			*(int *)((char *)local_208j + 0x14) = CreateNinjaAngle(*(int *)((char *)local_208j + 4), *(int *)((char *)local_208j + 0x14));
			*(int *)((char *)local_208j + 0x18) = CreateNinjaAngle(*(int *)((char *)local_208j + 8), *(int *)((char *)local_208j + 0x18));
			*(int *)((char *)local_208j + 0x1c) = CreateNinjaAngle(*(int *)((char *)local_208j + 0xc), *(int *)((char *)local_208j + 0x1c));
			*(int *)(local_204p + 0xc) = 2;
		}
		else
		{
			*(int *)(local_204p + 4) = 0;
			*(int *)(local_204p + 0xc) = 0;
		}
		if (local_1e4i == 3 || local_10l == 3)
		{
			local_230h = local_1f8h;
			local_22ck = local_1f0s;
			local_234t = local_204p;
			*(int *)(local_234t + 0x10) = *(int *)(local_204p + 0xc);
			*(int *)(local_234t + 0xc) = *(int *)(local_204p + 8);
			if (((local_10l == 3 && *(int *)(local_230h + 8) != 0) || (local_1e4i == 3 && *(int *)(local_22ck + 8) != 0)) && (local_238l = MAlloc(0x20)) != 0)
			{
				*(int *)(local_234t + 8) = (int)local_238l;
				*(int *)local_238l = 0;
				if (local_1e4i == 3 && *(int *)(local_22ck + 8) != 0)
				{
					local_23cg = *(int *)(local_22ck + 8);
					local_1f4i = 0;
					local_18o = *(int *)(local_22ck + 0x14);
					for (local_200 = 0; (unsigned int)*(int *)((char *)local_23cg + local_200 * 0x10) < mjp->nframe; local_200++)
					{
						if (local_200 >= local_18o - 1)
						{
							local_200 = 0;
							local_1f4i = local_18o - 1;
							break;
						}
						local_1f4i = local_200;
					}
					*(float *)((char *)local_238l + 4) = *(float *)((char *)local_23cg + local_1f4i * 0x10 + 4);
					*(float *)((char *)local_238l + 8) = *(float *)((char *)local_23cg + local_1f4i * 0x10 + 8);
					*(float *)((char *)local_238l + 0xc) = *(float *)((char *)local_23cg + local_1f4i * 0x10 + 0xc);
					if (local_200 != local_1f4i)
					{
						local_240h = *(int *)((char *)local_23cg + local_200 * 0x10) - *(int *)((char *)local_23cg + local_1f4i * 0x10);
						if (local_200 < local_1f4i)
						{
							local_240h += local_1e0k->nbFrame;
						}
						local_14s = (mjp->nframe - (unsigned int)*(int *)((char *)local_23cg + local_1f4i * 0x10)) / local_240h;
						*(float *)((char *)local_238l + 4) = (*(float *)((char *)local_23cg + local_200 * 0x10 + 4) - *(float *)((char *)local_23cg + local_1f4i * 0x10 + 4)) * local_14s + *(float *)((char *)local_238l + 4);
						*(float *)((char *)local_238l + 8) = (*(float *)((char *)local_23cg + local_200 * 0x10 + 8) - *(float *)((char *)local_23cg + local_1f4i * 0x10 + 8)) * local_14s + *(float *)((char *)local_238l + 8);
						*(float *)((char *)local_238l + 0xc) = (*(float *)((char *)local_23cg + local_200 * 0x10 + 0xc) - *(float *)((char *)local_23cg + local_1f4i * 0x10 + 0xc)) * local_14s + *(float *)((char *)local_238l + 0xc);
					}
				}
				else
				{
					*(float *)((char *)local_238l + 4) = local_ci->scl[0];
					*(float *)((char *)local_238l + 8) = local_ci->scl[1];
					*(float *)((char *)local_238l + 0xc) = local_ci->scl[2];
				}
				*(int *)((char *)local_238l + 0x10) = 1;
				if (local_10l == 3 && *(int *)(local_230h + 8) != 0)
				{
					local_244g = (void *)*(int *)(local_230h + 8);
					*(float *)((char *)local_238l + 0x14) = *(float *)((char *)local_244g + 4);
					*(float *)((char *)local_238l + 0x18) = *(float *)((char *)local_244g + 8);
					*(float *)((char *)local_238l + 0x1c) = *(float *)((char *)local_244g + 0xc);
				}
				else
				{
					*(float *)((char *)local_238l + 0x14) = local_ci->scl[0];
					*(float *)((char *)local_238l + 0x18) = local_ci->scl[1];
					*(float *)((char *)local_238l + 0x1c) = local_ci->scl[2];
				}
				*(int *)(local_234t + 0x14) = 2;
			}
			else
			{
				*(int *)(local_234t + 8) = 0;
				*(int *)(local_234t + 0x14) = 0;
			}
		}
		if (local_10l == 3 || local_1e4i == 3)
		{
			local_204p += 0x18;
		}
		else
		{
			local_204p += 0x10;
		}
		if (local_10l == 3)
		{
			local_1f8h += 0x18;
		}
		else
		{
			local_1f8h += 0x10;
		}
		if (local_1e4i == 3)
		{
			local_1f0s += 0x18;
		}
		else
		{
			local_1f0s += 0x10;
		}
	}
	if (local_10l == 3 || local_1e4i == 3)
	{
		mjp->actwkptr->motion->type = 7;
		mjp->actwkptr->motion->inp_fn = 3;
		return;
	}
	mjp->actwkptr->motion->type = 3;
	mjp->actwkptr->motion->inp_fn = 2;
}

// FUNCTION: SADX 0x004ee220
void PTerminateInterpolateMotion(struct mtnjvwk *mjp)
{
	char *local_10;
	unsigned short local_ci;
	int local_8g;

	local_10 = (char *)mjp->actwkptr->motion->mdata;
	local_ci = mjp->actwkptr->motion->inp_fn;
	for (local_8g = mjp->plactptr[mjp->reqaction].objnum; local_8g > 0; local_8g--)
	{
		if (*(int *)local_10 != 0)
		{
			Free((void *)*(int *)local_10);
			*(int *)local_10 = 0;
			*(int *)(local_10 + local_ci * 4) = 0;
		}
		local_10 += 4;
		if (*(int *)local_10 != 0)
		{
			Free((void *)*(int *)local_10);
			*(int *)local_10 = 0;
			*(int *)(local_10 + local_ci * 4) = 0;
		}
		local_10 += 4;
		if (local_ci == 3 && *(int *)local_10 != 0)
		{
			Free((void *)*(int *)local_10);
			*(int *)local_10 = 0;
			*(int *)(local_10 + local_ci * 4) = 0;
		}
		if (local_ci == 3)
		{
			local_10 += 0x10;
		}
		else
		{
			local_10 += 8;
		}
	}
}

// FUNCTION: SADX 0x004ee340
void PJoinVertexes(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	int local_7c;
	int local_78;
	void *local_74;
	void *local_70;
	struct NJS_POINT3 local_6c;
	struct NJS_POINT3 local_60o;
	struct NJS_POINT3 *local_54r;
	struct NJS_POINT3 *local_50h;
	int local_4ci;
	struct NJS_POINT3 *local_48y;
	struct NJS_POINT3 local_44u;
	struct NJS_POINT3 *local_38n;
	struct NJS_POINT3 *local_34m;
	struct NJS_POINT3 *local_30g;
	int local_2c;
	struct NJS_POINT3 local_28g;
	void *local_18;
	void *local_14;
	struct mtnjvwk *local_10;
	unsigned short local_ci;
	struct PL_JOIN_VERTEX *local_8g;

	local_10 = &pwp->mj;
	switch (local_10->jvmode)
	{
	case 0:
		for (local_8g = local_10->pljvptr; local_8g->objptr != 0; local_8g++)
		{
			switch (local_8g->inpmode)
			{
			case 0:
				local_8g->org = 0;
				break;
			case 1:
			case 2:
			case 3:
				local_8g->org = (struct NJS_POINT3 *)MAlloc(local_8g->numVertex * 0x30);
				local_14 = local_8g->srcobj->model;
				local_18 = local_8g->dstobj->model;
				for (local_ci = 0; local_ci < local_8g->numVertex; local_ci++)
				{
					local_8g->org[(local_ci << 2)] = *(struct NJS_POINT3 *)(*(int *)local_14 + local_8g->pnum[(local_ci << 1)] * 0xc);
					local_8g->org[(local_ci * 4 + 1)] = *(struct NJS_POINT3 *)(*(int *)((char *)local_14 + 4) + local_8g->pnum[(local_ci << 1)] * 0xc);
					local_8g->org[(local_ci * 4 + 2)] = *(struct NJS_POINT3 *)(*(int *)local_18 + local_8g->pnum[(local_ci << 1) + 1] * 0xc);
					local_8g->org[(local_ci * 4 + 3)] = *(struct NJS_POINT3 *)(*(int *)((char *)local_18 + 4) + local_8g->pnum[(local_ci << 1) + 1] * 0xc);
				}
				local_8g->srcdepth = SearchTheObjectTreeForTheObject(local_8g->objptr, local_8g->srcobj);
				local_8g->dstdepth = SearchTheObjectTreeForTheObject(local_8g->objptr, local_8g->dstobj);
				break;
			case 4:
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
				local_8g->org = 0;
				local_8g->srcdepth = SearchTheObjectTreeForTheObject(local_8g->objptr, local_8g->srcobj);
				local_8g->dstdepth = 0;
			}
		}
		local_10->jvmode = 1;
		return;
	case 1:
		if (local_10->mtnmode == 2)
		{
			CalcMMMatrix((float (*)[16])_nj_unit_matrix_, local_10->actwkptr, local_10->nframe, local_10->plactptr[local_10->reqaction].objnum, 0);
		}
		else
		{
			CalcMMMatrix((float (*)[16])_nj_unit_matrix_, local_10->plactptr[local_10->reqaction].actptr, local_10->nframe, local_10->plactptr[local_10->reqaction].objnum, 0);
		}
		for (local_8g = local_10->pljvptr; local_8g->objptr != 0; local_8g++)
		{
			if (local_8g->objptr != local_10->plactptr[local_10->reqaction].actptr->object)
			{
				continue;
			}
			if (local_8g->inpmode == 0)
			{
				continue;
			}
			if (local_8g->srcdepth == 0xff)
			{
				local_8g->srcdepth = SearchTheObjectTreeForTheObject(local_8g->objptr, local_8g->srcobj);
				if (local_8g->srcdepth == 0xff)
				{
					continue;
				}
			}
			GetMMMatrix(local_8g->srcdepth, (float (*)[16])&DAT_05baf490);
			if (local_8g->dstobj != 0)
			{
				if (local_8g->dstdepth == 0xff)
				{
					local_8g->dstdepth = SearchTheObjectTreeForTheObject(local_8g->objptr, local_8g->dstobj);
					if (local_8g->dstdepth == 0xff)
					{
						continue;
					}
				}
				local_34m = local_8g->srcobj->model->points;
				local_48y = local_8g->srcobj->model->normals;
				njSetMatrix(&DAT_05baf450, &DAT_05baf490);
				njInvertMatrix(&DAT_05baf450);
				GetMMMatrix(local_8g->dstdepth, (float (*)[16])&DAT_05baf410);
				local_38n = local_8g->dstobj->model->points;
				local_30g = local_8g->dstobj->model->normals;
				njSetMatrix(&DAT_05baf3d0, &DAT_05baf410);
				njInvertMatrix(&DAT_05baf3d0);
				switch (local_8g->inpmode)
				{
				case 1:
					for (local_ci = 0; local_ci < local_8g->numVertex; local_ci++)
					{
						local_4ci = local_8g->pnum[(local_ci << 1)];
						local_2c = local_8g->pnum[(local_ci << 1) + 1];
						local_50h = local_8g->org + (local_ci << 2);
						local_54r = local_8g->org + (local_ci * 4 + 2);
						njCalcPoint(&DAT_05baf490, local_50h, &local_44u);
						njCalcPoint(&DAT_05baf410, local_54r, &local_28g);
						local_44u.x = (local_44u.x + local_28g.x) * 0.5f;
						local_44u.y = (local_44u.y + local_28g.y) * 0.5f;
						local_44u.z = (local_44u.z + local_28g.z) * 0.5f;
						njCalcPoint(&DAT_05baf450, &local_44u, local_34m + local_4ci);
						njCalcPoint(&DAT_05baf3d0, &local_44u, local_38n + local_2c);
						njCalcVector(&DAT_05baf490, local_8g->org + (local_ci * 4 + 1), &local_44u);
						njCalcVector(&DAT_05baf410, local_8g->org + (local_ci * 4 + 3), &local_28g);
						local_44u.x += local_28g.x;
						local_44u.y += local_28g.y;
						local_44u.z += local_28g.z;
						___njUnitVector(&local_44u);
						njCalcVector(&DAT_05baf450, &local_44u, local_48y + local_4ci);
						njCalcVector(&DAT_05baf3d0, &local_44u, local_30g + local_2c);
					}
					break;
				case 2:
					njPushMatrix(&DAT_05baf3d0);
					njMultiMatrix(0, &DAT_05baf490);
					for (local_ci = 0; local_ci < local_8g->numVertex; local_ci++)
					{
						local_4ci = local_8g->pnum[(local_ci << 1)];
						local_2c = local_8g->pnum[(local_ci << 1) + 1];
						local_34m[local_4ci] = local_8g->org[(local_ci << 2)];
						njCalcPoint(0, local_8g->org + (local_ci << 2), local_38n + local_2c);
						local_48y[local_4ci] = local_8g->org[(local_ci * 4 + 1)];
						njCalcVector(0, local_8g->org + (local_ci * 4 + 1), local_30g + local_2c);
					}
					njPopMatrixEx();
					break;
				case 3:
					njPushMatrix(&DAT_05baf450);
					njMultiMatrix(0, &DAT_05baf410);
					for (local_ci = 0; local_ci < local_8g->numVertex; local_ci++)
					{
						local_4ci = local_8g->pnum[(local_ci << 1)];
						local_2c = local_8g->pnum[(local_ci << 1) + 1];
						local_38n[local_2c] = local_8g->org[(local_ci * 4 + 2)];
						njCalcPoint(0, local_8g->org + (local_ci * 4 + 2), local_34m + local_4ci);
						local_30g[local_2c] = local_8g->org[(local_ci * 4 + 3)];
						njCalcVector(0, local_8g->org + (local_ci * 4 + 3), local_48y + local_4ci);
					}
					njPopMatrixEx();
				}
			}
			else
			{
				local_6c.z = 0.0f;
				local_6c.y = local_6c.z;
				local_6c.x = local_6c.y;
				local_60o.z = 0.0f;
				local_60o.y = local_60o.z;
				local_60o.x = local_60o.y;
				if (local_8g->numVertex == 0)
				{
					local_60o.x = 1.0f;
				}
				else if (local_8g->numVertex == 1)
				{
					local_60o.y = 1.0f;
				}
				else
				{
					local_60o.z = 1.0f;
				}
				njPushMatrix(&DAT_05baf490);
				switch (local_8g->inpmode)
				{
				case 4:
					njCalcPoint(0, &local_6c, &pwp->righthand_pos);
					njCalcVector(0, &local_60o, &pwp->righthand_vec);
					break;
				case 5:
					njCalcPoint(0, &local_6c, &pwp->lefthand_pos);
					njCalcVector(0, &local_60o, &pwp->lefthand_vec);
					break;
				case 6:
					njCalcPoint(0, &local_6c, &pwp->rightfoot_pos);
					njCalcVector(0, &local_60o, &pwp->rightfoot_vec);
					break;
				case 7:
					njCalcPoint(0, &local_6c, &pwp->leftfoot_pos);
					njCalcVector(0, &local_60o, &pwp->leftfoot_vec);
					break;
				case 8:
					njCalcPoint(0, &local_6c, &pwp->user0_pos);
					njCalcVector(0, &local_60o, &pwp->user0_vec);
					break;
				case 9:
					njCalcPoint(0, &local_6c, &pwp->user1_pos);
					njCalcVector(0, &local_60o, &pwp->user1_vec);
				}
				njPopMatrixEx();
			}
		}
		break;
	default:
		for (local_8g = local_10->pljvptr; local_8g->objptr != 0; local_8g++)
		{
			if (local_8g->org != 0)
			{
				local_70 = local_8g->srcobj->model;
				local_74 = local_8g->dstobj->model;
				for (local_ci = 0; local_ci < local_8g->numVertex; local_ci++)
				{
					local_7c = local_8g->pnum[(local_ci << 1)];
					local_78 = local_8g->pnum[(local_ci << 1) + 1];
					*(struct NJS_POINT3 *)(*(int *)local_70 + local_7c * 0xc) = local_8g->org[(local_ci << 2)];
					*(struct NJS_POINT3 *)(*(int *)((char *)local_70 + 4) + local_7c * 0xc) = local_8g->org[(local_ci * 4 + 1)];
					*(struct NJS_POINT3 *)(*(int *)local_74 + local_78 * 0xc) = local_8g->org[(local_ci * 4 + 2)];
					*(struct NJS_POINT3 *)(*(int *)((char *)local_74 + 4) + local_78 * 0xc) = local_8g->org[(local_ci * 4 + 3)];
				}
				Free(local_8g->org);
				local_8g->org = 0;
			}
		}
	}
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

// FUNCTION: SADX 0x004ef250
void PlayerFaceMotionExec(struct task *tp)
{
	struct PL_FACE *local_1c;
	struct taskwk *local_18;
	struct facewk *local_14;
	struct taskwk *local_10;
	struct obj *local_cj;
	short i;

	local_18 = tp->twp;
	local_10 = playertwp[local_18->counter.b[0]];
	local_1c = (struct PL_FACE *)tp->mwp;
	if (local_10 == 0)
	{
		FreeTask(tp);
		return;
	}
	local_14 = &local_10->ewp->face;
	ExecEventFace(local_10);
	switch (local_18->mode)
	{
	case 0:
		local_1c->tblpoint = 0;
		playerpwp[local_18->counter.b[0]]->pfp = local_1c;
		if (local_1c->tbl == 0)
		{
			local_1c->sibling->sibling = local_1c->faceorg;
			local_1c->frame = 0.0f;
			local_1c->framespeed = 0.0f;
			local_18->mode = 1;
			return;
		}
		local_18->mode = 2;
	case 2:
		local_1c->lastface = local_1c->face;
		if (local_1c->tbl == 0 || local_1c->tbl[local_1c->tblpoint].nbFrame == 0)
		{
			local_1c->sibling->sibling = local_1c->faceorg;
			local_1c->frame = 0.0f;
			local_1c->framespeed = 0.0f;
			local_1c->face = 0;
			local_1c->tblpoint = 0;
			local_1c->tbl = 0;
			local_18->mode = 1;
			return;
		}
		local_1c->face = local_1c->tbl[local_1c->tblpoint].faceNo;
		local_1c->frame = 0.0f;
		local_1c->framespeed = 1.0f / local_1c->tbl[local_1c->tblpoint].nbFrame;
		local_18->mode = 3;
	case 3:
		if (local_1c->tbl == 0)
		{
			local_18->mode = 2;
			return;
		}
		local_1c->frame += local_1c->framespeed;
		if (local_1c->frame >= 1.0f)
		{
			local_1c->frame = 1.0f;
		}
		local_cj = local_1c->facebuf;
		i = 0;
		PlayerFaceModelInterpolateSub(local_cj, local_1c, &i);
		if (local_1c->frame >= 1.0f)
		{
			local_18->mode = 2;
			local_1c->tblpoint++;
		}
		local_1c->sibling->sibling = local_1c->facebuf;
		return;
	case 1:
		if (local_14->nbFrame != 0)
		{
			local_18->mode = 4;
		}
		else if (local_1c->tbl != 0)
		{
			local_18->mode = 2;
			return;
		}
		else
		{
			local_1c->frame = 0.0f;
			local_1c->framespeed = 0.0f;
			local_1c->sibling->sibling = local_1c->faceorg;
			return;
		}
	case 4:
		if (local_14->nbFrame == 0)
		{
			local_18->mode = 1;
			return;
		}
		local_1c->lastface = local_14->old;
		local_1c->face = local_14->__new;
		local_cj = local_1c->facebuf;
		local_1c->frame = (float)local_14->frame / (float)local_14->nbFrame;
		i = 0;
		PlayerFaceModelInterpolateSub(local_cj, local_1c, &i);
		local_1c->sibling->sibling = local_1c->facebuf;
	}
}

// FUNCTION: SADX 0x004ef550
void PlayerFaceModelInterpolateSub(struct obj *objbufp, struct PL_FACE *pfp, short *ip)
{
	struct NJS_POINT3 *local_18;
	struct obj *local_14;
	struct NJS_POINT3 *local_10;
	struct NJS_POINT3 *local_ci;
	char *local_8g;

	local_18 = objbufp->model->points;
	local_8g = (char *)pfp->facetypes->mdata + *ip * 0x10;
	if (*(int *)local_8g != 0)
	{
		local_10 = (struct NJS_POINT3 *)*(int *)((char *)*(int *)local_8g + pfp->lastface * 8 + 4);
		local_ci = (struct NJS_POINT3 *)*(int *)((char *)*(int *)local_8g + pfp->face * 8 + 4);
		InterpolatePointAsLiner(local_10, local_ci, local_18, pfp->frame, objbufp->model->nbPoint);
	}
	local_14 = objbufp->child;
	if (local_14 != 0)
	{
		(*ip)++;
		PlayerFaceModelInterpolateSub(local_14, pfp, ip);
	}
	local_14 = objbufp->sibling;
	if (local_14 != 0)
	{
		(*ip)++;
		PlayerFaceModelInterpolateSub(local_14, pfp, ip);
	}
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

// FUNCTION: SADX 0x004ef700
void PSetRippleEffect(unsigned char pno, struct NJS_POINT3 *pp, long *ap)
{
	float local_20;
	struct taskwk *local_1c;
	struct playerwk *local_18;
	struct NJS_POINT3 vec;

	local_1c = playertwp[pno];
	local_18 = playerpwp[pno];
	if (local_1c->pos.y + local_18->p.height < pp->y)
	{
		return;
	}
	if (njScalor(&local_18->spd) == 0.0f)
	{
		if ((float)(rand() / 32768.0) <= 0.9f)
		{
			return;
		}
	}
	else if ((float)(rand() / 32768.0) <= 0.8f)
	{
		return;
	}
	local_20 = fabs(local_18->spd.y) * 0.005f;
	vec.x = local_20 + 0.03f;
	vec.y = 0.0f;
	vec.z = 1.5f;
	CreateWaterripple(pp, &vec, local_18->p.rad * 0.1f);
}

// FUNCTION: SADX 0x004ef840
void PSetSplashEffect(struct taskwk *twp)
{
	struct NJS_POINT3 velo;
	int local_8g;

	velo.y = fabs(playerpwp[twp->counter.b[0]]->spd.y) * 0.5f;
	for (local_8g = 0; local_8g < 0x14; local_8g++)
	{
		velo.x = (0.5f - (float)(rand() / 32768.0)) * 2.0f;
		velo.z = (0.5f - (float)(rand() / 32768.0)) * 2.0f;
		CreateWater(&twp->pos, &velo, 0.2f);
	}
	dsPlay_oneshot(0x2f4, 0, 0, 0);
}

// FUNCTION: SADX 0x004ef920
void FUN_004ef920(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	struct NJS_POINT3 local_20;
	float local_10;
	float *local_ci;
	void (*local_8g)(particle_info *);

	local_ci = 0;
	local_8g = 0;
	local_10 = njScalor2(&param_2->spd.x);
	if (local_10 > 3.0f && param_3->mj.mtnmode == 0xc)
	{
		if ((param_3->attr & 0xc) != 0)
		{
			if ((float)(rand() / 32768.0) > 0.95f)
			{
				SetEffectSnowPiece(param_1->counter.b[0]);
			}
			dsPlay_timer(0xed, (int)param_1, 1, 0, 2);
		}
		else if ((param_3->attr & 0x10) != 0)
		{
			dsPlay_timer(0x2da, (int)param_1, 1, 0, 2);
		}
	}
	if ((param_3->attr & 8) != 0)
	{
		local_ci = &pi_psnow.scl;
		local_8g = CreateSnow2;
	}
	else if ((param_3->attr & 0x10) != 0)
	{
		local_ci = &pi_psand.scl;
		local_8g = CreateSand2;
	}
	if (local_ci != 0)
	{
		if (local_10 > 3.0f && (float)(rand() / 32768.0) <= 0.1f)
		{
			local_20.x = -param_3->p.height * 0.4f;
			local_20.y = 0.0f;
			local_20.z = 0.0f;
			PConvertVector_P2G(param_1, &local_20);
			local_ci[5] = param_1->pos.x + local_20.x;
			local_ci[6] = param_1->pos.y + local_20.y + 1.0f;
			local_ci[7] = param_1->pos.z + local_20.z;
			*local_ci = local_10 * 0.002f + (float)(rand() / 32768.0) * 0.01f;
			local_ci[8] = param_2->spd.x * 0.2f;
			local_ci[9] = param_2->spd.y * 0.2f;
			local_ci[0xa] = param_2->spd.z * 0.2f;
			local_8g((struct particle_info *)local_ci);
		}
		if (local_10 < 4.0f && param_3->mj.mtnmode != 0xc)
		{
			return;
		}
		if ((float)(rand() / 32768.0) <= 0.25f)
		{
			local_20.x = 0.0f;
			local_20.y = 0.0f;
			local_20.z = -param_2->force;
			PConvertVector_P2G(param_1, &local_20);
			local_ci[5] = param_1->pos.x + local_20.x + param_2->spd.x;
			local_ci[6] = param_1->pos.y + local_20.y + param_2->spd.y + 1.0f;
			local_ci[7] = param_1->pos.z + local_20.z + param_2->spd.z;
			*local_ci = local_10 * 0.002f + (float)(rand() / 32768.0) * 0.01f;
			local_ci[8] = param_2->spd.x * 0.2f + local_20.x;
			local_ci[9] = param_2->spd.y * 0.2f + local_20.y;
			local_ci[0xa] = param_2->spd.z * 0.2f + local_20.z;
			local_8g((struct particle_info *)local_ci);
		}
	}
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

// FUNCTION: SADX 0x004efcd0
static void LoopSECallForTheMode(struct task *tp)
{
	struct anywk *local_10;
	int local_ci;
	struct taskwk *local_8g;

	local_10 = tp->awp;
	local_ci = tp->awp->work.ub[4];
	local_8g = playertwp[local_ci];
	if (local_8g != 0 && local_8g->mode == local_10->work.sw[3])
	{
		if (local_ci == 0)
		{
			dsPlay_timer_v(local_10->work.ul[0], (int)tp, 1, 0, 2, local_8g->pos.x, local_8g->pos.y, local_8g->pos.z);
		}
		else
		{
			dsPlay_Dolby_time(local_10->work.ul[0], (int)tp, 1, 0, 2, local_8g);
		}
		return;
	}
	FreeTask(tp);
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

// FUNCTION: SADX 0x004f0160
void ExecFallingDownP(unsigned char pno)
{
	struct taskwk *local_8;

	local_8 = playertwp[pno];
	CameraSetEventCameraFunc(CameraStay, 0, 0);
	if (playerpwp[pno] != 0 && (playerpwp[pno]->item & 0x4000) != 0)
	{
		return;
	}
	switch (local_8->counter.b[1])
	{
	case 0:
		if (gu8flgPlayingMetalSonic != 0)
		{
			Serif_Play(0x7fe);
		}
		else
		{
			dsPlay_oneshot(0x5df, 0, 0, 0);
		}
		return;
	case 2:
		dsPlay_oneshot(0x5b9, 0, 0, 0);
		SetInputP(0, 0x18);
		return;
	case 3:
		dsPlay_oneshot(0x5ad, 0, 0, 0);
		SetInputP(0, 0x18);
		return;
	case 5:
		dsPlay_oneshot(0x574, 0, 0, 0);
		return;
	case 7:
		dsPlay_oneshot(0x584, 0, 0, 0);
		return;
	case 6:
		dsPlay_oneshot(0x599, 0, 0, 0);
	}
}

// FUNCTION: SADX 0x004f02a0
void FUN_004f02a0(struct task *param_1, unsigned char param_2)
{
	struct task *local_8;
	local_8 = CreateChildTask(8, GamePlayerMissed, param_1);
	local_8->dest = (void (*)(struct task *))FUN_005b5aa0;
	ExecFallingDownP(param_2);
}

// FUNCTION: SADX 0x004f02e0
void BreathCounterP(struct task *tp)
{
	int local_10;
	int local_ci;
	unsigned long local_8g;

	local_ci = tp->awp->work.ub[0];
	local_8g = tp->awp->work.ul[1];
	tp->awp->work.ul[1]++;
	if (local_8g < 0x30c && playerpwp[local_ci]->breathtimer < 0x3c)
	{
		FreeTask(tp);
		return;
	}
	if (local_8g == 0x30c)
	{
		if (local_ci != 0)
		{
			playertwp[local_ci]->flag |= 4;
			FreeTask(tp);
			return;
		}
		else
		{
			SetInputP((unsigned char)local_ci, 0x27);
			switch (playertp[local_ci]->twp->counter.b[1])
			{
			case 0:
				local_10 = 0x5e2;
				break;
			case 2:
				local_10 = 0x5bc;
				break;
			case 3:
				local_10 = 0x5ac;
				break;
			case 5:
				local_10 = 0x575;
				break;
			case 7:
				local_10 = 0x589;
			}
			if (gu8flgPlayingMetalSonic != 0)
			{
				Serif_Play(0x7fe);
			}
			else
			{
				dsPlay_oneshot(local_10, 0, 0, 0);
			}
		}
		BGM_Stop();
		return;
	}
	else if (local_8g == 0x3fc)
	{
		SetChangeGameMode(2);
		FreeTask(tp);
		return;
	}
	else if (CheckEditMode() != 0)
	{
		FreeTask(tp);
		playerpwp[local_ci]->breathtimer = 0;
		return;
	}
	if (local_8g <= 1)
	{
		tp->dest = DestructBreathCounterP;
		tp->disp = DisplayBreathCounterP;
		if (local_ci == 0)
		{
			Jingle_Play(0x60);
		}
	}
	tp->disp(tp);
}

// FUNCTION: SADX 0x004f04d0
void DisplayBreathCounterP(struct task *tp)
{
	struct NJS_POINT3 pos;
	struct NJS_POINT2 hv;
	int local_18o;
	int local_14s;
	struct taskwk *local_10l;
	float local_ci;
	unsigned int local_8g;

	local_14s = tp->awp->work.ub[0];
	local_8g = tp->awp->work.ul[1] - 0x1a4;
	local_ci = (int)local_8g % 0x3c * 1.0f / 60.0f;
	local_10l = playertwp[local_14s];
	local_18o = (int)local_8g / 0x3c;
	if (local_18o >= 5 || local_18o < 0)
	{
		return;
	}
	breathcount.value = 5 - local_18o;
	if (local_ci >= 0.3f)
	{
		local_ci = 0.3f;
	}
	local_ci = (1.0f + local_ci) * 2.0f;
	breathcount.scl = local_ci;
	pos = local_10l->pos;
	njProjectScreen(0, &pos, &hv);
	hv.y -= 96.0f;
	breathcount.pos.x = hv.x;
	breathcount.pos.y = hv.y;
	___njFogDisable();
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	FUN_0055de60(&breathcount);
	___njFogEnable();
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

// FUNCTION: SADX 0x004f0bd0
void PlayerLookingAt(struct task *tp)
{
	struct anywk *local_8;

	local_8 = tp->awp;
	if (playertwp[local_8->work.ub[0]] == 0 || local_8->work.ul[1]++ > local_8->work.ul[2])
	{
		FreeTask(tp);
	}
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

// FUNCTION: SADX 0x004f0e00
void SetVelocityP(unsigned char pno, float x, float y, float z)
{
	struct taskwk *local_20;
	struct playerwk *local_1c;
	struct motionwk2 *local_18;
	struct NJS_POINT3 v;

	local_20 = playertwp[pno];
	local_18 = playermwp[pno];
	local_1c = playerpwp[pno];
	if (local_18 == 0 || local_1c == 0 || local_20 == 0)
	{
		return;
	}
	local_18->spd.x = x;
	local_18->spd.y = y;
	local_18->spd.z = z;
	v.x = x;
	v.y = y;
	v.z = z;
	PConvertVector_G2P(local_20, &v);
	if (v.x <= 0.001f && v.x >= -0.001f)
	{
		v.x = 0.0f;
	}
	if (v.z <= 0.001f && v.z >= -0.001f)
	{
		v.z = 0.0f;
	}
	local_1c->spd = v;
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

// FUNCTION: SADX 0x004f1430
void SetRotationByVectorP(unsigned char pno, float x, float y, float z)
{
	float local_2cg;
	float local_28;
	long local_24;
	struct taskwk *local_20;
	float local_1c;
	float local_18;
	int local_14;
	float local_10;
	struct motionwk2 *local_ci;
	long local_8g;

	local_20 = playertwp[pno];
	local_ci = playermwp[pno];
	local_1c = njSqrt(x * x + y * y + z * z);
	local_24 = (long)(atan2((double)z, (double)x) * 65536.0 / 6.283184);
	local_18 = njSin(local_24);
	local_28 = (float)((float)fabs((double)(float)(local_18 * local_1c)));
	local_8g = (long)(acos((double)(-z / local_28)) * 65536.0 / 6.283184);
	local_10 = njSqrt(x * x + y * y);
	local_2cg = (float)((float)fabs((double)(float)(local_18 * local_1c)));
	local_14 = (int)(asin((double)(y / local_10)) * 65536.0 / 6.283184) - (int)(asin((double)local_2cg * njSin(local_8g) / local_10) * 65536.0 / 6.283184);
	local_20->ang.x = local_8g;
	local_20->ang.y = local_24;
	local_ci->ang_aim.y = local_20->ang.y;
	local_20->ang.z = local_14;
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

// FUNCTION: SADX 0x004f16f0
void SetPositionP(unsigned char pno, float x, float y, float z)
{
	unsigned char local_5;

	local_5 = DAT_05ba32d8[pno] & 0xff;
	if (playertwp[pno] == 0)
	{
		return;
	}
	playertwp[pno]->pos.x = x;
	playertwp[pno]->pos.y = y;
	playertwp[pno]->pos.z = z;
	pos_history[local_5][pno].x = x;
	pos_history[local_5][pno].y = y;
	pos_history[local_5][pno].z = z;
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

// FUNCTION: SADX 0x004f1860
long CheckCollisionP(struct NJS_POINT3 *vp, float d)
{
	struct CCL_INFO *local_38g;
	struct colliwk *local_34l;
	float local_30j;
	float local_2cg;
	struct taskwk *local_28;
	float *local_24;
	float local_20;
	float local_1c;
	int local_18;
	struct NJS_POINT3 v;

	local_24 = &vp->x;
	local_1c = *local_24;
	local_24++;
	local_30j = *local_24;
	local_24++;
	local_2cg = *local_24;
	local_24++;
	for (local_18 = 0; local_18 < 2; local_18++)
	{
		local_28 = playertwp[local_18];
		if (local_28 == 0)
		{
			continue;
		}
		local_34l = local_28->cwp;
		if (local_34l == 0)
		{
			continue;
		}
		local_38g = local_34l->info;
		local_24 = &local_38g->center.x;
		v.x = *local_24 - local_1c;
		local_24++;
		v.y = *local_24 - local_30j;
		local_24++;
		v.z = *local_24 - local_2cg;
		local_24++;
		local_20 = njScalor(&v);
		local_20 -= d;
		if (local_20 < 0.0f)
		{
			return local_18 + 1;
		}
	}
	return 0;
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

// FUNCTION: SADX 0x004f1a90
long GetPlayerRunningSpeed(unsigned char pno, float *v)
{
	struct taskwk *local_cg;
	struct playerwk *local_8g;

	local_cg = playertwp[pno];
	local_8g = playerpwp[pno];
	if (local_cg == 0)
	{
		return 0;
	}
	if ((local_cg->flag & 3) != 0)
	{
		*v = local_8g->spd.x;
	}
	else
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x004f1af0
long GetPlayerPosition(unsigned char pno, unsigned char frame, struct NJS_POINT3 *pos, long *ang)
{
	unsigned char local_5;

	local_5 = DAT_05ba32d8[pno] - frame & 0xff;
	if (playertwp[pno] == 0)
	{
		return 0;
	}
	if (pos != 0)
	{
		*pos = pos_history[local_5][pno];
	}
	if (ang != 0)
	{
		*ang = ang_history[local_5][pno][0];
		ang[1] = ang_history[local_5][pno][1];
		ang[2] = ang_history[local_5][pno][2];
	}
	return 1;
}

// FUNCTION: SADX 0x004f1bb0
long SetPlayerPosition(unsigned char pno, unsigned char frame, struct NJS_POINT3 *pos, long *ang)
{
	unsigned char local_5;

	local_5 = DAT_05ba32d8[pno] - frame & 0xff;
	if (playertwp[pno] == 0)
	{
		return 0;
	}
	if (pos != 0)
	{
		pos_history[local_5][pno] = *pos;
	}
	if (ang != 0)
	{
		ang_history[local_5][pno][0] = *ang;
		ang_history[local_5][pno][1] = ang[1];
		ang_history[local_5][pno][2] = ang[2];
	}
	return 1;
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

// FUNCTION: SADX 0x004f1d40
long GetTheNearestPlayerNumber(struct NJS_POINT3 *pos)
{
	float local_24;
	struct NJS_POINT3 v;
	float local_10l;
	long local_ci;
	int local_8g;

	local_ci = 0;
	local_10l = 10000000.0f;
	for (local_8g = 0; local_8g < 8; local_8g++)
	{
		if (playertwp[local_8g] != 0)
		{
			v = *pos;
			njSubVector(&v, &playertwp[local_8g]->pos);
			local_24 = njScalor(&v);
			if (local_10l > local_24)
			{
				local_10l = local_24;
				local_ci = local_8g;
			}
		}
	}
	return local_ci;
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

// FUNCTION: SADX 0x004f23a0
static void MomentMuteki(struct task *tp)
{
	struct taskwk *local_cg;
	struct playerwk *local_8g;

	local_cg = tp->twp;
	local_8g = playerpwp[local_cg->counter.b[0]];
	local_cg->wtimer++;
	if (local_cg->wtimer > 0x78)
	{
		if (local_8g != 0)
		{
			local_8g->item &= ~0x8000;
		}
		FreeTask(tp);
		return;
	}
	else if (local_8g != 0)
	{
		playerpwp[local_cg->counter.b[0]]->item |= 0x8000;
	}
}

// FUNCTION: SADX 0x004f2440
void SetHoldingItemIDP(unsigned char pno, long itemID)
{
	short *local_8;

	local_8 = (short *)playertwp[pno];
	PlayerHoldingItemID[*(unsigned char *)((char *)local_8 + 9)] = (char)itemID;
}

// FUNCTION: SADX 0x004f2470
long GetHoldingItemIDP(unsigned char pno)
{
	struct taskwk *local_8;

	local_8 = playertwp[pno];
	if (((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x2700 || ((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x2800 || ((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x2900)
	{
		switch (PlayerHoldingItemID[local_8->counter.b[1]])
		{
		case 5:
		case 0xa:
		case 0xb:
			return PlayerHoldingItemID[local_8->counter.b[1]];
		}
		return 0;
	}
	return PlayerHoldingItemID[local_8->counter.b[1]];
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

// FUNCTION: SADX 0x004f2670
void EntryIslandForP(float x, float y, float z, float r)
{
	int local_18;
	struct taskwk *local_14;
	struct playerwk *local_10;
	float local_ci;
	int local_8g;

	for (local_8g = 0; local_8g < 2; local_8g++)
	{
		local_14 = playertwp[local_8g];
		if (local_14 == 0 || local_14->pos.y < y)
		{
			continue;
		}
		local_10 = playerpwp[local_8g];
		local_ci = (x - local_14->pos.x) * (x - local_14->pos.x);
		local_ci = (y - local_14->pos.y) * (y - local_14->pos.y) + local_ci;
		local_ci = (z - local_14->pos.z) * (z - local_14->pos.z) + local_ci;
		local_ci = njSqrt(local_ci) - r;
		if (local_ci > 120.0f)
		{
			continue;
		}
		if (local_10->island_num < 0xf)
		{
			local_18 = local_10->island_num;
			local_10->island_list[local_18].x = x;
			local_10->island_list[local_18].y = y;
			local_10->island_list[local_18].z = z;
			local_10->island_list[local_18].r = r;
			local_10->island_list[local_18].d = local_ci;
			local_10->island_num++;
			return;
		}
	}
}

// FUNCTION: SADX 0x004f27d0
long PPresetAccelerationAir(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_44;
	float *local_40;
	float local_3cg;
	struct PL_LANDPOSI *local_38;
	int local_34;
	struct NJS_POINT3 local_30;
	long local_24s;
	struct NJS_POINT3 local_20h;
	struct NJS_POINT3 local_14m;

	local_40 = 0;
	local_14m = twp->pos;
	for (local_34 = 0; local_34 < pwp->island_num; local_34++)
	{
		local_38 = pwp->island_list + local_34;
		if (local_14m.y < local_38->y)
		{
			continue;
		}
		local_24s = (long)(atan2((double)(local_38->z - local_14m.z), (double)(local_38->x - local_14m.x)) * 65536.0 / 6.283184);
		local_44 = SubAngle(twp->ang.y, local_24s);
		if (local_44 > 0x1800 || local_44 < -0x1800)
		{
			local_3cg = (local_38->z - local_14m.z) * (local_38->z - local_14m.z);
			local_3cg = (local_38->x - local_14m.x) * (local_38->x - local_14m.x) + local_3cg;
			local_3cg = njSqrt(local_3cg);
			if (local_3cg > local_38->r)
			{
				continue;
			}
		}
		if (local_40 != 0 && local_40[4] < local_38->d)
		{
			continue;
		}
		local_38->angy_dif = local_44;
		local_38->angy_aim = local_24s;
		local_40 = &local_38->x;
	}
	if (local_40 == 0)
	{
		return 0;
	}
	local_44 = *(int *)((char *)local_40 + 0x18);
	if (local_44 > 0x1800 || local_44 < -0x1800 || local_40[4] < 0.0f)
	{
		return 0;
	}
	local_44 = twp->ang.y;
	local_24s = mwp->ang_aim.y;
	PGetRotation(twp, mwp, pwp);
	twp->ang.y = local_44;
	local_44 = mwp->ang_aim.y;
	mwp->ang_aim.y = local_24s;
	local_44 = DiffAngle(local_44, *(int *)((char *)local_40 + 0x1c));
	if (local_44 > 0x1800)
	{
		return 0;
	}
	local_24s = *(int *)((char *)local_40 + 0x1c);
	local_14m.x -= *local_40;
	local_14m.y -= local_40[1];
	local_14m.z -= local_40[2];
	local_40[5] = njSqrt(local_14m.x * local_14m.x + local_14m.z * local_14m.z);
	local_20h = mwp->spd;
	local_30.x = 0.0f;
	local_30.y = -pwp->p.weight;
	local_30.z = 0.0f;
	for (local_34 = 0; local_34 < 0x78; local_34++)
	{
		local_20h.x = pwp->p.air_resist_air * local_20h.x + local_30.x + local_20h.x;
		local_20h.y = pwp->p.air_resist_y * local_20h.y + local_30.y + local_20h.y;
		local_20h.z = pwp->p.air_resist_z * local_20h.z + local_30.z + local_20h.z;
		if (-pwp->p.lim_v_spd > local_20h.y)
		{
			local_20h.y = -pwp->p.lim_v_spd;
		}
		local_14m.x += local_20h.x;
		local_14m.y += local_20h.y;
		local_14m.z += local_20h.z;
		if (local_14m.y <= local_40[1])
		{
			local_14m.x = *local_40 - twp->pos.x + local_14m.x;
			local_14m.z = local_40[2] - twp->pos.z + local_14m.z;
			local_3cg = njSqrt(local_14m.x * local_14m.x + local_14m.z * local_14m.z);
			if (local_3cg > local_40[5])
			{
				local_3cg = local_40[5] - local_40[3] * 0.75f - local_3cg;
				local_20h.x = njCos(local_24s) * local_3cg;
				local_20h.y = 0.0f;
				local_20h.z = njSin(local_24s) * local_3cg;
			}
			else if (local_40[5] - local_40[3] * 0.75f < local_3cg)
			{
				if (local_20h.x * local_20h.x + local_20h.z * local_20h.z > pwp->p.run_speed)
				{
					local_3cg = local_40[5] - local_40[3] - local_3cg;
					local_20h.x = njCos(local_24s) * local_3cg;
					local_20h.y = 0.0f;
					local_20h.z = njSin(local_24s) * local_3cg;
				}
				else
				{
					local_20h.z = 0.0f;
					local_20h.y = local_20h.z;
					local_20h.x = local_20h.y;
				}
			}
			else
			{
				local_3cg = local_40[5] - local_40[3] * 0.5f - local_3cg;
				local_20h.x = njCos(local_24s) * local_3cg;
				local_20h.y = 0.0f;
				local_20h.z = njSin(local_24s) * local_3cg;
			}
			local_3cg = local_34 + 1.0f;
			local_20h.x /= local_3cg;
			local_20h.z /= local_3cg;
			if (local_20h.x > pwp->p.run_accel)
			{
				local_20h.x = pwp->p.run_accel;
			}
			if (-pwp->p.run_accel > local_20h.x)
			{
				local_20h.x = -pwp->p.run_accel;
			}
			if (local_20h.z > pwp->p.run_accel)
			{
				local_20h.z = pwp->p.run_accel;
			}
			if (-pwp->p.run_accel > local_20h.z)
			{
				local_20h.z = -pwp->p.run_accel;
			}
			mwp->acc.x += local_20h.x;
			mwp->acc.z += local_20h.z;
			if (*(int *)((char *)local_40 + 0x18) < 0x1000 && *(int *)((char *)local_40 + 0x18) > -0x1000)
			{
				twp->ang.y = AdjustAngle(twp->ang.y, *(int *)((char *)local_40 + 0x1c), 0x100);
			}
			PGetInertia(twp, mwp, pwp);
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x004f2dc0
void PPutHeldObject(struct taskwk *twp, struct taskwk *htwp, struct playerwk *pwp)
{
	struct NJS_POINT3 v;
	float local_14s;
	float local_10l;
	struct colliwk *local_ci;
	float local_8g;

	local_ci = htwp->cwp;
	if (local_ci == 0)
	{
		return;
	}
	local_14s = local_ci->info->a;
	local_8g = local_ci->info[1].a;
	if ((ssStageNumber << 8 | ssActNumber) == 0xc01 && GetPlayerCharacterName(0) == 5)
	{
		local_10l = pwp->p.rad + local_8g;
	}
	else if (local_14s < local_8g)
	{
		local_10l = pwp->p.rad + local_8g;
	}
	else
	{
		local_14s -= 0.5f;
		if (local_14s < local_8g)
		{
			local_10l = pwp->p.rad + local_8g;
		}
		else
		{
			local_10l = pwp->p.rad + local_14s;
		}
	}
	if (njSqrt((twp->pos.x - htwp->pos.x) * (twp->pos.x - htwp->pos.x) + (twp->pos.y - htwp->pos.y) * (twp->pos.y - htwp->pos.y) + (twp->pos.z - htwp->pos.z) * (twp->pos.z - htwp->pos.z)) < local_10l)
	{
		v = htwp->pos;
		njSubVector(&v, &twp->pos);
		v.y = 0.0f;
		___njUnitVector(&v);
		htwp->pos.x = v.x * local_10l + twp->pos.x;
		htwp->pos.z = v.z * local_10l + twp->pos.z;
	}
}

// FUNCTION: SADX 0x004f2f70
void PPlayADXAsWaiting(struct taskwk *twp)
{
	short local_1c;
	short local_18;
	int local_14;
	int local_10;
	int local_ci;
	short *local_8g;

	local_14 = twp->counter.b[1];
	local_10 = (ssStageNumber << 8 | ssActNumber) >> 8;
	local_ci = (ssStageNumber << 8 | ssActNumber) & 0xff;
	if (twp->counter.b[0] != 0)
	{
		return;
	}
	if (EV_CheckCansel() != 0)
	{
		return;
	}
	if (GetNumPlayer() == 0)
	{
		return;
	}
	if (local_14 == 5 && local_10 == 0x20 && local_ci == 2)
	{
		local_10 = 0;
	}
	local_8g = plADXNamePlayingAsWaiting[local_10];
	switch (local_14)
	{
	case 0:
		if (local_10 == 0x13)
		{
			local_18 = 0x18c;
		}
		else
		{
			local_18 = 0x186;
		}
		break;
	case 2:
		local_18 = 0x187;
		break;
	case 3:
		local_18 = 0x188;
		break;
	case 5:
		local_18 = 0x189;
		break;
	case 6:
		local_18 = 0x18a;
		break;
	case 7:
		local_18 = 0x18b;
	}
	if (local_8g != 0 && (float)(rand() / 32768.0) >= 0.5f)
	{
		while (*local_8g != -1)
		{
			if (*local_8g++ == local_14)
			{
				if ((local_1c = *local_8g++) == 1)
				{
					local_18 = *local_8g;
					break;
				}
				else
				{
					if (local_10 == 0x27 || local_10 == 0x28 || local_10 == 0x29)
					{
						local_ci = (long)((float)(rand() / 32768.0) * (float)local_1c);
						if (local_ci == local_1c)
						{
							local_ci--;
						}
					}
					local_1c = local_1c - 1;
					if (local_1c < local_ci)
					{
						local_ci = local_1c;
					}
					local_18 = local_8g[local_ci];
					break;
				}
			}
			local_8g += *local_8g + 1;
		}
	}
	Serif_Play(local_18);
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

// FUNCTION: SADX 0x004f3230
long NP_PCheckWhistle(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp, struct NP_PCHECKDATA pdatatbl)
{
	if (NP_ChkStageChaoGarden() == 0)
	{
		return 0;
	}
	if (twp->mode != pdatatbl.md_stand)
	{
		return 0;
	}
	if ((perG[twp->counter.b[0]].press & gChaofue_button) == 0)
	{
		return 0;
	}
	twp->mode = pdatatbl.md_cfue;
	pwp->mj.reqaction = pdatatbl.act_cfue;
	switch (GetPlayerNumber())
	{
	case 0:
		dsPlay_oneshot(0x307, 0, 0, 0);
		break;
	case 2:
		dsPlay_oneshot(0x308, 0, 0, 0);
		break;
	case 3:
		dsPlay_oneshot(0x31a, 0, 0, 0);
		break;
	case 5:
		dsPlay_oneshot(0x334, 0, 0, 0);
		break;
	case 6:
		IsndPlay(1, 0x5d, 0, 0x1f);
		break;
	case 7:
		dsPlay_oneshot(0x358, 0, 0, 0);
	}
	return 1;
}

// FUNCTION: SADX 0x004f3350
long NP_PCheckNade(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct taskwk *local_cg;
	long local_8g;

	if (NP_ChkStageChaoGarden() == 0)
	{
		return 0;
	}
	if ((perG[twp->counter.b[0]].on & gChaonade_button) == 0)
	{
		return 0;
	}
	local_8g = PCheckHoldObject(twp);
	if (local_8g != 0)
	{
		switch (PCheckColliAngle(twp, mwp))
		{
		case 1:
		case 2:
		case 3:
		case 4:
			if ((local_8g & 0x200) != 0)
			{
				local_cg = CCL_GetNearestKindDir(twp, 0x4000 - twp->ang.y, 0x2000, 0x92);
				if (local_cg != 0)
				{
					if (fabs(local_cg->pos.y - twp->pos.y) > 1.499f)
					{
						break;
					}
					return 1;
				}
			}
		}
	}
	return 0;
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
