#include "decls.h"
extern struct CUSTOM_OBJ *DAT_05a8de70;
extern struct CUSTOM_OBJ *DAT_05a8e650;
extern struct CUSTOM_OBJ ball_model[];
extern void *DAT_05a8f6b4;
struct FUN_005a5490_0
{
	unsigned short field_0x0;
	unsigned char field_0x2;
	unsigned char field_0x3;
	unsigned char field_0x4;
	int field_0x8;
	struct NJS_POINT3 field_0xc;
	struct Angle3 field_0x18;
};
extern void FUN_005d96c0(void *param_1, int param_2, int param_3);
extern struct OBJECT_SAVEPOINT_DATA *savepoint_data;
void InitContinueData();

// GLOBAL: SADX 0x05eda24c
struct FUN_005a5490_0 DAT_05eda24c;

// FUNCTION: SADX 0x005a5490
void InitContinueData()
{
	unsigned char *local_8g;
	int local_cg;
	local_8g = (unsigned char *)&DAT_05eda24c;
	for (local_cg = sizeof(DAT_05eda24c); local_cg != 0; local_cg--)
	{
		*local_8g++ = 0;
	}
}

// FUNCTION: SADX 0x005a54d0
long CheckContinueData()
{
	if ((ssStageNumber << 8 | ssActNumber) != DAT_05eda24c.field_0x0)
	{
		InitContinueData();
	}
	return DAT_05eda24c.field_0x8;
}

// FUNCTION: SADX 0x005a5500
void RestoreContinueData(struct NJS_POINT3 *pos, struct Angle3 *ang)
{
	*pos = DAT_05eda24c.field_0xc;
	*ang = DAT_05eda24c.field_0x18;
	SetTimeFrame(DAT_05eda24c.field_0x2, DAT_05eda24c.field_0x3, DAT_05eda24c.field_0x4);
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
	GetTimeFrame(&DAT_05eda24c.field_0x2, &DAT_05eda24c.field_0x3, &DAT_05eda24c.field_0x4);
	DAT_05eda24c.field_0xc = *pos;
	DAT_05eda24c.field_0x18 = *ang;
	DAT_05eda24c.field_0x8 = 1;
	DAT_05eda24c.field_0x0 = ssStageNumber << 8 | ssActNumber;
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
		*(int *)((char *)*(void **)((char *)DAT_05a8e650 + 0x10) + 0xc) = 0x3c;
		*(int *)((char *)*(void **)((char *)DAT_05a8de70 + 0x10) + 0xc) = 0x3c;
	}
	else
	{
		*(int *)((char *)*(void **)((char *)DAT_05a8e650 + 0x10) + 0xc) = 0x3b;
		*(int *)((char *)*(void **)((char *)DAT_05a8de70 + 0x10) + 0xc) = 0x3b;
	}
	local_8->counter.ptr = &DAT_05a8f6b4;
	DrawCustomObject((struct obj *)local_8->counter.ptr, ball_model);
	njPopMatrix(1);
}

// STUB: SADX 0x005a5a20
void *FUN_005a5a20()
{
	return (void *)0;
}

// STUB: SADX 0x005a5a70
void rotateBall(struct obj *obj)
{
}

// STUB: SADX 0x005a5cf0
void savepointCollision(struct task *tp, struct taskwk *twp)
{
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
		FUN_005d96c0(&custom, DAT_05eda24c.field_0x2, DAT_05eda24c.field_0x3);
		break;
	}
}
