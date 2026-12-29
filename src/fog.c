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

// STUB: SADX 0x00573180
int setfog()
{
	return (int)0;
}

// FUNCTION: SADX 0x00573260
void ___njFogDisable(void)
{
	if (loop_count != 0)
		return;
	gu8FogEnbale = 0;
	njFogDisable();
}
