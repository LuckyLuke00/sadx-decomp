#include "decls.h"
#include <string.h>
#include "advertise.h"
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
extern struct BEST3_SCORE DAT_0098aca4;
extern struct BEST3_SCORE DAT_0098acb0;
extern struct BEST3_SCORE DAT_0098acbc;
extern const struct BEST3_TIME DAT_0098acc8[6];
extern struct BEST3_TIME DAT_0098ad00;
void FUN_00554640();
unsigned short FUN_00554390(char *param_1);
extern signed char scPlayableFlag[8];
extern unsigned char seqVars[512];
extern struct SEQUENCE seqTable[];
extern char flgCompletedActionStage[8][43];
void FUN_00553f00(struct SAVE_DATA *param_1);
void FUN_00553fa0(struct SAVE_DATA *param_1);
void FUN_00554000(struct SAVE_DATA *param_1);
void FUN_00554060(struct SAVE_DATA *param_1);
void FUN_00554370(struct SAVE_DATA *param_1);
void FUN_00554430(struct SAVE_DATA *param_1);
void FUN_005544e0(struct SAVE_DATA *param_1);
void FUN_00554590(struct SAVE_DATA *param_1);
void FUN_005545d0(struct SAVE_DATA *param_1);
void FUN_00554690(struct SAVE_DATA *param_1);
void FUN_00554770(struct SAVE_DATA *param_1);
void FUN_005547f0(struct SAVE_DATA *param_1);
void FUN_00554870(struct SAVE_DATA *param_1);
void FUN_005548b0(struct SAVE_DATA *param_1);
void FUN_00554920(struct SAVE_DATA *param_1);
extern int DAT_05ccca0c;
extern long DAT_05ccca10;
extern unsigned char DAT_05ccc9d0[60];

// GLOBAL: SADX 0x026010e8
int plconv[8] = { 0, 0, 1, 2, 0, 3, 4, 5 };

// FUNCTION: SADX 0x00553be0
void CreateInitData()
{
	int local_598k;
	int local_594o;
	int local_590s;
	struct SAVE_DATA sd;
	int local_8g;

	memset(&sd, 0, sizeof(sd));
	sd.totalTime = 0;
	for (local_8g = 0; local_8g < 32; local_8g++)
	{
		sd.bestScore[local_8g] = 0;
	}
	for (local_8g = 0; local_8g < 23; local_8g++)
	{
		sd.bestTime[local_8g].m = 99;
		sd.bestTime[local_8g].s = 59;
		sd.bestTime[local_8g].f = 59;
	}
	for (local_8g = 23; local_8g < 28; local_8g++)
	{
		sd.bestTime[local_8g].m = 0;
		sd.bestTime[local_8g].s = 0;
		sd.bestTime[local_8g].f = 0;
	}
	MirenSaveDataInitSnowboardData(&sd);
	MirenSaveDataInitSandboardData(&sd);
	MirenSaveDataInitCartData(&sd);
	FUN_00553f00(&sd);
	FUN_00553fa0(&sd);
	FUN_00554000(&sd);
	for (local_8g = 0; local_8g < 7; local_8g++)
	{
		sd.charenge[local_8g] = 4;
	}
	local_590s = 65;
	local_598k = local_590s / 8;
	local_594o = 1 << local_590s % 8;
	sd.seqVars[local_598k] |= local_594o;
	sd.seqTable[0].stage = 0x1a00;
	sd.lastStage = 100;
	sd.vibration = 1;
	for (local_8g = 0; local_8g < 60; local_8g++)
	{
		sd.MissionData[local_8g] = 0;
	}
	sd.u32TotalRing = 0;
	for (local_8g = 0; local_8g < 10; local_8g++)
	{
		sd.M_bestScore[local_8g] = 0;
	}
	for (local_8g = 0; local_8g < 10; local_8g++)
	{
		sd.M_bestTime[local_8g].m = 99;
		sd.M_bestTime[local_8g].s = 59;
		sd.M_bestTime[local_8g].f = 59;
	}
	for (local_8g = 0; local_8g < 10; local_8g++)
	{
		sd.M_bestRing[local_8g] = 0;
	}
	MetalSaveDataInitSnowboardData(&sd);
	MetalSaveDataInitSandboardData(&sd);
	MetalSaveDataInitCartData(&sd);
	FUN_00554060(&sd);
	sd.M_emblem = 0;
	FUN_00554370(&sd);
	SaveData[0] = sd;
	ResetNumRing();
}

// FUNCTION: SADX 0x00553f00
void FUN_00553f00(struct SAVE_DATA *param_1)
{
	int local_8g;
	struct BEST3_SCORE *local_cg;
	for (local_8g = 0, local_cg = param_1->miniShooting; local_8g < 2; local_8g++, local_cg++)
	{
		*local_cg = DAT_0098acb0;
	}
	for (local_8g = 0, local_cg = param_1->miniShooting2; local_8g < 2; local_8g++, local_cg++)
	{
		*local_cg = DAT_0098aca4;
	}
}

// FUNCTION: SADX 0x00553fa0
void FUN_00553fa0(struct SAVE_DATA *param_1)
{
	int local_8g;
	struct BEST3_SCORE *local_cg;
	for (local_8g = 0, local_cg = &param_1->miniMole; local_8g < 1; local_8g++, local_cg++)
	{
		*local_cg = DAT_0098acbc;
	}
}

// FUNCTION: SADX 0x00554000
void FUN_00554000(struct SAVE_DATA *param_1)
{
	int local_8g;
	struct BEST3_TIME *local_cg;
	for (local_8g = 0, local_cg = param_1->bossGame; local_8g < 6; local_8g++, local_cg++)
	{
		*local_cg = DAT_0098acc8[local_8g];
	}
}

// FUNCTION: SADX 0x00554060
void FUN_00554060(struct SAVE_DATA *param_1)
{
	struct BEST3_TIME *local_8 = &param_1->M_bossGame;
	*local_8 = DAT_0098ad00;
}

// FUNCTION: SADX 0x00554090
void CreateSaveData()
{
	unsigned char local_58dg;
	struct SAVE_DATA sd;
	unsigned char local_5i;

	sd = SaveData[0];
	sd.totalTime = ulGlobalTimer;
	if (gu8flgPlayingMetalSonic != 0)
	{
		sd.charenge[6] = scNumPlayer;
	}
	else
	{
		SetDefaultNumPlayer();
		sd.charenge[plconv[GetPlayerNumber()]] = scNumPlayer;
	}
	local_58dg = GetPlayerNumber();
	if (local_58dg == 0)
	{
		if (gu8flgPlayingMetalSonic != 0)
		{
			local_58dg = 8;
		}
		else if (flgPlayingSuperSonic != 0)
		{
			local_58dg = 9;
		}
	}
	sd.lastPlayer = local_58dg;
	sd.lastStage = (short)DAT_05ccca0c;
	FUN_00554430(&sd);
	FUN_005544e0(&sd);
	FUN_00554590(&sd);
	FUN_00554690(&sd);
	FUN_005545d0(&sd);
	for (local_5i = 0; local_5i < 60; local_5i++)
	{
		sd.MissionData[local_5i] = DAT_05ccc9d0[local_5i];
	}
	sd.u32TotalRing = DAT_05ccca10;
	sd.vibration = gu8Vibration;
	FUN_00554370(&sd);
	SaveData[0] = sd;
}

// FUNCTION: SADX 0x00554220
void ExtractLoadData()
{
	struct SAVE_DATA sd;
	unsigned char local_5i;

	sd = SaveData[0];
	ulGlobalTimer = sd.totalTime;
	if (gu8flgPlayingMetalSonic != 0)
	{
		scNumPlayer = sd.charenge[6];
	}
	else
	{
		if (sd.lastPlayer > 7)
		{
			SetPlayerNumber(0);
		}
		else
		{
			SetPlayerNumber(sd.lastPlayer);
		}
		scNumPlayer = sd.charenge[plconv[GetPlayerNumber()]];
	}
	DAT_05ccca0c = sd.lastStage;
	FUN_00554770(&sd);
	FUN_005547f0(&sd);
	FUN_00554870(&sd);
	FUN_00554920(&sd);
	FUN_005548b0(&sd);
	for (local_5i = 0; local_5i < 60; local_5i++)
	{
		DAT_05ccc9d0[local_5i] = sd.MissionData[local_5i];
	}
	DAT_05ccca10 = sd.u32TotalRing;
	gu8Vibration = sd.vibration;
}

// FUNCTION: SADX 0x00554370
void FUN_00554370(struct SAVE_DATA *param_1)
{
	param_1->code = FUN_00554390((char *)param_1);
}

// FUNCTION: SADX 0x00554390
unsigned short FUN_00554390(char *param_1)
{
	unsigned short local_cn;
	unsigned int local_8w;
	int local_10;
	local_cn = 0xffff;
	for (local_8w = 4; local_8w < sizeof(struct SAVE_DATA); local_8w++)
	{
		local_cn ^= *(unsigned char *)(param_1 + local_8w);
		for (local_10 = 0; local_10 < 8; local_10++)
		{
			if (local_cn & 1)
			{
				local_cn = (local_cn >> 1) ^ 0x8408;
			}
			else
			{
				local_cn >>= 1;
			}
		}
	}
	local_cn = local_cn ^ 0xffff;
	return local_cn;
}

// FUNCTION: SADX 0x00554430
void FUN_00554430(struct SAVE_DATA *param_1)
{
	int local_8g;
	int local_10;
	int local_cj;
	for (local_8g = 0; local_8g < 0x200; local_8g = local_8g + 1)
	{
		if (local_8g % 8 == 0)
		{
			param_1->seqVars[local_8g / 8] = 0;
		}
		if (seqVars[local_8g] == 1)
		{
			local_10 = local_8g / 8;
			local_cj = 1 << (local_8g % 8);
			param_1->seqVars[local_10] |= local_cj;
		}
	}
}

// FUNCTION: SADX 0x005544e0
void FUN_005544e0(struct SAVE_DATA *param_1)
{
	int local_8g;
	int local_10;
	int local_cj;
	for (local_8g = 0; local_8g < 0x200; local_8g = local_8g + 1)
	{
		if (local_8g % 8 == 0)
		{
			param_1->evExecFlag[local_8g / 8] = 0;
		}
		if (evExecFlag[local_8g] == 1)
		{
			local_10 = local_8g / 8;
			local_cj = 1 << (local_8g % 8);
			param_1->evExecFlag[local_10] |= local_cj;
		}
	}
}

// FUNCTION: SADX 0x00554590
void FUN_00554590(struct SAVE_DATA *param_1)
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8++)
	{
		param_1->scPlayableFlag[local_8] = scPlayableFlag[local_8];
	}
}

// FUNCTION: SADX 0x005545d0
void FUN_005545d0(struct SAVE_DATA *param_1)
{
	int local_8g;
	int local_cg;
	for (local_8g = 0; local_8g < 8; local_8g = local_8g + 1)
	{
		for (local_cg = 0; local_cg < 0x2b; local_cg = local_cg + 1)
		{
			param_1->flgCompletedActionStage[local_8g][local_cg] = flgCompletedActionStage[local_8g][local_cg];
		}
	}
}

// FUNCTION: SADX 0x00554640
void FUN_00554640()
{
	if ((seqTable[2].time == 2) && (seqTable[2].seqno == 2) && (seqTable[2].sec == 7) && (seqTable[2].nextsec == 0) && (seqTable[2].stage == 0x2200))
	{
		seqTable[2].stage = 0x2100;
	}
}

// FUNCTION: SADX 0x00554690
void FUN_00554690(struct SAVE_DATA *param_1)
{
	int local_8;
	FUN_00554640();
	for (local_8 = 0; local_8 < 8; local_8++)
	{
		param_1->seqTable[local_8].time = seqTable[local_8].time;
		param_1->seqTable[local_8].seqno = seqTable[local_8].seqno;
		param_1->seqTable[local_8].sec = seqTable[local_8].sec;
		param_1->seqTable[local_8].nextsec = seqTable[local_8].nextsec;
		param_1->seqTable[local_8].stage = seqTable[local_8].stage;
		param_1->seqTable[local_8].destination = seqTable[local_8].destination;
	}
}

// FUNCTION: SADX 0x00554770
void FUN_00554770(struct SAVE_DATA *param_1)
{
	int local_8g;
	int local_cg;
	for (local_8g = 0; local_8g < 0x200; local_8g = local_8g + 1)
	{
		if (local_8g % 8 == 0)
		{
			local_cg = param_1->seqVars[local_8g / 8];
		}
		if (local_cg & 1)
		{
			seqVars[local_8g] = 1;
		}
		else
		{
			seqVars[local_8g] = 0;
		}
		local_cg = local_cg >> 1;
	}
}

// FUNCTION: SADX 0x005547f0
void FUN_005547f0(struct SAVE_DATA *param_1)
{
	int local_8g;
	int local_cg;
	for (local_8g = 0; local_8g < 0x200; local_8g = local_8g + 1)
	{
		if (local_8g % 8 == 0)
		{
			local_cg = param_1->evExecFlag[local_8g / 8];
		}
		if (local_cg & 1)
		{
			evExecFlag[local_8g] = 1;
		}
		else
		{
			evExecFlag[local_8g] = 0;
		}
		local_cg = local_cg >> 1;
	}
}

// FUNCTION: SADX 0x00554870
void FUN_00554870(struct SAVE_DATA *param_1)
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8++)
	{
		scPlayableFlag[local_8] = param_1->scPlayableFlag[local_8];
	}
}

// FUNCTION: SADX 0x005548b0
void FUN_005548b0(struct SAVE_DATA *param_1)
{
	int local_8g;
	int local_cg;
	for (local_8g = 0; local_8g < 8; local_8g++)
	{
		for (local_cg = 0; local_cg < 43; local_cg++)
		{
			flgCompletedActionStage[local_8g][local_cg] = param_1->flgCompletedActionStage[local_8g][local_cg];
		}
	}
}

// FUNCTION: SADX 0x00554920
void FUN_00554920(struct SAVE_DATA *param_1)
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8++)
	{
		seqTable[local_8].time = param_1->seqTable[local_8].time;
		seqTable[local_8].seqno = param_1->seqTable[local_8].seqno;
		seqTable[local_8].sec = param_1->seqTable[local_8].sec;
		seqTable[local_8].nextsec = param_1->seqTable[local_8].nextsec;
		seqTable[local_8].stage = param_1->seqTable[local_8].stage;
		seqTable[local_8].destination = param_1->seqTable[local_8].destination;
	}
	FUN_00554640();
}
