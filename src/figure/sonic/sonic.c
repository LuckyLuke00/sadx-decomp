#include "decls.h"
#include <math.h>
#include "../../___now/___draw.h"
#include <stdlib.h>

// GLOBAL: SADX 0x05cc7b28
static struct obj *plheadeyelist[3];

// GLOBAL: SADX 0x05cc77b0
static struct PL_JOIN_VERTEX jv_list[37];

// GLOBAL: SADX 0x025de8f0
static struct CCL_INFO colli_info[2];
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
extern int DAT_05cc8658;
extern int DAT_05cc865c;

// FUNCTION: SADX 0x0053e630
void SonicTheHedgehog(struct task *tp)
{
	float local_3cj;
	struct taskwk *local_38g;
	float local_34l;
	long local_30j;
	int local_2cg;
	struct task *local_28;
	struct task *local_24;
	struct PL_JOIN_VERTEX *local_20;
	struct CCL_INFO *local_1c;
	int local_18;
	int local_14;
	struct taskwk *local_10;
	struct playerwk *local_ci;
	struct motionwk2 *local_8g;

	local_10 = tp->twp;
	local_8g = (struct motionwk2 *)tp->mwp;
	local_ci = (struct playerwk *)local_8g->work.l;
	gpCharTwp = local_10;
	gpCharPwp = local_ci;
	if ((local_10->flag & 0x20) != 0 && local_8g->spd.y <= 0.0f)
	{
		local_10->flag |= 2;
		local_10->ang.x = local_10->cwp->mytask->twp->ang.x;
		local_10->ang.z = local_10->cwp->mytask->twp->ang.z;
	}
	else
	{
		local_10->flag &= ~2;
	}
	if (CheckEditMode() != 0)
	{
		local_10->mode = 0x57;
	}
	else if (local_10->mode != 0x56)
	{
		chk_mode(local_10, local_8g, local_ci);
	}
	if (local_10->cwp != 0)
	{
		local_1c = local_10->cwp->info;
		if ((local_ci->item & 0x8000) != 0)
		{
			local_18 = 3;
			local_14 = 3;
		}
		else if ((local_ci->equipment & 0x8000) != 0)
		{
			local_18 = 3;
			local_14 = 3;
		}
		else if (local_10->mode == 0x2c)
		{
			local_18 = 2;
			local_14 = 3;
		}
		else if (local_10->mode == 6)
		{
			local_18 = 1;
			local_14 = 3;
		}
		else if ((local_10->flag & 0x100) != 0)
		{
			local_18 = 1;
			local_14 = 1;
		}
		else if (local_10->mode == 0x2d)
		{
			local_18 = 0;
			local_14 = 1;
		}
		else
		{
			local_18 = 0;
			local_14 = 0;
		}
		local_1c->damage = local_1c->damage & ~3 | (unsigned char)local_18 & 3;
		local_1c->damage = local_1c->damage & ~0xc | (unsigned char)local_14 << 2 & 0xc;
		if (local_10->mode == 0x48)
		{
			local_10->cwp->info[1].attr &= ~0x10;
		}
		else
		{
			local_10->cwp->info[1].attr |= 0x10;
		}
	}
	if ((local_10->flag & 0x100) != 0)
	{
		local_ci->free.sw[1]++;
	}
	flagSuperSonicMode = local_10->mode >= 0x4b && local_10->mode <= 0x52;
	switch (local_10->mode)
	{
	case 0:
		local_10->counter.b[1] = 0;
		PInitialize(local_10->counter.b[0], tp);
		local_ci = (struct playerwk *)local_8g->work.l;
		local_ci->mj.plactptr = sonic_action;
		local_ci->mj.reqaction = 0;
		if (gu8flgPlayingMetalSonic == 0 && ___SONIC_OBJECTS[6]->sibling != ___SONIC_OBJECTS[5])
		{
			___SONIC_OBJECTS[6]->sibling = ___SONIC_OBJECTS[5];
			local_ci->mj.pljvptr = jv_list;
			local_ci->mj.pljvptr[0xb].dstobj = ___SONIC_OBJECTS[6]->sibling;
			local_ci->mj.jvmode = 0;
			PJoinVertexes(local_10, local_8g, local_ci);
			local_ci->mj.pljvptr = jv_list;
		}
		OldObj = ___SONIC_OBJECTS[6]->sibling;
		CCL_Init(tp, colli_info, 2, 0);
		local_10->cwp->info->a = local_ci->p.rad;
		local_10->mode = 1;
		local_ci->waittimer = 0;
		LoadPlayersTexture(0);
		if (gu8flgPlayingMetalSonic != 0)
		{
			LoadPlayersTexture(8);
		}
		local_ci->free.f[6] = 0.0f;
		local_ci->free.f[7] = 0.0f;
		FUN_0054e480(local_10->counter.b[0], (float *)plheadeyelist);
		PSetMotion(&local_ci->mj);
		if (gu8flgPlayingMetalSonic == 0)
		{
			local_20 = jv_list;
		}
		else
		{
			local_20 = aJvListMetalSonic;
		}
		if (((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x1300)
		{
			while (local_20->objptr != 0)
			{
				if (local_20->objptr == ___SONIC_OBJECTS[0x16])
				{
					local_20->inpmode = 2;
				}
				local_20++;
			}
		}
		else
		{
			while (local_20->objptr != 0)
			{
				if (local_20->objptr == ___SONIC_OBJECTS[0x16])
				{
					local_20->inpmode = 0;
				}
				local_20++;
			}
		}
		if (gu8flgPlayingMetalSonic == 0)
		{
			local_ci->mj.pljvptr = jv_list;
		}
		else
		{
			local_ci->mj.pljvptr = aJvListMetalSonic;
		}
		PJoinVertexes(local_10, local_8g, local_ci);
		if (gu8flgPlayingMetalSonic == 0)
		{
			local_24 = CreateElementalTask(2, 3, SonicFaceMotion);
			if (local_24 != 0)
			{
				local_24->twp->counter.b[0] = local_10->counter.b[0];
			}
			local_28 = CreateElementalTask(3, 3, SonicHeadSpikesShake);
			if (local_28 != 0)
			{
				local_28->twp->counter.b[0] = local_10->counter.b[0];
			}
		}
		tp->dest = SonicDestruct;
		tp->disp = SonicDisplay;
		break;
	case 1:
		PGetRotation(local_10, local_8g, local_ci);
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		SonicChangeWaitingMotion(local_10, local_8g, local_ci);
		break;
	case 2:
		if (local_ci->mj.lastaction == 0x1e && local_ci->mj.action != 0x1e)
		{
			local_ci->spd.x += local_ci->p.jog_speed;
		}
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		if (PSetPosition(local_10, local_8g, local_ci) == 2)
		{
			if (local_10->counter.b[0] == 0 && gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4c6, 0, 0, 0);
			}
			local_10->mode = 0x12;
			local_ci->mj.reqaction = 0x1b;
			PSetCrashEffect(local_10);
			local_ci->spd.x = -local_ci->spd.x * 0.3f;
			local_ci->spd.z = -local_ci->spd.z * 0.3f;
		}
		else
		{
			PResetPosition(local_10, local_8g, local_ci);
			SonicChangeRunningMotion(local_10, local_8g, local_ci);
		}
		break;
	case 3:
		PGetAcceleration1D(local_10, local_8g, local_ci);
		PGetSpeed1D(local_10, local_8g, local_ci);
		PSetPosition1D(local_10, local_8g, local_ci);
		SonicChangeRunningMotion(local_10, local_8g, local_ci);
		break;
	case 4:
		PGetRotation(local_10, local_8g, local_ci);
		PGetBreak(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		FUN_0054eaf0(local_10);
		if ((local_ci->equipment & 2) != 0)
		{
			if ((float)(rand() / 32768.0) < 0.1f)
			{
				for (local_2cg = 0; local_2cg < 3; local_2cg++)
				{
					CreateEffectSpinRibbon(local_10, 0x1f);
				}
			}
		}
		break;
	case 5:
		PGetRotation(local_10, local_8g, local_ci);
		PGetInertia(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		if (local_ci->spd.x >= local_ci->p.run_speed)
		{
			PSetDashEffect(local_10);
			local_ci->free.sb[0] |= 1;
			PSetSpinDSEffect(local_10);
		}
		break;
	case 6:
		SonicHomingOnRings(local_10, local_8g, local_ci);
		if (PSetPosition(local_10, local_8g, local_ci) == 2)
		{
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4c6, 0, 0, 0);
			}
			local_10->mode = 0x12;
			local_ci->mj.reqaction = 0x1b;
			local_10->flag &= ~0x400;
			local_ci->free.sw[2] = 0;
			dsStop_num(0x2fc);
			PSetCrashEffect(local_10);
		}
		else
		{
			PResetPosition(local_10, local_8g, local_ci);
			PSetDashEffect(local_10);
			local_ci->free.sb[0] |= 1;
		}
		break;
	case 7:
		PGetInertia(local_10, local_8g, local_ci);
		PGetSpeed1D(local_10, local_8g, local_ci);
		PSetPosition1D(local_10, local_8g, local_ci);
		PSetSpinDSEffect(local_10);
		break;
	case 8:
		PResetAngle(local_10, local_8g, local_ci);
		if (PPresetAccelerationAir(local_10, local_8g, local_ci) == 0)
		{
			PGetAccelerationAir(local_10, local_8g, local_ci);
		}
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 9:
		PGetAccelerationAir(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0xa:
		if (local_ci->spd.y >= local_ci->p.nocon_speed)
		{
			PGetFriction(local_10, local_8g, local_ci);
		}
		else
		{
			PGetAccelerationAir(local_10, local_8g, local_ci);
		}
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0xb:
		PGetGravity(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0xc:
		PResetAngle(local_10, local_8g, local_ci);
		if (PPresetAccelerationAir(local_10, local_8g, local_ci) == 0)
		{
			PGetAccelerationAir(local_10, local_8g, local_ci);
		}
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0xd:
		PGetBreak(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0xe:
		PResetAngle(local_10, local_8g, local_ci);
		SonicHomingOnTarget(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		PSetDashEffect(local_10);
		local_ci->free.sb[0] |= 1;
		PSetSpinDSEffect(local_10);
		break;
	case 0xf:
		if (local_ci->mj.reqaction == 0x15)
		{
			PGetBreak(local_10, local_8g, local_ci);
		}
		else
		{
			PGetAccelerationPushPull(local_10, local_8g, local_ci);
			if (gu8flgPlayingMetalSonic == 0)
			{
				if ((PCheckHoldObject(local_10) & 0x400) != 0)
				{
					dsPlay_timer(0xf, (int)local_10, 1, 0, 2);
				}
				if (local_ci->mj.lastaction == 0x15)
				{
					dsPlay_oneshot(0x4ca, 0, 0, 0);
				}
			}
		}
		PGetPushSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x10:
		if ((local_10->flag & 3) != 0)
		{
			PResetAngle(local_10, local_8g, local_ci);
		}
		PGetBreak(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x11:
		PGetBreak(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x12:
		PGetBreak(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x13:
		PGetRotation(local_10, local_8g, local_ci);
		PGetFriction(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x24:
		PSetPositionIn1D(local_10, local_8g, local_ci);
		SonicChangeHangingMotion(local_10, local_8g, local_ci);
		break;
	case 0x25:
		PSetPositionIn1D(local_10, local_8g, local_ci);
		SonicChangeHangingMotion(local_10, local_8g, local_ci);
		break;
	case 0x26:
		PSetPositionOn1D(local_10, local_8g, local_ci);
		SonicChangeLadderingMotion(local_10, local_8g, local_ci);
		break;
	case 0x27:
		PSetPositionOn1D(local_10, local_8g, local_ci);
		SonicChangeLadderingMotion(local_10, local_8g, local_ci);
		break;
	case 0x28:
		if (ExecutePlayerPanelJump(local_10, local_8g, local_ci) <= 0x1f)
		{
			local_ci->mj.reqaction = 0x48;
		}
		break;
		break;
	case 0x2a:
		PGetFriction(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x2b:
		PFaceChange(0, 0x1e);
		PGetFriction(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		if (PCheckPower(local_10, &local_30j, &local_34l) != 0)
		{
			local_8g->spd.x = (0.5f - (float)(rand() / 32768.0)) * local_34l;
			if ((local_10->flag & 3) != 0)
			{
				if ((float)(rand() / 32768.0) > 0.8f)
				{
					local_8g->spd.y = (float)(rand() / 32768.0) * 0.2f + 0.3f;
				}
			}
			local_8g->spd.z = (0.5f - (float)(rand() / 32768.0)) * local_34l;
		}
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x2c:
		PResetAngle(local_10, local_8g, local_ci);
		if (SonicLSAOnTarget(local_10, local_8g, local_ci) == 0)
		{
			local_10->mode = 0xc;
			local_ci->mj.reqaction = 0x12;
			local_10->flag &= ~0x500;
		}
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		PSetDashEffect(local_10);
		local_ci->free.sb[0] |= 1;
		break;
		break;
	case 0x15:
		PGetFriction(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x16:
		PGetFriction(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x17:
		PGetRotation(local_10, local_8g, local_ci);
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x18:
		PGetAccelerationPushPull(local_10, local_8g, local_ci);
		PGetPushSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x1a:
		PLockingOnTargetEnemy(local_10, local_8g, local_ci);
		PGetFriction(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x19:
		if (local_ci->mj.lastaction == 0x24 && local_ci->mj.action != 0x24)
		{
			local_ci->spd.x += local_ci->p.jog_speed;
		}
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		SonicChangeRunningMotion(local_10, local_8g, local_ci);
		break;
	case 0x1b:
		PGetBreak(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x1c:
		PResetAngle(local_10, local_8g, local_ci);
		if (PPresetAccelerationAir(local_10, local_8g, local_ci) == 0)
		{
			PGetAccelerationAir(local_10, local_8g, local_ci);
		}
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x1d:
		PResetAngle(local_10, local_8g, local_ci);
		if (PPresetAccelerationAir(local_10, local_8g, local_ci) == 0)
		{
			PGetAccelerationAir(local_10, local_8g, local_ci);
		}
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x1e:
		PGetAccelerationAir(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x1f:
		if (local_ci->spd.y >= local_ci->p.nocon_speed)
		{
			PGetFriction(local_10, local_8g, local_ci);
		}
		else
		{
			PGetAccelerationAir(local_10, local_8g, local_ci);
		}
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x20:
		PGetAccelerationPushPull(local_10, local_8g, local_ci);
		FUN_004e3110(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		if (gu8flgPlayingMetalSonic == 0 && (PCheckHoldObject(local_10) & 0x400) != 0)
		{
			dsPlay_timer(0xf, (int)local_10, 1, 0, 2);
		}
		break;
	case 0x21:
		PResetAngle(local_10, local_8g, local_ci);
		PLockingOnTargetEnemy(local_10, local_8g, local_ci);
		PGetFriction(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x22:
		PShakeObject(local_10, local_8g, local_ci);
		break;
	case 0x23:
		local_ci->htp->mwp->acc.x = local_ci->htp->mwp->acc.y = local_ci->htp->mwp->acc.z = local_ci->mj.nframe * 0.01f;
		break;
		break;
	case 0x2e:
		PGetAccelerationForBuilding(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		if (PSetPositionForBuilding(local_10, local_8g, local_ci) == 2)
		{
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4c6, 0, 0, 0);
			}
			local_10->mode = 0x32;
			local_ci->mj.reqaction = 0x2e;
			PSetCrashEffect(local_10);
			local_10->pos.x = local_ci->cstsp->tnorm.x * 5.0f + local_10->pos.x;
			local_10->pos.y = local_ci->cstsp->tnorm.y * 5.0f + local_10->pos.y;
			local_10->pos.z = local_ci->cstsp->tnorm.z * 5.0f + local_10->pos.z;
			local_ci->spd.x *= 0.2f;
			local_ci->spd.y = local_ci->p.jmp_y_spd;
			local_10->ang.x = 0;
			local_10->ang.z = 0xc000;
		}
		else
		{
			PResetPositionForBuilding(local_10, local_8g, local_ci);
			SonicChangeRunningMotion(local_10, local_8g, local_ci);
		}
		break;
	case 0x2f:
		PGetAccelerationForBuilding(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		if (PSetPositionForBuilding(local_10, local_8g, local_ci) == 2)
		{
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4c6, 0, 0, 0);
			}
			local_10->flag &= ~0x500;
			local_10->mode = 0x32;
			local_ci->mj.reqaction = 0x2e;
			PSetCrashEffect(local_10);
			local_10->pos.x = local_ci->cstsp->tnorm.x * 5.0f + local_10->pos.x;
			local_10->pos.y = local_ci->cstsp->tnorm.y * 5.0f + local_10->pos.y;
			local_10->pos.z = local_ci->cstsp->tnorm.z * 5.0f + local_10->pos.z;
			local_ci->spd.x *= 0.2f;
			local_ci->spd.y = local_ci->p.jmp_y_spd;
			local_10->ang.x = 0;
			local_10->ang.z = 0xc000;
		}
		else
		{
			PResetPositionForBuilding(local_10, local_8g, local_ci);
		}
		if (local_ci->spd.x >= local_ci->p.run_speed)
		{
			PSetDashEffect(local_10);
			local_ci->free.sb[0] |= 1;
			PSetSpinDSEffect(local_10);
		}
		break;
	case 0x31:
		PResetAngleForBuilding(local_10, local_8g, local_ci);
		PGetAccelerationForBuilding(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		if (PSetPositionForBuilding(local_10, local_8g, local_ci) == 2)
		{
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4c6, 0, 0, 0);
			}
			local_10->mode = 0x32;
			local_ci->mj.reqaction = 0x2e;
			PSetCrashEffect(local_10);
			local_10->pos.x = local_ci->cstsp->tnorm.x * 5.0f + local_10->pos.x;
			local_10->pos.y = local_ci->cstsp->tnorm.y * 5.0f + local_10->pos.y;
			local_10->pos.z = local_ci->cstsp->tnorm.z * 5.0f + local_10->pos.z;
			local_ci->spd.x *= 0.2f;
			local_ci->spd.y = local_ci->p.jmp_y_spd;
			local_10->ang.x = 0;
			local_10->ang.z = 0xc000;
			local_10->flag &= ~0x500;
		}
		else
		{
			PResetPositionForBuilding(local_10, local_8g, local_ci);
		}
		PResetPositionForBuilding(local_10, local_8g, local_ci);
		break;
	case 0x30:
		PResetAngleForBuilding(local_10, local_8g, local_ci);
		PGetAccelerationForBuilding(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		if (PSetPositionForBuilding(local_10, local_8g, local_ci) == 2)
		{
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4c6, 0, 0, 0);
			}
			local_10->mode = 0x32;
			local_ci->mj.reqaction = 0x2e;
			PSetCrashEffect(local_10);
			local_10->pos.x = local_ci->cstsp->tnorm.x * 5.0f + local_10->pos.x;
			local_10->pos.y = local_ci->cstsp->tnorm.y * 5.0f + local_10->pos.y;
			local_10->pos.z = local_ci->cstsp->tnorm.z * 5.0f + local_10->pos.z;
			local_ci->spd.x *= 0.2f;
			local_ci->spd.y = local_ci->p.jmp_y_spd;
			local_10->ang.x = 0;
			local_10->ang.z = 0xc000;
		}
		else
		{
			PResetPositionForBuilding(local_10, local_8g, local_ci);
		}
		PResetPositionForBuilding(local_10, local_8g, local_ci);
		break;
	case 0x32:
		PGetAccelerationForBuilding(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		local_10->pos.y += local_8g->spd.y;
		PResetPositionForBuilding(local_10, local_8g, local_ci);
		break;
	case 0x33:
		SonicHoldOnPillar(local_10, local_8g, local_ci);
		break;
	case 0x34:
		local_38g = local_ci->htp->twp;
		local_10->pos.y -= 0.5f;
		local_3cj = local_38g->pos.y + local_38g->cwp->info->center.y - local_38g->cwp->info->b;
		if (local_3cj >= local_10->pos.y)
		{
			local_10->pos.y = local_3cj;
		}
		SonicHoldOnPillar(local_10, local_8g, local_ci);
		break;
	case 0x35:
		local_10->ang.y = FUN_0054d8f0(local_10, local_8g, local_ci) + local_10->ang.y;
		SonicHoldOnPillar(local_10, local_8g, local_ci);
		break;
	case 0x36:
		local_10->ang.y -= FUN_0054d8f0(local_10, local_8g, local_ci);
		SonicHoldOnPillar(local_10, local_8g, local_ci);
		break;
	case 0x37:
		SonicHoldOnIcicle(local_10, local_8g, local_ci);
		break;
	case 0x38:
		SonicHoldOnIcicle(local_10, local_8g, local_ci);
		break;
	case 0x39:
		local_10->ang.y += 0x300;
		local_10->ang.y &= 0xfe00;
		SonicHoldOnIcicle(local_10, local_8g, local_ci);
		break;
	case 0x3a:
		local_10->ang.y -= 0x300;
		local_10->ang.y &= 0xfe00;
		SonicHoldOnIcicle(local_10, local_8g, local_ci);
		break;
	case 0x3b:
		SonicHoldOnIcicle(local_10, local_8g, local_ci);
		break;
	case 0x3c:
		local_10->pos.y += 0.3f;
		SonicHoldOnIcicle(local_10, local_8g, local_ci);
		break;
	case 0x3d:
		SetFreeCameraMode(1);
		PResetAngle(local_10, local_8g, local_ci);
		PGetInertia(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x3e:
		PGetAccelerationSnowBoard(local_10, local_8g, local_ci, 5.98f);
		PGetSpeed(local_10, local_8g, local_ci);
		if (PSetPosition(local_10, local_8g, local_ci) == 2)
		{
			if (local_10->counter.b[0] == 0 && gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4c6, 0, 0, 0);
			}
			local_10->mode = 0x44;
			if (VectorAngle(&local_8g->spd, &local_ci->wall_normal, &local_ci->cstsp->tnorm) > 0x8000)
			{
				local_ci->mj.reqaction = 0x6e;
			}
			else
			{
				local_ci->mj.reqaction = 0x6d;
			}
			PSetCrashEffect(local_10);
			if ((ssStageNumber << 8 | ssActNumber) == 0x802 && gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0xeb, 0, 0, 0);
			}
		}
		else
		{
			PResetPosition(local_10, local_8g, local_ci);
			SonicChangeSnowBoardMotion(local_10, local_8g, local_ci);
		}
		FUN_004ef920(local_10, local_8g, local_ci);
		break;
	case 0x40:
		FUN_004e06f0(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		FUN_004ef920(local_10, local_8g, local_ci);
		break;
	case 0x41:
		PResetAngle(local_10, local_8g, local_ci);
		FUN_004e02d0(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x42:
		PResetAngle(local_10, local_8g, local_ci);
		FUN_004e02d0(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x43:
		PResetAngle(local_10, local_8g, local_ci);
		FUN_004e0580(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		if (PSetPosition(local_10, local_8g, local_ci) != 0)
		{
			local_ci->mj.reqaction = 0x70;
		}
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x44:
		FUN_004e06f0(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		FUN_004ef920(local_10, local_8g, local_ci);
		break;
	case 0x45:
	{
		long local_54;
		struct NJS_POINT3 local_50;
		float local_40;

		if (PCheckPower(local_10, 0, &local_40) != 0 && local_40 != 0.0f)
		{
			local_54 = (long)((float)(rand() / 32768.0) * 65536.0);
			local_50.x = njSin(local_54) * local_40;
			local_50.z = njCos(local_54) * local_40;
			local_50.y = 0.0f;
			AddCameraOffset(&local_50);
			if ((float)(rand() / 32768.0) > 0.8f)
			{
				SetAccelerationP(local_10->counter.b[0], local_50.x * 0.5f, local_50.y, local_50.z * 0.1f);
			}
		}
		PRotatedByGravityAsPinball(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		if ((local_10->flag & 1) != 0)
		{
			local_8g->spd.y = 0.0f;
		}
		PResetPosition(local_10, local_8g, local_ci);
		if (local_ci->spd.x >= local_ci->p.run_speed)
		{
			PSetDashEffect(local_10);
			local_ci->free.sb[0] |= 1;
			PSetSpinDSEffect(local_10);
		}
		break;
	}
	case 0x46:
	{
		long local_68;
		struct NJS_POINT3 local_64;
		float local_58g;

		if (PCheckPower(local_10, 0, &local_58g) != 0 && local_58g != 0.0f)
		{
			local_68 = (long)((float)(rand() / 32768.0) * 65536.0);
			local_64.x = njSin(local_68) * local_58g;
			local_64.z = njCos(local_68) * local_58g;
			local_64.y = 0.0f;
			AddCameraOffset(&local_64);
		}
		PResetAngle(local_10, local_8g, local_ci);
		PGetInertia(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		if (local_ci->spd.x >= local_ci->p.run_speed)
		{
			PSetDashEffect(local_10);
			local_ci->free.sb[0] |= 1;
			PSetSpinDSEffect(local_10);
		}
		break;
	}
	case 0x47:
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x48:
		PGetRotation(local_10, local_8g, local_ci);
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x49:
		PGetRotation(local_10, local_8g, local_ci);
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x4a:
		PGetRotation(local_10, local_8g, local_ci);
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x4b:
		PGetRotation(local_10, local_8g, local_ci);
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x4c:
		PGetAcceleration(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		if (PSetPosition(local_10, local_8g, local_ci) == 2)
		{
			local_10->mode = 0x4b;
			local_ci->mj.reqaction = 0x86;
			local_ci->spd.x = -local_ci->spd.x * 0.3f;
			local_ci->spd.z = -local_ci->spd.z * 0.3f;
		}
		else
		{
			PResetPosition(local_10, local_8g, local_ci);
			SonicChangeRunningMotionS(local_10, local_8g, local_ci);
		}
		break;
	case 0x4d:
		PGetAcceleration1D(local_10, local_8g, local_ci);
		PGetSpeed1D(local_10, local_8g, local_ci);
		PSetPosition1D(local_10, local_8g, local_ci);
		SonicChangeRunningMotionS(local_10, local_8g, local_ci);
		FUN_0054eab0(local_10);
		local_ci->free.sb[0] |= 1;
		break;
	case 0x52:
		PResetAngle(local_10, local_8g, local_ci);
		PGetAccelerationAir(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x50:
		PGetAccelerationAir(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x4f:
		if (local_ci->spd.y >= local_ci->p.nocon_speed)
		{
			PGetFriction(local_10, local_8g, local_ci);
		}
		else
		{
			PGetAccelerationAir(local_10, local_8g, local_ci);
		}
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x4e:
		PResetAngle(local_10, local_8g, local_ci);
		PGetAccelerationAir(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x51:
		PResetAngle(local_10, local_8g, local_ci);
		SonicHomingOnTarget(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		FUN_0054eab0(local_10);
		local_ci->free.sb[0] |= 1;
		FUN_0054eb70(local_10);
		break;
	case 0x53:
		PGetBreak(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x54:
		ExecEventPath(local_10);
		break;
	case 0x55:
		if ((local_ci->mj.flag & 1) != 0 && local_ci->shadow.y_top > local_10->cwp->info->center.y && (local_ci->shadow.Attr_top & 2) != 0)
		{
			local_ci->spd.y = local_ci->shadow.y_top - local_10->cwp->info->center.y;
			if (local_ci->spd.y > 0.4f)
			{
				local_ci->spd.y = 0.4f;
			}
		}
		else
		{
			local_ci->spd.y = 0.0f;
		}
		PResetAngle(local_10, local_8g, local_ci);
		PGetBreak(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x56:
		if ((local_10->flag & 3) != 0)
		{
			local_ci->mj.reqaction = 0x57;
		}
		PResetAngle(local_10, local_8g, local_ci);
		PGetBreak(local_10, local_8g, local_ci);
		PGetSpeed(local_10, local_8g, local_ci);
		PSetPosition(local_10, local_8g, local_ci);
		PResetPosition(local_10, local_8g, local_ci);
		break;
	case 0x57:
		FUN_00548980(local_10, local_8g, local_ci);
	}
	PSetMotion(&local_ci->mj);
	if ((local_10->flag & 0x100) == 0)
	{
		if (gu8flgPlayingMetalSonic == 0)
		{
			if ((local_ci->equipment & 2) != 0)
			{
				___SONIC_OBJECTS[0x13]->sibling = ___SONIC_OBJECTS[0x3a];
				___SONIC_OBJECTS[0xe]->sibling = ___SONIC_OBJECTS[0x3c];
			}
			else
			{
				___SONIC_OBJECTS[0x13]->sibling = ___SONIC_OBJECTS[0x14];
				___SONIC_OBJECTS[0xe]->sibling = ___SONIC_OBJECTS[0xf];
			}
			if ((local_ci->equipment & 1) != 0)
			{
				___SONIC_OBJECTS[0x3e]->sibling = ___SONIC_OBJECTS[0x3f];
			}
			else
			{
				___SONIC_OBJECTS[0x3e]->sibling = ___SONIC_OBJECTS[3];
			}
		}
		PJoinVertexes(local_10, local_8g, local_ci);
	}
	if (gu8flgPlayingMetalSonic != 0)
	{
		if (local_ci->mj.reqaction == 0x92)
		{
			local_ci->rightfoot_pos.y = 0.0f;
			local_ci->leftfoot_pos.y = 0.0f;
			if (u8MetalSeRush == 0)
			{
				dsPlay_iloop(0x309, (int)local_10, 3, 0);
				u8MetalSeRush = 1;
			}
		}
		else
		{
			if (u8MetalSeRush == 1)
			{
				dsStop_num(0x309);
			}
			u8MetalSeRush = 0;
		}
	}
	FUN_00547230(local_10, local_8g, local_ci);
	SonicDisplay(tp);
	if (local_ci->htp != 0)
	{
		SonicHoldObject(local_10, local_8g, local_ci);
	}
	local_ci->free.sb[0] = local_ci->free.sb[0] << 1;
	CharacterShadow(local_10, &local_ci->shadow);
	if (local_ci->mj.action != 0x4b && local_ci->mj.action != 0x8f && (local_10->mode < 0x37 || local_10->mode > 0x3c))
	{
		EntryColliList(local_10);
		SET_COLLI_RANGE(local_10->cwp, njScalor(&local_ci->spd) + local_ci->p.height);
	}
	else
	{
		local_10->cwp->hit_num = -1;
		local_10->cwp->hit_cwp = 0;
		local_10->cwp->flag &= ~0x1f;
	}
	PSetupInput(local_10, local_8g, local_ci);
}

// FUNCTION: SADX 0x005417f0
void chk_mode(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct colliwk *local_7c;
	long local_78k;
	struct forcewk *local_74t;
	long local_70m;
	long local_6cj;
	int local_68k;
	long local_64v;
	struct NJS_POINT3 local_60m;
	struct taskwk *local_54i;
	struct NJS_POINT3 local_50k;
	struct NJS_POINT3 local_44;
	struct forcewk *local_38l;
	struct taskwk *local_34u;
	float local_30k;
	long local_2ck;
	long local_28h;
	struct colliwk *local_24h;
	struct NJS_POINT3 local_20o;
	struct task *local_10t;
	struct colliwk *local_cg;
	struct NP_PCHECKDATA ptbl;

	if (NP_ChkStageChaoGarden() != 0)
	{
		SetMovableYButtonP(twp->counter.b[0], GetSonicMovableYButton(twp, mwp, pwp));
	}
	if (pwp != 0 && (pwp->item & 0x8000) != 0)
	{
		twp->flag |= 0x8000;
		twp->wtimer = 0;
	}
	else if (twp->wtimer == 0)
	{
		if (SonicCheckDamage(twp, mwp, pwp) != 0)
		{
			twp->flag |= 0x8000;
			if ((twp->flag & 0x800) != 0)
			{
				SonicThrowTheObjectOut(twp, mwp, pwp);
			}
			twp->flag &= ~0x3b00;
			if ((pwp->item & 3) != 0)
			{
				pwp->item &= ~3;
			}
			else
			{
				DamegeRingScatter(twp->counter.b[0]);
			}
		}
		else
		{
			twp->flag &= ~0x8000;
		}
	}
	else
	{
		twp->wtimer--;
		twp->flag &= ~4;
	}
	switch (twp->mode)
	{
	case 1:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0 || SonicCheckBeInTheAir(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0 || SonicCheckHoldObject(twp, mwp, pwp) != 0 || SonicCheckStartSpin(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (NP_PCheckNade(twp, mwp, pwp) == 1)
		{
			twp->mode = 0x47;
			pwp->mj.reqaction = 0x82;
		}
		else
		{
			ptbl.md_stand = 1;
			ptbl.md_cfue = 0x4a;
			ptbl.act_cfue = 0x85;
			if (NP_PCheckWhistle(twp, mwp, pwp, ptbl) == 1)
			{
				return;
			}
		}
		if (PCheckPower(twp, 0, 0) != 0)
		{
			twp->mode = 2;
			pwp->mj.reqaction = 9;
			return;
		}
		else if (pwp->cstsp->tnorm.y < 0.77f && njScalor(&pwp->spd) > pwp->p.slide_speed)
		{
			twp->mode = 0x13;
			pwp->mj.reqaction = 0x1f;
			return;
		}
		break;
	case 2:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if (SonicCheckHoldObject(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartSpin(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if (SonicCheckStop(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if ((twp->cwp->flag & 0x10) != 0 && (twp->flag & 4) == 0 && (twp->cwp->hit_cwp->info[twp->cwp->hit_num].attr & 0x2000) == 0 && (twp->cwp->flag & 4) != 0)
		{
			switch (PCheckPushAngle(twp, mwp))
			{
			case 4:
				twp->mode = 0xf;
				pwp->mj.reqaction = 0x15;
				twp->flag &= ~0x2000;
			}
		}
		if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x >= pwp->p.jog_speed)
		{
			twp->mode = 0xd;
			pwp->mj.reqaction = 0x14;
			if (gu8flgPlayingMetalSonic != 0)
			{
				dsPlay_oneshot(0x308, 0, 0, 0);
			}
			else
			{
				dsPlay_oneshot(0x12, 0, 0, 0);
			}
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 3:
		twp->flag &= ~0x500;
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0 || SonicCheckBeInTheAir(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if (pwp->spd.x < pwp->p.jog_speed)
		{
			twp->mode = 2;
			pwp->mj.reqaction = 9;
			twp->flag &= ~0x2000;
			return;
		}
		if (SonicCheckStop(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 4:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			dsStop_num(0x2ff);
			dsStop_num(0x2fb);
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			ChangeMotionSonicSpin(pwp);
			pwp->work.f = 5.0f;
			twp->flag |= 0x500;
			dsStop_num(0x2ff);
			dsStop_num(0x2fb);
			return;
		}
		if (FUN_0054c720(twp, mwp, pwp) != 0)
		{
			return;
		}
		break;
	case 5:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			ChangeMotionSonicSpin(pwp);
			pwp->work.f = 5.0f;
			twp->flag |= 0x500;
			twp->flag &= ~0x2000;
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if (FUN_0054c9d0((unsigned char *)twp, (int)mwp, (int)pwp) != 0)
		{
			twp->flag &= ~0x500;
			return;
		}
		if ((perG[twp->counter.b[0]].press & action_button) != 0)
		{
			twp->mode = 2;
			pwp->mj.reqaction = 0x1d;
			twp->flag &= ~0x500;
			return;
		}
		break;
	case 6:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			pwp->free.sw[2] = 0;
			dsStop_num(0x2fc);
			if (pwp->spd.x > 2.0f)
			{
				pwp->spd.x = 2.0f;
			}
			twp->flag &= ~0x400;
			return;
		}
		if (pwp->free.sw[2]-- <= 0 || pwp->free.sw[3]++ > 0x168)
		{
			twp->mode = 0xd;
			pwp->mj.reqaction = 0x14;
			if (pwp->spd.x > 2.0f)
			{
				pwp->spd.x = 2.0f;
			}
			twp->flag &= ~0x400;
			pwp->free.sw[2] = 0;
			dsStop_num(0x2fc);
			return;
		}
		else
		{
			local_cg = twp->cwp->hit_cwp;
			if (local_cg != 0 && (local_10t = local_cg->mytask) != 0 && local_10t->twp->id == 0xb)
			{
				pwp->free.sw[3] = 0;
			}
		}
		GetPlayerPosition(twp->counter.b[0], 1, &local_20o, 0);
		if (njSqrt((local_20o.x - twp->pos.x) * (local_20o.x - twp->pos.x) + (local_20o.y - twp->pos.y) * (local_20o.y - twp->pos.y) + (local_20o.z - twp->pos.z) * (local_20o.z - twp->pos.z)) <= 1.5f)
		{
			twp->mode = 0xd;
			pwp->mj.reqaction = 0x14;
			if (pwp->spd.x > 2.0f)
			{
				pwp->spd.x = 2.0f;
			}
			twp->flag &= ~0x400;
			pwp->free.sw[2] = 0;
			dsStop_num(0x2fc);
			return;
		}
		break;
	case 7:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			ChangeMotionSonicSpin(pwp);
			pwp->work.f = 5.0f;
			twp->ang.z = 0;
			twp->ang.x = 0;
			twp->flag |= 0x500;
			twp->flag &= ~0x2000;
			return;
		}
		if (pwp->spd.x < 1.85f)
		{
			ChangeMotionSonicSpin(pwp);
			pwp->work.f = 5.0f;
			twp->ang.z = 0;
			twp->ang.x = 0;
			twp->flag |= 0x500;
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 8:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x > 0.0f)
			{
				twp->mode = 0xd;
				pwp->mj.reqaction = 0x14;
			}
			else if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				if (mwp->spd.y > -5.0f)
				{
					pwp->mj.reqaction = 2;
				}
				else
				{
					pwp->mj.reqaction = 0x13;
				}
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 2;
				SonicChangeRunningMotion(twp, mwp, pwp);
			}
			twp->flag &= ~0x500;
			return;
		}
		if (SonicCheckJumpCancel(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (PCheckJump(twp, pwp) != 0)
		{
			twp->mode = 0xe;
			SonicHomeOnTarget(twp, mwp, pwp);
			return;
		}
		if (PCheckJump2(twp, pwp) != 0)
		{
			pwp->spd.y = pwp->p.jmp_addit * 0.8f + pwp->spd.y;
		}
		return;
	case 9:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (mwp->spd.y <= 0.0f)
		{
			twp->mode = 0xc;
			if (pwp->mj.reqaction == 0x27)
			{
				pwp->mj.reqaction = 0x28;
			}
			else if (pwp->mj.reqaction == 0x29)
			{
				pwp->mj.reqaction = 0x2a;
			}
			else
			{
				pwp->mj.reqaction = 0x11;
			}
		}
		return;
	case 0xa:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (mwp->spd.y <= 0.0f)
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x11;
		}
		return;
	case 0xb:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x > 0.0f)
			{
				twp->mode = 0xd;
				pwp->mj.reqaction = 0x14;
			}
			else if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				if (mwp->spd.y > -5.0f)
				{
					pwp->mj.reqaction = 2;
				}
				else
				{
					pwp->mj.reqaction = 0x13;
				}
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 2;
				SonicChangeRunningMotion(twp, mwp, pwp);
			}
		}
		return;
	case 0xc:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x > 0.0f)
			{
				twp->mode = 0xd;
				pwp->mj.reqaction = 0x14;
			}
			else if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				if (mwp->spd.y > -5.0f)
				{
					pwp->mj.reqaction = 1;
				}
				else
				{
					pwp->mj.reqaction = 0x13;
				}
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 2;
				SonicChangeRunningMotion(twp, mwp, pwp);
			}
		}
		return;
	case 0xd:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->spd.x <= 0.0f && PCheckBreak(twp, mwp) != 0)
		{
			twp->mode = 2;
			pwp->mj.reqaction = 0x1e;
			PGetRotation(twp, mwp, pwp);
			twp->ang.y = mwp->ang_aim.y;
			return;
		}
		if (pwp->mj.reqaction != 0x14)
		{
			FUN_00547070(twp, mwp, pwp);
		}
		return;
	case 0xe:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		local_24h = twp->cwp->hit_cwp;
		if (pwp->free.sw[3]++ >= 0x168 || (local_24h != 0 && (local_24h->id == 0 || local_24h->id == 2 || local_24h->id == 3)))
		{
			pwp->free.sw[2] = -1;
			twp->mode = 8;
			return;
		}
		if (pwp->free.sw[2] >= 6.0f || (perG[twp->counter.b[0]].press & action_button) != 0)
		{
			pwp->free.sw[2] = 0;
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			twp->flag &= ~0x500;
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			twp->flag &= ~0x500;
			if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x > 0.0f)
			{
				twp->mode = 0xd;
				pwp->mj.reqaction = 0x14;
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
			}
			else if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				if (mwp->spd.y > -5.0f)
				{
					pwp->mj.reqaction = 2;
				}
				else
				{
					pwp->mj.reqaction = 0x13;
				}
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 2;
				SonicChangeRunningMotion(twp, mwp, pwp);
			}
		}
		return;
	case 0xf:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0 || SonicCheckBeInTheAir(twp, mwp, pwp) != 0 || SonicCheckStop(twp, mwp, pwp) != 0)
		{
			dsStop_num(0xf);
			return;
		}
		if ((twp->cwp->flag & 0x10) != 0 && (twp->flag & 4) == 0 && (twp->cwp->hit_cwp->info[twp->cwp->hit_num].attr & 0x2000) == 0 && (twp->cwp->flag & 4) != 0)
		{
			switch (PCheckPushAngle(twp, mwp))
			{
			case 4:
				break;
			case 3:
				if ((twp->flag & 0x800) == 0)
				{
					twp->mode = 2;
					pwp->mj.reqaction = 9;
					dsStop_num(0xf);
				}
				break;
			default:
				if ((twp->flag & 0x800) != 0)
				{
					twp->mode = 0x20;
					pwp->mj.reqaction = 0x30;
				}
				else
				{
					twp->mode = 2;
					pwp->mj.reqaction = 9;
				}
				dsStop_num(0xf);
			}
			return;
		}
		else
		{
			SonicThrowTheObjectOut(twp, mwp, pwp);
			twp->mode = 2;
			pwp->mj.reqaction = 9;
			dsStop_num(0xf);
			return;
		}
		break;
	case 0x10:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->mj.reqaction != 0x17 && pwp->mj.reqaction != 0x18)
		{
			if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				FUN_00547070(twp, mwp, pwp);
				return;
			}
			else
			{
				twp->mode = 2;
				SonicChangeRunningMotion(twp, mwp, pwp);
				return;
			}
		}
		else if (twp->wtimer <= 0)
		{
			if ((twp->flag & 3) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 2;
				SonicChangeRunningMotion(twp, mwp, pwp);
				return;
			}
			else
			{
				twp->mode = 0xc;
				pwp->mj.reqaction = 0x12;
			}
		}
		else if (twp->wtimer <= 0x3c && PCheckPower(twp, 0, 0) != 0)
		{
			if (SonicCheckJump(twp, mwp, pwp) != 0)
			{
				return;
			}
			else if ((twp->flag & 3) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 2;
				SonicChangeRunningMotion(twp, mwp, pwp);
				return;
			}
		}
		else if (twp->wtimer != 0x78 && (twp->flag & 3) != 0)
		{
			twp->ang.x = mwp->ang_aim.x;
			twp->ang.z = mwp->ang_aim.z;
			pwp->mj.reqaction = 0x18;
			return;
		}
		break;
	case 0x11:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0 || SonicCheckBeInTheAir(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0 || SonicCheckStop(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->spd.x >= 0.0f)
		{
			twp->mode = 2;
			SonicChangeRunningMotion(twp, mwp, pwp);
			return;
		}
		break;
	case 0x14:
		if ((pwp->equipment & 0x8000) != 0)
		{
			if (SonicCheckInputS(twp, mwp, pwp) != 0)
			{
				return;
			}
		}
		else if ((twp->flag & 0x800) != 0)
		{
			if (SonicCheckInputForH(twp, mwp, pwp) != 0)
			{
				return;
			}
		}
		else if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		break;
	case 0x12:
		if (pwp->mj.reqaction != 0x1b)
		{
			if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
			{
				return;
			}
			if (pwp->mj.reqaction != 0x1c)
			{
				FUN_00547070(twp, mwp, pwp);
			}
		}
		return;
	case 0x13:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0 || SonicCheckBeInTheAir(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0 || SonicCheckStartSpin(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (PCheckPower(twp, 0, 0) != 0)
		{
			twp->mode = 2;
			pwp->mj.reqaction = 9;
			return;
		}
		else if (njScalor(&mwp->spd) < pwp->p.slide_speed || pwp->cstsp->tnorm.y > 0.98f)
		{
			twp->mode = 1;
			pwp->waittimer = 0;
			pwp->mj.reqaction = 2;
			return;
		}
		break;
	case 0x24:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if ((twp->flag & 0x2000) != 0)
		{
			if (PCheckPower(twp, &local_28h, 0) != 0)
			{
				if (DiffAngle(twp->ang.y, local_28h) < 0x4000)
				{
					pwp->spd.x = 0.375f;
					if (pwp->mj.reqaction == 0x44)
					{
						pwp->mj.start_frame = 0.0f;
					}
					else
					{
						pwp->mj.start_frame = 32.0f;
					}
				}
				else
				{
					pwp->spd.x = -0.375f;
					if (pwp->mj.reqaction == 0x44)
					{
						pwp->mj.start_frame = 0.0f;
					}
					else
					{
						pwp->mj.start_frame = 32.0f;
					}
				}
				twp->mode = 0x25;
				pwp->mj.reqaction = 0x42;
				return;
			}
		}
		else
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			twp->flag &= ~0x2000;
			return;
		}
		if ((perG[twp->counter.b[0]].press & action_button) != 0)
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 0x25:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if ((twp->flag & 0x2000) != 0)
		{
			UNKNOWN_NO_CODE();
		}
		else
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			twp->flag &= ~0x2000;
			return;
		}
		if ((perG[twp->counter.b[0]].press & action_button) != 0)
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 0x26:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if ((twp->flag & 0x2000) != 0)
		{
			if (PCheckPower(twp, &local_2ck, 0) != 0)
			{
				if (DiffAngle(0xc000 - camera_twp->ang.y, local_2ck) < 0x4000)
				{
					pwp->spd.x = 0.375f;
					return;
				}
				else
				{
					pwp->spd.x = -0.375f;
					return;
				}
				twp->mode = 0x27;
			}
		}
		else
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			PClearSpeed(mwp, pwp);
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 0x27:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if ((twp->flag & 0x2000) != 0)
		{
			UNKNOWN_NO_CODE();
		}
		else
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			PClearSpeed(mwp, pwp);
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 0x28:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (CheckCollisionedForJumpPanel(twp) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			PClearSpeed(mwp, pwp);
			twp->mode = 0x29;
			pwp->mj.reqaction = 0x4a;
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			PClearSpeed(mwp, pwp);
			twp->mode = 1;
			pwp->waittimer = 0;
			pwp->mj.reqaction = 2;
			return;
		}
		break;
	case 0x29:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (CanIMakePanelJump(twp) <= 0)
		{
			twp->mode = 1;
			pwp->waittimer = 0;
			pwp->mj.reqaction = 2;
			return;
		}
		else if (PCheckJump(twp, pwp) == 2)
		{
			StartPlayerPanelJump(twp);
			twp->mode = 0x28;
			FUN_0054f8d0(pwp);
			if (gu8flgPlayingMetalSonic != 0)
			{
				dsPlay_oneshot(0x307, 0, 0, 0);
			}
			else
			{
				dsPlay_oneshot(0x11, 0, 0, 0);
			}
		}
		return;
	case 0x2a:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((swdatae[twp->counter.b[0]] & 0x306fe) != 0)
		{
			pwp->free.sw[3] -= 0x14;
		}
		if (pwp->free.sw[3] <= 0)
		{
			FUN_00547070(twp, mwp, pwp);
			return;
		}
		break;
	case 0x2b:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckStartLSDorLSA(twp, mwp, pwp) != 0)
		{
			PFaceCancel(twp->counter.b[0]);
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x10, 0, 0, 0);
			}
			return;
		}
		if ((swdatae[twp->counter.b[0]] & 0x306fe) != 0)
		{
			pwp->free.sw[3] -= 0x14;
		}
		else
		{
			pwp->free.sw[3]--;
		}
		if (pwp->free.sw[3] <= 0)
		{
			twp->mode = 8;
			pwp->spd.y = pwp->p.jmp_y_spd;
			ChangeMotionSonicSpin(pwp);
			pwp->work.f = 5.0f;
			twp->flag &= ~2;
			twp->flag |= 0x500;
			pwp->jumptimer = 0;
			if (gu8flgPlayingMetalSonic != 0)
			{
				dsPlay_oneshot(0x307, 0, 0, 0);
			}
			else
			{
				dsPlay_oneshot(0x11, 0, 0, 0);
			}
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x10, 0, 0, 0);
			}
			PFaceCancel(twp->counter.b[0]);
			return;
		}
		break;
	case 0x53:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((pwp->mj.flag & 1) != 0)
		{
			FUN_00547070(twp, mwp, pwp);
			return;
		}
		break;
	case 0x2c:
		if (SonicCheckLSSTargetEnemy(twp, pwp) == 0 || (perG[twp->counter.b[0]].press & action_button) != 0 || pwp->free.sw[3]++ > 0x168)
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			twp->flag &= ~0x500;
			local_30k = pwp->p.jmp_y_spd;
			mwp->spd.x = vG.x * local_30k;
			mwp->spd.y = vG.y * local_30k;
			mwp->spd.z = vG.z * local_30k;
			pwp->spd.x = 0.0f;
			pwp->spd.y = local_30k;
			pwp->spd.z = 0.0f;
			if (ssStageNumber < 0xf || ssStageNumber > 0x19)
			{
				CameraReleaseEventCamera();
			}
			if (UNKNOWN_CONDITION)
			{
				UNKNOWN_NO_CODE();
			}
			if (UNKNOWN_CONDITION)
			{
				UNKNOWN_NO_CODE();
			}
			return;
		}
		break;
	case 0x15:
		if ((twp->flag & 0x800) != 0)
		{
			if (SonicCheckInputForH(twp, mwp, pwp) != 0)
			{
				return;
			}
		}
		else if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckPickObject(twp, mwp, pwp) != 0)
		{
			return;
		}
		break;
	case 0x18:
		if (SonicCheckTouch(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			return;
		}
		break;
	case 0x17:
		if (SonicCheckInputForH(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->htp != 0 && (pwp->htp->twp == 0 || pwp->htp->mwp == 0))
		{
			twp->flag &= ~0x800;
			pwp->htp = 0;
			twp->mode = 1;
			pwp->waittimer = 0;
			pwp->mj.reqaction = 2;
			return;
		}
		if ((perG[twp->counter.b[0]].on & hold_button) != 0 && PCheckPower(twp, 0, 0) != 0 && pwp->htp->twp->id == 4)
		{
			twp->mode = 0x23;
			pwp->mj.reqaction = 0x32;
			return;
		}
		if (SonicCheckThrowObject(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (PCheckPower(twp, 0, 0) != 0)
		{
			twp->mode = 0x19;
			pwp->mj.reqaction = 0x26;
			return;
		}
		break;
	case 0x19:
		if (SonicCheckInputForH(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->htp != 0 && (pwp->htp->twp == 0 || pwp->htp->mwp == 0))
		{
			twp->flag &= ~0x800;
			pwp->htp = 0;
			twp->mode = 2;
			pwp->mj.reqaction = 9;
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0 || SonicCheckThrowObject(twp, mwp, pwp) != 0 || SonicCheckStop(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		if (SonicCheckThrowObject(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x >= pwp->p.jog_speed)
		{
			twp->mode = 0x1b;
			pwp->mj.reqaction = 0x23;
			if (gu8flgPlayingMetalSonic != 0)
			{
				dsPlay_oneshot(0x308, 0, 0, 0);
			}
			else
			{
				dsPlay_oneshot(0x12, 0, 0, 0);
			}
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 0x16:
	case 0x1a:
		if ((twp->flag & 0x800) != 0)
		{
			if (SonicCheckInputForH(twp, mwp, pwp) != 0)
			{
				return;
			}
		}
		else if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckFinishThrowObject(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->mj.reqaction != 0x3b && pwp->mj.reqaction != 0x3c && pwp->mj.reqaction != 0x3f)
		{
			FUN_00547070(twp, mwp, pwp);
		}
		return;
	case 0x1b:
		if (SonicCheckInputForH(twp, mwp, pwp) != 0 || SonicCheckBeInTheAir(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->spd.x <= 0.0f && PCheckBreak(twp, mwp) != 0)
		{
			twp->mode = 0x19;
			pwp->mj.reqaction = 0x24;
			PGetRotation(twp, mwp, pwp);
			twp->ang.y = mwp->ang_aim.y;
			return;
		}
		if (pwp->mj.reqaction != 0x23)
		{
			twp->mode = 0x17;
			pwp->mj.reqaction = 0x25;
		}
		return;
	case 0x1c:
		if (SonicCheckInputForH(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->htp != 0 && (pwp->htp->twp == 0 || pwp->htp->mwp == 0))
		{
			twp->flag &= ~0x800;
			pwp->htp = 0;
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x > 0.0f)
			{
				twp->mode = 0x1b;
				pwp->mj.reqaction = 0x23;
			}
			else if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				if (mwp->spd.y > -5.0f)
				{
					pwp->mj.reqaction = 0x25;
				}
				else
				{
					pwp->mj.reqaction = 0x3a;
				}
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 0x19;
				SonicChangeRunningMotion(twp, mwp, pwp);
			}
			return;
		}
		if (SonicCheckThrowObject(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 0x1d:
		if (SonicCheckInputForH(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->htp != 0 && (pwp->htp->twp == 0 || pwp->htp->mwp == 0))
		{
			twp->flag &= ~0x800;
			pwp->htp = 0;
			twp->mode = 8;
			ChangeMotionSonicSpin(pwp);
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x > 0.0f)
			{
				twp->mode = 0x1b;
				pwp->mj.reqaction = 0x23;
			}
			else if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				if (mwp->spd.y > -5.0f)
				{
					pwp->mj.reqaction = 0x25;
				}
				else
				{
					pwp->mj.reqaction = 0x3a;
				}
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 0x19;
				SonicChangeRunningMotion(twp, mwp, pwp);
			}
			twp->flag &= ~0x500;
			return;
		}
		if (PCheckJump2(twp, pwp) != 0)
		{
			pwp->spd.y = pwp->p.jmp_addit * 0.4f + pwp->spd.y;
		}
		if (SonicCheckThrowObject(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (mwp->spd.y <= 0.0f)
		{
			twp->mode = 0x1c;
			pwp->mj.reqaction = 0x38;
		}
		return;
	case 0x1e:
		if (mwp->spd.y <= 0.0f)
		{
			twp->mode = 0x1c;
			pwp->mj.reqaction = 0x38;
		}
		return;
	case 0x1f:
		if (mwp->spd.y <= 0.0f)
		{
			twp->mode = 0x1c;
			pwp->mj.reqaction = 0x38;
		}
		return;
	case 0x20:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0 || SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			dsStop_num(0xf);
			return;
		}
		if ((perG[twp->counter.b[0]].on & hold_button) == 0)
		{
			FUN_00547070(twp, mwp, pwp);
			SonicThrowTheObjectOut(twp, mwp, pwp);
			dsStop_num(0xf);
		}
		if ((twp->cwp->flag & 0x10) != 0 && (twp->flag & 4) == 0 && (twp->cwp->hit_cwp->info[twp->cwp->hit_num].attr & 0x2000) == 0 && (twp->cwp->flag & 4) != 0)
		{
			switch (PCheckPushAngle(twp, mwp))
			{
			case 4:
				twp->mode = 0xf;
				pwp->mj.reqaction = 0x15;
				dsStop_num(0xf);
				break;
			case 0:
				if ((twp->flag & 0x800) != 0)
				{
					twp->mode = 0x18;
					pwp->mj.reqaction = 0x36;
					dsStop_num(0xf);
				}
				break;
			default:
				if ((twp->flag & 0x800) != 0)
				{
					twp->mode = 0x20;
					pwp->mj.reqaction = 0x30;
				}
				else
				{
					twp->mode = 2;
					pwp->mj.reqaction = 9;
				}
				dsStop_num(0xf);
			}
			return;
		}
		else
		{
			SonicThrowTheObjectOut(twp, mwp, pwp);
			twp->mode = 2;
			pwp->mj.reqaction = 9;
			dsStop_num(0xf);
			return;
		}
		break;
	case 0x21:
		if ((twp->flag & 0x800) != 0)
		{
			if (SonicCheckInputForH(twp, mwp, pwp) != 0)
			{
				return;
			}
		}
		else if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x > 0.0f)
			{
				twp->mode = 0x1b;
				pwp->mj.reqaction = 0x23;
			}
			else if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				if ((twp->flag & 0x800) != 0)
				{
					if (mwp->spd.y > -5.0f)
					{
						pwp->mj.reqaction = 0x25;
					}
					else
					{
						pwp->mj.reqaction = 0x3a;
					}
				}
				else if (mwp->spd.y > -5.0f)
				{
					SonicChangeWaitingMotion(twp, mwp, pwp);
				}
				else
				{
					pwp->mj.reqaction = 0x13;
				}
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				if ((twp->flag & 0x800) != 0)
				{
					twp->mode = 0x19;
				}
				else
				{
					twp->mode = 2;
				}
				SonicChangeRunningMotion(twp, mwp, pwp);
			}
			return;
		}
		if (SonicCheckFinishThrowObject(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->mj.reqaction != 0x3d && pwp->mj.reqaction != 0x3e)
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
		}
		return;
	case 0x22:
		if (SonicCheckInputForH(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (PCheckHoldSwingableObject(twp, mwp, pwp) == 0)
		{
			FUN_00547070(twp, mwp, pwp);
			SonicThrowTheObjectOut(twp, mwp, pwp);
			return;
		}
		if (PCheckPower(twp, 0, 0) == 0)
		{
			twp->mode = 0x18;
			pwp->mj.reqaction = 0x36;
			return;
		}
		break;
	case 0x23:
		if (SonicCheckInputForH(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->htp == 0 || pwp->htp->twp == 0 || pwp->htp->twp->id != 4)
		{
			FUN_00547070(twp, mwp, pwp);
			SonicThrowTheObjectOut(twp, mwp, pwp);
			return;
		}
		if (PCheckPower(twp, 0, 0) == 0)
		{
			twp->mode = 0x17;
			pwp->mj.reqaction = 0x34;
			return;
		}
		break;
	case 0x2d:
		if ((twp->flag & 0x1000) != 0)
		{
			if (twp->smode == 0x1c)
			{
				twp->mode = 9;
				ChangeMotionSonicLaunch(pwp);
				twp->flag &= ~0x2500;
				return;
			}
			else if (twp->smode == 0x32)
			{
				twp->mode = 0x56;
				pwp->mj.reqaction = 0x56;
				twp->flag &= ~0x2500;
				if (gu8flgPlayingMetalSonic != 0)
				{
					Serif_Play(0x7fe);
				}
				else
				{
					dsPlay_oneshot(0x5de, 0, 0, 0);
				}
				return;
			}
		}
		break;
	case 0x2e:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x30;
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			pwp->spd.y = pwp->p.jmp_y_spd * 1.05f;
			twp->mode = 0x31;
			return;
		}
		if ((perG[twp->counter.b[0]].press & action_button) != 0)
		{
			twp->mode = 0x2f;
			pwp->mj.reqaction = 0xf;
			dsPlay_oneshot(0x300, 0, 0, 0);
			twp->flag |= 0x500;
		}
		return;
	case 0x2f:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x30;
			twp->flag &= ~0x500;
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x31;
			pwp->spd.y = pwp->p.jmp_y_spd * 1.05f;
			return;
		}
		if ((perG[twp->counter.b[0]].press & action_button) != 0)
		{
			twp->mode = 0x2e;
			SonicChangeRunningMotion(twp, mwp, pwp);
			twp->flag &= ~0x500;
		}
		return;
	case 0x31:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			twp->ang.x = mwp->ang_aim.x;
			twp->ang.z = mwp->ang_aim.z;
			twp->mode = 0x2e;
			SonicChangeRunningMotion(twp, mwp, pwp);
			twp->flag &= ~0x500;
			return;
		}
		break;
	case 0x30:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			twp->ang.x = mwp->ang_aim.x;
			twp->ang.z = mwp->ang_aim.z;
			twp->mode = 0x2e;
			SonicChangeRunningMotion(twp, mwp, pwp);
		}
		return;
	case 0x32:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->mj.reqaction != 0x2e)
		{
			twp->mode = 0x2e;
			pwp->mj.reqaction = 9;
		}
		return;
	case 0x33:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (perG[twp->counter.b[0]].x1 << 8 < -0xc00)
		{
			twp->mode = 0x35;
			pwp->mj.reqaction = 0x5a;
			return;
		}
		if (perG[twp->counter.b[0]].x1 << 8 > 0xc00)
		{
			twp->mode = 0x36;
			pwp->mj.reqaction = 0x5b;
			return;
		}
		if (twp->mode < 0x33 || twp->mode > 0x36)
		{
			pwp->htp = 0;
		}
		return;
	case 0x34:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (pwp->htp != 0)
		{
			local_34u = pwp->htp->twp;
			if (local_34u->pos.y + local_34u->cwp->info->center.y - local_34u->cwp->info->b >= twp->pos.y)
			{
				twp->mode = 0x33;
				pwp->mj.reqaction = 0x5d;
				return;
			}
		}
		else
		{
			FUN_00547070(twp, mwp, pwp);
			return;
		}
		if (twp->mode < 0x33 || twp->mode > 0x36)
		{
			pwp->htp = 0;
		}
		return;
	case 0x35:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (perG[twp->counter.b[0]].x1 << 8 > -0xc00)
		{
			twp->mode = 0x33;
			pwp->mj.reqaction = 0x59;
			return;
		}
		if (twp->mode < 0x33 || twp->mode > 0x36)
		{
			pwp->htp = 0;
		}
		return;
	case 0x36:
		if (SonicCheckInput(twp, mwp, pwp) != 0 || SonicCheckJump(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (perG[twp->counter.b[0]].x1 << 8 < 0xc00)
		{
			twp->mode = 0x33;
			pwp->mj.reqaction = 0x59;
			return;
		}
		if (twp->mode < 0x33 || twp->mode > 0x36)
		{
			pwp->htp = 0;
		}
		return;
	case 0x37:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (PCheckJump(twp, pwp) != 0)
		{
			twp->mode = 0x3b;
			pwp->mj.reqaction = 0x60;
			twp->flag &= ~2;
			return;
		}
		if (perG[twp->counter.b[0]].x1 << 8 < -0xc00)
		{
			twp->mode = 0x39;
			pwp->mj.reqaction = 0x63;
			return;
		}
		if (perG[twp->counter.b[0]].x1 << 8 > 0xc00)
		{
			twp->mode = 0x3a;
			pwp->mj.reqaction = 0x64;
			return;
		}
		if (pwp->free.sw[3] == 0x12c || pwp->free.sw[3] == 0x1a4 || pwp->free.sw[3] == 0x1e0)
		{
			twp->mode = 0x38;
			pwp->mj.reqaction = 0x5f;
			return;
		}
		break;
	case 0x38:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (PCheckJump(twp, pwp) != 0)
		{
			twp->mode = 0x3b;
			pwp->mj.reqaction = 0x60;
			twp->flag &= ~2;
			return;
		}
		if (pwp->mj.reqaction != 0x5f)
		{
			if (pwp->free.sw[3] >= 0x1e0)
			{
				twp->mode = 0xc;
				pwp->mj.reqaction = 0x12;
				pwp->free.sw[3] = 0;
				pwp->htp = 0;
				pwp->jumptimer = 0;
				SetFreeCameraMode(1);
				return;
			}
			else
			{
				twp->mode = 0x37;
				pwp->mj.reqaction = 0x5e;
				return;
			}
			break;
		}
		break;
	case 0x39:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (PCheckJump(twp, pwp) != 0)
		{
			twp->mode = 0x3b;
			pwp->mj.reqaction = 0x60;
			twp->flag &= ~2;
			return;
		}
		if (pwp->free.sw[3] == 0x12c || pwp->free.sw[3] == 0x1a4 || pwp->free.sw[3] == 0x1e0)
		{
			twp->mode = 0x38;
			pwp->mj.reqaction = 0x5f;
			return;
		}
		if (fabs((float)(float)(perG[twp->counter.b[0]].x1 << 8)) < 3072.0f)
		{
			twp->mode = 0x37;
			pwp->mj.reqaction = 0x5e;
			return;
		}
		break;
	case 0x3a:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (PCheckJump(twp, pwp) != 0)
		{
			twp->mode = 0x3b;
			pwp->mj.reqaction = 0x60;
			twp->flag &= ~2;
			return;
		}
		if (pwp->free.sw[3] == 0x12c || pwp->free.sw[3] == 0x1a4 || pwp->free.sw[3] == 0x1e0)
		{
			twp->mode = 0x38;
			pwp->mj.reqaction = 0x5f;
			return;
		}
		if (fabs((float)(float)(perG[twp->counter.b[0]].x1 << 8)) < 3072.0f)
		{
			twp->mode = 0x37;
			pwp->mj.reqaction = 0x5e;
			return;
		}
		break;
	case 0x3b:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (pwp->mj.plactptr[pwp->mj.action].actptr->motion->nbFrame - 2.0f <= pwp->mj.nframe)
		{
			twp->mode = 0x3d;
			twp->ang.y += 0x8000;
			mwp->ang_aim.y = twp->ang.y;
			pwp->spd.x = 2.0f;
			pwp->spd.y = 0.5f;
			pwp->spd.z = 0.0f;
			pwp->jumptimer = 0;
			dsPlay_oneshot(0xdb, 0, 0, 0);
			pwp->htp = 0;
			twp->smode = 0;
			return;
		}
		break;
	case 0x3c:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			pwp->htp = 0;
			return;
		}
		if (PCheckJump(twp, pwp) != 0)
		{
			twp->mode = 0x3b;
			pwp->mj.reqaction = 0x60;
			twp->flag &= ~2;
			return;
		}
		if (pwp->htp->twp->pos.y <= twp->pos.y + 16.0f)
		{
			twp->mode = 0x37;
			pwp->mj.reqaction = 0x5e;
			return;
		}
		if (pwp->free.sw[3] == 0x12c || pwp->free.sw[3] == 0x1a4 || pwp->free.sw[3] == 0x1e0)
		{
			twp->mode = 0x38;
			pwp->mj.reqaction = 0x5f;
			return;
		}
		break;
	case 0x3d:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			pwp->jumptimer = 0;
			return;
		}
		if (pwp->jumptimer++ > 0x14)
		{
			pwp->jumptimer = 0;
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
			pwp->htp = 0;
			return;
		}
		break;
	case 0x3e:
		if (SonicCheckInputInSnowBoard(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x41;
			pwp->mj.reqaction = 0x6f;
			return;
		}
		if ((perG[twp->counter.b[0]].press & jump_button) != 0)
		{
			twp->mode = 0x42;
			pwp->mj.reqaction = 0x6a;
			pwp->spd.y = pwp->p.jmp_y_spd;
			if (pwp->spd.x < pwp->p.rush_speed)
			{
				pwp->spd.x += pwp->p.jog_speed;
			}
			if (pwp->ttp != 0)
			{
				local_38l = pwp->ttp->fwp;
				if (local_38l != 0)
				{
					SetAccelerationP(twp->counter.b[0], local_38l->pos_spd.x, local_38l->pos_spd.y, local_38l->pos_spd.z);
				}
				if (pwp->ttp->twp->id == 9)
				{
					twp->mode = 0x43;
					dsPlay_oneshot(0xe6, 0, 0, 0);
					local_54i = pwp->ttp->twp;
					local_44.x = 0.0f;
					local_44.y = 1.7f;
					local_44.z = 3.0f;
					njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
					if (local_54i->ang.z != 0)
					{
						njRotateZ(0, (unsigned short)local_54i->ang.z);
					}
					if (local_54i->ang.y != 0)
					{
						njRotateY(0, (unsigned short)local_54i->ang.y);
					}
					if (local_54i->ang.x != 0)
					{
						njRotateX(0, (unsigned short)local_54i->ang.x);
					}
					UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
					njCalcVector(0, &local_44, &local_50k);
					local_44.z = 0.0f;
					local_44.x = local_44.z;
					local_44.y = 1.0f;
					njCalcVector(0, &local_44, &local_60m);
					local_64v = (long)(atan2((double)local_50k.x, (double)local_50k.z) * 65536.0 / 6.283184);
					local_6cj = (long)(asin((double)local_60m.z) * 65536.0 / 6.283184);
					local_68k = -((int)(asin((double)local_60m.x) * 65536.0 / 6.283184));
					SetRotationP(twp->counter.b[0], local_6cj, local_64v, local_68k);
					njPopMatrix(1);
					SetAccelerationP(twp->counter.b[0], local_50k.x, local_50k.y, local_50k.z);
					if (pwp->spd.x > 4.14f)
					{
						if ((float)(rand() / 32768.0) > 0.66f)
						{
							pwp->mj.reqaction = 0x75;
							if (gu8flgPlayingMetalSonic == 0)
							{
								dsPlay_oneshot(0x5e3, 0, 0, 0);
							}
						}
						else if ((float)(rand() / 32768.0) > 0.66f)
						{
							pwp->mj.reqaction = 0x76;
							if (gu8flgPlayingMetalSonic == 0)
							{
								dsPlay_oneshot(0x5e4, 0, 0, 0);
							}
						}
						else
						{
							pwp->mj.reqaction = 0x77;
							pwp->mj.reqaction = 0x76;
							if (gu8flgPlayingMetalSonic == 0)
							{
								dsPlay_oneshot(0x5e4, 0, 0, 0);
							}
						}
						if ((float)(rand() / 32768.0) >= 0.5f)
						{
							CameraSetEventCameraFunc(CameraSnowboardSpecial1, 0, 2);
							camcont_wp->xspd = 0.0f;
						}
						else
						{
							CameraSetEventCameraFunc(CameraSnowboardSpecial2, 0, 2);
							camcont_wp->xspd = 0.0f;
						}
						FUN_00547040(0x64);
					}
					else if (pwp->spd.x > 2.76f)
					{
						pwp->mj.reqaction = 0x78;
						FUN_00547040(0x32);
					}
					else if (pwp->spd.x > 1.84f)
					{
						pwp->mj.reqaction = 0x7b;
						FUN_00547040(0x1e);
					}
					else
					{
						twp->mode = 0x42;
						pwp->mj.reqaction = 0x6a;
						FUN_00547040(0xa);
					}
				}
			}
			twp->flag &= ~2;
			pwp->jumptimer = 0;
			PSetLoopSECallForTheMode(0xe7, twp->counter.b[0], (unsigned short)twp->mode);
			return;
		}
		if (PCheckBreak(twp, mwp) != 0 && pwp->spd.x >= pwp->p.jog_speed && pwp->spd.x >= pwp->p.jog_speed)
		{
			twp->mode = 0x40;
			PCheckPower(twp, &local_70m, 0);
			local_70m = SubAngle(twp->ang.y, local_70m);
			if (local_70m > 0)
			{
				pwp->mj.reqaction = 0x67;
			}
			else
			{
				pwp->mj.reqaction = 0x68;
			}
			return;
		}
		break;
	case 0x40:
		if (SonicCheckInputInSnowBoard(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x41;
			pwp->mj.reqaction = 0x6f;
			return;
		}
		if ((perG[twp->counter.b[0]].release & jump_button) != 0)
		{
			twp->mode = 0x42;
			pwp->spd.y = pwp->p.jmp_y_spd;
			if (pwp->spd.x < pwp->p.rush_speed)
			{
				pwp->spd.x += pwp->p.jog_speed;
			}
			if (pwp->ttp != 0)
			{
				local_74t = pwp->ttp->fwp;
				if (local_74t != 0)
				{
					SetAccelerationP(twp->counter.b[0], local_74t->pos_spd.x, local_74t->pos_spd.y, local_74t->pos_spd.z);
				}
			}
			pwp->mj.reqaction = 0x6a;
			twp->flag &= ~2;
			pwp->jumptimer = 0;
			if (gu8flgPlayingMetalSonic != 0)
			{
				dsPlay_oneshot(0x307, 0, 0, 0);
			}
			else
			{
				dsPlay_oneshot(0x11, 0, 0, 0);
			}
			return;
		}
		if (PCheckBreak(twp, mwp) == 0 || pwp->spd.x < pwp->p.jog_speed)
		{
			twp->mode = 0x3e;
			pwp->mj.reqaction = 0x66;
			FUN_005488e0((char *)twp, (char *)mwp, (char *)pwp);
		}
		else
		{
			PCheckPower(twp, &local_78k, 0);
			local_78k = SubAngle(twp->ang.y, local_78k);
			if (local_78k > 0)
			{
				pwp->mj.reqaction = 0x67;
			}
			else
			{
				pwp->mj.reqaction = 0x68;
			}
			return;
		}
		break;
	case 0x41:
		if (SonicCheckInputInSnowBoard(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			twp->mode = 0x3e;
			if (pwp->spd.y <= -3.0f)
			{
				pwp->mj.reqaction = 0x71;
			}
			else
			{
				pwp->mj.reqaction = 0x66;
				if (pwp->spd.x <= 0.3f)
				{
					pwp->spd.x = 1.0f;
				}
			}
			twp->ang.x = mwp->ang_aim.x;
			twp->ang.z = mwp->ang_aim.z;
			FUN_005488e0((char *)twp, (char *)mwp, (char *)pwp);
		}
		return;
	case 0x42:
		if (SonicCheckInputInSnowBoard(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			twp->mode = 0x3e;
			if (pwp->spd.y <= -3.0f)
			{
				pwp->mj.reqaction = 0x71;
			}
			else
			{
				pwp->mj.reqaction = 0x66;
				if (pwp->spd.x <= 0.3f)
				{
					pwp->spd.x = 1.0f;
				}
			}
			twp->ang.x = mwp->ang_aim.x;
			twp->ang.z = mwp->ang_aim.z;
			FUN_005488e0((char *)twp, (char *)mwp, (char *)pwp);
			return;
		}
		break;
	case 0x43:
		if (SonicCheckInputInSnowBoard(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			twp->mode = 0x3e;
			if (pwp->spd.y <= -3.0f)
			{
				pwp->mj.reqaction = 0x71;
			}
			else
			{
				pwp->mj.reqaction = 0x66;
			}
			twp->ang.x = mwp->ang_aim.x;
			twp->ang.z = mwp->ang_aim.z;
			FUN_005488e0((char *)twp, (char *)mwp, (char *)pwp);
			return;
		}
		break;
	case 0x44:
		if (SonicCheckInputInSnowBoard(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->mj.reqaction != 0x6d && pwp->mj.reqaction != 0x6e)
		{
			twp->mode = 0x3e;
			pwp->mj.reqaction = 0x66;
			FUN_005488e0((char *)twp, (char *)mwp, (char *)pwp);
		}
		return;
	case 0x45:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x46;
			return;
		}
		break;
	case 0x46:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (twp->counter.b[0] == 0)
			{
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x30a, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x21, 0, 0, 0);
				}
			}
			twp->mode = 0x45;
			twp->ang.x = mwp->ang_aim.x;
			twp->ang.z = mwp->ang_aim.z;
			return;
		}
		break;
	case 0x47:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (FUN_0054ca40(twp, mwp, pwp) != 0)
		{
			return;
		}
		break;
	case 0x48:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (NP_PCheckNade(twp, mwp, pwp) == 0 || PCheckPower(twp, 0, 0) != 0)
		{
			twp->mode = 0x49;
			return;
		}
		break;
	case 0x49:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->mj.reqaction != 0x84)
		{
			FUN_00547070(twp, mwp, pwp);
		}
		return;
	case 0x4a:
		if (SonicCheckInput(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (pwp->mj.reqaction != 0x85)
		{
			FUN_00547070(twp, mwp, pwp);
		}
		return;
	case 0x4b:
		if (SonicCheckInputS(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x4e;
			pwp->mj.reqaction = 0x8d;
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x52;
			pwp->mj.reqaction = 0x91;
			return;
		}
		if (PCheckPower(twp, 0, 0) != 0)
		{
			twp->mode = 0x4c;
			SonicChangeRunningMotionS(twp, mwp, pwp);
			return;
		}
		break;
	case 0x4c:
		if (SonicCheckInputS(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x4e;
			pwp->mj.reqaction = 0x8d;
			twp->flag &= ~0x2000;
			return;
		}
		if (SonicCheckJump(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x52;
			pwp->mj.reqaction = 0x91;
			return;
		}
		if (SonicCheckStop(twp, mwp, pwp) != 0)
		{
			twp->flag &= ~0x2000;
			twp->mode = 0x4b;
			pwp->mj.reqaction = 0x86;
			return;
		}
		break;
	case 0x4d:
		twp->flag &= ~0x500;
		if (SonicCheckInputS(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (SonicCheckBeInTheAir(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x4e;
			pwp->mj.reqaction = 0x8d;
			twp->flag &= ~0x2000;
			return;
		}
		if (pwp->spd.x < pwp->p.jog_speed)
		{
			twp->mode = 0x4c;
			pwp->mj.reqaction = 0x87;
			twp->flag &= ~0x2000;
			return;
		}
		if (SonicCheckStop(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x4b;
			pwp->mj.reqaction = 0x86;
			twp->flag &= ~0x2000;
			return;
		}
		break;
	case 0x52:
		if (SonicCheckInputS(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 0x4b;
				pwp->mj.reqaction = 0x86;
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 0x4c;
				SonicChangeRunningMotionS(twp, mwp, pwp);
			}
			twp->flag &= ~0x500;
			return;
		}
		if (SonicCheckJumpCancel(twp, mwp, pwp) != 0)
		{
			twp->mode = 0x4e;
			pwp->mj.reqaction = 0x8d;
			return;
		}
		if (PCheckJump(twp, pwp) != 0)
		{
			twp->mode = 0x51;
			SonicHomeOnTarget(twp, mwp, pwp);
			return;
		}
		if (PCheckJump2(twp, pwp) != 0)
		{
			pwp->spd.y = pwp->p.jmp_addit * 0.8f + pwp->spd.y;
		}
		return;
	case 0x50:
		if (SonicCheckInputS(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (mwp->spd.y <= 0.0f)
		{
			twp->mode = 0x4e;
			pwp->mj.reqaction = 0x8c;
		}
		return;
	case 0x4f:
		if (SonicCheckInputS(twp, mwp, pwp) != 0)
		{
			return;
		}
		if (mwp->spd.y <= 0.0f)
		{
			twp->mode = 0x4e;
			pwp->mj.reqaction = 0x8c;
		}
		return;
	case 0x4e:
		if (SonicCheckInputS(twp, mwp, pwp) != 0)
		{
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 0x4b;
				pwp->mj.reqaction = 0x86;
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 0x4c;
				SonicChangeRunningMotionS(twp, mwp, pwp);
			}
		}
		return;
	case 0x51:
		if (SonicCheckInputS(twp, mwp, pwp) != 0)
		{
			return;
		}
		local_7c = twp->cwp->hit_cwp;
		if (pwp->free.sw[3]++ >= 0x168 || (local_7c != 0 && (local_7c->id == 0 || local_7c->id == 2 || local_7c->id == 3)))
		{
			pwp->free.sw[2] = -1;
			twp->mode = 0x52;
			return;
		}
		if (pwp->free.sw[2] >= 6.0f)
		{
			pwp->free.sw[2] = 0;
			twp->mode = 0x4e;
			pwp->mj.reqaction = 0x8d;
			twp->flag &= ~0x500;
			return;
		}
		if ((twp->flag & 3) != 0)
		{
			twp->flag &= ~0x500;
			if (SonicCheckStop(twp, mwp, pwp) != 0)
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 0x4b;
				pwp->mj.reqaction = 0x86;
			}
			else
			{
				twp->ang.x = mwp->ang_aim.x;
				twp->ang.z = mwp->ang_aim.z;
				twp->mode = 0x4c;
				SonicChangeRunningMotionS(twp, mwp, pwp);
			}
		}
		return;
	case 0x54:
		if (twp->ewp->path.list == 0)
		{
			twp->ang.x = mwp->ang_aim.x;
			twp->ang.z = mwp->ang_aim.z;
			FUN_00547070(twp, mwp, pwp);
		}
		return;
	case 0x57:
		if ((perG[twp->counter.b[0]].press & 4) != 0)
		{
			if ((perG[twp->counter.b[0]].on & 2) != 0 && (ssStageNumber << 8 | ssActNumber) == 0x401)
			{
				twp->mode = 0x2e;
				pwp->mj.reqaction = 9;
				return;
			}
			if ((perG[twp->counter.b[0]].on & 2) == 0 && (ssStageNumber << 8 | ssActNumber) == 0x802)
			{
				twp->mode = 0x41;
				pwp->mj.reqaction = 0x69;
				return;
			}
			if ((perG[twp->counter.b[0]].on & 2) == 0 && (ssStageNumber << 8 | ssActNumber) == 0x2600)
			{
				twp->mode = 0x41;
				pwp->mj.reqaction = 0x69;
				return;
			}
			if ((pwp->equipment & 0x8000) != 0 && ((ssStageNumber << 8 | ssActNumber) & 0xff00) == 0x1300)
			{
				twp->mode = 0x4b;
				pwp->mj.reqaction = 0x86;
				return;
			}
			twp->mode = 2;
			pwp->mj.reqaction = 9;
		}
	}
}

// FUNCTION: SADX 0x00547070
void FUN_00547070(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	param_1->mode = 1;
	param_3->waittimer = 0;
	SonicChangeWaitingMotion(param_1, param_2, param_3);
}

// FUNCTION: SADX 0x005470a0
long GetSonicMovableYButton(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct taskwk *local_cg;
	long local_8g;

	if (NP_ChkStageChaoGarden() == 0)
	{
		return 0;
	}
	if (twp->mode != 1 && (twp->mode < 0x47 || twp->mode > 0x4a))
	{
		return 0;
	}
	if ((twp->flag & 3) == 0)
	{
		return 0;
	}
	local_8g = PCheckHoldObject(twp);
	if (local_8g == 0)
	{
		return 2;
	}
	switch (PCheckColliAngle(twp, mwp))
	{
	case 1:
	case 2:
	case 3:
	case 4:
		if ((local_8g & 0x200) != 0 && (local_cg = CCL_GetNearestKindDir(twp, 0x4000 - twp->ang.y, 0x2000, 0x92)) != 0 && fabs(local_cg->pos.y - twp->pos.y) < 1.499f)
		{
			return 1;
		}
	}
	return 2;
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

// FUNCTION: SADX 0x00547230
void FUN_00547230(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	struct CCL_INFO *local_18;
	struct NJS_POINT3 local_14;

	local_18 = param_1->cwp->info;
	local_14.z = 0.0f;
	local_14.x = local_14.z;
	local_14.y = param_3->p.center_height;
	PConvertVector_P2G(param_1, &local_14);
	local_18->center = local_14;
	local_18->center.x += param_1->pos.x;
	local_18->center.y += param_1->pos.y;
	local_18->center.z += param_1->pos.z;
}

// FUNCTION: SADX 0x005472d0
void SonicDisplay(struct task *tp)
{
	struct NJS_POINT3 v;
	struct taskwk *local_14s;
	struct playerwk *local_10l;
	unsigned int local_ci;
	struct motionwk2 *local_8g;

	local_14s = tp->twp;
	local_8g = (struct motionwk2 *)tp->mwp;
	local_10l = (struct playerwk *)local_8g->work.l;
	if (dsCheckViewV(&local_14s->pos, 15.0f) == 0)
	{
		return;
	}
	FUN_00422560(1);
	SaveConstantAttr();
	OnConstantAttr(0, 0x80000);
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	if (flagSuperSonicMode != 0)
	{
		___dsSetPalette(4);
	}
	else
	{
		___dsSetPalette(2);
	}
	if (gu8flgPlayingMetalSonic == 0 && ___SONIC_OBJECTS[6]->sibling != OldObj)
	{
		local_10l->mj.jvmode = 2;
		PJoinVertexes(local_14s, local_8g, local_10l);
		local_10l->mj.pljvptr[0xb].dstobj = ___SONIC_OBJECTS[6]->sibling;
		local_10l->mj.jvmode = 0;
		PJoinVertexes(local_14s, local_8g, local_10l);
		OldObj = ___SONIC_OBJECTS[6]->sibling;
	}
	local_ci = local_10l->mj.reqaction;
	if (local_10l->mj.mtnmode == 2)
	{
		local_ci = local_10l->mj.action;
	}
	if ((local_14s->wtimer & 2) == 0)
	{
		if (local_ci >= 0x86 && local_ci <= 0x91)
		{
			___njSetTexture(&texlist_supersonic);
		}
		else
		{
			___njSetTexture(&texlist_sonic);
		}
		if (gu8flgPlayingMetalSonic == 0)
		{
			SonicInterpolateFeetModel(local_14s, local_8g, local_10l);
		}
		njPushMatrix(0);
		njTranslateV(0, &local_14s->cwp->info->center);
		if (local_14s->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_14s->ang.z);
		}
		if (local_14s->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_14s->ang.x);
		}
		UNKNOWN_ROTATE_Y_MACRO(0, 0x8000 - local_14s->ang.y);
		if (local_ci == 0xe && (local_14s->flag & 3) != 0)
		{
			v.x = 0.0f;
			v.y = -1.0f;
			v.z = 0.0f;
			njTranslateV(0, &v);
			UNKNOWN_ROTATE_Z_MACRO(0, 0x2000);
			v.x = 0.7f;
			v.y = 1.1f;
			v.z = 0.8f;
			njScaleV(0, &v);
		}
		if (local_14s->ewp->action.list != 0)
		{
			DrawEventAction(local_14s);
		}
		else
		{
			if (local_10l->mj.mtnmode != 2)
			{
				if ((local_14s->flag & 0x100) != 0 && local_ci != 0x91 && (local_10l->free.sw[1] & 0x11) != 0)
				{
					local_ci = 0x20;
				}
				DrawSonicMotion(local_10l, local_ci);
			}
			else
			{
				DrawSonicMotionLink(local_10l);
			}
			if ((local_14s->flag & 0x200) != 0)
			{
				___dsSetPalette(0);
				SonicChargeBodyDisplay(local_14s, local_8g, local_10l);
			}
		}
		njPopMatrix(1);
	}
	___dsSetPalette(0);
	ResetMaterial();
	LoadControl3D();
	LoadConstantAttr();
	npSetZCompare();
	if (ChkPause() != 0)
	{
		DrawCharacterShadow(local_14s, &local_10l->shadow);
	}
}

// FUNCTION: SADX 0x00547690
void SonicChangeWaitingMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_LINE pl;
	struct NJS_POINT3 local_34g;
	struct NJS_POINT3 local_28k;
	struct NJS_POINT3 local_1cp;
	long local_ci;
	float local_8g;

	if (pwp->mj.reqaction == 0x1d)
	{
		return;
	}
	local_8g = -njInnerProduct(&vG, &pwp->floor_normal);
	if (njCos(0x11c7) < local_8g && gu8flgPlayingMetalSonic == 0)
	{
		if (pwp->mj.reqaction != 0 && pwp->mj.reqaction != 1 && pwp->mj.reqaction != 2 && pwp->mj.reqaction != 3 && pwp->mj.reqaction != 4 && pwp->mj.reqaction != 5 && pwp->mj.reqaction != 6)
		{
			pwp->mj.reqaction = 0;
		}
		else if (pwp->waittimer > 0x708)
		{
			pwp->waittimer = 0;
			pwp->mj.reqaction = 4;
			PPlayADXAsWaiting(twp);
		}
	}
	else if ((pwp->attr & 0x4000) == 0 && njCos(0x2000) < local_8g)
	{
		pl.vx = pwp->floor_normal.x;
		pl.vy = pwp->floor_normal.y;
		pl.vz = pwp->floor_normal.z;
		pl.pz = 0.0f;
		pl.py = pl.pz;
		pl.px = pl.py;
		local_1cp.x = 1.0f;
		local_1cp.z = 0.0f;
		local_1cp.y = local_1cp.z;
		PConvertVector_P2G(twp, &local_1cp);
		njDistanceP2PL(&local_1cp, &pl, &local_34g);
		___njUnitVector(&local_34g);
		njDistanceP2PL(&vG, &pl, &local_28k);
		___njUnitVector(&local_28k);
		local_ci = VectorAngle(&local_34g, &local_28k, &pwp->floor_normal);
		if (local_ci > 0xc000 || local_ci < 0x4000)
		{
			pwp->mj.reqaction = 8;
		}
		else
		{
			pwp->mj.reqaction = 7;
		}
	}
	pwp->waittimer++;
}

// FUNCTION: SADX 0x005478e0
void SonicChangeRunningMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_8;

	local_8 = mwp->accel * 5.0f + pwp->spd.x;
	if (pwp->mj.reqaction == 0x1d || pwp->mj.reqaction == 0x1e || pwp->mj.reqaction == 0x24)
	{
		return;
	}
	else if ((twp->flag & 0x800) != 0)
	{
		if (local_8 > pwp->p.run_speed)
		{
			pwp->mj.reqaction = 0x22;
		}
		else
		{
			pwp->mj.reqaction = 0x26;
		}
	}
	else if (pwp->p.jog_speed < pwp->spd.x && PCheckPower(twp, 0, 0) == 0 && (pwp->attr & 4) != 0)
	{
		pwp->mj.reqaction = 0x47;
	}
	else if (local_8 > pwp->p.dash_speed)
	{
		FUN_0054f850(pwp);
	}
	else if (local_8 > pwp->p.rush_speed)
	{
		ChangeMotionSonicRush(pwp);
	}
	else if (local_8 > pwp->p.run_speed)
	{
		ChangeMotionSonicRun(pwp);
	}
	else if (local_8 > pwp->p.jog_speed)
	{
		pwp->mj.reqaction = 0xa;
	}
	else
	{
		pwp->mj.reqaction = 9;
	}
	pwp->work.f = mwp->accel * 20.0f + pwp->spd.x;
}

// FUNCTION: SADX 0x00547a80
void SonicChangeRunningMotionS(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_8;

	local_8 = mwp->accel * 5.0f + pwp->spd.x;
	if (local_8 > pwp->p.rush_speed)
	{
		pwp->mj.reqaction = 0x8a;
	}
	else if (local_8 > pwp->p.run_speed)
	{
		pwp->mj.reqaction = 0x89;
	}
	else if (local_8 > pwp->p.jog_speed)
	{
		pwp->mj.reqaction = 0x88;
	}
	else
	{
		pwp->mj.reqaction = 0x87;
	}
	pwp->work.f = mwp->accel * 20.0f + pwp->spd.x;
}

// FUNCTION: SADX 0x00547b40
void SonicChangeHangingMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 p;

	p.x = 0.0f;
	p.y = pwp->p.height;
	p.z = 0.0f;
	PConvertVector_P2G(twp, &p);
	njSubVector(&twp->pos, &p);
	if (pwp->spd.x != 0.0f && mwp->force == 0.0f)
	{
		if (pwp->mj.nframe == 0.0f || pwp->mj.nframe >= 32.0f)
		{
			twp->mode = 0x24;
			if (pwp->mj.nframe == 0.0f)
			{
				pwp->mj.reqaction = 0x44;
			}
			else
			{
				pwp->mj.reqaction = 0x43;
			}
			pwp->spd.x = 0.0f;
		}
		else
		{
			twp->mode = 0x24;
			pwp->spd.x = 0.0f;
			if (pwp->mj.nframe >= 16.0f && pwp->mj.nframe <= 48.0f)
			{
				pwp->mj.reqaction = 0x43;
			}
			else
			{
				pwp->mj.reqaction = 0x44;
			}
		}
		return;
	}
	if (pwp->spd.x > 0.0f)
	{
		if (pwp->mj.nframe >= 0.0f && pwp->mj.nframe < 32.0f)
		{
			pwp->mj.nframe += 2.0f;
			if (pwp->mj.nframe == 32.0f && PCheckPower(twp, 0, 0) == 0)
			{
				twp->mode = 0x24;
				pwp->mj.reqaction = 0x43;
				pwp->spd.x = 0.0f;
			}
		}
		else
		{
			pwp->mj.nframe += 2.0f;
			if (pwp->mj.nframe >= 63.0f)
			{
				pwp->mj.nframe = 0.0f;
			}
			if (pwp->mj.nframe == 0.0f && PCheckPower(twp, 0, 0) == 0)
			{
				twp->mode = 0x24;
				pwp->mj.reqaction = 0x44;
				pwp->spd.x = 0.0f;
			}
		}
		return;
	}
	if (pwp->spd.x < 0.0f)
	{
		if (pwp->mj.nframe > 0.0f && pwp->mj.nframe <= 32.0f)
		{
			pwp->mj.nframe -= 2.0f;
			if (pwp->mj.nframe == 0.0f && PCheckPower(twp, 0, 0) == 0)
			{
				twp->mode = 0x24;
				pwp->mj.reqaction = 0x44;
				pwp->spd.x = 0.0f;
			}
		}
		else
		{
			pwp->mj.nframe -= 2.0f;
			if (pwp->mj.nframe < 0.0f)
			{
				pwp->mj.nframe = 62.0f;
			}
			if (pwp->mj.nframe == 32.0f && PCheckPower(twp, 0, 0) == 0)
			{
				twp->mode = 0x24;
				pwp->mj.reqaction = 0x43;
				pwp->spd.x = 0.0f;
			}
		}
		return;
	}
	pwp->spd.x = 0.0f;
}

// FUNCTION: SADX 0x00547ef0
void SonicChangeLadderingMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 p;

	p.x = 0.0f;
	p.y = pwp->p.height;
	p.z = 0.0f;
	PConvertVector_P2G(twp, &p);
	njSubVector(&twp->pos, &p);
	if (pwp->spd.x != 0.0f && mwp->force == 0.0f)
	{
		if (pwp->mj.nframe == 16.0f || pwp->mj.nframe == 30.0f)
		{
			twp->mode = 0x26;
			pwp->spd.x = 0.0f;
		}
		return;
	}
	if (pwp->spd.x > 0.0f)
	{
		if (pwp->mj.nframe >= 0.0f && pwp->mj.nframe < 16.0f)
		{
			pwp->mj.nframe += 2.0f;
			if (pwp->mj.nframe == 16.0f && PCheckPower(twp, 0, 0) == 0)
			{
				twp->mode = 0x26;
				pwp->spd.x = 0.0f;
			}
			else if (pwp->mj.nframe == 16.0f && (GetGlobalTime() & 0x7f) < 0x1f && gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4cf, 0, 0, 0);
			}
		}
		else
		{
			pwp->mj.nframe += 2.0f;
			if (pwp->mj.nframe >= 32.0f)
			{
				pwp->mj.nframe = 0.0f;
			}
			if (pwp->mj.nframe == 30.0f && PCheckPower(twp, 0, 0) == 0)
			{
				twp->mode = 0x26;
				pwp->spd.x = 0.0f;
			}
		}
		return;
	}
	if (pwp->spd.x < 0.0f)
	{
		if (pwp->mj.nframe > 16.0f && pwp->mj.nframe <= 32.0f)
		{
			pwp->mj.nframe -= 2.0f;
			if (pwp->mj.nframe == 16.0f && PCheckPower(twp, 0, 0) == 0)
			{
				twp->mode = 0x26;
				pwp->spd.x = 0.0f;
			}
		}
		else
		{
			pwp->mj.nframe -= 2.0f;
			if (pwp->mj.nframe < 0.0f)
			{
				pwp->mj.nframe = 30.0f;
			}
			if (pwp->mj.nframe == 30.0f && PCheckPower(twp, 0, 0) == 0)
			{
				twp->mode = 0x26;
				pwp->spd.x = 0.0f;
			}
			else if (pwp->mj.nframe == 30.0f && (GetGlobalTime() & 0x7f) < 0x1f && gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4cf, 0, 0, 0);
			}
		}
		return;
	}
	pwp->spd.x = 0.0f;
}

// PLACEHOLDER: UNKNOWN_DIFFERENCE_INLINE: likely an inline function, since the result of fabs is stored once more in the part of the frame that holds the arguments of inlined calls.
static __inline float UNKNOWN_DIFFERENCE_INLINE(float param_1, float param_2)
{
	return param_1 - param_2;
}

// PLACEHOLDER: UNKNOWN_SUM_INLINE: likely an inline function, for the same reason as UNKNOWN_DIFFERENCE_INLINE.
static __inline float UNKNOWN_SUM_INLINE(float param_1, float param_2)
{
	return param_1 + param_2;
}

// FUNCTION: SADX 0x00548270
void SonicChangeSnowBoardMotion(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_8;

	if (pwp->mj.reqaction != 0x66 && pwp->mj.reqaction != 0x7c && pwp->mj.reqaction != 0x6c && pwp->mj.reqaction != 0x6b && pwp->mj.reqaction != 0x72 && pwp->mj.reqaction != 0x73)
	{
		return;
	}
	if (PCheckPower(twp, 0, 0) != 0)
	{
		if (mwp->force < 0.0f)
		{
			if (pwp->mj.reqaction == 0x66 || pwp->mj.reqaction == 0x7c || pwp->mj.reqaction == 0x72 || pwp->mj.reqaction == 0x73)
			{
				pwp->mj.reqaction = 0x6c;
				pwp->mj.nframe = 0.0f;
				local_8 = -mwp->force * 12.0f + 4.0f;
			}
			else if (pwp->mj.reqaction == 0x6b)
			{
				if (pwp->mj.nframe == 0.0f)
				{
					pwp->mj.reqaction = 0x6c;
					local_8 = -mwp->force * 12.0f + 4.0f;
				}
				else
				{
					local_8 = 0.0f;
				}
			}
			else
			{
				local_8 = -mwp->force * 12.0f + 4.0f;
			}
		}
		else if (mwp->force > 0.0f)
		{
			if (pwp->mj.reqaction == 0x66 || pwp->mj.reqaction == 0x7c || pwp->mj.reqaction == 0x72 || pwp->mj.reqaction == 0x73)
			{
				pwp->mj.reqaction = 0x6b;
				pwp->mj.nframe = 0.0f;
				local_8 = mwp->force * 12.0f + 4.0f;
			}
			else if (pwp->mj.reqaction == 0x6c)
			{
				if (pwp->mj.nframe == 0.0f)
				{
					pwp->mj.reqaction = 0x6b;
					local_8 = mwp->force * 12.0f + 4.0f;
				}
				else
				{
					local_8 = 0.0f;
				}
			}
			else
			{
				local_8 = mwp->force * 12.0f + 4.0f;
			}
		}
		else if (pwp->mj.reqaction == 0x66 || pwp->mj.reqaction == 0x7c || pwp->mj.reqaction == 0x72 || pwp->mj.reqaction == 0x73)
		{
			if ((perG[twp->counter.b[0]].on & (jump_button | action_button)) != 0)
			{
				pwp->mj.reqaction = 0x7c;
			}
			local_8 = pwp->mj.nframe;
		}
		else
		{
			pwp->mj.nframe -= 1.0f;
			if (pwp->mj.nframe <= 0.0f)
			{
				pwp->mj.nframe = 0.0f;
				if ((perG[twp->counter.b[0]].on & (jump_button | action_button)) != 0)
				{
					pwp->mj.reqaction = 0x7c;
				}
				else
				{
					pwp->mj.reqaction = 0x66;
				}
			}
			local_8 = pwp->mj.nframe;
		}
		if (local_8 < pwp->mj.nframe)
		{
			if (local_8 == 0.0f)
			{
				pwp->mj.nframe -= 2.0f;
				if (pwp->mj.nframe < 0.0f)
				{
					pwp->mj.nframe = 0.0f;
				}
			}
			else if (pwp->mj.nframe - local_8 > 1.0f)
			{
				if (fabs(mwp->force) > 0.5f)
				{
					pwp->mj.nframe = UNKNOWN_DIFFERENCE_INLINE(pwp->mj.nframe, fabs(mwp->force));
				}
				else
				{
					pwp->mj.nframe -= 0.5f;
				}
			}
			else
			{
				pwp->mj.nframe = local_8;
			}
		}
		else if (local_8 > pwp->mj.nframe)
		{
			if (local_8 - pwp->mj.nframe > 1.0f)
			{
				if (fabs(mwp->force) > 0.5f)
				{
					pwp->mj.nframe = UNKNOWN_SUM_INLINE(pwp->mj.nframe, fabs(mwp->force));
				}
				else
				{
					pwp->mj.nframe += 0.5f;
				}
			}
			else
			{
				pwp->mj.nframe = local_8;
			}
		}
		return;
	}
	if (pwp->mj.reqaction == 0x6c || pwp->mj.reqaction == 0x6b)
	{
		pwp->mj.nframe -= 1.0f;
		if (pwp->mj.nframe <= 0.0f)
		{
			if ((perG[twp->counter.b[0]].on & (jump_button | action_button)) != 0)
			{
				pwp->mj.reqaction = 0x7c;
			}
			else
			{
				pwp->mj.reqaction = 0x66;
			}
			pwp->mj.nframe = 0.0f;
		}
		return;
	}
	if ((perG[twp->counter.b[0]].on & (action_button | jump_button)) != 0)
	{
		pwp->mj.reqaction = 0x7c;
		return;
	}
	if (pwp->mj.reqaction == 0x66 && pwp->spd.x < 1.38f)
	{
		pwp->mj.reqaction = 0x72;
		return;
	}
	if (pwp->mj.reqaction == 0x72 && pwp->spd.x < 1.38f)
	{
		pwp->mj.reqaction = 0x73;
	}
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

// FUNCTION: SADX 0x00548980
void FUN_00548980(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	long local_20;
	float local_1c;
	float local_18;
	float local_14;
	int local_10;
	float local_ci;
	float local_8g;

	if ((perG[param_1->counter.b[0]].press & 2) != 0)
	{
		SetPlayerInitialPosition(param_1);
	}
	if ((perG[param_1->counter.b[0]].on & 0x400) != 0)
	{
		local_ci = perG[param_1->counter.b[0]].x1 << 8;
		local_8g = perG[param_1->counter.b[0]].y1 << 8;
		if (local_ci <= 3072.0f && local_ci >= -3072.0f && local_8g <= 3072.0f && local_8g >= -3072.0f)
		{
			local_10 = 0;
		}
		else
		{
			if (local_8g != 0.0f)
			{
				local_14 = local_8g / njSqrt(local_8g * local_8g);
			}
			else
			{
				local_14 = 0.0f;
			}
			param_1->pos.y -= local_14 * 5.0f;
		}
		return;
	}
	local_1c = perG[param_1->counter.b[0]].x1 << 8;
	local_18 = perG[param_1->counter.b[0]].y1 << 8;
	if (local_1c <= 3072.0f && local_1c >= -3072.0f && local_18 <= 3072.0f && local_18 >= -3072.0f)
	{
		local_20 = 0;
		return;
	}
	local_20 = (int)(atan2((double)local_18, (double)local_1c) * 65536.0 / 6.283184) - camera_twp->ang.y;
	param_1->pos.x = njCos(local_20) * 5.0f + param_1->pos.x;
	param_1->pos.z = njSin(local_20) * 5.0f + param_1->pos.z;
}

// FUNCTION: SADX 0x00548b90
void SonicHomeOnTarget(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((pwp->equipment & 0x8000) != 0)
	{
		FUN_0054ebf0(twp);
	}
	else
	{
		FUN_0054ebb0(twp);
	}
	pwp->free.sw[2] = -1;
	pwp->free.sw[3] = 0;
	dsPlay_oneshot(0x2fa, 0, 0, 0);
	if ((twp->counter.b[0] == 0 ? around_enemy_list_p0 : around_enemy_list_p1)->twp == 0 && GetRivalPlayerNumber(twp->counter.b[0]) == -1)
	{
		if ((pwp->equipment & 0x8000) != 0)
		{
			pwp->spd.x = 10.0f;
		}
		else
		{
			pwp->spd.x = 5.0f;
		}
		pwp->free.sw[2] = 1;
		return;
	}
	SonicHomingOnTarget(twp, mwp, pwp);
	if (pwp->free.sw[2] != 0)
	{
		pwp->spd.x = 5.0f;
	}
}

// FUNCTION: SADX 0x00548c90
void SonicHomingOnTarget(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_38g;
	long local_34l;
	struct taskwk *local_30j;
	float local_2cg;
	void *local_28;
	long local_24;
	int local_20;
	struct NJS_POINT3 v;
	struct colliwk *local_ci;
	struct colaround *local_8g;

	if (twp->counter.b[0] == 0)
	{
		local_8g = around_enemy_list_p0;
	}
	else
	{
		local_8g = around_enemy_list_p1;
	}
	if ((pwp->free.sw[2] > 0 || local_8g->twp == 0) && GetRivalPlayerNumber(twp->counter.b[0]) == -1)
	{
		pwp->free.sw[2]++;
		pwp->spd.x *= 0.9f;
		PGetAcceleration(twp, mwp, pwp);
		PGetSpeed(twp, mwp, pwp);
		return;
	}
	local_34l = GetRivalPlayerNumber(twp->counter.b[0]);
	if (local_34l != -1)
	{
		local_30j = playertwp[local_34l];
		v.x = twp->pos.x - local_30j->pos.x;
		v.y = twp->pos.y - local_30j->pos.y;
		v.z = twp->pos.z - local_30j->pos.z;
		local_2cg = njScalor2(&v.x);
		local_24 = (long)(atan2((double)-v.z, (double)-v.x) * 65536.0 / 6.283184);
		if (DiffAngle(twp->ang.y, local_24) > 0x5000 || local_2cg >= 10000.0f)
		{
			local_30j = 0;
			local_2cg = 10000.0f;
		}
	}
	else
	{
		local_30j = 0;
		local_2cg = 10000.0f;
	}
	for (local_20 = 0; local_8g->twp != 0; local_20++)
	{
		local_ci = local_8g->twp->cwp;
		local_28 = local_ci->info;
		v = *(struct NJS_POINT3 *)((char *)local_28 + 8);
		if ((*(int *)((char *)local_28 + 4) & 0x20) == 0)
		{
			njAddVector(&v, &local_8g->twp->pos);
		}
		njSubVector(&v, &twp->pos);
		local_24 = (long)(atan2((double)v.z, (double)v.x) * 65536.0 / 6.283184);
		if ((pwp->equipment & 0x8000) == 0 && DiffAngle(twp->ang.y, local_24) > 0x5000)
		{
			UNKNOWN_NO_CODE();
		}
		else if (local_8g->dist < local_2cg)
		{
			local_2cg = local_8g->dist;
			local_30j = local_8g->twp;
		}
		local_8g++;
	}
	if (local_30j == 0)
	{
		pwp->free.sw[2] = 1;
		PGetAcceleration(twp, mwp, pwp);
		PGetSpeed(twp, mwp, pwp);
		return;
	}
	local_ci = local_30j->cwp;
	local_28 = local_ci->info;
	v = *(struct NJS_POINT3 *)((char *)local_28 + 8);
	if ((*(int *)((char *)local_28 + 4) & 0x20) == 0)
	{
		njAddVector(&v, &local_30j->pos);
	}
	njSubVector(&v, &twp->pos);
	local_24 = (int)(atan2((double)v.z, (double)v.x) * 65536.0 / 6.283184) & 0xffff;
	if ((pwp->equipment & 0x8000) != 0)
	{
		twp->ang.y = AdjustAngle(twp->ang.y, local_24, 0x1000);
	}
	else
	{
		twp->ang.y = AdjustAngle(twp->ang.y, local_24, 0x800);
	}
	if (v.y > 0.0f && pwp->free.sw[2] < 0)
	{
		v.y = 0.0f;
		pwp->free.sw[2] = 1;
	}
	___njUnitVector(&v);
	v.x = njCos(twp->ang.y) * njSqrt(1.0f - v.y * v.y);
	v.z = njSin(twp->ang.y) * njSqrt(1.0f - v.y * v.y);
	if ((pwp->equipment & 0x8000) != 0)
	{
		local_38g = 10.0f;
	}
	else
	{
		local_38g = 5.0f;
	}
	if (pwp->free.sw[3] > 0xb4)
	{
		local_38g = ((float)(rand() / 32768.0) * 0.1f + 0.7f) * local_38g;
	}
	v.x *= local_38g;
	v.y *= local_38g;
	v.z *= local_38g;
	mwp->spd = v;
	PConvertVector_G2P(twp, &v);
	pwp->spd = v;
	if (pwp->free.sw[2] < 0)
	{
		pwp->free.sw[2] = 0;
	}
}

// FUNCTION: SADX 0x005491d0
struct taskwk *SonicCheckLSSTargetEnemy(struct taskwk *twp, struct playerwk *pwp)
{
	long local_30i;
	struct taskwk *local_2cg;
	float local_28;
	struct CCL_INFO *local_24;
	int local_20;
	struct NJS_POINT3 v;
	struct colliwk *local_ci;
	struct colaround *local_8g;

	if (twp->counter.b[0] == 0)
	{
		local_8g = around_enemy_list_p0;
	}
	else
	{
		local_8g = around_enemy_list_p1;
	}
	pwp->free.sw[3] = 0;
	if (local_8g->twp == 0)
	{
		return 0;
	}
	else
	{
		local_30i = GetRivalPlayerNumber(twp->counter.b[0]);
		if (local_30i != -1)
		{
			local_2cg = playertwp[local_30i];
			v.x = twp->pos.x - local_2cg->pos.x;
			v.y = twp->pos.y - local_2cg->pos.y;
			v.z = twp->pos.z - local_2cg->pos.z;
			local_28 = njScalor2(&v.x);
		}
		else
		{
			local_2cg = 0;
			local_28 = 160000.0f;
		}
		for (local_20 = 0; local_8g->twp != 0; local_20++)
		{
			local_ci = local_8g->twp->cwp;
			local_24 = local_ci->info;
			if ((local_ci->id == 2 || local_ci->id == 3) && local_8g->dist < local_28)
			{
				local_28 = local_8g->dist;
				local_2cg = local_8g->twp;
			}
			local_8g++;
		}
		return local_2cg;
	}
}

// FUNCTION: SADX 0x00549320
long SonicLSAOnTarget(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_40;
	struct NJS_POINT3 local_3cl;
	float local_30g;
	struct colliwk *local_2c;
	void *local_28g;
	struct NJS_POINT3 local_24g;
	struct NJS_POINT3 local_18;
	struct taskwk *local_8g;

	local_8g = SonicCheckLSSTargetEnemy(twp, pwp);
	if (local_8g == 0)
	{
		pwp->spd.x *= 0.9f;
		PGetAcceleration(twp, mwp, pwp);
		PGetSpeed(twp, mwp, pwp);
		return 0;
	}
	else if (pwp->free.sw[1] < 2)
	{
		local_18 = pwp->spd;
		PConvertVector_P2G(twp, &local_18);
		mwp->spd = local_18;
		DAT_05cc865c = (int)local_8g;
		DAT_05cc8658 = 0;
		return 1;
	}
	else
	{
		if (DAT_05cc865c == (int)local_8g)
		{
			DAT_05cc8658++;
			if (DAT_05cc8658 > 0x78)
			{
				if (ssStageNumber < 0xf || ssStageNumber > 0x19)
				{
					CameraReleaseEventCamera();
				}
				return 0;
			}
		}
		else
		{
			DAT_05cc865c = (int)local_8g;
			DAT_05cc8658 = 0;
		}
		local_2c = local_8g->cwp;
		local_28g = local_2c->info;
		local_24g = *(struct NJS_POINT3 *)((char *)local_28g + 8);
		if ((*(int *)((char *)local_28g + 4) & 0x20) == 0)
		{
			njAddVector(&local_24g, &local_8g->pos);
		}
		njSubVector(&local_24g, &twp->pos);
		if (njScalor(&local_24g) == 0.0f)
		{
			local_24g.x = -vG.x;
			local_24g.y = -vG.y;
			local_24g.z = -vG.z;
		}
		else
		{
			___njUnitVector(&local_24g);
		}
		local_3cl = mwp->spd;
		if (njScalor(&local_3cl) == 0.0f)
		{
			local_3cl = local_24g;
		}
		else
		{
			___njUnitVector(&local_3cl);
		}
		local_30g = 8.0f;
		local_40 = 10.0f - local_30g + (pwp->free.sw[1] & 0x1f) / 16.0f;
		local_24g.x = local_3cl.x * local_30g + local_24g.x * local_40;
		local_24g.y = local_3cl.y * local_30g + local_24g.y * local_40;
		local_24g.z = local_3cl.z * local_30g + local_24g.z * local_40;
		if (njScalor(&local_24g) == 0.0f)
		{
			local_24g = local_3cl;
		}
		else
		{
			___njUnitVector(&local_24g);
		}
		local_24g.x *= 10.0f;
		local_24g.y *= 10.0f;
		local_24g.z *= 10.0f;
		mwp->spd = local_24g;
		PConvertVector_G2P(twp, &local_24g);
		pwp->spd = local_24g;
	}
	return 1;
}

// FUNCTION: SADX 0x00549660
void SonicHomingOnRings(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct taskwk *local_3c;
	struct taskwk *local_38o;
	float dist;
	struct CCL_INFO *local_30g;
	long local_2c;
	int local_28g;
	struct NJS_POINT3 local_24g;
	struct NJS_POINT3 local_18;
	struct colaround *local_8g;

	if (twp->counter.b[0] == 0)
	{
		local_8g = around_ring_list_p0;
	}
	else
	{
		local_8g = around_ring_list_p1;
	}
	if (local_8g->twp == 0)
	{
		PGetInertia(twp, mwp, pwp);
		PGetSpeed(twp, mwp, pwp);
		return;
	}
	local_18.x = 1.0f;
	local_18.y = 0.0f;
	local_18.z = 0.0f;
	PConvertVector_P2G(twp, &local_18);
	___njUnitVector(&local_18);
	local_38o = 0;
	for (local_28g = 0; local_8g->twp != 0; local_28g++)
	{
		local_3c = local_8g->twp;
		local_30g = local_3c->cwp->info;
		local_24g = local_3c->pos;
		njAddVector(&local_24g, &local_30g->center);
		njSubVector(&local_24g, &twp->pos);
		___njUnitVector(&local_24g);
		local_2c = VectorAngle(&local_18, &local_24g, 0);
		if (local_2c <= 0x3000 && (local_38o == 0 || local_8g->dist < dist))
		{
			local_38o = local_3c;
			dist = local_8g->dist;
		}
		local_8g++;
	}
	if (local_38o == 0)
	{
		return;
	}
	if (pwp->free.sw[2] < 5)
	{
		pwp->free.sw[2] = 5;
	}
	local_30g = local_38o->cwp->info;
	local_24g = local_38o->pos;
	njAddVector(&local_24g, &local_30g->center);
	njSubVector(&local_24g, &twp->pos);
	local_2c = (long)(atan2((double)local_24g.z, (double)local_24g.x) * 65536.0 / 6.283184);
	twp->ang.y = AdjustAngle(twp->ang.y, local_2c, 0x1800);
	mwp->ang_aim.y = twp->ang.y;
	dist = njSqrt(dist);
	if (dist > 8.0f)
	{
		dist = 8.0f;
	}
	else if (dist < 2.0f)
	{
		dist = 2.0f;
	}
	if (njScalor(&local_24g) <= 1.0f)
	{
		local_24g = mwp->spd;
	}
	___njUnitVector(&local_24g);
	mwp->spd.x = local_24g.x * dist;
	mwp->spd.y = local_24g.y * dist;
	mwp->spd.z = local_24g.z * dist;
	PConvertVector_G2P(twp, &local_24g);
	pwp->spd = local_24g;
}

// FUNCTION: SADX 0x00549970
long SonicCheckDamage(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (twp->id == 2)
	{
		return 0;
	}
	if ((twp->flag & 4) != 0 || (pwp != 0 && (pwp->attr & 0x10000) != 0))
	{
		twp->wtimer = 0x78;
		VibConvergence(twp->counter.b[0], 7, 0x3b, 6);
		if (twp->mode >= 0x2e && twp->mode <= 0x32)
		{
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4c6, 0, 0, 0);
			}
			twp->mode = 0x32;
			pwp->mj.reqaction = 0x2e;
			PSetCrashEffect(twp);
			if (GetNumRing() > 0)
			{
				twp->pos.x = pwp->cstsp->tnorm.x * 5.0f + twp->pos.x;
				twp->pos.y = pwp->cstsp->tnorm.y * 5.0f + twp->pos.y;
				twp->pos.z = pwp->cstsp->tnorm.z * 5.0f + twp->pos.z;
				pwp->spd.x *= 0.2f;
				pwp->spd.y = pwp->p.jmp_y_spd;
				twp->ang.x = 0;
				twp->ang.z = 0xc000;
			}
			return 1;
		}
		else if (twp->mode >= 0x3e && twp->mode <= 0x44)
		{
			if (gu8flgPlayingMetalSonic != 0)
			{
				Serif_Play(0x7fd);
			}
			else
			{
				dsPlay_oneshot(0x4d1, 0, 0, 0);
			}
			twp->mode = 0x44;
			pwp->mj.reqaction = 0x6e;
			twp->flag &= ~4;
			return 0;
		}
		else if ((pwp->equipment & 0x8000) != 0)
		{
			pwp->spd.x *= 0.5f;
			return 0;
		}
		else if (twp->mode != 0x2d)
		{
			if (twp->mode == 0x2c && (ssStageNumber < 0xf || ssStageNumber > 0x19))
			{
				CameraReleaseEventCamera();
			}
			if (gu8flgPlayingMetalSonic != 0)
			{
				Serif_Play(0x7fd);
			}
			else
			{
				dsPlay_oneshot(0x4d1, 0, 0, 0);
			}
			twp->mode = 0x10;
			pwp->mj.reqaction = 0x17;
			twp->flag &= ~4;
			PFaceChange(0, 8);
			pwp->spd.y = pwp->p.jmp_y_spd;
			pwp->spd.x = -pwp->p.run_speed;
			twp->flag &= ~0x500;
		}
		else
		{
			return 0;
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x00549c60
long SonicCheckJump(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct forcewk *local_cg;
	long local_8g;

	if (PCheckJump(twp, pwp) == 2)
	{
		if ((twp->flag & 0x800) != 0)
		{
			SonicThrowTheObjectOut(twp, mwp, pwp);
		}
		StartPlayerPanelJump(twp);
		twp->mode = 0x28;
		FUN_0054f8d0(pwp);
		twp->flag &= ~2;
		pwp->jumptimer = 0;
		if (gu8flgPlayingMetalSonic != 0)
		{
			dsPlay_oneshot(0x307, 0, 0, 0);
		}
		else
		{
			dsPlay_oneshot(0x11, 0, 0, 0);
		}
		return 1;
	}
	else if (PCheckJump(twp, pwp) != 0)
	{
		if ((twp->flag & 0x800) != 0)
		{
			local_8g = PCheckHoldObject(twp);
			if ((local_8g & 0x200) != 0)
			{
				twp->mode = 0x1d;
				pwp->spd.y = pwp->p.jmp_y_spd;
				pwp->mj.reqaction = 0x37;
				twp->flag &= ~2;
				pwp->jumptimer = 0;
				if (gu8flgPlayingMetalSonic != 0)
				{
					dsPlay_oneshot(0x307, 0, 0, 0);
				}
				else
				{
					dsPlay_oneshot(0x11, 0, 0, 0);
				}
				return 1;
			}
			else
			{
				SonicThrowTheObjectOut(twp, mwp, pwp);
			}
		}
		twp->mode = 8;
		pwp->spd.y = pwp->p.jmp_y_spd;
		if (pwp->ttp != 0)
		{
			local_cg = pwp->ttp->fwp;
			if (local_cg != 0)
			{
				SetAccelerationP(twp->counter.b[0], local_cg->pos_spd.x, local_cg->pos_spd.y, local_cg->pos_spd.z);
			}
		}
		ChangeMotionSonicSpin(pwp);
		pwp->work.f = 5.0f;
		twp->flag &= ~2;
		twp->flag |= 0x500;
		pwp->jumptimer = 0;
		if (gu8flgPlayingMetalSonic != 0)
		{
			dsPlay_oneshot(0x307, 0, 0, 0);
		}
		else
		{
			dsPlay_oneshot(0x11, 0, 0, 0);
		}
		return 1;
	}
	else
	{
		return 0;
	}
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

// FOLD: the game's link folded this copy into the one of miles.c (0x005394e0).
static long SonicCheckAutoPilot(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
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

// FUNCTION: SADX 0x00549f40
long SonicCheckInput(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct task *local_14;
	struct task *local_10;
	struct CCL_INFO *local_ci;
	struct taskwk *local_8g;

	if (twp->ewp->move.mode != 0)
	{
		SonicCheckAutoPilot(twp, mwp, pwp);
		return 0;
	}
	else if (twp->ewp->path.list != 0)
	{
		twp->mode = 0x54;
		twp->flag &= ~0x2500;
		return 1;
	}
	else if ((twp->flag & 0x1000) == 0)
	{
		return 0;
	}
	switch (twp->smode)
	{
	case 3:
	case 8:
		twp->mode = 9;
		ChangeMotionSonicLaunch(pwp);
		twp->flag &= ~0x2500;
		break;
	case 6:
		twp->mode = 9;
		pwp->mj.reqaction = 0x27;
		twp->flag &= ~0x2500;
		break;
	case 7:
		twp->mode = 9;
		pwp->mj.reqaction = 0x29;
		twp->flag &= ~0x2500;
		break;
	case 4:
		twp->mode = 0xa;
		ChangeMotionSonicLaunch(pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 5:
		twp->mode = 0xb;
		pwp->mj.reqaction = 0x46;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0xb:
		twp->mode = 0xc;
		pwp->mj.reqaction = 0x1a;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 1:
		twp->mode = 3;
		ChangeMotionSonicRun(pwp);
		pwp->hpos = 0.0f;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag |= 0x2000;
		break;
	case 2:
		twp->mode = 7;
		pwp->mj.reqaction = 0xf;
		pwp->hpos = 0.0f;
		twp->flag |= 0x500;
		twp->flag |= 0x2000;
		break;
	case 0xc:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0xe:
		twp->mode = 0x14;
		ChangeMotionSonicRush(pwp);
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0xd:
		twp->mode = 0x14;
		ChangeMotionSonicSpin(pwp);
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag |= 0x500;
		pwp->work.f = 5.0f;
		dsPlay_oneshot(0x2ff, 0, 0, 0);
		twp->flag &= ~0x2000;
		break;
	case 0xf:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x15;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0x10:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x2f;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		break;
	case 0x11:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x12;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		break;
	case 0x12:
		twp->mode = 0x2d;
		pwp->mj.reqaction = 0x41;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		break;
	case 0x13:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x4b;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		CancelLookingAtP(0);
		break;
	case 0x14:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x4d;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		break;
	case 0x15:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x4f;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		break;
	case 0x16:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x50;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		break;
	case 0x17:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x58;
		twp->flag &= ~0x2500;
		break;
	case 9:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x2c;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0xa:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x2d;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0x18:
		FUN_00547070(twp, mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		twp->flag &= ~0x200;
		break;
	case 0x19:
		twp->mode = 5;
		pwp->mj.reqaction = 0xf;
		twp->flag |= 0x500;
		dsPlay_oneshot(0x300, 0, 0, 0);
		break;
	case 0x1a:
		if (twp->mode == 2 || twp->mode == 5 || pwp->spd.x > pwp->p.run_speed)
		{
			twp->flag |= 0x2000;
		}
		return 0;
	case 0x2b:
		twp->mode = 0x30;
		pwp->mj.reqaction = 0x12;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0x2c:
		twp->mode = 0x41;
		pwp->mj.reqaction = 0x69;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0x1d:
		if (gu8flgPlayingMetalSonic != 0)
		{
			dsPlay_oneshot(0x30a, 0, 0, 0);
		}
		else
		{
			dsPlay_oneshot(0x22, 0, 0, 0);
		}
		twp->mode = 0x24;
		pwp->mj.reqaction = 0x43;
		pwp->mj.nframe = 0.0f;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x500;
		twp->flag |= 0x2000;
		break;
	case 0x1f:
		if ((twp->flag & 3) == 0)
		{
			if (gu8flgPlayingMetalSonic != 0)
			{
				dsPlay_oneshot(0x30a, 0, 0, 0);
			}
			else
			{
				dsPlay_oneshot(0x22, 0, 0, 0);
			}
			twp->mode = 0x26;
			pwp->mj.reqaction = 0x45;
			pwp->mj.nframe = 0.0f;
			PClearSpeed(mwp, pwp);
			twp->flag &= ~0x500;
			twp->flag |= 0x2000;
			break;
		}
		return 0;
	case 0x20:
		if (twp->mode >= 0x33 && twp->mode <= 0x36)
		{
			twp->smode = 0;
			return 0;
		}
		local_8g = pwp->htp->twp;
		local_ci = local_8g->cwp->info;
		if (local_8g->pos.y + local_ci->center.y - local_ci->b < twp->pos.y)
		{
			twp->mode = 0x34;
			pwp->mj.reqaction = 0x5c;
		}
		else
		{
			twp->mode = 0x33;
			pwp->mj.reqaction = 0x59;
		}
		if (gu8flgPlayingMetalSonic != 0)
		{
			dsPlay_oneshot(0x30a, 0, 0, 0);
		}
		else
		{
			dsPlay_oneshot(0x22, 0, 0, 0);
		}
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		pwp->free.sw[3] = 0;
		break;
	case 0x1e:
		if (twp->mode >= 0x37 && twp->mode <= 0x3c)
		{
			twp->smode = 0;
			return 0;
		}
		if (pwp->htp->twp->pos.y > twp->pos.y + 16.0f)
		{
			twp->mode = 0x3c;
			pwp->mj.reqaction = 0x65;
		}
		else
		{
			twp->mode = 0x37;
			pwp->mj.reqaction = 0x5e;
		}
		if (gu8flgPlayingMetalSonic != 0)
		{
			dsPlay_oneshot(0x30a, 0, 0, 0);
		}
		else
		{
			dsPlay_oneshot(0x22, 0, 0, 0);
		}
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		pwp->free.sw[3] = 0;
		break;
	case 0x2d:
		twp->mode = 0x45;
		pwp->mj.reqaction = 0x7d;
		twp->flag |= 0x500;
		twp->flag &= ~0x2000;
		twp->flag &= ~0x200;
		break;
	case 0x21:
		twp->mode = 0x2a;
		pwp->mj.reqaction = 0x51;
		pwp->free.sw[3] = 0xb4;
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		if (gu8flgPlayingMetalSonic == 0)
		{
			dsPlay_oneshot(0x5dc, 0, 0, 0);
		}
		break;
	case 0x26:
		if (twp->mode != 0x2b)
		{
			twp->mode = 0x2b;
			pwp->mj.reqaction = 0x52;
			pwp->free.sw[3] = 0x12c;
			SetSonicIce(twp->counter.b[0]);
			PClearSpeed(mwp, pwp);
			if ((twp->flag & 0x100) != 0)
			{
				twp->flag &= ~0x500;
			}
			twp->flag &= ~0x2000;
		}
		break;
	case 0x23:
		twp->mode = 0x12;
		pwp->mj.reqaction = 0x1b;
		if (twp->counter.b[0] == 0 && gu8flgPlayingMetalSonic == 0)
		{
			dsPlay_oneshot(0x4c6, 0, 0, 0);
		}
		pwp->free.sw[2] = 0;
		PSetCrashEffect(twp);
		twp->flag &= ~0x2500;
		break;
	case 0x22:
		twp->mode = 0x53;
		pwp->mj.reqaction = 3;
		twp->flag &= ~0x2500;
		break;
	case 0x28:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x7e;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		break;
	case 0x29:
		twp->mode = 0x53;
		pwp->mj.reqaction = 0x80;
		break;
	case 0x2a:
		twp->mode = 0x53;
		pwp->mj.reqaction = 0x81;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		break;
	case 0x24:
		twp->mode = 0x53;
		pwp->mj.reqaction = 0x54;
		pwp->breathtimer = 0;
		twp->flag &= ~0x2500;
		break;
	case 0x25:
		twp->mode = 0x17;
		pwp->mj.reqaction = 0x25;
		pwp->htp = (struct task *)twp->value.l;
		pwp->htp->twp->flag |= 0x1000;
		twp->flag |= 0x800;
		twp->flag &= ~8;
		twp->flag &= ~0x2500;
		break;
	case 0x2e:
		pwp->equipment |= 0x8000;
		local_10 = CreateElementalTask(2, 2, EffectSuperSonicAura);
		if (local_10 != 0)
		{
			local_10->twp->counter.b[0] = twp->counter.b[0];
		}
		local_14 = CreateElementalTask(8, 2, SuperSonicStatusManager);
		if (local_14 != 0)
		{
			local_14->awp->work.ub[0] = twp->counter.b[0];
		}
		twp->mode = 0x4b;
		pwp->mj.reqaction = 0x86;
		twp->flag &= ~0x2500;
		break;
	case 0x27:
		twp->mode = 0x55;
		pwp->mj.reqaction = 0x55;
		twp->flag &= ~0x2500;
		break;
	case 0x32:
		twp->mode = 0x56;
		pwp->mj.reqaction = 0x56;
		twp->flag &= ~0x2500;
		if (gu8flgPlayingMetalSonic != 0)
		{
			Serif_Play(0x7fe);
		}
		else
		{
			dsPlay_oneshot(0x5de, 0, 0, 0);
		}
		break;
	default:
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x0054b110
long SonicCheckInputForH(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct task *local_cg;
	struct task *local_8g;

	if (twp->ewp->move.mode != 0)
	{
		SonicCheckAutoPilot(twp, mwp, pwp);
		return 0;
	}
	else if ((twp->flag & 0x1000) == 0)
	{
		return 0;
	}
	switch (twp->smode)
	{
	case 3:
	case 6:
	case 7:
	case 8:
		twp->mode = 0x1e;
		pwp->mj.reqaction = 0x37;
		twp->flag &= ~0x2000;
		break;
	case 4:
		twp->mode = 0x1f;
		pwp->mj.reqaction = 0x37;
		twp->flag &= ~0x2000;
		break;
	case 0xb:
		twp->mode = 0x1c;
		pwp->mj.reqaction = 0x39;
		twp->flag &= ~0x2000;
		break;
	case 1:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 3;
		ChangeMotionSonicRun(pwp);
		pwp->hpos = 0.0f;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag |= 0x2000;
		break;
	case 2:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 7;
		pwp->mj.reqaction = 0xf;
		pwp->hpos = 0.0f;
		twp->flag |= 0x500;
		twp->flag |= 0x2000;
		break;
	case 0xc:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x25;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2000;
		break;
	case 0xd:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x14;
		ChangeMotionSonicSpin(pwp);
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag |= 0x500;
		pwp->work.f = 5.0f;
		dsPlay_oneshot(0x2ff, 0, 0, 0);
		twp->flag &= ~0x2000;
		break;
	case 0xf:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x15;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2000;
		break;
	case 0xe:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x14;
		ChangeMotionSonicRush(pwp);
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0x10:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x2f;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2000;
		break;
	case 0x11:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x12;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2000;
		break;
	case 0x12:
		twp->mode = 0x2d;
		pwp->mj.reqaction = 0x41;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2000;
		break;
	case 0x13:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x4b;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2000;
		CancelLookingAtP(0);
		break;
	case 0x14:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x4d;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		break;
	case 0x17:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x58;
		twp->flag &= ~0x2500;
		break;
	case 9:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x25;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2000;
		break;
	case 0xa:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x25;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2000;
		break;
	case 0x18:
		twp->mode = 0x17;
		pwp->mj.reqaction = 0x25;
		twp->flag &= ~0x2000;
		twp->flag &= ~0x200;
		break;
	case 0x19:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 5;
		pwp->mj.reqaction = 0xf;
		twp->flag |= 0x500;
		dsPlay_oneshot(0x300, 0, 0, 0);
		break;
	case 0x2b:
		twp->mode = 0x30;
		pwp->mj.reqaction = 0x12;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0x1a:
		if (twp->mode == 0x19 || pwp->spd.x > pwp->p.run_speed)
		{
			twp->flag |= 0x2000;
		}
		return 0;
	case 0x1d:
		if (gu8flgPlayingMetalSonic != 0)
		{
			dsPlay_oneshot(0x30a, 0, 0, 0);
		}
		else
		{
			dsPlay_oneshot(0x22, 0, 0, 0);
		}
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x24;
		pwp->mj.reqaction = 0x43;
		pwp->mj.nframe = 0.0f;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x500;
		twp->flag |= 0x2000;
		break;
	case 0x1f:
		if ((twp->flag & 3) == 0)
		{
			SonicThrowTheObjectOut(twp, mwp, pwp);
			if (gu8flgPlayingMetalSonic != 0)
			{
				dsPlay_oneshot(0x30a, 0, 0, 0);
			}
			else
			{
				dsPlay_oneshot(0x22, 0, 0, 0);
			}
			twp->mode = 0x26;
			pwp->mj.reqaction = 0x45;
			pwp->mj.nframe = 0.0f;
			PClearSpeed(mwp, pwp);
			twp->flag &= ~0x500;
			twp->flag |= 0x2000;
			break;
		}
		return 0;
	case 0x21:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x2a;
		pwp->mj.reqaction = 0x51;
		pwp->free.sw[3] = 0xb4;
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0x26:
		if (twp->mode != 0x2b)
		{
			SonicThrowTheObjectOut(twp, mwp, pwp);
			twp->mode = 0x2b;
			pwp->mj.reqaction = 0x52;
			pwp->free.sw[3] = 0x12c;
			PClearSpeed(mwp, pwp);
			SetSonicIce(twp->counter.b[0]);
			if ((twp->flag & 0x100) != 0)
			{
				twp->flag &= ~0x500;
			}
			twp->flag &= ~0x2000;
		}
		break;
	case 0x23:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x12;
		pwp->mj.reqaction = 0x1b;
		if (twp->counter.b[0] == 0 && gu8flgPlayingMetalSonic == 0)
		{
			dsPlay_oneshot(0x4c6, 0, 0, 0);
		}
		pwp->free.sw[2] = 0;
		PSetCrashEffect(twp);
		twp->flag &= ~0x2500;
		break;
	case 0x22:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x53;
		pwp->mj.reqaction = 3;
		twp->flag &= ~0x2500;
		break;
	case 0x2e:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		pwp->equipment |= 0x8000;
		local_8g = CreateElementalTask(2, 2, EffectSuperSonicAura);
		if (local_8g != 0)
		{
			local_8g->twp->counter.b[0] = twp->counter.b[0];
		}
		local_cg = CreateElementalTask(8, 2, SuperSonicStatusManager);
		if (local_cg != 0)
		{
			local_cg->awp->work.ub[0] = twp->counter.b[0];
		}
		twp->mode = 0x4b;
		pwp->mj.reqaction = 0x86;
		twp->flag &= ~0x2500;
		break;
	case 0x27:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x55;
		pwp->mj.reqaction = 0x55;
		twp->flag &= ~0x2500;
		break;
	case 0x32:
		SonicThrowTheObjectOut(twp, mwp, pwp);
		twp->mode = 0x56;
		pwp->mj.reqaction = 0x56;
		twp->flag &= ~0x2500;
		if (gu8flgPlayingMetalSonic != 0)
		{
			Serif_Play(0x7fe);
		}
		else
		{
			dsPlay_oneshot(0x5de, 0, 0, 0);
		}
		break;
	default:
		return 0;
	}
	return 1;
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

// FUNCTION: SADX 0x0054be90
long SonicCheckInputS(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((twp->flag & 0x1000) == 0)
	{
		return 0;
	}
	switch (twp->smode)
	{
	case 3:
		twp->mode = 0x50;
		pwp->mj.reqaction = 0x8b;
		twp->flag &= ~0x2500;
		break;
	case 4:
		twp->mode = 0x4f;
		pwp->mj.reqaction = 0x8b;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 1:
		twp->mode = 0x4d;
		pwp->mj.reqaction = 0x89;
		pwp->hpos = 0.0f;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag |= 0x2000;
		break;
	case 0xe:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x8a;
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0xc:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x86;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0xd:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x91;
		twp->ang.z = 0;
		twp->ang.x = 0;
		PClearSpeed(mwp, pwp);
		twp->flag |= 0x500;
		twp->flag &= ~0x2000;
		break;
	case 0x13:
		twp->mode = 0x14;
		pwp->mj.reqaction = 0x8f;
		twp->ang.z = 0;
		twp->ang.x = 0;
		twp->pos.y = 10.0f;
		PClearSpeed(mwp, pwp);
		twp->flag &= ~0x2500;
		CancelLookingAtP(0);
		break;
	case 0x18:
		twp->mode = 0x4b;
		pwp->mj.reqaction = 0x86;
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		twp->flag &= ~0x200;
		break;
	case 0x2f:
		pwp->equipment &= ~0x8000;
		FUN_00547070(twp, mwp, pwp);
		if ((twp->flag & 0x100) != 0)
		{
			twp->flag &= ~0x500;
		}
		twp->flag &= ~0x2000;
		break;
	case 0x1a:
		if (twp->mode == 0x4c || pwp->spd.x > pwp->p.run_speed)
		{
			twp->flag |= 0x2000;
		}
		return 0;
	case 0x32:
		pwp->equipment &= ~0x8000;
		twp->mode = 0x56;
		pwp->mj.reqaction = 0x56;
		twp->flag &= ~0x2500;
		if (gu8flgPlayingMetalSonic != 0)
		{
			Serif_Play(0x7fe);
		}
		else
		{
			dsPlay_oneshot(0x5de, 0, 0, 0);
		}
		break;
	default:
		return 0;
	}
	return 1;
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

// FUNCTION: SADX 0x0054c520
long SonicCheckStartLSDorLSA(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct taskwk *local_8;

	if ((perG[twp->counter.b[0]].on & action_button) == 0 && (twp->flag & 0x200) != 0)
	{
		if ((pwp->equipment & 4) != 0 && (local_8 = SonicCheckLSSTargetEnemy(twp, pwp)) != 0)
		{
			twp->flag &= ~0x200;
			twp->mode = 0x2c;
			pwp->mj.reqaction = 0xf;
			pwp->spd.y = 8.0f;
			twp->flag |= 0x500;
			dsPlay_oneshot(0x2fc, 0, 0, 0);
			pwp->free.sw[1] = 0;
			if (ssStageNumber < 0xf || ssStageNumber > 0x19)
			{
				CameraSetEventCameraFunc(CameraStay, 0, 0);
			}
			twp->cwp->info->damage = twp->cwp->info->damage & ~3 | 3;
			twp->cwp->info->damage = twp->cwp->info->damage & ~0xc | 0xc;
			return 1;
		}
		else
		{
			twp->flag &= ~0x200;
			twp->mode = 6;
			pwp->mj.reqaction = 0x40;
			pwp->free.sw[2] = 0xa;
			pwp->free.sw[3] = 0;
			pwp->spd.x = 8.0f;
			twp->flag &= ~0x500;
			twp->flag |= 0x400;
			dsPlay_oneshot(0x2fc, 0, 0, 0);
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsStop_num(0x4cb);
				dsPlay_oneshot(0x4cc, 0, 0, 0);
			}
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x0054c720
int FUN_0054c720(struct taskwk *param_1, struct motionwk2 *param_2, struct playerwk *param_3)
{
	if ((param_3->free.sw[1] >= 0x78 && (param_3->equipment & 3) == 3) || (param_3->free.sw[1] >= 0xd2 && (param_3->equipment & 2) != 0))
	{
		param_1->flag |= 0x200;
		FUN_0054ec30(param_1, (int)param_2, (struct taskwk *)param_3);
		param_3->free.sw[1] = 0;
		if (param_3->spd.x <= 0.0f)
		{
			param_1->mode = 1;
			param_3->waittimer = 0;
		}
		else
		{
			param_1->mode = 2;
		}
		param_3->mj.reqaction = 0x1d;
		param_1->flag &= ~0x500;
		dsStop_num(0x2ff);
		dsStop_num(0x2fb);
		if (gu8flgPlayingMetalSonic == 0)
		{
			dsPlay_oneshot(0x4cb, 0, 0, 0);
		}
		return 1;
	}
	else if (param_3->free.sw[1] >= 0x12c)
	{
		param_3->free.sw[1] = 0;
		if (param_3->spd.x <= 0.0f)
		{
			param_1->mode = 1;
			param_3->waittimer = 0;
		}
		else
		{
			param_1->mode = 2;
		}
		param_3->mj.reqaction = 0x1d;
		param_1->flag &= ~0x500;
		dsStop_num(0x2ff);
		dsStop_num(0x2fb);
		return 1;
	}
	else if ((perG[param_1->counter.b[0]].on & action_button) == 0)
	{
		param_1->mode = 5;
		param_3->mj.reqaction = 0xf;
		param_3->spd.x = param_3->work.f;
		dsPlay_oneshot(0x300, 0, 0, 0);
		dsStop_num(0x2ff);
		dsStop_num(0x2fb);
		param_3->free.sw[1] = 0;
		param_3->work.f = 0.0f;
		if ((param_1->flag & 0x100) == 0)
		{
			dsStop_num(0x2fb);
		}
		return 1;
	}
	else
	{
		if (param_3->work.f < 10.0f)
		{
			param_3->work.f += 0.4f;
		}
		if ((param_3->equipment & 2) != 0)
		{
			if ((param_1->flag & 0x100) != 0)
			{
				dsPlay_timer(0x2fb, (int)param_1, 1, 0, 2);
			}
			else
			{
				dsStop_num(0x2fb);
			}
		}
		else
		{
			dsPlay_timer(0x2ff, (int)param_1, 1, 0, 2);
		}
		return 0;
	}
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

// FUNCTION: SADX 0x0054cae0
long SonicCheckHoldObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_8;

	if ((perG[twp->counter.b[0]].press & hold_button) != 0)
	{
		local_8 = PCheckHoldObject(twp);
		if (local_8 != 0)
		{
			switch (PCheckColliAngle(twp, mwp))
			{
			case 1:
			case 2:
			case 3:
			case 4:
				if ((local_8 & 0x400) != 0)
				{
					twp->mode = 0x18;
					pwp->mj.reqaction = 0x35;
					pwp->htp = twp->cwp->hit_cwp->mytask;
					twp->flag |= 0x800;
					return 1;
					break;
				}
				if ((local_8 & 0x200) != 0)
				{
					twp->mode = 0x15;
					pwp->mj.reqaction = 0x21;
					if (pwp->spd.x >= pwp->p.jog_speed)
					{
						pwp->spd.x = pwp->p.jog_speed;
					}
					return 1;
					break;
				}
				if ((local_8 & 0x800) != 0)
				{
					twp->mode = 0x18;
					pwp->mj.reqaction = 0x35;
					return 1;
				}
			}
		}
	}
	return 0;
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

// FUNCTION: SADX 0x0054cd40
long SonicCheckThrowObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if ((perG[twp->counter.b[0]].press & hold_button) != 0)
	{
		if ((twp->flag & 3) == 0)
		{
			twp->mode = 0x21;
			if (PCheckTargetEnemy(twp->counter.b[0]) != 0)
			{
				pwp->mj.reqaction = 0x3d;
			}
			else
			{
				pwp->mj.reqaction = 0x3e;
			}
		}
		else if (pwp->spd.x < pwp->p.jog_speed)
		{
			twp->mode = 0x16;
			pwp->mj.reqaction = 0x3f;
			PClearSpeed(mwp, pwp);
		}
		else
		{
			twp->mode = 0x1a;
			if (PCheckTargetEnemy(twp->counter.b[0]) != 0)
			{
				pwp->mj.reqaction = 0x3b;
			}
			else
			{
				pwp->mj.reqaction = 0x3c;
			}
		}
		return 1;
	}
	else if ((twp->flag & 0x800) == 0)
	{
		if ((twp->flag & 3) != 0)
		{
			FUN_00547070(twp, mwp, pwp);
		}
		else
		{
			twp->mode = 0xc;
			pwp->mj.reqaction = 0x12;
		}
		if (pwp->htp != 0)
		{
			pwp->htp->twp->flag &= ~0x1000;
			pwp->htp = 0;
		}
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0054ceb0
long SonicCheckFinishThrowObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct taskwk *local_2cg;
	float local_28;
	void *local_24;
	signed char local_1d;
	struct NJS_POINT3 u;
	struct colaround *local_ci;
	struct taskwk *local_8g;

	if (twp->counter.b[0] == 0)
	{
		local_ci = around_enemy_list_p0;
	}
	else
	{
		local_ci = around_enemy_list_p1;
	}
	if (pwp->htp == 0 || pwp->htp->twp == 0 || pwp->htp->mwp == 0)
	{
		if ((twp->flag & 0x800) != 0)
		{
			pwp->htp = 0;
			twp->flag &= ~0x800;
			return 1;
		}
	}
	else if (((pwp->mj.reqaction == 0x3b && pwp->mj.nframe == 20.0f) || (pwp->mj.reqaction == 0x3d && pwp->mj.nframe == 7.0f)) && local_ci->twp != 0)
	{
		local_8g = pwp->htp->twp;
		if (local_8g != 0)
		{
			local_8g->flag &= ~0x1000;
			local_2cg = local_ci->twp;
			local_28 = local_ci->dist;
			for (local_1d = 0; local_ci->twp != 0; local_1d++)
			{
				if (local_ci->dist < local_28)
				{
					local_28 = local_ci->dist;
					local_2cg = local_ci->twp;
				}
				local_ci++;
			}
			local_24 = local_2cg->cwp->info;
			u.x = local_2cg->pos.x + *(float *)((char *)local_24 + 8) - twp->pos.x;
			u.y = local_2cg->pos.y + *(float *)((char *)local_24 + 0xc) - twp->pos.y;
			u.z = local_2cg->pos.z + *(float *)((char *)local_24 + 0x10) - twp->pos.z;
			u.x = njSqrt(u.x * u.x + u.z * u.z);
			u.z = 0.0f;
			___njUnitVector(&u);
			u.x *= 3.0f;
			u.y *= 3.0f;
			PConvertVector_P2G(twp, &u);
			pwp->htp->mwp->spd = u;
		}
		twp->flag &= ~0x800;
		pwp->htp = 0;
		if (gu8flgPlayingMetalSonic == 0)
		{
			dsPlay_oneshot(0x4c9, 0, 0, 0);
		}
		return 1;
	}
	else if ((pwp->mj.reqaction == 0x3c && pwp->mj.nframe == 24.0f) || (pwp->mj.reqaction == 0x3e && pwp->mj.nframe == 6.0f))
	{
		local_8g = pwp->htp->twp;
		if (local_8g != 0)
		{
			local_8g->flag &= ~0x1000;
			u.x = 2.0f;
			u.y = 0.8f;
			u.z = 0.0f;
			PConvertVector_P2G(twp, &u);
			pwp->htp->mwp->spd = u;
		}
		twp->flag &= ~0x800;
		pwp->htp = 0;
		if (gu8flgPlayingMetalSonic == 0)
		{
			dsPlay_oneshot(0x4c9, 0, 0, 0);
		}
		return 1;
	}
	else if (pwp->mj.reqaction == 0x3f && pwp->mj.nframe == 12.0f)
	{
		local_8g = pwp->htp->twp;
		if (local_8g != 0)
		{
			local_8g->flag &= ~0x1000;
			PPutHeldObject(twp, local_8g, pwp);
		}
		twp->flag &= ~0x800;
		pwp->htp = 0;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0054d2d0
long SonicCheckTouch(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	long local_8;

	if ((perG[twp->counter.b[0]].on & hold_button) != 0)
	{
		local_8 = PCheckPushAngle(twp, mwp);
		if (local_8 == 0)
		{
			return 0;
		}
		else if ((PCheckHoldObject(twp) & 0x800) != 0)
		{
			twp->mode = 0x22;
			pwp->mj.reqaction = 0x31;
			return 1;
		}
		else if (local_8 == 4)
		{
			twp->mode = 0xf;
			pwp->mj.reqaction = 0x16;
			if (gu8flgPlayingMetalSonic == 0)
			{
				dsPlay_oneshot(0x4ca, 0, 0, 0);
			}
			return 1;
		}
		else
		{
			twp->mode = 0x20;
			pwp->mj.reqaction = 0x30;
			return 1;
		}
		return 0;
	}
	else if ((PCheckHoldObject(twp) & 0x200) != 0)
	{
		twp->mode = 0x15;
		pwp->mj.reqaction = 0x21;
		if (pwp->spd.x >= pwp->p.jog_speed)
		{
			pwp->spd.x = pwp->p.jog_speed;
		}
		return 1;
	}
	else
	{
		SonicThrowTheObjectOut(twp, mwp, pwp);
		FUN_00547070(twp, mwp, pwp);
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x0054d450
void SonicThrowTheObjectOut(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct NJS_POINT3 u;
	struct taskwk *local_8g;

	if ((twp->flag & 0x800) != 0)
	{
		local_8g = pwp->htp->twp;
		if (local_8g != 0)
		{
			local_8g->flag &= ~0x1000;
		}
		twp->flag &= ~0x800;
		if ((PCheckHoldObject(twp) & 0x200) != 0)
		{
			u.x = 1.0f;
			u.y = 1.0f;
			u.z = 0.0f;
			PConvertVector_P2G(twp, &u);
			if (pwp->htp->mwp != 0)
			{
				pwp->htp->mwp->spd = u;
			}
		}
		pwp->htp = 0;
	}
}

// FUNCTION: SADX 0x0054d520
void SonicHoldObject(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	float local_30i;
	long local_2cg;
	struct CCL_INFO *local_28;
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	struct taskwk *local_8g;

	local_8g = pwp->htp->twp;
	local_28 = twp->cwp->info;
	if ((PCheckHoldObject(twp) & 0x200) == 0)
	{
		if (twp->cwp->hit_cwp == 0)
		{
			return;
		}
		else if (local_8g != twp->cwp->hit_cwp->mytask->twp || pwp->htp->exec == (void (*)( task *))DestroyTask || pwp->htp->exec == 0)
		{
			SonicThrowTheObjectOut(twp, mwp, pwp);
			if (pwp->htp == 0)
			{
				if ((twp->flag & 3) != 0)
				{
					FUN_00547070(twp, mwp, pwp);
				}
				else
				{
					twp->mode = 0xc;
					pwp->mj.reqaction = 0x12;
				}
			}
		}
		return;
	}
	local_8g->pos = local_28->center;
	if (pwp->mj.reqaction == 0x3b || pwp->mj.reqaction == 0x3c || pwp->mj.reqaction == 0x3d || pwp->mj.reqaction == 0x3e)
	{
		local_24.x = pwp->righthand_vec.x * 2.5f + pwp->righthand_pos.x;
		local_24.y = pwp->righthand_vec.y * 2.5f + pwp->righthand_pos.y;
		local_24.z = pwp->righthand_vec.z * 2.5f + pwp->righthand_pos.z;
	}
	else
	{
		local_24.x = (pwp->righthand_pos.x + pwp->lefthand_pos.x) * 0.5f;
		local_24.y = (pwp->righthand_pos.y + pwp->lefthand_pos.y) * 0.5f;
		local_24.z = (pwp->righthand_pos.z + pwp->lefthand_pos.z) * 0.5f;
	}
	local_24.x -= local_8g->cwp->info->center.x + 1.0f;
	local_2cg = GetHoldingItemIDP(0);
	switch (local_2cg)
	{
	case 3:
		local_30i = 2.7f;
		break;
	case 1:
	case 2:
		local_30i = 3.7f;
		break;
	case 5:
	case 6:
	case 0xa:
	case 0xb:
		local_30i = 1.7f;
		break;
	default:
		local_30i = 1.0f;
	}
	local_24.y -= local_8g->cwp->info->center.y - local_30i;
	local_24.z -= local_8g->cwp->info->center.z + 0.15f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (twp->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)twp->ang.x);
	}
	UNKNOWN_ROTATE_Y_MACRO(0, 0x8000 - twp->ang.y);
	njCalcVector(0, &local_24, &local_18);
	njPopMatrix(1);
	njAddVector(&local_8g->pos, &local_18);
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

// FUNCTION: SADX 0x0054d9e0
void SonicHoldOnIcicle(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	struct taskwk *local_8;

	local_8 = pwp->htp->twp;
	pwp->free.sw[3]++;
	mwp->ang_aim.y = 0x8000 - twp->ang.y;
	twp->pos.x = local_8->pos.x - njCos(twp->ang.y) * 4.0f;
	twp->pos.z = local_8->pos.z - njSin(twp->ang.y) * 4.0f;
}

// FUNCTION: SADX 0x0054da60
void SonicInterpolateFeetModel(struct taskwk *twp, struct motionwk2 *mwp, struct playerwk *pwp)
{
	if (pwp->mj.reqaction == 0xd)
	{
		if (pwp->mj.nframe < 16.0f)
		{
			pwp->free.f[6] = (16.0f - pwp->mj.nframe) / 16.0f;
			InterpolateModel(fl_list[1], fl_list[2], fl_list[0], (pwp->free.f[6]));
			___SONIC_OBJECTS[0x15]->model = fl_list[0];
		}
		else if (pwp->mj.nframe > 24.0f)
		{
			pwp->free.f[6] = (pwp->mj.nframe - 24.0f) / 8.0f;
			InterpolateModel(fl_list[1], fl_list[2], fl_list[0], (pwp->free.f[6]));
			___SONIC_OBJECTS[0x15]->model = fl_list[0];
		}
		else
		{
			pwp->free.f[6] = 0.0f;
			___SONIC_OBJECTS[0x15]->model = fl_list[1];
		}
		if (pwp->mj.nframe >= 8.0f && pwp->mj.nframe <= 16.0f)
		{
			pwp->free.f[7] = (pwp->mj.nframe - 8.0f) / 8.0f;
			InterpolateModel(fr_list[1], fr_list[2], fr_list[0], (pwp->free.f[7]));
			___SONIC_OBJECTS[0x10]->model = fr_list[0];
		}
		else if (pwp->mj.nframe > 16.0f && pwp->mj.nframe <= 32.0f)
		{
			pwp->free.f[7] = (32.0f - pwp->mj.nframe) / 16.0f;
			InterpolateModel(fr_list[1], fr_list[2], fr_list[0], (pwp->free.f[7]));
			___SONIC_OBJECTS[0x10]->model = fr_list[0];
		}
		else
		{
			pwp->free.f[7] = 0.0f;
			___SONIC_OBJECTS[0x10]->model = fr_list[1];
		}
		return;
	}
	pwp->free.f[6] = 0.0f;
	pwp->free.f[7] = 0.0f;
	___SONIC_OBJECTS[0x15]->model = fl_list[3];
	___SONIC_OBJECTS[0x10]->model = fr_list[3];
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

// FUNCTION: SADX 0x0054dd60
void SonicHeadSpikesShake(struct task *tp)
{
	int local_68o;
	struct NJS_POINT3 local_64j;
	struct playerwk *local_58;
	float local_54;
	struct NJS_POINT3 local_50;
	struct NJS_POINT3 local_44h;
	float *local_38g;
	struct taskwk *local_34l;
	struct motionwk2 *local_30j;
	long local_2cg;
	struct NJS_POINT3 *local_28;
	struct taskwk *local_24;
	struct motionwk *local_20;
	unsigned int local_1c;
	struct NJS_MODEL **local_18;
	struct NJS_POINT3 local_14;

	local_34l = tp->twp;
	local_20 = tp->mwp;
	local_24 = playertwp[local_34l->counter.b[0]];
	local_30j = playermwp[local_34l->counter.b[0]];
	local_18 = head_list[0];
	local_28 = (*local_18)->points;
	local_38g = &local_18[1]->points->x;
	local_2cg = local_18[1]->nbPoint;
	switch (local_34l->mode)
	{
	case 0:
		local_34l->mode = 1;
		tp->dest = SonicHeadSpikesShakeEnd;
		break;
	case 1:
		if (local_24 == 0)
		{
			local_34l->mode = 2;
			return;
		}
		if ((float)fabs(local_20->spd.y) < local_30j->spd.y)
		{
			local_20->spd.y = local_30j->spd.y;
			local_20->ang_spd.z = 0x8000;
		}
		else if (-((float)fabs(local_20->spd.y)) > local_30j->spd.y)
		{
			local_20->spd.y = local_30j->spd.y;
			local_20->ang_spd.z = 0;
		}
		local_50.z = 0.0f;
		local_50.y = local_50.z;
		local_50.x = local_50.y;
		GetWindStatus(&local_24->pos, &local_50);
		local_44h.x = 1.0f;
		local_44h.y = 0.0f;
		local_44h.z = 0.0f;
		PConvertVector_P2G(local_24, &local_44h);
		local_44h.y = 0.0f;
		if (___njUnitVector(&local_44h) != 0.0f)
		{
			local_58 = GetPlayerWorkPointer(0);
			local_20->spd.z = njScalor(&local_50);
			local_54 = njScalor(&local_30j->spd);
			if (local_54 > 0.2f)
			{
				local_20->spd.z = local_54 * 0.25f * (1.0f + (float)(rand() / 32768.0));
			}
			___njUnitVector(&local_50);
			local_20->ang_spd.y = VectorAngle(&local_44h, &local_50, &local_58->cstsp->tnorm);
			local_20->ang_spd.x = (long)(local_20->spd.z / 10.0f * 65536.0);
		}
		if (local_20->spd.y >= 0.2f || local_20->spd.y <= -0.2f)
		{
			local_20->spd.y *= 0.98f;
		}
		else
		{
			local_20->spd.y = 0.0f;
		}
		local_20->ang_spd.z = local_20->ang_spd.z + 0x1000 & 0xfe00;
		local_64j.z = njCos(local_20->ang_spd.z);
		local_34l->ang.z = (long)(local_20->spd.y / 5.0f * local_64j.z * 4096.0f);
		if (local_20->spd.z >= 0.2f || local_20->spd.z <= -0.2f)
		{
			local_20->spd.z *= 0.98f;
		}
		else
		{
			local_20->spd.z = 0.0f;
		}
		local_20->ang_spd.y = local_20->ang_spd.y + 0x1000 & 0xfe00;
		local_64j.x = njCos(local_20->ang_spd.y);
		local_34l->ang.y = (long)(local_20->spd.z / 5.0f * local_64j.x * 8192.0f);
		local_64j.y = njSin(local_20->ang_spd.x);
		local_34l->ang.x = (long)(local_20->spd.z / 5.0f * local_64j.y * 2048.0f);
		if (loop_count == 0)
		{
			local_68o = local_34l->ang.x + local_34l->ang.z;
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			if (local_34l->ang.y != 0)
			{
				njRotateY(0, (unsigned short)local_34l->ang.y);
			}
			if (local_68o != 0)
			{
				njRotateZ(0, (unsigned short)local_68o);
			}
			for (local_1c = local_2cg; local_1c > 0; local_1c--)
			{
				if (*local_38g < -2.0f)
				{
					local_14.x = *local_38g;
					local_38g++;
					local_14.y = *local_38g + 2.0f;
					local_38g++;
					local_14.z = *local_38g;
					local_38g++;
					njCalcVector(0, &local_14, local_28);
					local_28->y -= 2.0f;
				}
				else
				{
					local_38g += 3;
				}
				local_28++;
			}
			local_28 = (*local_18)->points;
			local_38g = &local_18[1]->points->x;
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			UNKNOWN_ROTATE_Y_MACRO(0, local_34l->ang.y >> 1);
			UNKNOWN_ROTATE_Z_MACRO(0, local_68o >> 1);
			for (local_1c = local_2cg; local_1c > 0; local_1c--)
			{
				if (*local_38g < -1.2f)
				{
					local_14.x = *local_38g;
					local_38g++;
					local_14.y = *local_38g + 2.0f;
					local_38g++;
					local_14.z = *local_38g;
					local_38g++;
					njCalcVector(0, &local_14, local_28);
					local_28->y -= 2.0f;
				}
				else
				{
					local_38g += 3;
				}
				local_28++;
			}
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			UNKNOWN_ROTATE_Y_MACRO(0, local_34l->ang.y >> 2);
			UNKNOWN_ROTATE_Z_MACRO(0, local_68o >> 2);
			for (local_1c = local_2cg; local_1c > 0; local_1c--)
			{
				if (*local_38g < -0.6f)
				{
					local_14.x = *local_38g;
					local_38g++;
					local_14.y = *local_38g + 2.0f;
					local_38g++;
					local_14.z = *local_38g;
					local_38g++;
					njCalcVector(0, &local_14, local_28);
					local_28->y -= 2.0f;
				}
				else
				{
					local_38g += 3;
				}
				local_28++;
			}
			njPopMatrix(3);
		}
		break;
	default:
		DestroyTask(tp);
	}
	___SONIC_OBJECTS[0x31]->model = *local_18;
}

// FUNCTION: SADX 0x0054e460
void SonicHeadSpikesShakeEnd(struct task *tp)
{
	___SONIC_OBJECTS[0x31]->model = head_list[0][1];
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

// FUNCTION: SADX 0x0054e510
void SonicDirectAhead(struct task *tp)
{
	void *local_68o;
	struct NJS_POINT3 local_64j;
	struct eventwk *local_58;
	struct NJS_POINT3 local_54;
	struct CCL_INFO *local_48;
	struct taskwk *local_44;
	struct NJS_POINT3 local_40;
	struct NJS_POINT3 local_34m;
	struct CCL_INFO *local_28g;
	struct Angle3 local_24g;
	struct taskwk *local_14;
	struct motionwk2 *local_10;
	struct pheadeyewk *local_ci;
	struct taskwk *local_8g;

	local_14 = tp->twp;
	local_ci = (struct pheadeyewk *)tp->mwp;
	local_24g.x = 0;
	local_24g.y = 0;
	local_24g.z = 0;
	local_8g = playertwp[local_14->counter.b[0]];
	local_10 = playermwp[local_14->counter.b[0]];
	if (local_8g == 0)
	{
		local_14->mode = 4;
	}
	else if (local_14->mode == 0)
	{
		UNKNOWN_NO_CODE();
	}
	else if (local_8g->ewp->look.mode != 0)
	{
		local_14->mode = 3;
	}
	else
	{
		local_14->mode = 1;
	}
	switch (local_14->mode)
	{
	case 0:
		local_14->mode = 1;
		local_ci->orghead.ang[0] = local_ci->headobjptr->ang[0];
		local_ci->orghead.ang[1] = local_ci->headobjptr->ang[1];
		local_ci->orghead.ang[2] = local_ci->headobjptr->ang[2];
		local_ci->orgleye.ang[0] = local_ci->leyeobjptr->ang[0];
		local_ci->orgleye.ang[1] = local_ci->leyeobjptr->ang[1];
		local_ci->orgleye.ang[2] = local_ci->leyeobjptr->ang[2];
		local_ci->orgreye.ang[0] = local_ci->reyeobjptr->ang[0];
		local_ci->orgreye.ang[1] = local_ci->reyeobjptr->ang[1];
		local_ci->orgreye.ang[2] = local_ci->reyeobjptr->ang[2];
		local_ci->angy_head_max = 0x2000;
		local_ci->angy_head_min = -0x2000;
		local_ci->angz_head_max = 0x400;
		local_ci->angz_head_min = -0x1800;
		local_ci->angy_leye_max = 0x200;
		local_ci->angy_leye_min = -0x1b00;
		local_ci->angy_reye_max = 0x1b00;
		local_ci->angy_reye_min = -0x200;
		local_ci->angz_leye_max = 0x800;
		local_ci->angz_leye_min = -0xd00;
		local_ci->angz_reye_max = 0x800;
		local_ci->angz_reye_min = -0xd00;
		tp->dest = KnucklesDirectAheadEnd;
		break;
	case 1:
		local_ci->angy_head = -SubAngle(local_8g->ang.y, local_10->ang_aim.y);
		local_ci->angz_head = 0;
		PAdjustAngleFacingTo(local_ci);
		local_ci->angy_eye = 0;
		local_ci->angz_eye = 0;
		PAdjustAngleStaringEyes(local_ci);
		break;
	case 2:
		local_44 = camera_twp;
		local_28g = local_8g->cwp->info;
		local_40.z = 0.0f;
		local_40.y = local_40.z;
		local_40.x = 1.0f;
		PConvertVector_P2G(local_8g, &local_40);
		local_34m = local_44->pos;
		njSubVector(&local_34m, &local_28g->center);
		GetZYAngleForTheTargetPoint(&local_34m, &local_40, &local_24g.x);
		local_ci->angy_head = -local_24g.y;
		local_ci->angz_head = local_24g.z;
		PAdjustAngleFacingTo(local_ci);
		local_ci->angy_eye = local_24g.y + local_ci->angy_ahead;
		local_ci->angz_eye = local_24g.z - local_ci->angz_ahead;
		PAdjustAngleStaringEyes(local_ci);
		break;
	case 3:
		local_58 = local_8g->ewp;
		local_48 = local_8g->cwp->info;
		switch (local_58->look.mode)
		{
		case 1:
			local_24g.y = local_58->look.ang.y;
			local_24g.z = local_58->look.ang.z;
			break;
		case 2:
			local_64j.z = 0.0f;
			local_64j.y = local_64j.z;
			local_64j.x = 1.0f;
			PConvertVector_P2G(local_8g, &local_64j);
			local_54 = local_58->look.pos;
			njSubVector(&local_54, &local_48->center);
			GetZYAngleForTheTargetPoint(&local_54, &local_64j, &local_24g.x);
			break;
		case 3:
			if (local_58->look.obj == 0)
			{
				local_58->look.mode = 0;
				break;
			}
			local_68o = local_58->look.obj->twp;
			if (local_68o == 0)
			{
				local_58->look.mode = 0;
				break;
			}
			local_64j.z = 0.0f;
			local_64j.y = local_64j.z;
			local_64j.x = 1.0f;
			PConvertVector_P2G(local_8g, &local_64j);
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			if (*(int *)((char *)local_68o + 0x1c) != 0)
			{
				njRotateZ(0, *(unsigned short *)((char *)local_68o + 0x1c));
			}
			if (*(int *)((char *)local_68o + 0x14) != 0)
			{
				njRotateX(0, *(unsigned short *)((char *)local_68o + 0x14));
			}
			if (*(int *)((char *)local_68o + 0x18) != 0)
			{
				njRotateY(0, *(unsigned short *)((char *)local_68o + 0x18));
			}
			njCalcVector(0, &local_58->look.pos, &local_54);
			njPopMatrix(1);
			njAddVector(&local_54, (struct NJS_POINT3 *)((char *)local_68o + 0x20));
			njSubVector(&local_54, &local_48->center);
			GetZYAngleForTheTargetPoint(&local_54, &local_64j, &local_24g.x);
			break;
		default:
			local_24g.y = 0;
			local_24g.z = 0;
		}
		local_ci->angy_head = -local_24g.y;
		local_ci->angz_head = local_24g.z;
		PAdjustAngleFacingTo(local_ci);
		local_ci->angy_eye = local_24g.y + local_ci->angy_ahead;
		local_ci->angz_eye = local_24g.z - local_ci->angz_ahead;
		PAdjustAngleStaringEyes(local_ci);
		break;
	default:
		FreeTask(tp);
	}
	if (local_14->counter.b[0] == 0)
	{
		___SONIC_OBJECTS[0x37]->ang[1] = local_ci->headobjptr->ang[1];
		___SONIC_OBJECTS[0x37]->ang[2] = local_ci->headobjptr->ang[2];
	}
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

// FUNCTION: SADX 0x0054eca0
void ManageSonicLightSpinCharge(struct task *tp)
{
	void *local_8;

	local_8 = (void *)tp->awp->work.ul[0];
	if (playertwp[0] != 0 && (*(short *)((char *)local_8 + 4) & 0x200) != 0)
	{
		if ((perG[0].release & action_button) != 0)
		{
			FreeTask(tp);
			return;
		}
	}
	else
	{
		FreeTask(tp);
	}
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

// FUNCTION: SADX 0x0054f320
void DrawSonicMotion(struct playerwk *pwp, unsigned long action)
{
	if (gu8flgPlayingMetalSonic != 0)
	{
		if (pwp->mj.plactptr[action].actptr->object == *___SONIC_OBJECTS)
		{
			if (pwp->mj.plactptr[action].actptr == *___SONIC_ACTIONS)
			{
				___njSetTexture(&texlist_metalsonic);
				FUN_004a0aa0(___SONIC_OBJECTS[0x44], ___SONIC_MOTIONS[1], pwp->mj.nframe);
			}
			else
			{
				___njSetTexture(&texlist_metalsonic);
				FUN_004a0aa0(___SONIC_OBJECTS[0x44], pwp->mj.plactptr[action].actptr->motion, pwp->mj.nframe);
			}
		}
		else if (pwp->mj.plactptr[action].actptr->object == ___SONIC_OBJECTS[0x42])
		{
			___njSetTexture(&texlist_metalsonic);
			FUN_004a0aa0(___SONIC_OBJECTS[0x45], pwp->mj.plactptr[action].actptr->motion, pwp->mj.nframe);
		}
		else if (pwp->mj.plactptr[action].actptr->object == ___SONIC_OBJECTS[0x43])
		{
			___njSetTexture(&texlist_metalsonic);
			FUN_004a0aa0(___SONIC_OBJECTS[0x46], pwp->mj.plactptr[action].actptr->motion, pwp->mj.nframe);
		}
		else
		{
			FUN_004a88c0(pwp->mj.plactptr[action].actptr, (pwp->mj.nframe));
		}
		return;
	}
	if (late_suimen_draw_flag != 0)
	{
		late_z_ofs___ = -5952.0f;
		late_Action(pwp->mj.plactptr[action].actptr, pwp->mj.nframe, 1);
		late_z_ofs___ = 0.0f;
		return;
	}
	FUN_004a88c0(pwp->mj.plactptr[action].actptr, (pwp->mj.nframe));
}

// FUNCTION: SADX 0x0054f570
void DrawSonicMotionLink(struct playerwk *pwp)
{
	if (gu8flgPlayingMetalSonic != 0)
	{
		if (pwp->mj.actwkptr->object == *___SONIC_OBJECTS)
		{
			if (pwp->mj.actwkptr == *___SONIC_ACTIONS)
			{
				___njSetTexture(&texlist_metalsonic);
				FUN_004a0aa0(___SONIC_OBJECTS[0x44], ___SONIC_MOTIONS[1], pwp->mj.nframe);
			}
			else
			{
				___njSetTexture(&texlist_metalsonic);
				FUN_004a0aa0(___SONIC_OBJECTS[0x44], pwp->mj.actwkptr->motion, pwp->mj.nframe);
			}
		}
		else if (pwp->mj.actwkptr->object == ___SONIC_OBJECTS[0x42])
		{
			___njSetTexture(&texlist_metalsonic);
			FUN_004a0aa0(___SONIC_OBJECTS[0x45], pwp->mj.actwkptr->motion, pwp->mj.nframe);
		}
		else if (pwp->mj.actwkptr->object == ___SONIC_OBJECTS[0x43])
		{
			___njSetTexture(&texlist_metalsonic);
			FUN_004a0aa0(___SONIC_OBJECTS[0x46], pwp->mj.actwkptr->motion, pwp->mj.nframe);
		}
		else
		{
			FUN_004a88c0(pwp->mj.actwkptr, (pwp->mj.nframe));
		}
		return;
	}
	if (late_suimen_draw_flag != 0)
	{
		late_z_ofs___ = -5952.0f;
		late_Action(pwp->mj.actwkptr, pwp->mj.nframe, 1);
		late_z_ofs___ = 0.0f;
		return;
	}
	FUN_004a88c0(pwp->mj.actwkptr, (pwp->mj.nframe));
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

// FUNCTION: SADX 0x0054f960
void BlurManagerForMetalSonic(struct task *tp)
{
	struct taskwk *local_18;
	struct taskwk *local_14;
	struct task *local_10;
	struct task *local_ci;
	struct playerwk *local_8g;

	local_14 = tp->twp;
	if (--local_14->timer.l < 0)
	{
		FreeTask(tp);
		return;
	}
	local_10 = GetPlayerTaskPointer(0);
	if (local_10 == 0)
	{
		return;
	}
	local_8g = GetPlayerWorkPointer(0);
	if (local_8g == 0)
	{
		return;
	}
	local_ci = CreateElementalTask(2, 4, BlurOfMetalSonic);
	if (local_ci == 0)
	{
		return;
	}
	else
	{
		local_18 = local_ci->twp;
		local_18->pos = local_10->twp->cwp->info->center;
		local_18->ang = local_10->twp->ang;
		local_18->value.f = local_8g->mj.nframe;
		local_18->counter.f = 0.5f;
	}
	local_ci->disp = DrawBlurOfMetalSonic;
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
