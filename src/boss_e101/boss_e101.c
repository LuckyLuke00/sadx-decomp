#include "decls.h"
static void execMode(struct task *pTask);
static void hover(struct task *pTask);
static void fall(struct task *pTask);
static void destTgt(struct task *pTask);
static void execTgt(struct task *pTask);
extern float boss_life_f;
extern "C" double atan2(double v, double u);
extern "C" double fabs(double param_1);
extern "C" int rand(void);
static void normal(struct task *pTask);
static void FUN_00705690(long *param_1, long *param_2);
extern signed char ccsi_flag;
static void waitPlayer(struct task *pTask);
static void FUN_00705520(struct task *param_1);
static void FUN_007054e0(struct task *param_1, int param_2);
static void turnBody(struct task *pTask, struct NJS_POINT3 *posTarget, long angMax);
static int FUN_00705400(struct task *param_1, float param_2);
static void chkDamage(struct task *pTask);
extern struct obj object_e101old_kihon0_e101old_e_head[];
extern struct obj object_e101old_kihon0_e101old_e_head[1];
long CalcMMMatrix(float (*inpmat)[16], struct NJS_ACTION *actptr, float motfrm, unsigned long srcnmb, float (*ansmat)[16]);
void FUN_004a88c0(struct NJS_ACTION *param_1, float param_2);
void FUN_0067d830(float *param_1, float param_2, float param_3, float param_4);

// GLOBAL: SADX 0x060c451c
static struct TGT_WK *spTgtWk;

// FUNCTION: SADX 0x00705270
static void chkDamage(struct task *pTask)
{
	struct motionwk *var1 = pTask->mwp;
	struct taskwk *var2 = pTask->twp;
	struct TGT_WK *var3 = (struct TGT_WK *)pTask->awp;
	struct task *var4;
	struct NJS_POINT3 local_14;
	struct NJS_POINT3 local_24;
	float local_18;
	if (var3->flag & 8)
	{
		E102KillCursorOnly(pTask);
		return;
	}
	if ((var2->flag & 4) && var2->mode != 5)
	{
		var4 = (struct task *)FUN_005e5720(*(int *)((char *)var1 + 0x40));
		if (var4)
		{
			local_14.x = var4->twp->pos.x;
			local_14.y = var4->twp->pos.y;
			local_14.z = var4->twp->pos.z;
			local_24.x = var4->mwp->spd.x;
			local_24.y = var4->mwp->spd.y;
			local_24.z = var4->mwp->spd.z;
		}
		else
		{
			local_14.x = var2->pos.x;
			local_14.y = var2->pos.y;
			local_14.z = var2->pos.z;
			local_24.x = local_24.y = local_24.z = 0.0f;
		}
		var3->flag |= 8;
		dsPlay_oneshot(0x9b, 0, 0, 0);
		E102Hit(&local_14, -15.0f);
		E102KillCursor(pTask);
		local_18 = var3->fHitPoint - 1.0;
		var3->fHitPoint = local_18;
		if (local_18 <= 0.0f)
		{
			if (pTask->twp->mode != 7)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 7;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
		}
		else
		{
			if (pTask->twp->mode != 5)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 5;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
			var3->spd.x = local_24.x * 0.3f;
			var3->spd.y = local_24.y * 0.3f;
			var3->spd.z = local_24.z * 0.3f;
		}
	}
}

// FUNCTION: SADX 0x00705400
static int FUN_00705400(struct task *param_1, float param_2)
{
	struct taskwk *var1 = param_1->twp;
	struct taskwk *var3 = playertwp[0];
	float local_8 = var1->pos.x - var3->pos.x;
	float local_c = var1->pos.z - var3->pos.z;
	float var2 = local_8 * local_8 + local_c * local_c;
	if (var2 < param_2)
	{
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x00705460
static void turnBody(struct task *pTask, struct NJS_POINT3 *posTarget, long angMax)
{
	struct taskwk *var1 = pTask->twp;
	struct TGT_WK *var2 = (struct TGT_WK *)pTask->awp;
	float local_8 = var1->pos.x - posTarget->x;
	float local_c = var1->pos.z - posTarget->z;
	long var3 = SubAngle(var1->ang.y, (long)(atan2(local_c, local_8) * 65536.0 / -6.283184));
	if (var3 < -angMax)
	{
		var3 = -angMax;
	}
	else if (var3 > angMax)
	{
		var3 = angMax;
	}
	var1->ang.y += var3;
	var2->fTargetDist2 = local_8 * local_8 + local_c * local_c;
}

// FUNCTION: SADX 0x007054e0
static void FUN_007054e0(struct task *param_1, int param_2)
{
	struct TGT_WK *var1 = (struct TGT_WK *)param_1->awp;
	EnemyBossE101Missile(&var1->posMuzzle[param_2], &var1->vecMissile[param_2], param_1->twp->cwp);
	dsPlay_oneshot(0x99, 0, 0, 0);
}

// FUNCTION: SADX 0x00705520
static void FUN_00705520(struct task *param_1)
{
	struct TGT_WK *var1 = (struct TGT_WK *)param_1->awp;
	int var2;
	for (var2 = 0; var2 < 2; var2++)
	{
		bsmoke_data.pos.x = var1->posShoulder[var2].x;
		bsmoke_data.pos.y = var1->posShoulder[var2].y;
		bsmoke_data.pos.z = var1->posShoulder[var2].z;
		CreateSmoke2(&bsmoke_data);
	}
}

// FUNCTION: SADX 0x00705560
static void waitPlayer(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct TGT_WK *var2 = (struct TGT_WK *)pTask->awp;
	struct bosswk *var3 = (struct bosswk *)pTask->awp;
	SleepTimer();
	PadReadOff();
	switch (var1->smode)
	{
	case 0:
		var2->fHitPoint = 3.0f;
		var1->pos.x = posStart.x;
		var1->pos.y = posStart.y;
		var1->pos.z = posStart.z;
		var3->req_action = 0;
		var2->flag = (var2->flag & ~0x30) | 0xc;
		var1->cwp->info->damage |= 0xc;
		nBossE101Missile = 0;
		var1->smode = 1;
		break;
	case 1:
		SetParamCameraChaosStageInit(var1, 0.0f, 30.0f, 0xf0);
		CameraSetEventCamera(0x34, 0);
		SetDisplayBossName("E101|", -1, 0xf0, 0x78);
		var1->smode = 2;
		BGM_Play(0xb);
		break;
	case 2:
		if (ccsi_flag)
		{
			WakeTimer();
			PadReadOn();
			SetChaosLifeGauge(0, 0, 3);
			var2->flag &= ~8;
			var1->cwp->info->damage = (var1->cwp->info->damage & ~4) | 8;
			StartCameraE101_Tgt(&var1->pos, &CamEye);
			if (pTask->twp->mode != 6)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 6;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
			var1->smode = -1;
		}
		break;
	}
}

// FUNCTION: SADX 0x00705690
static void FUN_00705690(long *param_1, long *param_2)
{
	long local_c = SubAngle(*param_1, 0);
	long var1;
	if (local_c < -182)
	{
		local_c = -182;
	}
	else if (local_c > 182)
	{
		local_c = 182;
	}
	var1 = (long)(local_c - *param_2 * 0.2f) + *param_2;
	*param_2 = var1;
	*param_1 += var1;
	if ((float)fabs((float)*param_2) < 91.0f && (float)fabs((float)*param_1) < 91.0f)
	{
		*param_2 = 0;
		*param_1 = 0;
	}
}

// FUNCTION: SADX 0x00705730
static void move(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct TGT_WK *var2 = (struct TGT_WK *)pTask->awp;
	struct NJS_POINT3 vec;
	float local_18;
	float local_18g;
	float local_18h;
	struct NJS_POINT3 *var3 = &var2->oldPos;
	*var3 = var1->pos;
	if (ChkE103ColliLandXZ(&var1->pos, 5.0f, &var2->fGroundY, &vec) == 1)
	{
		var1->pos.x += vec.x;
		var1->pos.y += vec.y;
		var1->pos.z += vec.z;
		var2->spd.x = -var2->spd.x;
		var2->spd.z = -var2->spd.z;
	}
	if (var2->fGroundY < 0.0f)
	{
		local_18 = 0.0f;
	}
	else
	{
		if (var2->fGroundY > 40.0f)
		{
			local_18 = 40.0f;
		}
		else
		{
			local_18 = var2->fGroundY;
		}
	}
	local_18 = local_18 + 14.0;
	var2->fGroundY = local_18;
	var2->fGroundDist = var1->pos.y - local_18;
	if (var2->flag & 4)
	{
		var2->spd.y = var2->spd.y - 0.05f;
	}
	local_18g = var1->pos.y + var2->spd.y;
	var1->pos.y = local_18g;
	if (var2->fGroundY >= local_18g)
	{
		var1->pos.y = var2->fGroundY;
		var2->spd.y = 0.0f;
		if (!(var2->flag & 0x40))
		{
			var2->flag |= 0x40;
			dsPlay_oneshot_v(0x33e, 0, 0, 0, var1->pos.x, var1->pos.y, var1->pos.z);
		}
	}
	else
	{
		var2->flag &= ~0x40;
	}
	var1->pos.x += var2->spd.x;
	var1->pos.z += var2->spd.z;
	local_18g = var2->spd.x * 0.95f;
	var2->spd.x = local_18g;
	local_18h = var2->spd.z * 0.95f;
	var2->spd.z = local_18h;
	if (local_18g < 0.05f && -0.05f < local_18g)
	{
		var2->spd.x = 0.0f;
	}
	if (local_18h < 0.05f && -0.05f < local_18h)
	{
		var2->spd.z = 0.0f;
	}
	{
		long var4;
		if (var2->flag & 2)
		{
			float var5;
			float var6;
			if (!playertwp[0])
			{
				return;
			}
			var6 = var1->pos.z - playertwp[0]->pos.z;
			var5 = var1->pos.x - playertwp[0]->pos.x;
			var4 = -var1->ang.y - (long)(atan2(var6, var5) * 65536.0 / 6.283184);
		}
		else
		{
			var4 = 0;
		}
		var4 = SubAngle(var2->angHead, var4);
		if (var4 < -455)
		{
			var4 = -455;
		}
		else if (var4 > 455)
		{
			var4 = 455;
		}
		var2->angHead += var4;
		FUN_00705690(&var1->ang.x, &var2->angSpdX);
	}
}

// FUNCTION: SADX 0x00705990
static void normal(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct TGT_WK *var2 = (struct TGT_WK *)pTask->awp;
	struct bosswk *var3 = (struct bosswk *)pTask->awp;
	switch (var1->smode)
	{
	case 0:
		StartCameraE101_Tgt(&var1->pos, &CamEye);
		var3->req_action = 0;
		var2->flag |= 2;
		var1->smode = 1;
		break;
	case 1:
		if (perG[1].on & 4)
		{
			if (var1->mode != 0)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 0;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
			return;
		}
		if (nBossE101Missile == 0 && var2->timerShot > 10)
		{
			var2->timerShot = 10;
		}
		else if (--var2->timerShot < 0)
		{
			if (nBossE101Missile < 1)
			{
				if (pTask->twp->mode != 6)
				{
					((struct TGT_WK *)pTask->awp)->mode_req = 6;
					((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
				}
			}
			else if (pTask->twp->mode != 2)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 2;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
			var2->timerShot = 0x78;
		}
		if (FUN_00705400(pTask, 3600.0f) && pTask->twp->mode != 2)
		{
			((struct TGT_WK *)pTask->awp)->mode_req = 2;
			((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
		}
		if (var1->pos.y - var2->fGroundY >= 10.0 && pTask->twp->mode != 4)
		{
			((struct TGT_WK *)pTask->awp)->mode_req = 4;
			((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
		}
		break;
	}
}

// FUNCTION: SADX 0x00705ad0
static void jump(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct bosswk *var2 = (struct bosswk *)pTask->awp;
	struct TGT_WK *var3 = (struct TGT_WK *)pTask->awp;
	int var4;
	struct TGT_WK *var5;
	switch (var1->smode)
	{
	case 0:
		var2->req_action = 1;
		var3->flag &= ~2;
		var1->smode = 1;
		break;
	case 1:
		bossmtn_flag &= 0xfd;
		if (var2->action == 1)
		{
			var3->angSpdX = 0;
			var1->ang.x = 0;
			var1->smode = 2;
		}
		break;
	case 2:
		var5 = (struct TGT_WK *)pTask->awp;
		var4 = (rand() & 1) + var5->spotTarget + 1;
		if (var4 >= 3)
		{
			var4 -= 3;
		}
		var5->spotTarget = var4;
		var3->spd.y = var3->spd.y + 2.0;
		dsPlay_oneshot_v(0x33c, 0, 0, 0, var1->pos.x, var1->pos.y, var1->pos.z);
		var1->smode = 3;
		break;
	case 3:
		if (var3->spd.y <= 0.0f)
		{
			if (var1->mode != 3)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 3;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
			var1->smode = -1;
		}
		break;
	}
}

// FOLD: the game's link folded this copy into the one of e_mountain_e104.c (0x0082ae70).
static void FUN_0082ae70(struct NJS_POINT3 *param_1, long param_2, float param_3)
{
	struct NJS_POINT3 local_5c;
	struct NJS_POINT3 local_50;
	float local_44[16];
	local_5c.x = -param_3;
	local_5c.z = 0.0f;
	local_5c.y = 0.0f;
	njUnitMatrix(&local_44);
	if (param_2)
	{
		njRotateY(&local_44, (Uint16)param_2);
	}
	njCalcPoint(&local_44, &local_5c, &local_50);
	param_1->x += local_50.x;
	param_1->z += local_50.z;
}

// FUNCTION: SADX 0x00705bc0
static void hover(struct task *pTask)
{
	struct taskwk *var3 = pTask->twp;
	struct bosswk *var2 = (struct bosswk *)pTask->awp;
	struct TGT_WK *var1 = (struct TGT_WK *)pTask->awp;
	SetE101HoverSmoke(var3, var1->fGroundY - 14.0);
	switch (var3->smode)
	{
	case 0:
		var2->req_action = 4;
		var1->flag = (var1->flag & ~2) | 9;
		var3->cwp->info->damage |= 0xc;
		var3->smode = 1;
		break;
	case 1:
		dsPlay_timer_v(0x98, (int)pTask, 1, 0, 4, var3->pos.x, var3->pos.y, var3->pos.z);
		turnBody(pTask, &PosSpot[var1->spotTarget], 0x38e);
		var1->angSpdX = 0;
		if (var3->ang.x < 0x1c71)
		{
			var3->ang.x += 0x222;
		}
		if (var1->spd.y >= 0.0f)
		{
			var1->spd.y *= 0.95f;
		}
		else
		{
			var1->spd.y = 0.0f;
		}
		FUN_0082ae70(&var1->spd, var3->ang.y, 0.15f);
		if (var1->fTargetDist2 <= 400.0)
		{
			if (pTask->twp->mode != 4)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 4;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
			var3->smode = -1;
		}
		break;
	}
	if (var3->smode == -1)
	{
		var1->flag &= ~9;
		var1->spd.x *= 0.6f;
		var1->spd.z *= 0.6f;
		var3->cwp->info->damage = (var3->cwp->info->damage & ~4) | 8;
	}
}

// FUNCTION: SADX 0x00705d30
static void fall(struct task *pTask)
{
	struct TGT_WK *var1 = (struct TGT_WK *)pTask->awp;
	struct bosswk *var2 = (struct bosswk *)pTask->awp;
	struct taskwk *var3 = pTask->twp;
	SetE101HoverSmoke(var3, var1->fGroundY - 14.0);
	switch (var3->smode)
	{
	case 0:
		var2->req_action = 2;
		var3->smode = 1;
		break;
	case 1:
		turnBody(pTask, &playertwp[0]->pos, 0x49f);
		if (var1->fGroundY == var3->pos.y)
		{
			var2->req_action = 3;
			var3->smode = 2;
		}
		break;
	case 2:
		bossmtn_flag &= 0xfd;
		if (var2->action == 3)
		{
			bossmtn_flag &= 0xfe;
			var3->smode = 3;
		}
		break;
	case 3:
		if (bossmtn_flag & 1)
		{
			if (pTask->twp->mode != 6)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 6;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
			var3->smode = -1;
		}
		break;
	}
}

// FUNCTION: SADX 0x00705e20
static void damage(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct bosswk *var2 = (struct bosswk *)pTask->awp;
	struct TGT_WK *var3 = (struct TGT_WK *)pTask->awp;
	switch (var1->smode)
	{
	case 0:
		var2->req_action = 7;
		var3->flag = (var3->flag & ~2) | 8;
		var1->cwp->info->damage |= 0xc;
		if (var3->fHitPoint <= 1.0f)
		{
			var3->flag |= 0x10;
		}
		if (var3->fHitPoint <= 1.0f)
		{
			var3->flag |= 0x20;
		}
		var1->smode = 1;
		break;
	case 1:
		bossmtn_flag &= 0xfd;
		if (var2->action == 7)
		{
			bossmtn_flag &= 0xfe;
			var1->smode = 2;
		}
		break;
	case 2:
		if (bossmtn_flag & 1)
		{
			if (FUN_00705400(pTask, 14400.0f))
			{
				if (var1->mode != 1)
				{
					((struct TGT_WK *)pTask->awp)->mode_req = 1;
					((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
				}
			}
			else if (var1->mode != 6)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 6;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
			var1->smode = -1;
		}
		break;
	}
	if (var1->smode == -1)
	{
		var3->flag &= ~8;
		var1->cwp->info->damage = (var1->cwp->info->damage & ~4) | 8;
	}
}

// FUNCTION: SADX 0x00705f10
static void attack(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct TGT_WK *var2 = (struct TGT_WK *)pTask->awp;
	struct NJS_POINT3 *var3 = &var2->spd;
	switch (var1->smode)
	{
	case 0:
		if (nBossE101Missile >= 1)
		{
			if (var1->mode != 1)
			{
				((struct TGT_WK *)pTask->awp)->mode_req = 1;
				((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
			}
			return;
		}
		var3->x = var3->y = var3->z = 0.0f;
		var2->bwk.req_action = 5;
		var1->smode = 1;
		break;
	case 1:
		bossmtn_flag &= 0xfd;
		if (var2->bwk.action == 5)
		{
			var1->smode = 2;
		}
		break;
	case 2:
		turnBody(pTask, &playertwp[0]->pos, 0x2d8);
		bossmtn_flag &= 0xfd;
		if (var2->bwk.nframe >= 35.0f)
		{
			FUN_007054e0(pTask, 1);
			bossmtn_flag &= 0xfe;
			var1->smode = 3;
		}
		break;
	case 3:
		if (bossmtn_flag & 1)
		{
			if (FUN_00705400(pTask, 14400.0f))
			{
				if (var1->mode != 2)
				{
					((struct TGT_WK *)pTask->awp)->mode_req = 2;
					((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
				}
			}
			else if (rand() < 0x3fff)
			{
				if (pTask->twp->mode != 2)
				{
					((struct TGT_WK *)pTask->awp)->mode_req = 2;
					((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
				}
			}
			else
			{
				if (pTask->twp->mode != 1)
				{
					((struct TGT_WK *)pTask->awp)->mode_req = 1;
					((struct TGT_WK *)pTask->awp)->mode_old = pTask->twp->mode;
				}
				var2->timerShot = 0x78;
			}
			var1->smode = -1;
		}
		break;
	}
	if (var1->smode == -1)
	{
		var2->timerShot = 0x78;
	}
}

// FUNCTION: SADX 0x007060a0
static void death(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct bosswk *var2 = (struct bosswk *)pTask->awp;
	struct TGT_WK *var3 = (struct TGT_WK *)pTask->awp;
	switch (var1->smode)
	{
	case 0:
		var2->req_action = 0;
		var3->flag = (var3->flag & ~2) | 0x30;
		nBossE101Missile = -1;
		SleepTimer();
		PadReadOff();
		var1->smode = 1;
		break;
	case 1:
		bossmtn_flag &= 0xfd;
		if (var2->action == 0)
		{
			bossmtn_flag &= 0xfe;
			var3->timerGeneral = 0;
			var1->smode = 2;
		}
		break;
	case 2:
		if (!(var3->flag & 0x40))
		{
			var3->timerGeneral = 0;
		}
		if (var3->timerGeneral >= 0x78)
		{
			var2->req_action = 8;
			var1->smode = 3;
		}
		break;
	case 3:
		if (var2->action == 8)
		{
			bossmtn_flag &= 0xfe;
			var1->smode = 4;
		}
		break;
	case 4:
		var3->timerGeneral = 0;
		var1->smode = 5;
	case 5:
		if (var3->timerGeneral >= 0xc8)
		{
			var1->smode = 6;
		}
		break;
	case 6:
		SetFinishAction();
		var1->smode = -1;
		break;
	}
	if (var1->smode == -1)
	{
		var3->flag &= ~0x30;
		PadReadOn();
	}
}

// FUNCTION: SADX 0x007061a0
static void execMode(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	switch (var1->mode)
	{
	case 0:
		if (var1->smode != 0)
		{
			move(pTask);
		}
		waitPlayer(pTask);
		break;
	case 1:
		move(pTask);
		normal(pTask);
		break;
	case 2:
		move(pTask);
		jump(pTask);
		break;
	case 3:
		move(pTask);
		hover(pTask);
		break;
	case 4:
		move(pTask);
		fall(pTask);
		break;
	case 5:
		move(pTask);
		damage(pTask);
		break;
	case 6:
		move(pTask);
		attack(pTask);
		break;
	case 7:
		move(pTask);
		death(pTask);
		break;
	}
}

// FUNCTION: SADX 0x00706270
void callbackTgt(struct obj *obj)
{
	if (obj == &object_e101old_kihon0_e101old_e_head[0])
	{
		if (spTgtWk->angHead != 0)
		{
			njRotateY(0, (Uint16)spTgtWk->angHead);
		}
	}
}

// FUNCTION: SADX 0x00706420
static void destTgt(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct bosswk *var2 = (struct bosswk *)pTask->awp;
	if (var1->smode != -1)
	{
		var1->smode = -1;
		execMode(pTask);
	}
	var2->mtnmode = 0xe;
	BSetMotion(var1, var2);
}

// FUNCTION: SADX 0x00706460
static void dispTgt(struct task *pTask)
{
	float local_88[2][16];
	float local_108[2][16];
	float matBody[16];
	struct NJS_POINT3 v0;
	struct taskwk *var1 = pTask->twp;
	struct TGT_WK *var2 = (struct TGT_WK *)pTask->awp;
	struct NJS_ACTION *var3;
	float var4;
	struct obj *var5;
	var3 = (var2->bwk.mtnmode != 2) ? var2->bwk.plactptr[var2->bwk.action].actptr : var2->bwk.actwkptr;
	spTgtWk = var2;
	CalcMMMatrix(&_nj_unit_matrix_, var3, var2->bwk.nframe, 0x2d, &local_108[0]);
	GetMMMatrix(0x24, &local_108[1]);
	GetMMMatrix(0x1e, &matBody);
	GetMMMatrix(0x1f, &local_88[1]);
	GetMMMatrix(0x28, &local_88[0]);
	Shadow(var1, 2.0f);
	___njSetTexture(&texlist_e101);
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	njPushMatrix(0);
	njTranslateV(0, &var1->pos);
	if (var1->ang.z)
	{
		njRotateX(0, (Uint16)var1->ang.z);
	}
	if (var1->ang.y)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	if (var1->ang.x)
	{
		njRotateZ(0, (Uint16)var1->ang.x);
	}
	if (loop_count == 0)
	{
		___dsSetPalette(6);
		njSetMotionCallback(callbackTgt);
		FUN_004a88c0(var3, var2->bwk.nframe);
		njSetMotionCallback(0);
		njPushMatrix(0);
		njMultiMatrix(0, &matBody);
		njRotateZ(0, 0x8000);
		var4 = var2->fFanOfsY + 5.0;
		FUN_0067d830(0, 5.0f, var4, 0.0f);
		___dsDrawObject(object_e101_fun_e101_fun_e101_fun);
		___dsSetPalette(0);
		if (var2->flag & 1)
		{
			___njSetTexture(&texlist_e102_effect);
			var5 = *(struct obj **)((char *)___E102_OBJECTS + 0x34);
			var5->model->mats->attr_texId = ((var2->timerGeneral >> 1) & 3) + 8;
			var5 = *(struct obj **)((char *)___E102_OBJECTS + 0x34);
			late_DrawObject(var5, 4);
		}
		njPopMatrix(1);
	}
	njPushMatrix(&_nj_unit_matrix_);
	v0.x = 0.0f;
	v0.y = 0.0f;
	v0.z = 0.0f;
	njTranslateV(0, &var1->pos);
	if (var1->ang.z)
	{
		njRotateX(0, (Uint16)var1->ang.z);
	}
	if (var1->ang.y)
	{
		njRotateY(0, (Uint16)var1->ang.y);
	}
	if (var1->ang.x)
	{
		njRotateZ(0, (Uint16)var1->ang.x);
	}
	njPushMatrix(0);
	njMultiMatrix(0, &local_108[0]);
	v0.x = 3.0f;
	njCalcPoint(0, &v0, &var2->posMuzzle[0]);
	v0.x = -1.0f;
	njCalcVector(0, &v0, &var2->vecMissile[0]);
	njPopMatrix(1);
	njPushMatrix(0);
	njMultiMatrix(0, &local_108[1]);
	v0.x = 3.0f;
	njCalcPoint(0, &v0, &var2->posMuzzle[1]);
	v0.x = -1.0f;
	njCalcVector(0, &v0, &var2->vecMissile[1]);
	njPopMatrix(1);
	v0.x = 0.0f;
	njPushMatrix(0);
	njMultiMatrix(0, &local_88[1]);
	njCalcPoint(0, &v0, &var2->posShoulder[1]);
	njPopMatrix(1);
	njPushMatrix(0);
	njMultiMatrix(0, &local_88[0]);
	njCalcPoint(0, &v0, &var2->posShoulder[0]);
	njPopMatrix(1);
	njMultiMatrix(0, &matBody);
	njCalcPoint(0, &v0, &var2->posBody);
	njPopMatrix(2);
	ResetMaterial();
	LoadControl3D();
}

// FUNCTION: SADX 0x00706830
static void execTgt(struct task *pTask)
{
	struct taskwk *var1 = pTask->twp;
	struct TGT_WK *var2 = (struct TGT_WK *)pTask->awp;
	struct TGT_WK *var3 = (struct TGT_WK *)pTask->awp;
	struct TGT_WK *var4;
	float var5;
	if (playertwp[0]->pos.y <= -10.0f)
	{
		KillHimByFallingDownP(0);
	}
	var3->timerGeneral++;
	var4 = (struct TGT_WK *)pTask->awp;
	var4->angFan += 0xd55;
	var4->fFanOfsY = njSin(var4->angFan);
	if (var3->flag & 0x10)
	{
		FUN_00705520(pTask);
	}
	if (var3->flag & 0x20)
	{
		var4 = (struct TGT_WK *)pTask->awp;
		if (var4->timerGeneral % 90 == 0)
		{
			var5 = rand() * 3.0517578125e-05;
			if (var5 < 0.5f)
			{
				breakLightning((struct task *)&var4->posBody);
			}
		}
	}
	execMode(pTask);
	chkDamage(pTask);
	if (var1->mode != var3->mode_req)
	{
		if (var1->smode != -1)
		{
			var1->smode = -1;
			execMode(pTask);
		}
		var1->mode = var3->mode_req;
		var1->smode = 0;
	}
	boss_life_f = var3->fHitPoint;
	BSetMotion(var1, &var2->bwk);
	EntryColliList(var1);
	dispTgt(pTask);
}

// FUNCTION: SADX 0x00706930
void SetE101()
{
	struct task *var1 = CreateElementalTask(2, 2, execTgt);
	struct taskwk *var2;
	struct TGT_WK *var3;
	if (var1)
	{
		var2 = var1->twp;
		CCL_Init(var1, colliInfoTgt, 2, 3);
		EnemyInitialize(var1, var2);
		var3 = (struct TGT_WK *)BInitialize(var2, sizeof(struct TGT_WK));
		var3->bwk.req_action = 0;
		var3->bwk.action = 0;
		var3->bwk.plactptr = tgt_action;
		var1->awp = (struct anywk *)var3;
		BSetMotion(var2, &var3->bwk);
		var2->ang.z = 0;
		var2->ang.x = 0;
		var3->fHitPoint = 3.0f;
		boss_life_f = 3.0f;
		var3->mode_old = 0;
		var3->spd.z = 0.0f;
		var3->mode_req = 0;
		var3->spd.y = 0.0f;
		var3->spotTarget = 1;
		var3->spd.x = 0.0f;
		var1->disp = dispTgt;
		var1->dest = destTgt;
	}
}
