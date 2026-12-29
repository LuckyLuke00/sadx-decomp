#include "decls.h"
struct SAVE_DATA *GetSDp();
extern unsigned char DAT_05cd14ed;
extern struct SAVE_DATA DAT_05ccca18;
extern int DAT_05b3ebbc;
extern const unsigned char DAT_009921b4[7];

struct FUN_0059db20_0
{
	const unsigned short *field_0x0;
	unsigned char field_0x4;
};
struct FUN_005a45d0_0
{
	unsigned short *field_0x0;
	unsigned short field_0x4;
};

// GLOBAL: SADX 0x00990df4
struct FUN_0059db20_0 DAT_00990df4[7];

// GLOBAL: SADX 0x02601108
struct FUN_005a45d0_0 DAT_02601108[6];

// FUNCTION: SADX 0x005a4170
struct SAVE_DATA *GetSDp()
{
	return &DAT_05ccca18;
}

// FUNCTION: SADX 0x005a4180
signed char AvaGetOnseiSettei()
{
	struct SAVE_DATA *local_8g;
	local_8g = GetSDp();
	return (signed char)((*(char *)((char *)local_8g + 0x251) & 2) >> 1);
}

// FUNCTION: SADX 0x005a41a0
void AvaSetOnseiSettei(signed char bit)
{
	struct SAVE_DATA *local_8g;

	local_8g = GetSDp();
	if (bit)
	{
		*(signed char *)((char *)local_8g + 0x251) |= 2;
	}
	else
	{
		*(signed char *)((char *)local_8g + 0x251) &= 0xfd;
	}
}

// FUNCTION: SADX 0x005a41f0
signed char AvaGetVoiceSettei()
{
	struct SAVE_DATA *local_8g;
	signed char local_9;
	local_8g = GetSDp();
	local_9 = (signed char)((local_8g->option >> 2) & 3);
	switch (local_9)
	{
	case 0:
		return DAT_05b3ebbc != 0 ? 1 : 0;
	case 1:
		return 0;
	default:
		return 1;
	}
}

// FUNCTION: SADX 0x005a4240
void AvaSetVoiceSettei(signed char bit)
{
	struct SAVE_DATA *local_8g;

	local_8g = GetSDp();
	*(char *)((char *)local_8g + 0x251) = *(char *)((char *)local_8g + 0x251) & (char)0xf3;
	if (bit == 0)
	{
		*(char *)((char *)local_8g + 0x251) = *(char *)((char *)local_8g + 0x251) | 4;
	}
	else
	{
		*(char *)((char *)local_8g + 0x251) = *(char *)((char *)local_8g + 0x251) | 8;
	}
}

// FUNCTION: SADX 0x005a42a0
signed char AvaGetTextSettei()
{
	struct SAVE_DATA *local_8g;
	signed char local_9;
	local_8g = GetSDp();
	local_9 = (signed char)((local_8g->option >> 4) & 7);
	if (local_9 == 0 || local_9 > 6)
	{
		return (signed char)DAT_05b3ebbc;
	}
	else
	{
		return local_9 - 1;
	}
}

// FUNCTION: SADX 0x005a42f0
void AvaSetTextSettei(signed char bit)
{
	struct SAVE_DATA *local_8;
	local_8 = GetSDp();
	bit++;
	bit = (signed char)(bit & 7);
	bit = (signed char)(bit << 4);
	*(char *)((char *)local_8 + 0x251) &= (char)0x8f;
	*(char *)((char *)local_8 + 0x251) |= bit;
}

// FUNCTION: SADX 0x005a4350
enum AvaSerifuChEnum AvaGetLastPlayerForSerifu()
{
	struct SAVE_DATA *local_8g;
	int local_cg;
	local_8g = GetSDp();
	switch (local_8g->lastPlayer)
	{
	case 0:
		local_cg = 1;
		break;
	case 2:
		local_cg = 2;
		break;
	case 3:
		local_cg = 3;
		break;
	case 5:
		local_cg = 4;
		break;
	case 7:
		local_cg = 6;
		break;
	case 6:
		local_cg = 5;
		break;
	case 8:
		local_cg = 7;
		break;
	case 9:
		local_cg = 8;
		break;
	default:
		local_cg = 0;
		break;
	}
	return (enum AvaSerifuChEnum)local_cg;
}

// FUNCTION: SADX 0x005a4400
enum AvaCharEnum AvaGetlastPlayer()
{
	struct SAVE_DATA *local_8g;
	enum AvaCharEnum local_cg;
	local_8g = GetSDp();
	switch (local_8g->lastPlayer)
	{
	case 2:
		local_cg = AVA_MILES;
		break;
	case 3:
		local_cg = AVA_KNUCKLES;
		break;
	case 5:
		local_cg = AVA_AMY;
		break;
	case 7:
		local_cg = AVA_BIG;
		break;
	case 6:
		local_cg = AVA_E_102;
		break;
	default:
		local_cg = AVA_SONIC;
		break;
	}
	return local_cg;
}

// FUNCTION: SADX 0x005a4490
unsigned char AvaGetStartChiten(enum AvaCharEnum chnum)
{
	struct SAVE_DATA *local_8w;
	struct SEQ_DATA *local_cn;
	unsigned short local_10;
	local_8w = GetSDp();
	if (AvaGetEndingEnable(chnum) && chnum != AVA_SUPERSONIC)
	{
		local_10 = 26;
	}
	else
	{
		local_cn = &local_8w->seqTable[PlayerNoTbl[chnum]];
		local_10 = (local_cn->stage & 0xff00) >> 8;
	}
	return (unsigned char)local_10;
}

// FUNCTION: SADX 0x005a4500
unsigned char AvaGetSaishuuClear()
{
	struct SAVE_DATA *local_8g;
	unsigned char local_9;
	local_8g = GetSDp();
	local_9 = *(unsigned char *)((char *)local_8g + 0x25c);
	return local_9;
}

// FUNCTION: SADX 0x005a4530
long AvaGetPlayTime()
{
	struct SAVE_DATA *local_8g;
	int local_cg;

	local_8g = GetSDp();
	local_cg = *(int *)((char *)local_8g + 4);
	local_cg /= 0xe10;
	return local_cg;
}

// FUNCTION: SADX 0x005a4560
long AvaGetTrialBestScore(enum AvaCharEnum chnum, unsigned char stg)
{
	struct SAVE_DATA *local_8g;
	int local_cj;
	long local_10;

	local_8g = GetSDp();
	if (DAT_05cd14ed == 6)
	{
		local_10 = DAT_05ccca18.M_bestScore[stg - 1];
	}
	else
	{
		local_cj = serch_stg_from_stgactprm(stg, chnum);
		local_cj = FUN_005a4640(chnum) + local_cj;
		local_10 = *(int *)((char *)local_8g + 8 + local_cj * 4);
	}
	return local_10;
}

// FUNCTION: SADX 0x005a45d0
unsigned char serch_stg_from_stgactprm(unsigned char stg, enum AvaCharEnum chnum)
{
	unsigned char local_5;
	unsigned char local_6j;
	if (chnum >= AVA_SUPERSONIC)
	{
		chnum = AVA_E_102;
	}
	local_5 = DAT_009921b4[chnum];
	for (local_6j = 0; local_6j < DAT_02601108[local_5].field_0x4; local_6j++)
	{
		if ((unsigned char)(DAT_02601108[local_5].field_0x0[local_6j] >> 8) == stg)
		{
			break;
		}
	}
	return local_6j;
}

// FUNCTION: SADX 0x005a4640
int FUN_005a4640(int param_1)
{
	int local_8 = 0;
	switch (param_1)
	{
	case 4:
		local_8 += DAT_00990df4[5].field_0x4;
	case 5:
		local_8 += DAT_00990df4[3].field_0x4;
	case 3:
		local_8 += DAT_00990df4[2].field_0x4;
	case 2:
		local_8 += DAT_00990df4[1].field_0x4;
	case 1:
		local_8 += DAT_00990df4[0].field_0x4;
	}
	return local_8;
}

// FUNCTION: SADX 0x005a46d0
long AvaGetTrialWeight(unsigned char stg)
{
	struct SAVE_DATA *local_8g;
	int local_cj;
	int local_10;

	local_8g = GetSDp();
	local_cj = serch_stg_from_stgactprm(stg, AVA_BIG);
	local_10 = *(short *)((char *)local_8g + 0xdc + local_cj * 6) * 10;
	return local_10;
}

// FUNCTION: SADX 0x005a4720
void AvaGetTrialBestClearTime(struct CLEAR_TIME *ctp, enum AvaCharEnum chnum, unsigned char stg)
{
	struct SAVE_DATA *local_8g;
	int local_cj;
	local_8g = GetSDp();
	if (DAT_05cd14ed == 6)
	{
		*ctp = DAT_05ccca18.M_bestTime[stg - 1];
	}
	else
	{
		local_cj = serch_stg_from_stgactprm(stg, chnum);
		local_cj = FUN_005a4640(chnum) + local_cj;
		*ctp = local_8g->bestTime[local_cj];
	}
}

// FUNCTION: SADX 0x005a47b0
short AvaGetTrialBestRing(enum AvaCharEnum chnum, unsigned char stg)
{
	struct SAVE_DATA *local_8g;
	int local_cj;
	short local_10;

	local_8g = GetSDp();
	if (DAT_05cd14ed == 6)
	{
		local_10 = DAT_05ccca18.M_bestRing[stg - 1];
	}
	else
	{
		local_cj = serch_stg_from_stgactprm(stg, chnum);
		local_cj = FUN_005a4640(chnum) + local_cj;
		local_10 = *(short *)((char *)local_8g + 0x104 + local_cj * 2);
	}
	return local_10;
}

// FUNCTION: SADX 0x005a4820
enum AvaMiniStgAtrEnum AvaIsMiniGameStgTime(enum AvaCharEnum chnum, unsigned char stg)
{
	int local_8g;

	local_8g = 0;
	if (stg == 0x23)
	{
		local_8g = 1;
	}
	switch (chnum)
	{
	case AVA_SONIC:
		if (stg == 0x16)
		{
			local_8g = 2;
		}
		break;
	case AVA_MILES:
		if (stg == 0x15)
		{
			local_8g = 2;
		}
		break;
	case AVA_KNUCKLES:
		if (stg == 0x12)
		{
			local_8g = 2;
		}
		break;
	case AVA_AMY:
		if (stg == 0x17)
		{
			local_8g = 2;
		}
		break;
	case AVA_BIG:
		if (stg == 0x12)
		{
			local_8g = 2;
		}
		break;
	case AVA_E_102:
		if (stg == 0x19)
		{
			local_8g = 2;
		}
		break;
	case AVA_SUPERSONIC:
		if (stg == 0x16)
		{
			local_8g = 2;
		}
		break;
	}
	return (enum AvaMiniStgAtrEnum)local_8g;
}

// FUNCTION: SADX 0x005a4900
void AvaGetMiniGameCartTime(struct CLEAR_TIME *ctp, enum AvaCharEnum chnum, unsigned char stg, int rank)
{
	struct SAVE_DATA *local_8g;
	unsigned char local_9;
	local_8g = GetSDp();
	if (DAT_05cd14ed == 6)
	{
		*ctp = DAT_05ccca18.M_miniCart.time[rank];
	}
	else
	{
		local_9 = DAT_009921b4[chnum];
		*ctp = local_8g->miniCart[local_9].time[rank];
	}
}

// FUNCTION: SADX 0x005a4970
void AvaGetMiniGameBossTime(struct CLEAR_TIME *ctp, enum AvaCharEnum chnum, unsigned char stg, int rank)
{
	struct SAVE_DATA *local_8g;
	unsigned char local_9;
	local_8g = GetSDp();
	if (DAT_05cd14ed == 6)
	{
		*ctp = DAT_05ccca18.M_bossGame.time[rank];
	}
	else
	{
		local_9 = DAT_009921b4[chnum];
		*ctp = local_8g->bossGame[local_9].time[rank];
	}
}

// FUNCTION: SADX 0x005a49e0
long AvaGetMiniGameScore(enum AvaCharEnum chnum, unsigned char stg, int rank)
{
	long sc;
	struct SAVE_DATA *local_8;

	local_8 = GetSDp();
	if (DAT_05cd14ed == 6)
	{
		switch (stg)
		{
		case 8:
			sc = DAT_05ccca18.M_miniSnowBoard.score[rank];
			break;
		case 0x26:
			sc = DAT_05ccca18.M_miniSandBoard.score[rank];
			break;
		}
	}
	else
	{
		switch (stg)
		{
		case 0x24:
			sc = *(int *)((char *)local_8 + 0x144 + chnum * 0xc + rank * 4);
			break;
		case 0x25:
			sc = *(int *)((char *)local_8 + 0x15c + chnum * 0xc + rank * 4);
			break;
		case 8:
			sc = *(int *)((char *)local_8 + 0x174 + chnum * 0xc + rank * 4);
			break;
		case 0x26:
			sc = *(int *)((char *)local_8 + 0x18c + chnum * 0xc + rank * 4);
			break;
		case 0:
			sc = *(int *)((char *)local_8 + 0x1a4 + rank * 4);
			break;
		}
	}
	return sc;
}
