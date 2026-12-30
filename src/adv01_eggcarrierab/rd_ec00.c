#include "decls.h"
extern int flg_transform[8];
extern unsigned char seqVars[512];

// GLOBAL: SADX 0x060b8258
static struct task *TaskPointerTable[4];

// FUNCTION: SADX 0x00692b90
void FUN_00692b90(struct task *param_1)
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Adv01AB[local_8][ClipLevel];
	gClipSky = pClipSky_Adv01AB[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Adv01AB[local_8][ClipLevel];
	gSkyScale = pScale_Adv01AB[local_8][ClipLevel];
}

// FUNCTION: SADX 0x00692c40
void FUN_00692c40(void)
{
	int var1;

	for (var1 = 0; var1 < 4; var1++)
	{
		if (TaskPointerTable[var1] != 0)
		{
			DestroyTask(TaskPointerTable[var1]);
			TaskPointerTable[var1] = 0;
		}
	}
}

// FUNCTION: SADX 0x00692ca0
void ec_bgmcontrol(struct task *tp)
{
	struct taskwk *var1;

	var1 = tp->twp;
	if (slEventBossName == -1)
	{
		var1->wtimer--;
		if ((short)var1->wtimer < 0)
		{
			if (dsCheckBGMActive())
			{
				RoundBGM_Play(var1->mode);
			}
			DestroyTask(tp);
		}
	}
}

// FUNCTION: SADX 0x00692ce0
void colli_passage(struct task *tp)
{
	struct taskwk *var1;
	var1 = tp->twp;
	if (var1->mode == 0)
	{
		if (CheckCollisionCylinderP(&pos_passage, 50.0f, 30.0f) == 1)
		{
			SetEntranceNumber(1);
			SeqChangeStage(0x1d, 3);
			var1->mode = 1;
		}
	}
}

// FUNCTION: SADX 0x00692d30
int lift_active()
{
	switch (GetPlayerNumber())
	{
		case 0:
			return seqVars[144];
		case 2:
			return seqVars[207];
		case 3:
			return seqVars[267];
		case 5:
			return seqVars[329];
		case 6:
			return seqVars[391];
		case 7:
			return seqVars[456];
	}
	return 0;
}

// FUNCTION: SADX 0x00692da0
void FUN_00692da0()
{
	int var1 = flg_transform[GetPlayerNumber()];
	seqVars[var1] = (seqVars[var1] == 0);
}

// FUNCTION: SADX 0x00693060
long LoadMapEC(unsigned short act)
{
	switch (act)
	{
	case 0:
		texLoadTexturePvmFile("map_ec_b", &texlist_mapEC);
		break;
	case 1:
	case 2:
		texLoadTexturePvmFile("map_ec_a", &texlist_mapEC);
		break;
	case 3:
	case 4:
	case 5:
		if (SeqCheckFlag(flg_transform[GetPlayerNumber()]))
			texLoadTexturePvmFile("map_ec_a", &texlist_mapEC);
		else
			texLoadTexturePvmFile("map_ec_b", &texlist_mapEC);
		break;
	default:
		return 0;
	}
	FUN_004b6460(&texlist_mapEC, "mapEC");
	return 1;
}

// FUNCTION: SADX 0x006930f0
void DestroyMapEC(unsigned short act)
{
	FUN_004b6520((int)&texlist_mapEC);
	late_ReleaseTexture(&texlist_mapEC);
}

// STUB: SADX 0x00693110
int FUN_00693110(float *param_1)
{
	return (int)0;
}
