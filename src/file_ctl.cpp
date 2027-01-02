#include "decls.h"
#include <windows.h>
#include "advertise.h"
extern "C" char *strcat(char *param_1, const char *param_2);
extern "C" char *strcpy(char *param_1, const char *param_2);
void LoadSetFile(char *pcFileName, unsigned long u32SetType);
extern struct _OBJ_CAMERAENTRYTABLE *gpvCamData[];
extern unsigned char flgPlayingSuperSonic;
extern unsigned long *pNumEditEntry;
extern struct _OBJ_EDITENTRY *___objEditEntry;
extern struct _OBJ_EDITTABLE *gpvSetData[];
extern unsigned char gu8FrameRecalcFlag;
extern void (*___epilogfunc)();
void LoadCamFile(char *pcFileName, unsigned long u32CamType);

// FUNCTION: SADX 0x004cde50
void ReleaseModule(unsigned long u32ModuleType)
{
	if (u32ModuleType == 0)
	{
		ReleaseSetFile();
		ReleaseCamFile();
	}
	if (u32ModuleType == 5)
	{
		if (___epilogfunc == ReleaseMissionObject)
		{
			return;
		}
	}
	if (___epilogfunc != 0)
	{
		(*___epilogfunc)();
	}
	___epilogfunc = 0;
}

// FUNCTION: SADX 0x004cdea0
int LoadFile(char *fname, void *buff)
{
	char pathname[260];
	unsigned long local_144;
	unsigned long local_148i;

	wsprintfA(pathname, "SYSTEM\\%s", fname);
	gu8FrameRecalcFlag = 1;
	SOCFile *local_38 = new SOCFile();
	bool local_31o = local_38->Open(pathname, 1);
	if (local_31o)
	{
		local_148i = 0;
		local_144 = local_38->GetSize();
		if (!local_38->Read(buff, local_144, &local_148i))
		{
			delete local_38;
			return -1;
		}
		delete local_38;
		return 0;
	}
	else
	{
		delete local_38;
		return -1;
	}
}

// FUNCTION: SADX 0x004ce110
int LoadFileWithMalloc(char *pcFileName, void **pBuff)
{
	char pathname[260];
	unsigned long local_144;
	unsigned long local_148i;

	gu8FrameRecalcFlag = 1;
	wsprintfA(pathname, "SYSTEM\\%s", pcFileName);
	SOCFile *local_38 = new SOCFile();
	bool local_31o = local_38->Open(pathname, 1);
	if (local_31o)
	{
		local_144 = local_38->GetSize();
		*pBuff = syCalloc(1, local_38->GetSize());
		local_148i = 0;
		if (!local_38->Read(*pBuff, local_38->GetSize(), &local_148i))
		{
			delete local_38;
			return -1;
		}
		delete local_38;
		return 0;
	}
	else
	{
		delete local_38;
		return -1;
	}
}

// FUNCTION: SADX 0x004ce3a0
void ReleaseSetFile()
{
	unsigned int local_8;

	___OutputDebugString("ReleaseSetFile\n");
	pNumEditEntry = 0;
	___objEditEntry = 0;
	for (local_8 = 0; local_8 <= 5; local_8++)
	{
		if (gpvSetData[local_8] != 0)
		{
			syFree((void *)gpvSetData[local_8]);
			gpvSetData[local_8] = 0;
		}
	}
}

// FUNCTION: SADX 0x004ce420
char *GetFnamesPlayerStr()
{
	if (flgPlayingSuperSonic)
	{
		return last_initial;
	}
	else
	{
		return characterinitial[GetPlayerNumber()];
	}
}

// FUNCTION: SADX 0x004ce450
void ReleaseCamFile()
{
	unsigned int local_8;

	___OutputDebugString("ReleaseCamFile\n");
	for (local_8 = 0; local_8 <= 5; local_8++)
	{
		if (gpvCamData[local_8] != 0)
		{
			syFree((void *)gpvCamData[local_8]);
			gpvCamData[local_8] = 0;
		}
	}
}

// FUNCTION: SADX 0x004ce4b0
void LoadSubPrg_TEST()
{
	unsigned short local_8;

	local_8 = (ssStageNumber << 8 | ssActNumber) >> 8;
	if (ulGlobalMode == 0xa)
	{
		FUN_004c39c0("mission.rel", 9);
		___epilogfunc = ReleaseMissionObject;
	}
	switch (local_8)
	{
	case 0:
		FUN_004c39c0("Stg00.rel", 0);
		LoadSetFile("0000", 0);
		LoadSetFile("0001", 1);
		LoadCamFile("0000", 0);
		break;
	case 1:
		FUN_004c39c0("_Stg01.rel", 0);
		LoadSetFile("0100", 0);
		LoadSetFile("0101", 1);
		LoadSetFile("0102", 2);
		LoadCamFile("0100", 0);
		LoadCamFile("0101", 1);
		LoadCamFile("0102", 2);
		break;
	case 2:
		FUN_004c39c0("_Stg02.rel", 0);
		LoadSetFile("0200", 0);
		LoadSetFile("0201", 1);
		LoadSetFile("0202", 2);
		LoadCamFile("0200", 0);
		LoadCamFile("0201", 1);
		LoadCamFile("0202", 2);
		break;
	case 3:
		FUN_004c39c0("_Stg03.rel", 0);
		LoadSetFile("0300", 0);
		LoadSetFile("0301", 1);
		LoadSetFile("0302", 2);
		LoadCamFile("0300", 0);
		LoadCamFile("0301", 1);
		LoadCamFile("0302", 2);
		break;
	case 4:
		FUN_004c39c0("_Stg04.rel", 0);
		LoadSetFile("0400", 0);
		LoadSetFile("0401", 1);
		LoadSetFile("0402", 2);
		LoadCamFile("0400", 0);
		LoadCamFile("0401", 1);
		LoadCamFile("0402", 2);
		break;
	case 5:
		FUN_004c39c0("_Stg05.rel", 0);
		LoadSetFile("0500", 0);
		LoadSetFile("0501", 1);
		LoadSetFile("0502", 2);
		LoadCamFile("0500", 0);
		LoadCamFile("0501", 1);
		LoadCamFile("0502", 2);
		break;
	case 6:
		InitIntSkyDeck();
		FUN_004c39c0("_Stg06.rel", 0);
		LoadSetFile("0600", 0);
		LoadSetFile("0601", 1);
		LoadSetFile("0602", 2);
		LoadCamFile("0600", 0);
		LoadCamFile("0601", 1);
		LoadCamFile("0602", 2);
		break;
	case 7:
		FUN_004c39c0("_Stg07.rel", 0);
		LoadSetFile("0700", 0);
		LoadSetFile("0701", 1);
		LoadSetFile("0702", 2);
		LoadCamFile("0700", 0);
		LoadCamFile("0701", 1);
		LoadCamFile("0702", 2);
		break;
	case 8:
		FUN_004c39c0("_Stg08.rel", 0);
		LoadSetFile("0800", 0);
		LoadSetFile("0801", 1);
		LoadSetFile("0802", 2);
		LoadSetFile("0803", 3);
		LoadCamFile("0800", 0);
		LoadCamFile("0801", 1);
		LoadCamFile("0802", 2);
		LoadCamFile("0803", 3);
		break;
	case 9:
		InitInitCasino();
		FUN_004c39c0("_Stg09.rel", 0);
		LoadSetFile("0900", 0);
		LoadSetFile("0901", 1);
		LoadSetFile("0902", 2);
		LoadSetFile("0903", 3);
		LoadCamFile("0900", 0);
		LoadCamFile("0901", 1);
		LoadCamFile("0902", 2);
		LoadCamFile("0903", 3);
		break;
	case 0xa:
		FUN_004c39c0("_Stg10.rel", 0);
		LoadSetFile("1000", 0);
		LoadSetFile("1001", 1);
		LoadSetFile("1002", 2);
		LoadSetFile("1003", 3);
		LoadCamFile("1000", 0);
		LoadCamFile("1001", 1);
		LoadCamFile("1002", 2);
		LoadCamFile("1003", 3);
		break;
	case 0xc:
		InitInitShelter();
		FUN_004c39c0("_Stg12.rel", 0);
		LoadSetFile("1200", 0);
		LoadSetFile("1201", 1);
		LoadSetFile("1202", 2);
		LoadSetFile("1203", 3);
		LoadCamFile("1200", 0);
		LoadCamFile("1201", 1);
		LoadCamFile("1202", 2);
		LoadCamFile("1203", 3);
		break;
	case 0xf:
		FUN_004c39c0("b_chaos0.rel", 0);
		LoadSetFile("1500", 0);
		LoadCamFile("0000", 0);
		break;
	case 0x10:
		FUN_004c39c0("b_chaos2.rel", 0);
		LoadSetFile("1600", 0);
		LoadCamFile("0000", 0);
		break;
	case 0x11:
		FUN_004c39c0("b_chaos4.rel", 0);
		LoadSetFile("1700", 0);
		LoadCamFile("0000", 0);
		break;
	case 0x12:
		FUN_004c39c0("_B_chaos6.rel", 0);
		LoadSetFile("1800", 0);
		LoadSetFile("1801", 1);
		LoadCamFile("0000", 0);
		break;
	case 0x13:
		FUN_004c39c0("_B_chaos7.rel", 0);
		LoadSetFile("1900", 0);
		LoadCamFile("1900", 0);
		FUN_004c39c0("TIKAL_PROG.rel", 8);
		break;
	case 0x14:
		FUN_004c39c0("b_egm1.rel", 0);
		LoadSetFile("egm1", 0);
		LoadCamFile("0000", 0);
		break;
	case 0x15:
		FUN_004c39c0("b_egm2.rel", 0);
		LoadSetFile("egm2", 0);
		LoadCamFile("0000", 0);
		break;
	case 0x16:
		FUN_004c39c0("b_egm3.rel", 0);
		LoadSetFile("egm3", 0);
		LoadCamFile("0000", 0);
		break;
	case 0x17:
		_boss_robo_prolog();
		FUN_004c39c0("b_robo.rel", 0);
		LoadSetFile("zero", 0);
		LoadCamFile("0000", 0);
		break;
	case 0x18:
		FUN_004c39c0("b_e101.rel", 0);
		LoadSetFile("e101", 0);
		LoadCamFile("0000", 0);
		break;
	case 0x19:
		_boss_e101_r_prolog();
		FUN_004c39c0("b_e101_r.rel", 0);
		LoadSetFile("e101r", 0);
		LoadCamFile("0000", 0);
		break;
	case 0x1a:
	case 0x1b:
	case 0x1c:
		FUN_004c39c0("_Adv00.rel", 0);
		if (mesdatareserve == 0)
		{
			mesdatareserve = (char *)syMalloc(0xc000);
		}
		LoadSetFile("SS00", 0);
		LoadSetFile("SS01", 1);
		LoadSetFile("SS02", 2);
		LoadSetFile("SS03", 3);
		LoadSetFile("SS04", 4);
		LoadSetFile("SS05", 5);
		LoadCamFile("SS00", 0);
		LoadCamFile("SS01", 1);
		LoadCamFile("SS02", 2);
		LoadCamFile("SS03", 3);
		LoadCamFile("SS04", 4);
		LoadCamFile("SS05", 5);
		break;
	case 0x1d:
		FUN_004c39c0("adv01obj.rel", 0);
		FUN_004c39c0("_Adv0100.rel", 1);
		if (mesdatareserve == 0)
		{
			mesdatareserve = (char *)syMalloc(0xc000);
		}
		LoadSetFile("EC00", 0);
		LoadSetFile("EC01", 1);
		LoadSetFile("EC02", 2);
		LoadSetFile("EC03", 3);
		LoadSetFile("EC04", 4);
		LoadSetFile("EC05", 5);
		LoadCamFile("EC00", 0);
		LoadCamFile("EC01", 1);
		LoadCamFile("EC02", 2);
		LoadCamFile("EC03", 3);
		LoadCamFile("EC04", 4);
		LoadCamFile("EC05", 5);
		break;
	case 0x20:
		FUN_004c39c0("adv01obj.rel", 0);
		FUN_004c39c0("_Adv0130.rel", 1);
		if (mesdatareserve == 0)
		{
			mesdatareserve = (char *)syMalloc(0xc000);
		}
		LoadSetFile("EC30", 0);
		LoadSetFile("EC31", 1);
		LoadSetFile("EC32", 2);
		LoadSetFile("EC33", 3);
		LoadSetFile("EC34", 4);
		LoadSetFile("EC35", 5);
		LoadCamFile("EC30", 0);
		LoadCamFile("EC31", 1);
		LoadCamFile("EC32", 2);
		LoadCamFile("EC33", 3);
		LoadCamFile("EC34", 4);
		LoadCamFile("EC35", 5);
		break;
	case 0x21:
		FUN_004c39c0("_Adv02.rel", 0);
		if (mesdatareserve == 0)
		{
			mesdatareserve = (char *)syMalloc(0xc000);
		}
		LoadSetFile("MR00", 0);
		LoadSetFile("MR01", 1);
		LoadSetFile("MR02", 2);
		LoadSetFile("MR03", 3);
		LoadCamFile("MR00", 0);
		LoadCamFile("MR01", 1);
		LoadCamFile("MR02", 2);
		LoadCamFile("MR03", 3);
		break;
	case 0x22:
		FUN_004c39c0("_Adv03.rel", 0);
		if (mesdatareserve == 0)
		{
			mesdatareserve = (char *)syMalloc(0xc000);
		}
		LoadSetFile("Past00", 0);
		LoadSetFile("Past01", 1);
		LoadSetFile("Past02", 2);
		LoadCamFile("Past00", 0);
		LoadCamFile("Past01", 1);
		LoadCamFile("Past02", 2);
		FUN_004c39c0("TIKAL_PROG.rel", 8);
		break;
	case 0x23:
		FUN_004c39c0("_Minicart.rel", 0);
		LoadSetFile("MCart00", 0);
		LoadSetFile("MCart01", 1);
		LoadSetFile("MCart02", 2);
		LoadSetFile("MCart03", 3);
		LoadSetFile("MCart04", 4);
		LoadSetFile("MCart05", 5);
		LoadCamFile("MCart00", 0);
		LoadCamFile("MCart01", 1);
		LoadCamFile("MCart02", 2);
		LoadCamFile("MCart03", 3);
		LoadCamFile("MCart04", 4);
		LoadCamFile("MCart05", 5);
		break;
	case 0x24:
		FUN_004c39c0("_Shooting.rel", 0);
		LoadSetFile("Sht1", 0);
		LoadCamFile("Sht1", 0);
		break;
	case 0x25:
		FUN_004c39c0("_Shooting.rel", 0);
		LoadSetFile("Sht2", 0);
		LoadCamFile("Sht2", 0);
		break;
	case 0x26:
		FUN_004c39c0("sboard.rel", 0);
		if (GetPlayerNumber() == 0 || GetPlayerNumber() == 2)
		{
			FUN_004c39c0("s_sbmot.rel", 7);
			FUN_004c39c0("m_sbmot.rel", 6);
		}
		LoadSetFile("SBoard00", 0);
		LoadSetFile("SBoard01", 1);
		LoadCamFile("SBoard00", 0);
		LoadCamFile("SBoard01", 1);
		break;
	case 0x27:
	case 0x28:
	case 0x29:
	case 0x2a:
		FUN_004c39c0("ChaoMain.rel", 0);
		_al_stage_prolog();
		LoadCamFile("Garden00", 0);
		FUN_005b5aa0();
		break;
	default:
		while (1)
		{
			___OutputDebugString("Nothin' Module\x81" "E\xa5Set\x81" "E\xa5" "Cam\n");
		}
	}
	Init_objCameraEntryTable(local_8);
	Init_objEditTable(local_8);
	gu8FrameRecalcFlag = 1;
}

// FUNCTION: SADX 0x004cf3a0
void LoadSetFile(char *pcFileName, unsigned long u32SetType)
{
	char aFileName[32];
	char *local_8g;

	if (u32SetType == 0)
	{
		ReleaseSetFile();
	}
	local_8g = GetFnamesPlayerStr();
	strcpy(aFileName, "set");
	strcat(aFileName, pcFileName);
	strcat(aFileName, local_8g);
	strcat(aFileName, ".bin");
	if (LoadFileWithMalloc(aFileName, (void **)&gpvSetData[u32SetType]) == -1)
	{
		if (gpvSetData[u32SetType] != 0)
		{
			syFree((void *)gpvSetData[u32SetType]);
		}
		local_8g = characterinitial[0];
		strcpy(aFileName, "set");
		strcat(aFileName, pcFileName);
		strcat(aFileName, local_8g);
		strcat(aFileName, ".bin");
		LoadFileWithMalloc(aFileName, (void **)&gpvSetData[u32SetType]);
	}
}

// FUNCTION: SADX 0x004cf4c0
void LoadCamFile(char *pcFileName, unsigned long u32CamType)
{
	char aFileName[32];
	char *local_8g;

	if (u32CamType == 0)
	{
		ReleaseCamFile();
	}
	local_8g = characterinitial[GetPlayerNumber()];
	strcpy(aFileName, "cam");
	strcat(aFileName, pcFileName);
	strcat(aFileName, local_8g);
	strcat(aFileName, ".bin");
	if (LoadFileWithMalloc(aFileName, (void **)&gpvCamData[u32CamType]) == -1)
	{
		if (gpvCamData[u32CamType] != 0)
		{
			syFree((void *)gpvCamData[u32CamType]);
		}
		local_8g = characterinitial[0];
		strcpy(aFileName, "cam");
		strcat(aFileName, pcFileName);
		strcat(aFileName, local_8g);
		strcat(aFileName, ".bin");
		LoadFileWithMalloc(aFileName, (void **)&gpvCamData[u32CamType]);
	}
}

// FUNCTION: SADX 0x004cf5e0
void LoadPlayerMotionData(long PlayerNo)
{
	switch (PlayerNo)
	{
	case 0:
	case 2:
		FUN_004c39c0("s_mot.rel", 4);
		_sonicmot_init();
		return;
	case 7:
		FUN_004c39c0("b_mot.rel", 4);
		_bigmot_init();
		return;
	case 5:
		FUN_004c39c0("a_mot.rel", 4);
		return;
	case 3:
		FUN_004c39c0("k_mot.rel", 4);
		_knucklesmot_init();
		return;
	case 6:
		FUN_004c39c0("e_mot.rel", 4);
		return;
	}
	while (1)
	{
		___OutputDebugString("Nothin' Motion\n");
	}
}

// FUNCTION: SADX 0x004cfb60
long NeonuLoadTexture(struct NJS_TEXLIST *pTexlist)
{
	gu8FrameRecalcFlag = 1;
	return njLoadTexture(pTexlist);
}
