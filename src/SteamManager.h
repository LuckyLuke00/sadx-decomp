#pragma once

namespace STEAM
{
// VTABLE: SADX 0x00a5db60
class SteamManager
{
public:
	static SteamManager *FUN_00418940();
	SteamManager() : field_0x8(false), field_0x10(71250)
	{
	}
	virtual ~SteamManager()
	{
	}
	bool FUN_004189c0();
	void FUN_004189f0();
	void FUN_00418a00();
	bool FUN_00418a20();
	bool field_0x8;
	unsigned __int64 field_0x10;
};

// VTABLE: SADX 0x00a5dd48
class StatsAchievementsManager
{
public:
	static StatsAchievementsManager *FUN_00418a40();
	void FUN_00418bf0();
	bool FUN_0040ae00();
	void FUN_007d21b0();
	void FUN_00419040(int param_1);
	char field_0x4[0x2680];
};
}
