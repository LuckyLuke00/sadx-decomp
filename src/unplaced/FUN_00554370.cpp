#include "decls.h"
extern signed char scPlayableFlag[8];
extern unsigned char seqVars[512];
extern struct SEQUENCE seqTable[];
extern char flgCompletedActionStage[8][43];

// STUB: SADX 0x00554370
void FUN_00554370(unsigned short *param_1)
{
}

// STUB: SADX 0x00554390
unsigned short FUN_00554390(char *param_1)
{
	return (unsigned short)0;
}

// FUNCTION: SADX 0x00554430
void FUN_00554430(int param_1)
{
	int local_8g;
	int local_10;
	int local_cj;
	for (local_8g = 0; local_8g < 0x200; local_8g = local_8g + 1)
	{
		if (local_8g % 8 == 0)
		{
			*((char *)param_1 + local_8g / 8 + 0x260) = 0;
		}
		if (seqVars[local_8g] == 1)
		{
			local_10 = local_8g / 8;
			local_cj = 1 << (local_8g % 8);
			*((char *)param_1 + local_10 + 0x260) |= local_cj;
		}
	}
}

// FUNCTION: SADX 0x005544e0
void FUN_005544e0(char *param_1)
{
	int local_8g;
	int local_10;
	int local_cj;
	for (local_8g = 0; local_8g < 0x200; local_8g = local_8g + 1)
	{
		if (local_8g % 8 == 0)
		{
			*(char *)(param_1 + local_8g / 8 + 0x2a0) = 0;
		}
		if (evExecFlag[local_8g] == 1)
		{
			local_10 = local_8g / 8;
			local_cj = 1 << (local_8g % 8);
			*(char *)(param_1 + local_10 + 0x2a0) |= local_cj;
		}
	}
}

// FUNCTION: SADX 0x00554590
void FUN_00554590(char *param_1)
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8++)
	{
		*(char *)(param_1 + local_8 + 0x2e0) = scPlayableFlag[local_8];
	}
}

// FUNCTION: SADX 0x005545d0
void FUN_005545d0(char *param_1)
{
	int local_8g;
	int local_cg;
	for (local_8g = 0; local_8g < 8; local_8g = local_8g + 1)
	{
		for (local_cg = 0; local_cg < 0x2b; local_cg = local_cg + 1)
		{
			param_1[local_8g * 0x2b + local_cg + 0x348] = flgCompletedActionStage[local_8g][local_cg];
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

// FUNCTION: SADX 0x00554770
void FUN_00554770(int param_1)
{
	int local_8g;
	int local_cg;
	for (local_8g = 0; local_8g < 0x200; local_8g = local_8g + 1)
	{
		if (local_8g % 8 == 0)
		{
			local_cg = *(char *)((char *)param_1 + local_8g / 8 + 0x260);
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
void FUN_005547f0(char *param_1)
{
	int local_8g;
	int local_cg;
	for (local_8g = 0; local_8g < 0x200; local_8g = local_8g + 1)
	{
		if (local_8g % 8 == 0)
		{
			local_cg = (char)*(param_1 + local_8g / 8 + 0x2a0);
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
void FUN_00554870(char *param_1)
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8++)
	{
		scPlayableFlag[local_8] = param_1[local_8 + 0x2e0];
	}
}

// STUB: SADX 0x005548b0
void FUN_005548b0(char *param_1)
{
}
