#include "decls.h"
extern float DAT_05cd0d18;
extern int loop_count;
extern struct ___stcFog gFog;
extern struct ___stcFogEmu gFogEmu;
extern unsigned char gu8FogEnbale;
void FUN_00573100();

// FUNCTION: SADX 0x005730b0
void ___njFogEnable()
{
	if (loop_count != 0)
		return;
	if (gFog.u8Enable != 0)
	{
		if (setfog() != 0)
		{
			if ((gFogEmu.u8Emulation & 1) == 0)
				njFogEnable();
			else
				njFogDisable();
		}
		gu8FogEnbale = 1;
	}
	else
	{
		FUN_00573100();
		njFogDisable();
	}
}

// FUNCTION: SADX 0x00573100
void FUN_00573100()
{
	if ((oldn != -65535.0) || (oldf != -65535.0))
	{
		njSetFogColor(0);
		njGenerateFogTable3(&DAT_05cd0d18, -65535.0f, -65535.0f);
		njSetFogTable(&DAT_05cd0d18);
		oldn = -65535.0f;
		oldf = -65535.0f;
		njFogDisable();
	}
}

// FUNCTION: SADX 0x00573180
int setfog()
{
	float local_10;
	float local_ci;
	unsigned long local_8g;

	if ((gFogEmu.u8Emulation & 1) != 0)
	{
		return 1;
	}
	local_8g = gFog.Col;
	local_ci = gFog.f32StartZ;
	local_10 = gFog.f32EndZ;
	if (local_ci > 0.0f)
	{
		local_ci = -local_ci;
	}
	if (local_10 > 0.0f)
	{
		local_10 = -local_10;
	}
	njSetFogColor(local_8g);
	if (local_ci != oldn || local_10 != oldf)
	{
		njGenerateFogTable3(&DAT_05cd0d18, local_ci, local_10);
		njSetFogTable(&DAT_05cd0d18);
	}
	oldn = local_ci;
	oldf = local_10;
	return 1;
}

// FUNCTION: SADX 0x00573260
void ___njFogDisable(void)
{
	if (loop_count != 0)
		return;
	gu8FogEnbale = 0;
	njFogDisable();
}

// FUNCTION: SADX 0x00573280
void FUN_00573280(int param_1)
{
	float local_30i;
	unsigned int local_2cg;
	float local_28;
	float local_24;
	float local_20;
	int local_1c;
	float local_18;
	float local_14;
	float local_10;
	unsigned int local_ci;
	unsigned int local_8g;

	if (loop_count != 0)
	{
		return;
	}
	local_18 = gFog.f32StartZ;
	local_20 = gFog.f32EndZ;
	if (local_18 > 0.0f)
	{
		local_18 = -local_18;
	}
	if (local_20 > 0.0f)
	{
		local_20 = -local_20;
	}
	local_ci = gFog.Col & 0xffffff;
	local_8g = (unsigned int)0xff000000 / gFogEmu.u8FogSplitCnt;
	local_2cg = 0xff000000;
	local_24 = 0.0f;
	local_30i = local_24;
	local_14 = ScreenRaitoX * 640.0f;
	local_10 = ScreenRaitoY * 480.0f;
	njSetZUpdateMode(0);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	for (local_1c = gFogEmu.u8FogSplitCnt - 1; local_1c >= 0; local_1c--)
	{
		if (local_1c == gFogEmu.u8FogSplitCnt - 1)
		{
			local_28 = local_20;
		}
		else
		{
			local_28 = (local_20 - local_18) / (float)gFogEmu.u8FogSplitCnt * (float)local_1c + local_18;
			local_2cg -= local_8g;
		}
		if (param_1 != 0)
		{
			UNKNOWN_FOG_FLAG_MACRO(0);
			ds_DrawBoxFill2D(local_30i, local_24, local_14, local_10, local_28, local_2cg & ~0xffffff | local_ci);
			UNKNOWN_FOG_FLAG_MACRO(1);
		}
		else
		{
			late_DrawBoxFill2D(local_30i, local_24, local_14, local_10, local_28, local_2cg & ~0xffffff | local_ci, 0);
		}
	}
	njSetZUpdateMode(1);
}
