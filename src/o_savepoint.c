#include "decls.h"
#include <math.h>
extern struct obj DAT_05a8de6c;
extern struct obj DAT_05a8e64c;
extern struct CUSTOM_OBJ ball_model[];
extern void *DAT_05a8f6b4;
extern struct OBJECT_SAVEPOINT_DATA *savepoint_data;
void InitContinueData();

// GLOBAL: SADX 0x05eda24c
struct PLAYER_CONTINUE_DATA continue_data;

// FUNCTION: SADX 0x005a5490
void InitContinueData()
{
	unsigned char *local_8g;
	int local_cg;
	local_8g = (unsigned char *)&continue_data;
	for (local_cg = sizeof(continue_data); local_cg != 0; local_cg--)
	{
		*local_8g++ = 0;
	}
}

// FUNCTION: SADX 0x005a54d0
long CheckContinueData()
{
	if ((ssStageNumber << 8 | ssActNumber) != continue_data.stage_number)
	{
		InitContinueData();
	}
	return continue_data.continue_flag;
}

// FUNCTION: SADX 0x005a5500
void RestoreContinueData(struct NJS_POINT3 *pos, struct Angle3 *ang)
{
	*pos = continue_data.pos;
	*ang = continue_data.ang;
	SetTimeFrame(continue_data.minutes, continue_data.second, continue_data.frame);
	AddNumRing(-GetNumRing());
	GetInvincibleBodyForAMomentP(0);
	if (ssStageNumber == 3 && ssActNumber == 2 && usPlayer == 5)
	{
		pos->x = 751.0f;
		pos->z = -568.0f;
		ang->z = 0;
		ang->x = 0;
		ang->y = 0x88b8;
	}
}

// FUNCTION: SADX 0x005a55e0
void updateContinueData(struct NJS_POINT3 *pos, struct Angle3 *ang)
{
	GetTimeFrame(&continue_data.minutes, &continue_data.second, &continue_data.frame);
	continue_data.pos = *pos;
	continue_data.ang = *ang;
	continue_data.continue_flag = 1;
	continue_data.stage_number = ssStageNumber << 8 | ssActNumber;
}

// FUNCTION: SADX 0x005a5660
void ObjectSavePoint(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (CheckRangeOut(tp) != 0)
	{
		return;
	}
	savepoint_data = (struct OBJECT_SAVEPOINT_DATA *)tp->awp->work.ul[0];
	if (UNKNOWN_CONDITION)
	{
		if (local_8->mode == 0)
		{
			local_8->mode++;
			tp->awp->work.ul[0] = (unsigned long)FUN_005a5a20();
			tp->dest = savepointExit;
			tp->disp = savepointDisplay;
		}
		savepoint_data = (struct OBJECT_SAVEPOINT_DATA *)tp->awp->work.ul[0];
		savepointDisplay(tp);
		return;
	}
	switch (local_8->mode)
	{
	case 0:
		local_8->mode = 1;
		tp->awp->work.ul[0] = (unsigned long)FUN_005a5a20();
		savepoint_data = (struct OBJECT_SAVEPOINT_DATA *)tp->awp->work.ul[0];
		tp->dest = savepointExit;
		tp->disp = savepointDisplay;
		savepoint_data->tp[0] = CreateChildTask(2, (void (*)(struct task *))FUN_005b5aa0, tp);
		savepoint_data->tp[1] = CreateChildTask(2, (void (*)(struct task *))FUN_005b5aa0, tp);
		CCL_Init(tp, cci_savepoint, 1, 4);
		initCollidata(local_8);
		savepoint_data->ang.x = 0x4000;
		savepoint_data->ang.y = -0x4000;
		if (tp->ocp != 0)
		{
			SetNoRevive(tp);
		}
		if (CheckBroken(tp) != 0)
		{
			savepoint_data->ang.x = 0;
			local_8->mode = 3;
		}
		return;
	case 1:
		savepointDisplay(tp);
		savepointCollision(tp, local_8);
		return;
	case 2:
		savepointDisplay(tp);
		savepointCollision(tp, local_8);
		savepointSwingBall(tp, local_8);
		FUN_005b5aa0(tp, local_8);
		savepointPrintLaptime(tp, local_8);
		return;
	case 3:
		savepointDisplay(tp);
		savepointCollision(tp, local_8);
		savepointPrintLaptime(tp, local_8);
		return;
	case 4:
		savepointDisplay(tp);
		return;
	}
	DeadOut(tp);
}

// FUNCTION: SADX 0x005a58c0
void savepointExit(struct task *tp)
{
	if (tp->awp->work.ptr[0] != 0)
	{
		Free(tp->awp->work.ptr[0]);
		tp->awp->work.ptr[0] = 0;
	}
}

// FUNCTION: SADX 0x005a58f0
void savepointDisplay(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	if (dsCheckViewV(&local_8->pos, 20.0f) == 0)
	{
		return;
	}
	savepoint_data = (struct OBJECT_SAVEPOINT_DATA *)*(void **)tp->awp;
	njPushMatrix(NULL);
	njTranslateV(NULL, &local_8->pos);
	if (local_8->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)local_8->ang.z);
	}
	if (local_8->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)local_8->ang.x);
	}
	if (local_8->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)local_8->ang.y);
	}
	SetRegularTexture();
	if (local_8->mode != 1)
	{
		DAT_05a8e64c.model->mats->attr_texId = 0x3c;
		DAT_05a8de6c.model->mats->attr_texId = 0x3c;
	}
	else
	{
		DAT_05a8e64c.model->mats->attr_texId = 0x3b;
		DAT_05a8de6c.model->mats->attr_texId = 0x3b;
	}
	local_8->counter.ptr = &DAT_05a8f6b4;
	DrawCustomObject((struct obj *)local_8->counter.ptr, ball_model);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x005a5a20
void *FUN_005a5a20()
{
	unsigned int local_10;
	void *local_ci;
	void *local_8g;

	local_8g = MAlloc(0x38);
	local_ci = local_8g;
	for (local_10 = 0; local_10 < 0x38; local_10++)
	{
		*(signed char *)((char *)local_ci + local_10) = 0;
	}
	return local_8g;
}

// FUNCTION: SADX 0x005a5a70
void rotateBall(struct obj *obj)
{
	SetMaterial(1.0f, savepoint_data->materiral[0], savepoint_data->materiral[1], savepoint_data->materiral[2]);
	njTranslateV(0, (struct NJS_POINT3 *)obj->pos);
	if (obj == &DAT_05a8e64c)
	{
		if (savepoint_data->ang.y != 0)
		{
			njRotateY(0, (unsigned short)savepoint_data->ang.y);
		}
		if (savepoint_data->ang.x != 0)
		{
			njRotateX(0, (unsigned short)savepoint_data->ang.x);
		}
	}
	else
	{
		if (-savepoint_data->ang.y != 0)
		{
			njRotateY(0, (unsigned short)-savepoint_data->ang.y);
		}
		if (savepoint_data->ang.x != 0)
		{
			njRotateX(0, (unsigned short)savepoint_data->ang.x);
		}
	}
	ds_DrawModelClip(obj->model, 1.0f);
	ResetMaterial();
}

// FUNCTION: SADX 0x005a5b70
void initCollidata(struct taskwk *twp)
{
	struct NJS_POINT3 local_64;
	struct NJS_POINT3 local_58u;
	NJS_MATRIX local_4c;

	njUnitMatrix(&local_4c);
	if (twp->ang.z != 0)
	{
		njRotateZ(&local_4c, (unsigned short)twp->ang.z);
	}
	if (twp->ang.x != 0)
	{
		njRotateX(&local_4c, (unsigned short)twp->ang.x);
	}
	if (twp->ang.y != 0)
	{
		njRotateY(&local_4c, (unsigned short)twp->ang.y);
	}
	njCalcVector(&local_4c, vec, &local_64);
	njCalcVector(&local_4c, &vec[1], &local_58u);
	savepoint_data->tp[0]->twp->pos.x += local_64.x;
	savepoint_data->tp[0]->twp->pos.y += local_64.y;
	savepoint_data->tp[0]->twp->pos.z += local_64.z;
	savepoint_data->tp[1]->twp->pos.x += local_58u.x;
	savepoint_data->tp[1]->twp->pos.y += local_58u.y;
	savepoint_data->tp[1]->twp->pos.z += local_58u.z;
}

// FUNCTION: SADX 0x005a5cf0
void savepointCollision(struct task *tp, struct taskwk *twp)
{
	savepoint_data->tp[0]->twp->ang.x = savepoint_data->ang.x + twp->ang.x;
	savepoint_data->tp[0]->twp->ang.y = -savepoint_data->ang.y + twp->ang.y;
	savepoint_data->tp[0]->twp->ang.z = savepoint_data->ang.z + twp->ang.z;
	savepoint_data->tp[1]->twp->ang.x = savepoint_data->ang.x + twp->ang.x;
	savepoint_data->tp[1]->twp->ang.y = savepoint_data->ang.y + twp->ang.y;
	savepoint_data->tp[1]->twp->ang.z = savepoint_data->ang.z + twp->ang.z;
	if (twp->mode == 1 && (twp->cwp->flag & 1) != 0 && twp->cwp->hit_cwp->mytask == GetPlayerTaskPointer(0))
	{
		twp->mode = 2;
		savepoint_data->ang_spd.y = (long)(FUN_005a61b0(tp, twp) * 10.0f * 65536.0 / 360.0);
		savepoint_data->write_timer = 0x12c;
		if (playertwp[0] != 0)
		{
			updateContinueData(&playertwp[0]->pos, &playertwp[0]->ang);
		}
		SetBroken(tp);
		dsPlay_oneshot(0xa, 0, 0, 0);
	}
	EntryColliList(twp);
}

// FUNCTION: SADX 0x005a5e80
void savepointSwingBall(struct task *tp, struct taskwk *twp)
{
	struct NJS_POINT3 local_38g;
	struct NJS_POINT3 local_2cg;
	short local_20;
	short local_1c[3];
	short local_14;
	short local_10[3];

	if (playertwp[0] == 0)
	{
		return;
	}
	local_10[0] = (short)savepoint_data->ang.x & 0xffff;
	local_10[1] = (short)savepoint_data->ang.y & 0xffff;
	local_1c[0] = (short)savepoint_data->ang_spd.x & 0xffff;
	local_1c[1] = (short)savepoint_data->ang_spd.y & 0xffff;
	local_10[0] += local_1c[0];
	local_10[1] += local_1c[1];
	local_1c[1] = (short)(local_1c[1] * 0.995f);
	local_14 = (short)fabsf((double)local_1c[1]);
	if (local_14 < 0xe38)
	{
		if (local_10[0] > 0x2000)
		{
			local_20 = 0x47d2 - local_10[0];
		}
		else
		{
			local_20 = local_10[0];
		}
		local_20 = -((short)(local_20 * 0.1f * (float)(0xe38 - local_14) / 8192.0f));
		local_1c[0] = local_20;
	}
	savepoint_data->ang.x = local_10[0];
	savepoint_data->ang.y = local_10[1];
	savepoint_data->ang_spd.x = local_1c[0];
	savepoint_data->ang_spd.y = local_1c[1];
	if (local_1c[0] == 0 && local_1c[1] == 0)
	{
		twp->mode = 3;
		return;
	}
	if (savepoint_data->kiseki_timer < 3)
	{
		local_2cg.x = 0.0f;
		local_2cg.y = -0.3f;
		local_2cg.z = 0.0f;
		local_38g = playertwp[0]->pos;
		local_38g.y += 4.0f;
		CreateKiranR(&local_38g, &local_2cg, 0.1f, 0x38e);
		savepoint_data->kiseki_timer++;
	}
}

// FUNCTION: SADX 0x005a60a0
void savepointPrintLaptime(struct task *tp, struct taskwk *twp)
{
	// GLOBAL: SADX 0x05eda288
	// $S1

	// GLOBAL: SADX 0x05eda270
	static struct CUSTUM_PRINT_NUMBER custom = {
		ScreenRaitoX * 450.0f, ScreenRaitoY * 400.0f, 1.0f * ScreenRaitoX, 1.0f * ScreenRaitoY, ScreenRaitoX * 30.0f, 0.0f,
	};

	if (savepoint_data->write_timer <= 0)
	{
		return;
	}
	savepoint_data->write_timer = savepoint_data->write_timer - 1;
	switch ((0x12c - savepoint_data->write_timer) / 0xa)
	{
	case 1:
	case 3:
	case 5:
	case 7:
	case 9:
	case 11:
		break;
	default:
		FUN_005d96c0(&custom, continue_data.minutes, continue_data.second);
		break;
	}
}

// FUNCTION: SADX 0x005a61b0
float FUN_005a61b0(struct task *param_1, struct taskwk *param_2)
{
	float local_cg;
	int local_8g;

	if (playertwp[0] == 0)
	{
		return 0.0f;
	}
	local_cg = njScalor(&GetPlayerWorkPointer(0)->spd);
	local_8g = SubAngle(0x4000 - playertwp[0]->ang.y, param_2->ang.y);
	if ((int)fabsf((double)local_8g) > 0x4000)
	{
		return -local_cg;
	}
	else
	{
		return local_cg;
	}
}
