#include "decls.h"
extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
extern struct AL_RACE_INFO RaceInfo;

// FUNCTION: SADX 0x00443af0
void AL_InitRaceInfo()
{
	int var1;

	memset(&RaceInfo, 0, sizeof(RaceInfo));
	memcpy(&RaceInfo, AL_GetRaceSaveInfo(), sizeof(struct race_save_info));
	if (AL_GetStageNumber() - 1 == 0)
	{
		for (var1 = 0; var1 < 8; var1++)
		{
			AL_SetSelectedChaoSaveInfo(var1, 0);
		}
	}
}

// FUNCTION: SADX 0x00443b40
struct AL_RACE_INFO *AL_GetRaceInfo()
{
	return &RaceInfo;
}

// FUNCTION: SADX 0x00443b50
long AL_ClearnbPlayer()
{
	RaceInfo.nbUserEntry = 0;
	return 0;
}

// FUNCTION: SADX 0x00443b60
long AL_IncnbPlayer()
{
	RaceInfo.nbUserEntry += 1;
	if (RaceInfo.CurrRaceNum == 2)
		return (long)RaceInfo.nbUserEntry;
	return 1;
}

// FUNCTION: SADX 0x00443b80
long AL_GetnbPlayer()
{
	long var1 = 1;
	if (RaceInfo.CurrRaceNum == 2)
		var1 = RaceInfo.nbUserEntry;
	return var1;
}

// FUNCTION: SADX 0x00443ba0
void AL_SetRaceNew(enum eRaceNum num)
{
	if ((unsigned int)num <= 2 && RaceInfo.RaceActiveFlag[num] == 0)
	{
		RaceInfo.RaceActiveFlag[num] = 2;
	}
}

// FUNCTION: SADX 0x00443bc0
void AL_SetRacePlayed(enum eRaceNum num)
{
	if ((unsigned int)num <= 2)
	{
		RaceInfo.RaceActiveFlag[num] = 3;
	}
}

// FUNCTION: SADX 0x00443be0
enum eRACE_ACTIVE_FLAG AL_GetRaceActiveFlag(enum eRaceNum num)
{
	return (enum eRACE_ACTIVE_FLAG)RaceInfo.RaceActiveFlag[(int)num];
}

// FUNCTION: SADX 0x00443bf0
void AL_SetRaceNum(enum eRaceNum num)
{
	RaceInfo.CurrRaceNum = (signed char)num;
}

// FUNCTION: SADX 0x00443c00
enum eRaceNum AL_GetRaceNum()
{
	return (enum eRaceNum)RaceInfo.CurrRaceNum;
}

// FUNCTION: SADX 0x00443c10
void AL_SetCourseNum(enum eCourseNumDX num)
{
	RaceInfo.CurrCourseNum = (signed char)num;
}

// FUNCTION: SADX 0x00443c20
enum eCourseNumDX AL_GetCourseNum()
{
	return (enum eCourseNumDX)RaceInfo.CurrCourseNum;
}

// FUNCTION: SADX 0x00443c30
void AL_SetCourseLevel(long num)
{
	RaceInfo.CurrLevelNum = (signed char)num;
}

// FUNCTION: SADX 0x00443c40
long AL_GetCourseLevel()
{
	return RaceInfo.CurrLevelNum;
}

// FUNCTION: SADX 0x00443c50
void AL_SetCourseChallengedLevel(enum eCourseNumDX num, long lev)
{
	int var1;
	long var2;

	var1 = (int)num;
	var2 = lev;
	if (var2 <= RaceInfo.CourseChallengedLevel[var1])
		return;
	if (var1 < 0)
		return;
	if (var1 > 4)
		return;
	if (var2 > 5)
		return;
	RaceInfo.CourseChallengedLevel[var1] = (char)var2;
}

// FUNCTION: SADX 0x00443c80
long AL_GetCourseClearedLevel(enum eCourseNumDX num)
{
	return RaceInfo.CourseClearedLevel[num];
}

// FUNCTION: SADX 0x00443c90
void AL_CourseClearedLevelUp(enum eCourseNumDX num)
{
	int var1;

	var1 = (int)num;
	if (var1 < 0)
		return;
	if (var1 > 4)
		return;
	if (RaceInfo.CourseClearedLevel[var1] >= 5)
		return;
	RaceInfo.CourseClearedLevel[var1] += 1;
}

// STUB: SADX 0x00443cb0
void AL_GetCourseRecord(enum eCourseNumDX num, struct AL_RECORD *pRecord)
{
}

// STUB: SADX 0x00443ce0
void AL_SetCourseRecord(enum eCourseNumDX num, struct AL_RECORD *pRecord)
{
}
