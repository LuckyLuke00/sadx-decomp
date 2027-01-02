#include "decls.h"

struct FUN_007f5de0_0
{
	struct obj *field_0x0;
	unsigned char field_0x4;
	unsigned char field_0x5[8];
	unsigned char field_0xd;
	unsigned short field_0xe;
};

// GLOBAL: SADX 0x03a0b7d8
static struct FUN_007f5de0_0 land_anim_acg1_sand[13];

// GLOBAL: SADX 0x03a0b8a8
static struct FUN_007f5de0_0 land_anim_act1_wave[17];

// GLOBAL: SADX 0x03a0b9b8
static struct FUN_007f5de0_0 land_anim_act2_sand[12];

// GLOBAL: SADX 0x03a0ba78
static struct FUN_007f5de0_0 land_anim_act2_wave[14];

// GLOBAL: SADX 0x03a0bb58
static struct FUN_007f5de0_0 land_anim_act2_wt[1];

// GLOBAL: SADX 0x03a0bb68
static struct FUN_007f5de0_0 land_anim_act3_sand[28];

// GLOBAL: SADX 0x03a0bd28
static struct FUN_007f5de0_0 land_anim_act3_wave[9];

// GLOBAL: SADX 0x03a0bdb8
static struct FUN_007f5de0_0 land_anim_act3_wt[1];

// FUNCTION: SADX 0x007f5de0
static void Draw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct FUN_007f5de0_0 *var2 = (struct FUN_007f5de0_0 *)var1->counter.ptr;
	int var4;
	int var5;

	if (ChkPause())
	{
		return;
	}
	var1->wtimer++;
	if (var1->wtimer == var2->field_0xe)
	{
		var1->btimer++;
		if (var1->btimer >= var1->timer.b[1] + var2->field_0xd)
		{
			var1->btimer = var2->field_0xd;
		}
		var1->wtimer = 0;
	}
	for (var4 = 0; var4 < var1->timer.b[0]; var4++)
	{
		struct obj *var3 = var2[var4].field_0x0;

		for (var5 = 0; var5 < var2[var4].field_0x4; var5++)
		{
			var3->model->mats[var2[var4].field_0x5[var5]].attr_texId = var1->btimer;
		}
	}
}

// FUNCTION: SADX 0x007f5e80
void BeachTexAnimAct1(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if ((unsigned short)(ssStageNumber << 8 | ssActNumber) != 0x100)
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = Draw;
		var1->mode = 1;
		var1->btimer = land_anim_acg1_sand[0].field_0xd;
		var1->counter.ptr = land_anim_acg1_sand;
		var1->timer.b[0] = 13;
		var1->timer.b[1] = 15;
		break;
	case 1:
		Draw(tp);
		break;
	case 2:
		break;
	default:
		var1->mode = 0;
		break;
	}
}

// FUNCTION: SADX 0x007f5f00
void BeachTexAnimWaveAct1(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if ((unsigned short)(ssStageNumber << 8 | ssActNumber) != 0x100)
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = Draw;
		var1->mode = 1;
		var1->btimer = land_anim_act1_wave[0].field_0xd;
		var1->scl.z = 1.0f;
		var1->counter.ptr = land_anim_act1_wave;
		var1->timer.b[0] = 17;
		var1->timer.b[1] = 15;
		break;
	case 1:
		Draw(tp);
		break;
	case 2:
		break;
	default:
		var1->mode = 0;
		break;
	}
}

// FUNCTION: SADX 0x007f5f80
void BeachTexAnimWaveAct2(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if ((unsigned short)(ssStageNumber << 8 | ssActNumber) != 0x101)
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = Draw;
		var1->mode = 1;
		var1->btimer = land_anim_act2_wave[0].field_0xd;
		var1->scl.z = 1.0f;
		var1->counter.ptr = land_anim_act2_wave;
		var1->timer.b[0] = 14;
		var1->timer.b[1] = 15;
		break;
	case 1:
		Draw(tp);
		break;
	case 2:
		break;
	default:
		var1->mode = 0;
		break;
	}
}

// FUNCTION: SADX 0x007f6000
void BeachTexAnimSandAct2(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if ((unsigned short)(ssStageNumber << 8 | ssActNumber) != 0x101)
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = Draw;
		var1->mode = 1;
		var1->btimer = land_anim_act2_sand[0].field_0xd;
		var1->counter.ptr = land_anim_act2_sand;
		var1->timer.b[0] = 12;
		var1->timer.b[1] = 15;
		break;
	case 1:
		Draw(tp);
		break;
	case 2:
		break;
	default:
		var1->mode = 0;
		break;
	}
}

// FUNCTION: SADX 0x007f6080
void BeachTexAnimWtAct2(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if ((unsigned short)(ssStageNumber << 8 | ssActNumber) != 0x101)
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = Draw;
		var1->mode = 1;
		var1->btimer = land_anim_act2_wt[0].field_0xd;
		var1->counter.ptr = land_anim_act2_wt;
		var1->timer.b[0] = 1;
		var1->timer.b[1] = 12;
		break;
	case 1:
		Draw(tp);
		break;
	case 2:
		break;
	default:
		var1->mode = 0;
		break;
	}
}

// FUNCTION: SADX 0x007f6100
void BeachTexAnimWaveAct3(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if ((unsigned short)(ssStageNumber << 8 | ssActNumber) != 0x102)
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = Draw;
		var1->mode = 1;
		var1->btimer = land_anim_act3_wave[0].field_0xd;
		var1->scl.z = 1.0f;
		var1->counter.ptr = land_anim_act3_wave;
		var1->timer.b[0] = 9;
		var1->timer.b[1] = 15;
		break;
	case 1:
		Draw(tp);
		break;
	case 2:
		break;
	default:
		var1->mode = 0;
		break;
	}
}

// FUNCTION: SADX 0x007f6180
void BeachTexAnimSandAct3(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if ((unsigned short)(ssStageNumber << 8 | ssActNumber) != 0x102)
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = Draw;
		var1->mode = 1;
		var1->btimer = land_anim_act3_sand[0].field_0xd;
		var1->counter.ptr = land_anim_act3_sand;
		var1->timer.b[0] = 28;
		var1->timer.b[1] = 15;
		break;
	case 1:
		Draw(tp);
		break;
	case 2:
		break;
	default:
		var1->mode = 0;
		break;
	}
}

// FUNCTION: SADX 0x007f6200
void BeachTexAnimWtAct3(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if ((unsigned short)(ssStageNumber << 8 | ssActNumber) != 0x102)
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = Draw;
		var1->mode = 1;
		var1->btimer = land_anim_act3_wt[0].field_0xd;
		var1->counter.ptr = land_anim_act3_wt;
		var1->timer.b[0] = 1;
		var1->timer.b[1] = 12;
		break;
	case 1:
		Draw(tp);
		break;
	case 2:
		break;
	default:
		var1->mode = 0;
		break;
	}
}
