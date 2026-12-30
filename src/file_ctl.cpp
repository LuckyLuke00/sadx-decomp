#include "decls.h"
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

// STUB: SADX 0x004cf5e0
void LoadPlayerMotionData(long PlayerNo)
{
}

// FUNCTION: SADX 0x004cfb60
long NeonuLoadTexture(struct NJS_TEXLIST *pTexlist)
{
	gu8FrameRecalcFlag = 1;
	return njLoadTexture(pTexlist);
}
