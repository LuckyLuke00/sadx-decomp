#include "decls.h"
extern struct CCL_INFO air_info[1];
extern struct obj object_sky_obj_lift_b_obj_lift_b[];
extern struct obj object_sky_signal_signal[];
extern struct NJS_TEXLIST texlist_e_aircraft;
extern struct NJS_TEXLIST texlist_air_signal;
static void AirLiftDraw(struct task *tp);

// GLOBAL: SADX 0x026617ec
static struct NJS_SPRITE sprite_wing_light;

long AdjustAngle(long ang0, long ang1, long dang);
long AdjustAngle(long ang0, long ang1, long dang);
extern struct CCL_INFO lift_info[3];
void AirMove(struct taskwk *twp, struct enemywk *ewp);
void AirCollision(struct taskwk *twp, struct enemywk *ewp);
void AirDraw(struct taskwk *twp, struct enemywk *ewp);
long EntryColliList(struct taskwk *twp);
long AdjustAngle(long ang0, long ang1, long dang);
extern struct obj object_sky_obj_lift_a_obj_lift_a;

// FUNCTION: SADX 0x005c2b70
void EnemyAirLift(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	CCL_Init(tp, lift_info, 3, 4);
	local_8->btimer = 0;
	local_8->wtimer = 0;
	local_8->scl.x = 0.0f;
	local_8->scl.y = -40.0f;
	local_8->ang.x = 0;
	local_8->ang.z = 0;
	tp->dest = AirLiftDestructor;
	tp->exec = AirLiftExecutor;
	tp->disp = AirLiftDraw;
	local_8->flag = local_8->flag;
	local_8->flag = local_8->flag & ~0x100;
}

// FUNCTION: SADX 0x005c2c10
static void AirLiftDraw(struct task *tp)
{
	struct taskwk *local_8 = tp->twp;
	if (local_8->flag & 0x100)
		*(int *)((char *)object_sky_signal_signal[0].model->mats + 0x48) = 3;
	else
		*(int *)((char *)object_sky_signal_signal[0].model->mats + 0x48) = 8;
	___njSetTexture(&texlist_e_aircraft);
	njPushMatrix(0);
	FUN_0067d830(0, local_8->pos.x, local_8->pos.y, local_8->pos.z);
	UNKNOWN_ROTATE_Y_MACRO(0, local_8->ang.y);
	njPushMatrix(0);
	FUN_0067d830(0, 0.0f, 0.0f, -local_8->scl.x);
	___dsDrawObject(&object_sky_obj_lift_a_obj_lift_a);
	njPopMatrix(1);
	njPushMatrix(0);
	FUN_0067d830(0, 0.0f, 0.0f, local_8->scl.x);
	UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
	___dsDrawObject(&object_sky_obj_lift_a_obj_lift_a);
	njPopMatrix(1);
	njPushMatrix(0);
	FUN_0067d830(0, 0.0f, local_8->scl.y + local_8->timer.f, 0.0f);
	___dsDrawObject((struct obj *)&object_sky_obj_lift_b_obj_lift_b);
	FUN_0067d830(0, -26.0f, 0.0f, 0.0f);
	UNKNOWN_ROTATE_Y_MACRO(0, 0x4000);
	___njSetTexture(&texlist_air_signal);
	___dsDrawObject((struct obj *)&object_sky_signal_signal);
	njPopMatrix(1);
	njPopMatrix(1);
	*(int *)((char *)object_sky_signal_signal[0].model->mats + 0x48) = 3;
}

// FUNCTION: SADX 0x005c2e00
void AirLiftDestructor(struct task *tp)
{
	WithdrawCollisionEntry(tp, &object_sky_obj_lift_a_obj_lift_a);
	FreeTaskC(tp);
}

// FUNCTION: SADX 0x005c2e30
void AirLiftExecutor(struct task *tp)
{
	struct taskwk *local_10l;
	struct taskwk *local_ci;
	struct colliwk *local_8g;
	short local_14h;
	char *local_18;

	local_10l = tp->twp;
	local_ci = DAT_05baf368[0];
	local_8g = local_10l->cwp;
	local_14h = local_ci->flag;
	if (CheckEditMode())
	{
		FUN_005c2fb0(tp);
		return;
	}
	if (tp->ptp == 0)
	{
		if (CheckRangeOutWithR(tp, 4000000.0f))
		{
			return;
		}
	}
	switch (local_10l->mode)
	{
	case 0:
		AirLiftSleep(tp);
		break;
	case 1:
		FUN_005c5830(tp);
		break;
	case 2:
		FUN_005c5890(tp);
		break;
	case 3:
		AirLiftWait(tp);
		break;
	case 4:
		FUN_005c5a30(tp);
		break;
	case 5:
		FUN_005c5ae0(tp);
		break;
	}
	local_10l->wtimer++;
	local_18 = (char *)local_8g->info;
	*(float *)(local_18 + 0xc) = local_10l->scl.y - 5.0;
	local_18 += 0x30;
	*(float *)(local_18 + 0x10) = -local_10l->scl.x - 16.25;
	local_18 += 0x30;
	*(float *)(local_18 + 0x10) = local_10l->scl.x + 16.25;
	EntryColliList(local_10l);
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x005c2fb0
void FUN_005c2fb0(struct task *param_1)
{
	struct taskwk *local_8;
	local_8 = param_1->twp;
	AirLiftDraw(param_1);
}

// STUB: SADX 0x005c2fd0
void AirLiftSleep(struct task *tp)
{
}

// FUNCTION: SADX 0x005c3180
void EnemyAir(struct task *tp)
{
	struct taskwk *local_ci;
	struct enemywk *local_8g;
	struct task *local_10;

	local_ci = tp->twp;
	CCL_Init(tp, air_info, 4, 3);
	local_8g = EnemyInitialize(tp, local_ci);
	local_8g->flag |= 3;
	local_ci->btimer = 0;
	local_ci->wtimer = 0;
	local_8g->height = 0.0f;
	local_8g->angy_spd = 0xe0;
	local_8g->aim_angle = *(int *)((char *)local_ci + 0x18);
	local_8g->nframe = 0.0f;
	local_8g->shadow_scl = 1.6f;
	local_8g->shadow_scl_ratio = 1.0f;
	local_8g->height = 0.0f;
	local_8g->weight = 0.0f;
	local_8g->sub_angle[1] = 0;
	local_8g->sub_angle[5] = 0;
	*(int *)((char *)local_ci + 0x14) = 0;
	*(int *)((char *)local_ci + 0x1c) = 0;
	EnemyPreserveHomePosition(local_ci, local_8g);
	tp->dest = (void (__cdecl *)(struct task *))FUN_005c34a0;
	tp->exec = FUN_005c40f0;
	local_ci->flag |= 0x100;
	local_ci->flag &= ~0x600;
	local_10 = CreateChildTask(2, AirMissle, tp);
	if (local_10 != NULL)
	{
		local_10->twp->smode = 0;
		local_10->twp->value.l = (long)local_ci;
	}
	local_10 = CreateChildTask(2, AirMissle, tp);
	if (local_10 != NULL)
	{
		local_10->twp->smode = 1;
		local_10->twp->value.l = (long)local_ci;
	}
}

// FUNCTION: SADX 0x005c3320
void AirMissle(struct task *tp)
{
	struct taskwk *local_cg;
	struct enemywk *local_8g;

	local_cg = tp->twp;
	CCL_Init(tp, missle_info, 2, 3);
	local_8g = EnemyInitialize(tp, local_cg);
	local_8g->flag |= 2;
	local_cg->btimer |= 1;
	local_cg->wtimer = 0;
	local_8g->height = 0.0f;
	local_8g->angy_spd = 0xe0;
	local_8g->aim_angle = local_cg->ang.y;
	local_8g->nframe = 0.0f;
	local_8g->colli_center.x = 0.0f;
	local_8g->colli_center.y = 0.0f;
	local_8g->colli_center.z = 0.0f;
	local_8g->colli_top = 5.0f;
	local_8g->colli_radius = 5.0f;
	local_8g->colli_bottom = -5.0f;
	local_8g->cliff_height = 50.0f;
	local_8g->bound_side = 0.0f;
	local_8g->bound_floor = 0.0f;
	local_8g->bound_ceiling = 0.0f;
	local_8g->shadow_scl = 1.0f;
	local_8g->shadow_scl_ratio = 1.0f;
	local_cg->ang.x = 0;
	local_cg->ang.z = 0;
	tp->dest = (void (__cdecl *)(struct task *))FUN_005c34a0;
	tp->exec = MissleExecutor;
	local_cg->flag |= 0x100;
	local_cg->flag = local_cg->flag;
}

// FUNCTION: SADX 0x005c34a0
void FUN_005c34a0(void *param_1)
{
	int local_cg;
	int local_8g;
	local_cg = *(int *)((char *)param_1 + 0x20);
	local_8g = *(int *)((char *)param_1 + 0x24);
	FUN_005b5aa0(param_1, local_cg, local_8g);
}

// FUNCTION: SADX 0x005c34d0
void MissleExecutor(struct task *tp)
{
	struct taskwk *local_cg;
	struct motionwk *local_8g;

	local_cg = tp->twp;
	local_8g = tp->mwp;
	if (CheckEditMode())
	{
		return;
	}
	if (CheckRangeOutWithR(tp, 4000000.0f))
	{
		return;
	}
	switch (local_cg->mode)
	{
	case 0:
		FUN_005c35b0((int)tp, (int)local_8g);
		break;
	case 1:
		MissleLockOn(tp, (struct enemywk *)local_8g);
		break;
	case 2:
		MissleAttack(tp);
		break;
	case 3:
		FUN_005c3f90(local_cg, (struct enemywk *)local_8g);
		break;
	case 4:
		FreeTask(tp);
		break;
	}
	local_cg->wtimer++;
}

// FUNCTION: SADX 0x005c35b0
void FUN_005c35b0(int param_1, int param_2)
{
	int local_cg;
	int local_8g;

	local_cg = *(int *)((char *)param_1 + 0x20);
	local_8g = *(int *)((char *)*(int *)((char *)param_1 + 8) + 0x20);
	if (*(char *)local_8g == 7)
	{
		*(char *)(param_2 + 0x49) = *(char *)local_cg;
		*(char *)local_cg = 1;
		*(short *)((char *)local_cg + 6) = 0;
	}
}

// STUB: SADX 0x005c3b30
long MissleCollision(struct taskwk *twp, struct enemywk *ewp)
{
	return (long)0;
}

// STUB: SADX 0x005c3c30
void MissleDraw(struct taskwk *twp, struct enemywk *ewp)
{
}

// STUB: SADX 0x005c3ee0
void FUN_005c3ee0(int param_1, int param_2)
{
}

// FUNCTION: SADX 0x005c3f90
void FUN_005c3f90(struct taskwk *param_1, struct enemywk *param_2)
{
	MissleBombDraw(param_1, param_2);
	EntryColliList(param_1);
}

// STUB: SADX 0x005c3fc0
void MissleBombDraw(struct taskwk *twp, struct enemywk *ewp)
{
}

// STUB: SADX 0x005c40f0
void FUN_005c40f0(struct task *param_1)
{
}

// FUNCTION: SADX 0x005c42c0
void FUN_005c42c0(struct taskwk *param_1)
{
	if (DAT_05b9d838)
	{
		return;
	}
	___njSetTexture(&texlist_e_aircraft);
	njPushMatrix(0);
	njTranslateV(0, &param_1->pos);
	UNKNOWN_ROTATE_Y_MACRO(0, param_1->ang.y);
	UNKNOWN_ROTATE_Y_MACRO(0, 0x8000);
	___dsDrawObject(&object_saru_air[0]);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005c4350
void FUN_005c4350(struct task *param_1, int param_2, int param_3)
{
	FUN_005b5aa0(param_1, param_2, param_3);
	FreeTask(param_1);
}

// STUB: SADX 0x005c4380
void AirExecutor(struct task *tp)
{
}

// FUNCTION: SADX 0x005c4420
void FUN_005c4420(struct taskwk *param_1, struct enemywk *param_2)
{
	int local_8;

	local_8 = (int)param_1->cwp;
	AirCollision(param_1, param_2);
	AirDraw(param_1, param_2);
	if ((param_1->flag & 0x200) != 0)
	{
		param_2->old_mode = param_1->mode;
		param_1->mode = 1;
		param_1->wtimer = 0;
		param_1->flag = (short)(param_1->flag & 0xfffffdff);
	}
	if ((param_1->flag & 0x100) != 0)
	{
		EntryColliList(param_1);
	}
}

// STUB: SADX 0x005c44b0
void AirCollision(struct taskwk *twp, struct enemywk *ewp)
{
}

// FUNCTION: SADX 0x005c4ab0
void AirWingLightDraw(struct taskwk *twp)
{
	float local_8;
	if (DAT_05b9d838 != 0)
	{
		return;
	}
	local_8 = (float)njSin((Angle)(twp->counter.b[3] << 9)) * 0.5f + 0.5f;
	___njColorBlendingMode(0, 7);
	___njColorBlendingMode(1, 0xa);
	SetMaterial(local_8, 1.0f, 0.3f, 0.3f);
	njPushMatrix(0);
	FUN_0067d830(0, 21.05194f, -23.085514f, 34.323315f);
	___njFogDisable();
	___njDrawSprite3D(&sprite_wing_light, 0, 0x32);
	___njFogEnable();
	njPopMatrix(1);
	SetMaterial(local_8, 0.3f, 1.0f, 0.3f);
	njPushMatrix(0);
	FUN_0067d830(0, 21.05194f, -23.085514f, -34.323315f);
	___njFogDisable();
	___njDrawSprite3D(&sprite_wing_light, 0, 0x32);
	___njFogEnable();
	njPopMatrix(1);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// STUB: SADX 0x005c4c10
void FUN_005c4c10(struct taskwk *param_1, struct enemywk *param_2)
{
}

// STUB: SADX 0x005c4d60
void AirMove(struct taskwk *twp, struct enemywk *ewp)
{
}

// FUNCTION: SADX 0x005c4e30
void AirRun(struct taskwk *twp, struct enemywk *ewp)
{
	ewp->sub_angle[1] = AdjustAngle(ewp->sub_angle[1], 0, 0x10);
	switch (twp->smode)
	{
	case 0:
		if (twp->wtimer > 0x1e)
		{
			ewp->old_mode = twp->mode;
			twp->mode = 4;
			twp->wtimer = 0;
		}
		break;
	case 1:
		if (twp->wtimer > 0x1e)
		{
			ewp->old_mode = twp->mode;
			twp->mode = 5;
			twp->wtimer = 0;
		}
		break;
	case 2:
		if (twp->wtimer > 0xa)
		{
			ewp->old_mode = twp->mode;
			twp->mode = 6;
			twp->wtimer = 0;
		}
		break;
	}
	if (ewp->acc.x < 8.0f)
	{
		ewp->acc.x += 0.5f;
	}
	if (ewp->force.z > 0.0f)
	{
		ewp->weight = njSin(ewp->sub_angle[0]) * ewp->force.z;
		ewp->sub_angle[0] += 0x6500;
		ewp->force.z -= 0.003f;
	}
	else
	{
		ewp->weight = 0.0f;
	}
	AirMove(twp, ewp);
	AirCollision(twp, ewp);
	AirDraw(twp, ewp);
	AirSmokeGround(twp, ewp);
	if (twp->flag & 0x100)
	{
		EntryColliList(twp);
	}
}

// STUB: SADX 0x005c4fd0
void AirSmokeGround(struct taskwk *twp, struct enemywk *ewp)
{
}

// FUNCTION: SADX 0x005c5160
void AirTakeOff(struct taskwk *twp, struct enemywk *ewp)
{
	ewp->sub_angle[1] = AdjustAngle(ewp->sub_angle[1], 0x1800, 0xb0);
	ewp->acc.x = njCos(twp->ang.y) * 0.1f;
	ewp->acc.z = njSin(-twp->ang.y) * 0.1f;
	AirMove(twp, ewp);
	AirCollision(twp, ewp);
	AirDraw(twp, ewp);
	switch (twp->smode)
	{
	case 0:
		ewp->old_mode = twp->mode;
		twp->mode = 4;
		twp->wtimer = 0;
		break;
	case 1:
		ewp->old_mode = twp->mode;
		twp->mode = 5;
		twp->wtimer = 0;
		break;
	case 2:
		ewp->old_mode = twp->mode;
		twp->mode = 6;
		twp->wtimer = 0;
		break;
	}
	if ((twp->flag & 0x100) != 0)
	{
		EntryColliList(twp);
	}
}

// FUNCTION: SADX 0x005c5280
void FUN_005c5280(struct taskwk *param_1, struct enemywk *param_2)
{
	if (param_1->wtimer > 0x96)
	{
		param_2->sub_angle[3] = AdjustAngle(param_2->sub_angle[3], 0xffffd800, 0x20);
		param_2->sub_angle[1] = AdjustAngle(param_2->sub_angle[1], 0, 0x20);
		param_1->ang.y += 0xe3;
	}
	else if (param_1->wtimer > 0x32)
	{
		param_2->sub_angle[3] = AdjustAngle(param_2->sub_angle[3], 0xffffd800, 0x20);
		param_2->sub_angle[1] = AdjustAngle(param_2->sub_angle[1], 0x800, 0x10);
		param_1->ang.y += 0x88;
	}
	else
	{
		param_2->sub_angle[1] = AdjustAngle(param_2->sub_angle[1], 0x800, 0x20);
	}
	if (param_2->acc.x < 6.0f)
	{
		param_2->acc.x += 0.5f;
	}
	AirMove(param_1, param_2);
	AirDraw(param_1, param_2);
	if (param_1->wtimer > 0xfa)
	{
		param_2->old_mode = param_1->mode;
		param_1->mode = 7;
		param_1->wtimer = 0;
	}
}

// FUNCTION: SADX 0x005c53e0
void FUN_005c53e0(struct taskwk *param_1, struct enemywk *param_2)
{
	if (param_1->wtimer > 0x96)
	{
		param_2->sub_angle[3] = AdjustAngle(param_2->sub_angle[3], 0x2800, 0x20);
		param_2->sub_angle[1] = AdjustAngle(param_2->sub_angle[1], 0, 0x10);
		param_1->ang.y -= 0xe3;
	}
	else if (param_1->wtimer > 0x32)
	{
		param_2->sub_angle[3] = AdjustAngle(param_2->sub_angle[3], 0x2800, 0x10);
		param_2->sub_angle[1] = AdjustAngle(param_2->sub_angle[1], 0x800, 0x10);
		param_1->ang.y -= 0x88;
	}
	else
	{
		param_2->sub_angle[1] = AdjustAngle(param_2->sub_angle[1], 0x800, 0x20);
	}
	if (param_2->acc.x < 6.0f)
	{
		param_2->acc.x += 0.5f;
	}
	AirMove(param_1, param_2);
	AirDraw(param_1, param_2);
	if (param_1->wtimer > 0xfa)
	{
		param_2->old_mode = param_1->mode;
		param_1->mode = 7;
		param_1->wtimer = 0;
	}
}

// FUNCTION: SADX 0x005c5540
void FUN_005c5540(struct task *param_1)
{
	struct taskwk *local_cg;
	struct enemywk *local_8g;

	local_cg = param_1->twp;
	local_8g = (struct enemywk *)param_1->mwp;
	local_8g->sub_angle[1] = AdjustAngle(local_8g->sub_angle[1], 0x800, 0x20);
	if (local_8g->acc.x < 8.0)
	{
		local_8g->acc.x += 0.5;
	}
	AirMove(local_cg, local_8g);
	AirDraw(local_cg, local_8g);
}

// FUNCTION: SADX 0x005c55d0
void FUN_005c55d0(struct taskwk *param_1, struct enemywk *param_2)
{
	param_2->aim = DAT_05baf368[0]->pos;
	int local_8;
	local_8 = FUN_005e3d10(param_1, param_2);
	param_2->sub_angle[1] = AdjustAngle(param_2->sub_angle[1], 0xfe00, 0x10);
	if (param_2->acc.x < 6.0f)
	{
		param_2->acc.x += 0.5f;
	}
	if (local_8 < 0x1555)
	{
		param_2->old_mode = param_1->mode;
		param_1->mode = 8;
		param_1->wtimer = 0;
		param_1->flag |= 0x400;
	}
	else if (param_1->pos.y < param_2->home.y + 150.0f)
	{
		param_2->old_mode = param_1->mode;
		param_1->mode = 8;
		param_1->wtimer = 0;
	}
	AirMove(param_1, param_2);
	AirCollision(param_1, param_2);
	AirDraw(param_1, param_2);
	if (param_1->flag & 0x100)
	{
		EntryColliList(param_1);
	}
}

// FUNCTION: SADX 0x005c5710
void AirFlyAway(struct taskwk *twp, struct enemywk *ewp)
{
	if (DiffAngle(twp->ang.y, 0) == 0)
	{
		ewp->sub_angle[5] += 0x10;
		if (ewp->sub_angle[5] > 0x180)
		{
			ewp->sub_angle[5] = 0x180;
		}
		ewp->sub_angle[3] += ewp->sub_angle[5];
	}
	else
	{
		twp->ang.y = AdjustAngle(twp->ang.y, 0, 0x60);
	}
	if (twp->pos.y < 235.0f)
	{
		ewp->sub_angle[1] = AdjustAngle(ewp->sub_angle[1], 0x800, 0x20);
	}
	else
	{
		ewp->sub_angle[1] = AdjustAngle(ewp->sub_angle[1], 0, 0x20);
	}
	if (ewp->acc.x < 8.0)
	{
		ewp->acc.x += 0.5f;
	}
	AirMove(twp, ewp);
	AirDraw(twp, ewp);
}

// FUNCTION: SADX 0x005c5830
void FUN_005c5830(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	local_8->scl.x = local_8->scl.x + 0.44999998807907104;
	if (local_8->scl.x > 45.0)
	{
		local_8->scl.x = 45.0;
		local_8->mode = 2;
		local_8->wtimer = 0;
	}
	AirLiftDraw(param_1);
}

// FUNCTION: SADX 0x005c5890
void FUN_005c5890(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	local_8->scl.y += 0.4f;
	if ((local_8->flag & 0x100) && param_1->ctp && (*(char *)param_1->ctp->twp != 0xc))
	{
		param_1->ctp->twp->pos.y += 0.4f;
	}
	if (local_8->scl.y > 0.0f)
	{
		local_8->scl.y = 0.0f;
		local_8->mode = 3;
		local_8->wtimer = 0;
	}
	AirLiftDraw(param_1);
}

// FUNCTION: SADX 0x005c5930
void AirLiftWait(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (local_8->wtimer > 0x3c)
	{
		local_8->mode = 4;
		local_8->wtimer = 0;
	}
	if (local_8->wtimer < 0x10)
	{
		local_8->timer.f = njSin(local_8->value.l) * 0.4f;
		local_8->value.l += 0x7500;
	}
	else
	{
		local_8->timer.f = 0.0f;
	}
	if (tp->ctp != NULL)
	{
		tp->ctp->twp->pos.y = local_8->pos.y + 19.0f + local_8->timer.f;
	}
	if (local_8->wtimer > 5 && (local_8->flag & 0x100) != 0)
	{
		if (tp->ctp != NULL)
		{
			tp->ctp->twp->flag |= 0x200;
		}
		local_8->flag = (short)((int)local_8->flag & 0xfffffeff);
	}
	AirLiftDraw(tp);
}

// FUNCTION: SADX 0x005c5a30
void FUN_005c5a30(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	local_8->scl.y -= 0.4f;
	if ((local_8->flag & 0x100) && param_1->ctp && (*(char *)param_1->ctp->twp == 0xc))
	{
		param_1->ctp->twp->pos.y -= 0.4f;
	}
	if (local_8->scl.y < -40.0f)
	{
		local_8->scl.y = -40.0f;
		local_8->mode = 5;
		local_8->wtimer = 0;
	}
	AirLiftDraw(param_1);
}

// FUNCTION: SADX 0x005c5ae0
void FUN_005c5ae0(struct task *param_1)
{
	struct taskwk *local_8 = param_1->twp;
	local_8->scl.x = local_8->scl.x - 0.44999998807907104;
	if (local_8->scl.x < 0.0)
	{
		local_8->scl.x = 0.0;
		local_8->mode = 0;
		local_8->wtimer = 0;
	}
	AirLiftDraw(param_1);
}
