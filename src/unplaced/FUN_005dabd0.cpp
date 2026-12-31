#include "decls.h"
extern struct BEST3_SCORE DAT_00997a18;
extern struct BEST3_SCORE DAT_00997a24;
extern struct BEST3_CART DAT_00997a30;
extern struct BEST3_CART DAT_02675ba8[5][6];
long FUN_005db1a0();
unsigned char FUN_005db230(void);
struct BEST3_CART *FUN_005db120();
struct FUN_005daf70_0 FUN_007e4bd0(signed char param_1);
struct FUN_005daf70_0 FUN_007e4c90();
extern short ssStageNumber;
extern short ssActNumber;

// FUNCTION: SADX 0x005dabd0
void FUN_005dabd0(struct SAVE_DATA *param_1)
{
	int local_8g;
	struct BEST3_SCORE *local_cg;
	for (local_8g = 0, local_cg = param_1->miniSnowBoard; local_8g < 2; local_8g++, local_cg++)
	{
		*local_cg = DAT_00997a18;
	}
}

// FUNCTION: SADX 0x005dac30
void FUN_005dac30(struct SAVE_DATA *param_1)
{
	struct BEST3_SCORE *local_8 = &param_1->M_miniSnowBoard;
	*local_8 = DAT_00997a18;
}

// FUNCTION: SADX 0x005dac60
void FUN_005dac60(struct SAVE_DATA *param_1)
{
	int local_8g;
	struct BEST3_SCORE *local_cg;
	for (local_8g = 0, local_cg = param_1->miniSandBoard; local_8g < 2; local_8g++, local_cg++)
	{
		*local_cg = DAT_00997a24;
	}
}

// FUNCTION: SADX 0x005dacc0
void FUN_005dacc0(struct SAVE_DATA *param_1)
{
	struct BEST3_SCORE *local_8 = &param_1->M_miniSandBoard;
	*local_8 = DAT_00997a24;
}

// FUNCTION: SADX 0x005dacf0
void FUN_005dacf0(struct SAVE_DATA *param_1)
{
	int local_8;
	struct BEST3_CART *local_c;
	for (local_8 = 0, local_c = param_1->miniCart; local_8 < 6; local_8++, local_c++)
	{
		*local_c = DAT_00997a30;
	}
}

// FUNCTION: SADX 0x005dad60
void FUN_005dad60(struct SAVE_DATA *param_1)
{
	struct BEST3_CART *local_8 = &param_1->M_miniCart;
	*local_8 = DAT_00997a30;
}

// FUNCTION: SADX 0x005dadb0
long FUN_005dadb0()
{
	long local_cj = 3;
	long local_8g = FUN_005db1a0();
	if (local_8g < 2)
	{
		long local_10m = slScore;
		struct BEST3_SCORE *local_14;
		int local_18t;
		long *local_1cs;
		int local_20y;
		long *local_24;
		if (gu8flgPlayingMetalSonic == 0)
		{
			local_14 = &SaveData[0].miniSnowBoard[local_8g];
		}
		else
		{
			local_14 = &SaveData[0].M_miniSnowBoard;
		}
		for (local_18t = 0, local_1cs = local_14->score; local_18t < 3; local_18t++, local_1cs++)
		{
			if (local_10m >= *local_1cs)
			{
				break;
			}
		}
		local_cj = local_18t;
		if (local_cj < 3)
		{
			for (local_20y = 2, local_24 = &local_14->score[local_20y]; local_20y > local_cj; local_20y--, local_24--)
			{
				*local_24 = local_24[-1];
			}
			*local_24 = local_10m;
		}
	}
	return local_cj;
}

// FUNCTION: SADX 0x005dae90
long FUN_005dae90()
{
	long local_cj = 3;
	long local_8g = FUN_005db1a0();
	if (local_8g < 2)
	{
		long local_10m = slScore;
		struct BEST3_SCORE *local_14;
		int local_18t;
		long *local_1cs;
		int local_20y;
		long *local_24;
		if (gu8flgPlayingMetalSonic == 0)
		{
			local_14 = &SaveData[0].miniSandBoard[local_8g];
		}
		else
		{
			local_14 = &SaveData[0].M_miniSandBoard;
		}
		for (local_18t = 0, local_1cs = local_14->score; local_18t < 3; local_18t++, local_1cs++)
		{
			if (local_10m > *local_1cs)
			{
				break;
			}
		}
		local_cj = local_18t;
		if (local_cj < 3)
		{
			for (local_20y = 2, local_24 = &local_14->score[local_20y]; local_20y > local_cj; local_20y--, local_24--)
			{
				*local_24 = local_24[-1];
			}
			*local_24 = local_10m;
		}
	}
	return local_cj;
}

// FUNCTION: SADX 0x005daf70
long FUN_005daf70()
{
	struct FUN_005daf70_0 local_18t = FUN_007e4c90();
	long local_14 = local_18t.field_0x3 + (local_18t.field_0x1 * 60 + local_18t.field_0x2) * 100;
	struct BEST3_CART *local_8g = FUN_005db120();
	struct CLEAR_TIME *local_10m = local_8g->time;
	long local_cj;
	int local_1cs;
	struct CLEAR_TIME *local_20y;
	for (local_1cs = 0, local_20y = local_10m; local_1cs < 3; local_1cs++, local_20y++)
	{
		long local_24 = local_20y->f + (local_20y->m * 60 + local_20y->s) * 100;
		if (local_14 <= local_24)
		{
			break;
		}
	}
	local_cj = local_1cs;
	if (local_cj < 3)
	{
		int local_28i;
		struct CLEAR_TIME *local_2cg;
		for (local_28i = 2, local_2cg = &local_10m[local_28i]; local_28i > local_cj; local_28i--, local_2cg--)
		{
			*local_2cg = local_2cg[-1];
		}
		local_2cg->m = local_18t.field_0x1;
		local_2cg->s = local_18t.field_0x2;
		local_2cg->f = local_18t.field_0x3;
		if (local_cj == 0)
		{
			signed char local_2d;
			struct CLEAR_TIME *local_34l;
			for (local_2d = 0, local_34l = local_8g->lap; local_2d < 2; local_2d++, local_34l++)
			{
				struct FUN_005daf70_0 local_38 = FUN_007e4bd0(local_2d);
				local_34l->m = local_38.field_0x1;
				local_34l->s = local_38.field_0x2;
				local_34l->f = local_38.field_0x3;
			}
		}
	}
	return local_cj;
}

// FUNCTION: SADX 0x005db0e0
void MirenSaveDataLoadCartData(struct BEST3_CART *cartData_p)
{
	struct BEST3_CART *local_8;
	if (cartData_p != 0)
	{
		local_8 = FUN_005db120();
		*cartData_p = *local_8;
	}
}

// FUNCTION: SADX 0x005db120
struct BEST3_CART *FUN_005db120()
{
	long local_cg;
	unsigned char local_d;
	struct BEST3_CART *local_8g;
	if (gu8flgPlayingMetalSonic)
	{
		return &SaveData[0].M_miniCart;
	}
	local_cg = FUN_005db1a0();
	if (local_cg >= 6)
	{
		local_cg = 0;
	}
	local_d = FUN_005db230();
	switch (local_d)
	{
	case 0:
		local_8g = &SaveData[0].miniCart[local_cg];
		break;
	default:
		local_8g = &DAT_02675ba8[local_d - 1][local_cg];
		break;
	}
	return local_8g;
}

// FUNCTION: SADX 0x005db1a0
long FUN_005db1a0()
{
	long local_cg;
	long local_8g;

	local_8g = GetPlayerNumber();
	switch (local_8g)
	{
	case 0:
		local_cg = 0;
		break;
	case 2:
		local_cg = 1;
		break;
	case 3:
		local_cg = 2;
		break;
	case 5:
		local_cg = 3;
		break;
	case 6:
		local_cg = 4;
		break;
	case 7:
		local_cg = 5;
		break;
	default:
		local_cg = 6;
		break;
	}
	return local_cg;
}

// FUNCTION: SADX 0x005db230
unsigned char FUN_005db230(void)
{
	int local_8g;
	unsigned char local_9;

	local_8g = ((int)ssStageNumber << 8) | (int)ssActNumber;
	local_9 = (unsigned char)(local_8g & 0xff);
	if (local_9 <= 0 || local_9 >= 6)
		local_9 = 0;
	return local_9;
}
