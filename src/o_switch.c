#include "decls.h"

// GLOBAL: SADX 0x05cd290c
static unsigned char SwitchFlg[48];

// GLOBAL: SADX 0x02606c5c
static struct CCL_INFO ColliInfo[1];

// GLOBAL: SADX 0x02606c48
static char *KindMes[5];

static void InitData(struct task *tp);
static void ExecATask(struct task *tp);
static void DispATask(struct task *tp);
extern long ulGlobalMode;
extern unsigned char *gpu8MiStatus;
void FUN_0058ac40(struct task *param_1);
void FUN_0058b190(struct task *param_1);
void FUN_0058b210(struct task *param_1);
void FUN_0058b270(struct task *param_1);
void FUN_0058b4e0(struct task *param_1);
void FUN_0058b190(struct task *param_1);
void FUN_0058b210(struct task *param_1);
void FUN_0058b270(struct task *param_1);
void FUN_0058b4e0(struct task *param_1);
void FUN_0058b560(char *param_1);
void ExecRidingTime(struct task *tp);
long EntryColliList(struct taskwk *twp);
long CheckCollisionP(struct NJS_POINT3 *vp, float d);
void FUN_0058b190(struct task *param_1);
void FUN_0058b210(struct task *param_1);
void FUN_0058b270(struct task *param_1);
void FUN_0058b4e0(struct task *param_1);
void SetSwitchOnOff(unsigned int ID, int OnOff);
extern struct NJS_MODEL DAT_05a82608;
extern struct NJS_MODEL DAT_05a8279c;
extern struct NJS_MODEL DAT_05a82b84;
extern struct NJS_POINT3 DAT_05cd293c;
void FUN_0058b160(struct task *);

// FUNCTION: SADX 0x0058aab0
void ObjectSwitch(struct task *tp)
{
	struct taskwk *local_8;
	local_8 = tp->twp;
	if (ulGlobalMode == 0xa)
	{
		if (IsMissionStatus(tp->ocp) != 0)
		{
			if (*(unsigned char *)((char *)*(int *)((char *)tp->ocp + 0x10) + 1) != (*(unsigned char *)(gpu8MiStatus + *(unsigned char *)(*(int *)((char *)tp->ocp + 0x10))) & 1))
			{
				DestroyTask(tp);
				return;
			}
		}
	}
	if (FUN_004c39c0(tp) != 0)
	{
		switch (local_8->mode)
		{
		case 0:
			FUN_0058ac40(tp);
			break;
		case 1:
			FUN_0058b160(tp);
			InitData(tp);
			DispATask(tp);
			break;
		}
		DebPrintf(0x110010, "<- ANGLE X");
		DebPrintf(0x110011, "<- ANGLE Y");
		DebPrintf(0x110012, "<- ANGLE Z");
		DebPrintf(0x110013, "<- KIND:%s", KindMes[local_8->timer.w[0]]);
		DebPrintf(0x110014, "<- ID");
		if (local_8->timer.w[0] == 2)
		{
			DebPrintf(0x110015, "<- TIMER");
		}
	}
	else
	{
		switch (local_8->mode)
		{
		case 0:
			FUN_0058ac40(tp);
			break;
		case 1:
			DispATask(tp);
			ExecATask(tp);
			break;
		}
	}
}

// FUNCTION: SADX 0x0058ac40
void FUN_0058ac40(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	param_1->dest = FUN_0058b140;
	param_1->disp = DispATask;
	EnemyInitialize(param_1, local_8);
	CCL_Init(param_1, ColliInfo, 1, 2);
	local_8->cwp->flag &= ~0x40;
	SET_COLLI_RANGE(local_8->cwp, 50.0f);
	InitData(param_1);
	local_8->mode = 1;
}

// FUNCTION: SADX 0x0058acd0
static void InitData(struct task *tp)
{
	struct forcewk *local_1c;
	struct obj *local_18;
	struct OBJ_CONDITION *local_14;
	unsigned long local_10;
	unsigned short local_ci;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	local_10 = (unsigned long)local_8g->scl.x;
	if (local_10 > 4)
	{
		local_10 = 4;
	}
	local_8g->timer.w[0] = (short)local_10;
	local_ci = (unsigned short)local_8g->scl.y;
	if (ulGlobalMode == 0xa && IsMissionStatus(tp->ocp) != 0)
	{
		local_14 = tp->ocp;
		local_ci = *(unsigned char *)((char *)*(int *)((char *)local_14 + 0x10) + 4) + 0x20;
		local_8g->timer.w[0] = 3;
	}
	if (local_ci >= 0x30)
	{
		local_ci = 0x2f;
	}
	local_8g->timer.w[1] = local_ci;
	local_8g->btimer = 0;
	local_8g->wtimer = 0;
	local_8g->counter.b[0] = 0;
	local_8g->smode = 0;
	local_8g->counter.b[1] = 0;
	local_1c = tp->fwp;
	local_1c->pos_spd.x = 0.0f;
	local_1c->pos_spd.y = 0.0f;
	local_1c->pos_spd.z = 0.0f;
	local_1c->ang_spd.x = 0;
	local_1c->ang_spd.y = 0;
	local_1c->ang_spd.z = 0;
	local_18 = GetMobileLandObject();
	local_8g->value.l = (long)local_18;
	local_18->pos[0] = local_8g->pos.x;
	local_18->pos[1] = local_8g->pos.y - 2.0f;
	local_18->pos[2] = local_8g->pos.z;
	local_18->ang[0] = local_8g->ang.x;
	local_18->ang[1] = local_8g->ang.y;
	local_18->ang[2] = local_8g->ang.z;
	local_18->scl[0] = 1.0f;
	local_18->scl[1] = 1.0f;
	local_18->scl[2] = 1.0f;
	local_18->model = &DAT_05a82608;
	RegisterCollisionEntry(0x60004000, tp, local_18);
}

// FUNCTION: SADX 0x0058aeb0
static void ExecATask(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (FUN_004c39c0(tp) == 0)
	{
		switch (local_8->timer.w[0])
		{
		case 0:
			FUN_0058b190(tp);
			break;
		case 1:
			FUN_0058b210(tp);
			break;
		case 2:
			FUN_0058b270(tp);
			break;
		case 3:
			FUN_0058b4e0(tp);
			break;
		default:
			FUN_0058b190(tp);
			break;
		}
		ExecRidingTime(tp);
		FUN_0058b560((char *)local_8);
	}
	if (CheckCollisionP(&local_8->pos, 70.0f))
	{
		local_8->flag |= 0x100;
	}
	else
	{
		local_8->flag &= ~0x100;
	}
	EntryColliList(local_8);
}

// FUNCTION: SADX 0x0058afb0
static void DispATask(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckCollisionP(&local_8->pos, 410.0f) == 0)
	{
		return;
	}
	if (loop_count != 0)
	{
		return;
	}
	if (dsCheckViewV(&local_8->pos, 12.0f) == 0)
	{
		return;
	}
	SetRegularTexture();
	___dsSetPalette(2);
	njPushMatrix(0);
	njTranslateV(0, &local_8->pos);
	if (local_8->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_8->ang.x);
	}
	if (local_8->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_8->ang.y);
	}
	if (local_8->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)local_8->ang.z);
	}
	njDrawModel(&DAT_05a82b84);
	___dsSetPalette(0);
	SaveControl3D();
	njControl3D(0x12c);
	ResetMaterial();
	if (FUN_0058b630(tp) != 0)
	{
		FUN_0067d830(0, 0.0f, -1.2f, 0.0f);
		njDrawModel(&DAT_05a8279c);
	}
	else
	{
		FUN_0067d830(0, 0.0f, -0.3f, 0.0f);
		njDrawModel(model_switch_body_button2);
	}
	LoadControl3D();
	njPopMatrix(1);
}

// FUNCTION: SADX 0x0058b140
void FUN_0058b140(struct task *param_1)
{
	FUN_0058b160(param_1);
}

// FUNCTION: SADX 0x0058b160
void FUN_0058b160(struct task *param_1)
{
	struct obj *local_8;
	local_8 = (struct obj *)param_1->twp->value.l;
	WithdrawCollisionEntry(param_1, local_8);
	ReleaseMobileLandObject(local_8);
}

// FUNCTION: SADX 0x0058b190
void FUN_0058b190(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (FUN_0058b650((int)param_1) != 0)
	{
		if (local_8->counter.b[0] == 0)
		{
			FUN_0058b5a0((int)param_1, 1 - FUN_0058b630(param_1));
		}
		local_8->counter.b[0] = 1;
	}
	else
	{
		local_8->counter.b[0] = 0;
	}
	FUN_0058b530((int)local_8, FUN_0058b630(param_1));
}

// FUNCTION: SADX 0x0058b210
void FUN_0058b210(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (FUN_0058b650((int)param_1) != 0)
	{
		FUN_0058b5a0((int)param_1, 1);
		FUN_0058b530((int)local_8, 1);
	}
	else
	{
		FUN_0058b5a0((int)param_1, 0);
		FUN_0058b530((int)local_8, 0);
	}
}

// FUNCTION: SADX 0x0058b270
void FUN_0058b270(struct task *param_1)
{
	int local_8;

	local_8 = (long)param_1->twp;
	if (FUN_0058b8d0(*(short *)((char *)local_8 + 0xe)) != 0)
	{
		SwitchFlg[*(short *)((char *)local_8 + 0xe)] &= ~2;
		if (FUN_0058b630(param_1) == 1)
		{
			FUN_0058b530(local_8, 1);
			FUN_0058b400(local_8);
			FUN_0058b470(local_8);
		}
		else
		{
			FUN_0058b530(local_8, 0);
			*(short *)((char *)local_8 + 0xa) = 0;
		}
	}
	if (FUN_0058b650((int)param_1) != 0)
	{
		FUN_0058b5a0((int)param_1, 1);
		FUN_0058b530(local_8, 1);
		FUN_0058b400(local_8);
		FUN_0058b470(local_8);
		return;
	}
	if (FUN_0058b630(param_1) == 1)
	{
		if (*(unsigned short *)((char *)local_8 + 0xa) != 0)
		{
			(*(short *)((char *)local_8 + 0xa))--;
		}
		else
		{
			FUN_0058b530(local_8, 1 - *(signed char *)((char *)local_8 + 1));
			FUN_0058b470(local_8);
		}
		if (*(unsigned short *)((char *)local_8 + 6) > 0)
		{
			(*(short *)((char *)local_8 + 6))--;
			if (*(unsigned short *)((char *)local_8 + 6) == 0)
			{
				FUN_0058b5a0((int)param_1, 0);
				FUN_0058b530(local_8, 0);
			}
		}
		return;
	}
	FUN_0058b530(local_8, 0);
}

// FUNCTION: SADX 0x0058b400
void FUN_0058b400(int param_1)
{
	if (*(float *)((char *)param_1 + 0x34) > 5.0f && *(float *)((char *)param_1 + 0x34) < 30000.0f)
	{
		*(short *)((char *)param_1 + 6) = (unsigned short)*(float *)((char *)param_1 + 0x34);
		return;
	}
	*(short *)((char *)param_1 + 6) = 5;
}

// FUNCTION: SADX 0x0058b470
void FUN_0058b470(int param_1)
{
	int local_8;

	local_8 = *(unsigned short *)(param_1 + 6) - 0x28;
	if (local_8 > 0)
	{
		if (*(char *)(param_1 + 1) != 0)
			*(short *)(param_1 + 0xa) = (short)((int)(local_8 * 0.05999999865889549) + 1);
		else
			*(short *)(param_1 + 0xa) = (short)((int)(local_8 * 0.03999999910593033) + 1);
	}
	else
		*(short *)(param_1 + 0xa) = 1;
}

// FUNCTION: SADX 0x0058b4e0
void FUN_0058b4e0(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (FUN_0058b650((int)param_1) != 0)
	{
		FUN_0058b5a0((int)param_1, 1);
	}
	FUN_0058b530((int)local_8, FUN_0058b630(param_1));
}

// FUNCTION: SADX 0x0058b530
void FUN_0058b530(int param_1, int param_2)
{
	if (param_2 != 0)
	{
		*(char *)(param_1 + 1) = 1;
		*(char *)(param_1 + 9) = 0xff;
	}
	else
	{
		*(char *)(param_1 + 1) = 0;
	}
}

// FUNCTION: SADX 0x0058b560
void FUN_0058b560(char *param_1)
{
	if (*(char *)(param_1 + 1) == 0)
	{
		if (*(unsigned char *)(param_1 + 9) >= 0x32)
			*(unsigned char *)(param_1 + 9) = *(unsigned char *)(param_1 + 9) - 0x1e;
		else
			*(unsigned char *)(param_1 + 9) = 0x14;
	}
}

// FUNCTION: SADX 0x0058b5a0
void FUN_0058b5a0(int param_1, int param_2)
{
	if (param_2 != 0)
	{
		if (GetSwitchOnOff(*(short *)((char *)*(int *)((char *)param_1 + 0x20) + 0xe)) == 0)
			dsPlay_oneshot(0xd, 0, 0, 0);
		SetSwitchOnOff(*(short *)((char *)*(int *)((char *)param_1 + 0x20) + 0xe), 1);
	}
	else
	{
		if (GetSwitchOnOff(*(short *)((char *)*(int *)((char *)param_1 + 0x20) + 0xe)) != 0)
			dsPlay_oneshot(0xd, 0, 0, 0);
		SetSwitchOnOff(*(short *)((char *)*(int *)((char *)param_1 + 0x20) + 0xe), 0);
	}
}

// FUNCTION: SADX 0x0058b630
int FUN_0058b630(struct task *param_1)
{
	return GetSwitchOnOff(param_1->twp->timer.w[1]);
}

// FUNCTION: SADX 0x0058b650
int FUN_0058b650(int param_1)
{
	if (*(unsigned char *)(*(int *)(param_1 + 0x20) + 3) != 0)
		return 1;
	else
		return 0;
}

// FUNCTION: SADX 0x0058b670
void ExecRidingTime(struct task *tp)
{
	struct taskwk *local_2cg;
	struct NJS_POINT3 local_28;
	struct NJS_POINT3 local_1c;
	struct taskwk *local_ci;
	int local_8g;

	local_ci = tp->twp;
	local_8g = 0;
	if (CheckPlayerRideOnMobileLandObjectP(0, tp) != 0)
	{
		local_2cg = playertwp[GetTheNearestPlayerNumber(&local_ci->pos)];
		if (local_2cg != 0)
		{
			local_28 = local_2cg->pos;
		}
		else
		{
			local_28 = DAT_05cd293c;
		}
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		njTranslateV(0, &local_ci->pos);
		if (local_ci->ang.x != 0)
		{
			njRotateX(0, (unsigned short)local_ci->ang.x);
		}
		if (local_ci->ang.y != 0)
		{
			njRotateY(0, (unsigned short)local_ci->ang.y);
		}
		if (local_ci->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)local_ci->ang.z);
		}
		njInvertMatrix(0);
		njCalcPoint(0, &local_28, &local_1c);
		njPopMatrix(1);
		if (local_1c.x * local_1c.x + local_1c.z * local_1c.z < 49.0f)
		{
			local_8g = 1;
		}
	}
	if ((local_ci->flag & 4) != 0)
	{
		if (CCL_IsHitBulletEx(local_ci) != 0)
		{
			E102KillCursor(tp);
			local_8g = 1;
		}
		else if (local_ci->cwp != 0 && local_ci->cwp->hit_cwp != 0 && FUN_004f1c80(local_ci->cwp->hit_cwp->mytask) == 5)
		{
			local_8g = 1;
		}
	}
	if (local_8g != 0)
	{
		local_ci->btimer = 0x12;
		return;
	}
	if (local_ci->btimer != 0)
	{
		local_ci->btimer--;
	}
}

// FUNCTION: SADX 0x0058b860
void SetSwitchOnOff(unsigned int ID, int OnOff)
{
	if (OnOff != 0)
	{
		SwitchFlg[ID] |= 1;
	}
	else
	{
		SwitchFlg[ID] &= 0xfffffffe;
	}
	SwitchFlg[ID] |= 2;
}

// FUNCTION: SADX 0x0058b8b0
int GetSwitchOnOff(unsigned int ID)
{
	if ((SwitchFlg[ID] & 1) != 0)
		return 1;
	else
		return 0;
}

// FUNCTION: SADX 0x0058b8d0
int FUN_0058b8d0(int param_1)
{
	if ((SwitchFlg[param_1] & 2) != 0)
		return 1;
	else
		return 0;
}

// FUNCTION: SADX 0x0058b8f0
void ClearAllSwitches()
{
	int local_8;
	for (local_8 = 0; local_8 < 0x30; local_8 = local_8 + 1)
	{
		SwitchFlg[local_8] = 0;
	}
}
