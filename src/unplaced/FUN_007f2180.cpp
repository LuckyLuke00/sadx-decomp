#include "decls.h"
extern struct SAVE_DATA SaveData[3];

// FUNCTION: SADX 0x007f2180
long GetGG_EmblemNum()
{
	return GetTotalNumberEmblem(SaveData);
}

// FUNCTION: SADX 0x007f2190
long GetGG_MissionNum()
{
	int var1;
	int var2;

	var1 = 0;
	var2 = 0;
	do
	{
		if ((SaveData[0].MissionData[var2] & 0x80) != 0)
			var1++;
		if ((SaveData[0].MissionData[var2 + 1] & 0x80) != 0)
			var1++;
		if ((SaveData[0].MissionData[var2 + 2] & 0x80) != 0)
			var1++;
		if ((SaveData[0].MissionData[var2 + 3] & 0x80) != 0)
			var1++;
		if ((SaveData[0].MissionData[var2 + 4] & 0x80) != 0)
			var1++;
		if ((SaveData[0].MissionData[var2 + 5] & 0x80) != 0)
			var1++;
		var2 += 6;
	}
	while (var2 < 0x3c);
	return var1;
}

// FUNCTION: SADX 0x007f21e0
void FUN_007f21e0()
{
	dsPlay_oneshot(2, 0, 0, 0);
	dsPlay_oneshot(0x16, 0, 0, 0);
}

// FUNCTION: SADX 0x007f2200
void FUN_007f2200()
{
	dsPlay_oneshot(1, 0, 0, 0);
}

// FUNCTION: SADX 0x007f2220
void FUN_007f2220()
{
	dsPlay_oneshot(3, 0, 0, 0);
	dsPlay_oneshot(0x15, 0, 0, 0);
}

// FUNCTION: SADX 0x007f2240
void MainBGM_Play()
{
	SetAdvaBGM(0x48);
}
