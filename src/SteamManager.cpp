#include "decls.h"
#include "SteamManager.h"

extern void FUN_00418a70(void);
extern void FUN_0094bac0(void);
extern int DAT_0629c200;
extern int DAT_062994b8;

extern "C" __declspec(dllimport) bool __cdecl SteamAPI_RestartAppIfNecessary(unsigned int param_1);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RunCallbacks();
extern "C" __declspec(dllimport) void __cdecl SteamAPI_Shutdown();

// FUNCTION: SADX 0x00418940
STEAM::SteamManager *STEAM::SteamManager::FUN_00418940()
{
	// GLOBAL: SADX 0x0629bb58
	// $S1

	// GLOBAL: SADX 0x0629bb40
	static STEAM::SteamManager DAT_0629bb40;

	return &DAT_0629bb40;
}

// STUB: SADX 0x004189c0
bool STEAM::SteamManager::FUN_004189c0()
{
	return false;
}

// FUNCTION: SADX 0x004189f0
void STEAM::SteamManager::FUN_004189f0()
{
	if (field_0x8)
	{
		SteamAPI_RunCallbacks();
	}
}

// FUNCTION: SADX 0x00418a00
void STEAM::SteamManager::FUN_00418a00()
{
	SteamAPI_Shutdown();
	field_0x8 = false;
	field_0x10 = 0;
}

// FUNCTION: SADX 0x00418a20
bool STEAM::SteamManager::FUN_00418a20()
{
	return SteamAPI_RestartAppIfNecessary((unsigned int)field_0x10) ? true : false;
}

// FUNCTION: SADX 0x00418a40
STEAM::StatsAchievementsManager *STEAM::StatsAchievementsManager::FUN_00418a40()
{
	if ((DAT_0629c200 & 1) == 0)
	{
		DAT_0629c200 |= 1;
		FUN_00418a70();
		atexit(FUN_0094bac0);
	}
	return (STEAM::StatsAchievementsManager *)&DAT_062994b8;
}

#pragma optimize("", off)
// STUB: SADX 0x00418a70
void FUN_00418a70(void)
{
}
#pragma optimize("", on)

// STUB: SADX 0x00418b80
void __fastcall FUN_00418b80(void *param_1, int param_2)
{
}

// STUB: SADX 0x00418bf0
void STEAM::StatsAchievementsManager::FUN_00418bf0()
{
}

// FOLD: the game's link folded this copy into the one of FUN_0040ad10.cpp (0x0040ae00).
bool STEAM::StatsAchievementsManager::FUN_0040ae00()
{
	return true;
}

// FOLD: the game's link folded this copy into the one of FUN_007d21b0.cpp (0x007d21b0).
void STEAM::StatsAchievementsManager::FUN_007d21b0()
{
}

// STUB: SADX 0x00419040
void STEAM::StatsAchievementsManager::FUN_00419040(int param_1)
{
}
