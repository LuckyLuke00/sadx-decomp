#include "decls.h"
#include "advertise.h"
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <shlobj.h>
#include <windows.h>
extern char *JimakuPanel003[5];
extern char *JimakuPanel004[5];
extern char *JimakuPanel002[5];
extern char *JimakuPanel005[5];
extern char *JimakuPanel006[5];
void DialogJimakuInit();
void DialogJimakuPut(char *str);
extern long Language;
int FUN_00502cd0();
extern int loop_count_count;
extern volatile int gu32loop_count;
extern struct _LIST_DATA *listData;
extern char *DAT_05cc3564;
extern unsigned char DAT_05cc3560;
extern unsigned char DAT_05cc3568;
extern int DAT_05cc356c;
extern unsigned char DAT_05cc3570;
int FUN_00503160();

// GLOBAL: SADX 0x025ddb80
static char *JimakuPanel001[5];

extern char DAT_060ee900[260];
extern unsigned char SaveRetry;
extern signed char SaveOK;
extern unsigned char FirstCreateFlag;
extern unsigned char DAT_05cc3634;
void *_SOCMalloc(unsigned int param_1, const char *param_2, int param_3);
void _SOCFree(void *param_1, const char *param_2, int param_3);
bool FUN_004194f0(const std::string& param_1);
void FUN_00554370(struct SAVE_DATA *param_1);
void SOCDrawNowSaving(int param_1);

// FUNCTION: SADX 0x00502ac0
void DialogJimakuProcSR(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel001[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel002[Language]);
		break;
	}
}

// FUNCTION: SADX 0x00502b20
void DialogJimakuProcSRC(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel001[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel002[Language]);
		break;
	case 2:
		DialogJimakuPut(JimakuPanel003[Language]);
		break;
	}
}

// FUNCTION: SADX 0x00502b90
void DialogJimakuProcSRF(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel001[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel002[Language]);
		break;
	case 2:
		DialogJimakuPut(JimakuPanel004[Language]);
		break;
	}
}

// FUNCTION: SADX 0x00502c00
void DialogJimakuProcYN(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel005[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel006[Language]);
		break;
	}
}

// FUNCTION: SADX 0x00502c60
void DialogJimakuProcYNS(struct DDlgType *ddltype)
{
	DialogJimakuInit();
	switch (ddltype->Csr)
	{
	case 0:
		DialogJimakuPut(JimakuPanel005[Language]);
		break;
	case 1:
		DialogJimakuPut(JimakuPanel006[Language]);
		break;
	case 2:
		DialogJimakuPut(JimakuPanel002[Language]);
		break;
	}
}

// DIFF: frame: the original frame has 4 more bytes; their source is unknown.
// FUNCTION: SADX 0x00502cd0
int FUN_00502cd0()
{
	bool local_279;
	struct _LIST_DATA *local_278;
	char local_250g[260];
	unsigned short local_144;
	unsigned short local_140;
	LPITEMIDLIST local_13ci;
	char local_138j[260];

	local_279 = false;
	if (SHGetSpecialFolderLocation(0, CSIDL_PERSONAL, &local_13ci) >= 0)
	{
		if (SHGetPathFromIDListA(local_13ci, local_138j))
		{
			sprintf(local_250g, "%s\\SEGA\\Sonic Adventure DX\\SAVEDATA", local_138j);
		}
		CoTaskMemFree(local_13ci);
	}
	if (GB_vmsdisable != 0)
	{
		return -1;
	}
	if (listData != NULL)
	{
		local_278 = listData;
		local_140 = DAT_05cc3560;
		CreateInitData();
		for (local_144 = 0; local_144 < local_140; local_144++)
		{
			local_278 = (struct _LIST_DATA *)local_278->next;
		}
		sprintf(DAT_060ee900, "%s\\%s", local_250g, local_278->name);
	}
	else
	{
		sprintf(DAT_060ee900, "%s\\%s", local_250g, DAT_05cc3564);
	}
	SOCFile local_274;
	if (!local_274.Open(DAT_060ee900, 1))
	{
		return -1;
	}
	local_274.Read(SaveData, sizeof(struct SAVE_DATA), NULL);
	return local_279;
}

// FUNCTION: SADX 0x00502f00
int dsVMSLoadGame()
{
	int local_8;
	local_8 = FUN_00502cd0();
	return local_8;
}

// FUNCTION: SADX 0x005030d0
int dsVMSCheckGame()
{
	return 0xf;
}

// FUNCTION: SADX 0x005030e0
int FUN_005030e0()
{
	return 1;
}

// FUNCTION: SADX 0x005030f0
void InitGCMemocaState()
{
	DAT_05cc3560 = 1;
	DAT_05cc3568 = 0;
	DAT_05cc356c = 0;
	DAT_05cc3570 = 0;
	DAT_05cc3564 = NULL;
}

// FUNCTION: SADX 0x00503120
void l_edit_Init()
{
	loop_count_count = 0;
	gu32loop_count = 0;
	if (listData != 0)
	{
		ReleaseLineList();
	}
}

// FUNCTION: SADX 0x00503150
void SaveMissionData()
{
	FUN_00503160();
}

// DIFF: frame: the original frame has 8 more bytes; their source is unknown.
// FUNCTION: SADX 0x00503160
int FUN_00503160()
{
	unsigned long local_2b0;
	struct _LIST_DATA *local_2ac;
	char *local_2a8;
	unsigned char local_2a1;
	char local_2a0j[260];
	SOCFile *local_198v;
	LPITEMIDLIST local_194;
	char local_190j[260];

	local_2a1 = 1;
	SaveRetry = 0;
	SaveOK = 0;
	if (GB_vmsdisable != 0)
	{
		return -1;
	}
	if (SaveCount > 4)
	{
		now_saving = 0;
		SaveReady = 0;
		SaveExecFlag = 0;
		AlertFlag = 0;
		SaveCount = 0;
	}
	if (SHGetSpecialFolderLocation(0, CSIDL_PERSONAL, &local_194) >= 0)
	{
		if (SHGetPathFromIDListA(local_194, local_190j))
		{
			sprintf(local_2a0j, "%s\\SEGA", local_190j);
			FUN_004194f0(local_2a0j);
			sprintf(local_2a0j, "%s\\SEGA\\Sonic Adventure DX\\", local_190j);
			FUN_004194f0(local_2a0j);
			sprintf(local_2a0j, "%s\\SEGA\\Sonic Adventure DX\\SAVEDATA\\", local_190j);
		}
		CoTaskMemFree(local_194);
	}
	FUN_004194f0(local_2a0j);
	if (DAT_05cc3634 == 0)
	{
		CreateSaveData();
	}
	if (FirstCreateFlag != 0)
	{
		FirstCreateFlag = 0;
		if (DAT_05cc3568 > 98)
		{
			return 0;
		}
		local_2ac = (struct _LIST_DATA *)listData->next;
		local_2a8 = (char *)_SOCMalloc(260, "..\\..\\src\\l_edit.cpp", 1512);
		sprintf(local_2a8, "SonicAdventure%02d.snc", local_2a1);
		while (true)
		{
			if (local_2ac == NULL)
			{
				break;
			}
			if (_stricmp(local_2a8, local_2ac->name) == 0)
			{
				local_2ac = (struct _LIST_DATA *)listData->next;
				local_2a1++;
				if (local_2a1 > 99)
				{
					_SOCFree(local_2a8, "..\\..\\src\\l_edit.cpp", 1525);
					return 0;
				}
				sprintf(local_2a8, "SonicAdventure%02d.snc", local_2a1);
			}
			else
			{
				local_2ac = (struct _LIST_DATA *)local_2ac->next;
			}
		}
		if (DAT_05cc3564 != NULL)
		{
			_SOCFree(DAT_05cc3564, "..\\..\\src\\l_edit.cpp", 1535);
			DAT_05cc3564 = NULL;
		}
		DAT_05cc3564 = (char *)_SOCMalloc(260, "..\\..\\src\\l_edit.cpp", 1538);
		DAT_05cc3568 = DAT_05cc3568 + 1;
		DAT_05cc3560 = local_2a1;
		sprintf(DAT_05cc3564, "SonicAdventure%02d.snc", local_2a1);
		sprintf(local_2a8, "%sSonicAdventure%02d.snc", local_2a0j, local_2a1);
	}
	else
	{
		local_2a8 = (char *)_SOCMalloc(260, "..\\..\\src\\l_edit.cpp", 1546);
		sprintf(local_2a8, "%s%s", local_2a0j, DAT_05cc3564);
	}
	FUN_00503710((struct _SYSTEMTIME *)&SaveData[0].m_LastWritenTime);
	FUN_00554370(SaveData);
	local_198v = new SOCFile();
	local_198v->Open(local_2a8, 0);
	local_2b0 = 0;
	local_198v->Write(SaveData, sizeof(struct SAVE_DATA), &local_2b0);
	DAT_05cc3570 = 0;
	input_init();
	SaveCount = 0;
	now_saving = 0;
	SaveRetry = 0;
	SaveReady = 0;
	SaveExecFlag = 0;
	AlertFlag = 0;
	delete local_198v;
	local_198v = NULL;
	_SOCFree(local_2a8, "..\\..\\src\\l_edit.cpp", 1576);
	SaveOK = 1;
	SOCDrawNowSaving(1000);
	return 0;
}

// FUNCTION: SADX 0x00503710
inline void FUN_00503710(struct _SYSTEMTIME *param_1)
{
	time_t local_14;
	struct tm *local_8g;

	local_14 = time(0);
	local_8g = localtime(&local_14);
	param_1->wYear = local_8g->tm_year + 1900;
	param_1->wMonth = local_8g->tm_mon + 1;
	param_1->wDay = local_8g->tm_mday;
	param_1->wHour = local_8g->tm_hour;
	param_1->wMinute = local_8g->tm_min;
	param_1->wSecond = local_8g->tm_sec;
	param_1->wDayOfWeek = local_8g->tm_wday;
}
