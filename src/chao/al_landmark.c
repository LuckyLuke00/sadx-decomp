#include "decls.h"
extern long LandAttrSS[40][40];
extern long LandAttrEC[40][40];
extern long LandAttrMR[40][40];
extern struct LAND_ATTR_INDEX AttrIndexList[16];
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);

// FUNCTION: SADX 0x00442720
void AL_InitLandMark()
{
	int var1;
	int var2;

	memset(AttrIndexList, 0, sizeof(AttrIndexList));
	for (var1 = 0; var1 < 0x28; var1++)
	{
		for (var2 = 0; var2 < 0x28; var2++)
		{
			int var3;

			switch (AL_GetStageNumber())
			{
				case 4:
					var3 = LandAttrSS[var1][var2];
					break;
				case 5:
					var3 = LandAttrEC[var1][var2];
					break;
				case 6:
					var3 = LandAttrMR[var1][var2];
					break;
				default:
					continue;
			}
			if ((unsigned)(var3 - 1) > 0xe)
			{
				continue;
			}
			{
				struct LAND_ATTR_INDEX *var4 = &AttrIndexList[var3];

				var4->pos[var4->nbIndex].z = var1;
				var4->pos[var4->nbIndex].x = var2;
				var4->nbIndex++;
			}
		}
	}
}
