#include "decls.h"

extern struct NJS_TEXTURE_VTX DAT_060dd8c8[2][35][4];
extern struct stcWaterSurface gasPoolStat[2];

// FUNCTION: SADX 0x007f7800
void DrawSaltWater3D_1(unsigned long *pu32SaltStat)
{
	struct stcWaterSurface *var1 = (struct stcWaterSurface *)pu32SaltStat;
	float var2;
	unsigned int var3;

	if (ssStageNumber != 1)
	{
		return;
	}
	FUN_00422560(3);
	njSetZUpdateMode(0);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 10);
	___njSetTexture(&texlist_seates);
	njDrawTexture3DExStart(1);
	njPushMatrix(NULL);
	if (ssGameMode != 0x10)
	{
		if (var1->s8Frame0-- == 0)
		{
			var1->s8AnimNo0++;
			if (cosSaltWaterAnimation[var1->s8AnimNo0].s8TexNo == -1)
			{
				var1->s8AnimNo0 = 0;
			}
			var1->s8Frame0 = cosSaltWaterAnimation[var1->s8AnimNo0].s8Frame;
		}
	}
	var2 = njSin(gu32LocalCnt << 6) * var1->f32TransScale;
	FUN_0067d830(NULL, var1->f32x0 + var2, var1->f32y0, var1->f32z0 + var2);
	njPushMatrix(NULL);
	FUN_0067d830(NULL, var2 * 0.5f, -1.0f, var2 * 0.5f);
	___njSetTextureNum(cosSaltWaterAnimation[var1->s8AnimNo0].s8TexNo);
	for (var3 = 0; var3 < var1->u8WrapX; var3++)
	{
		njDrawTexture3DExSetData(DAT_060dd8c8[var1->u8StripArrayNo][0], var1->u8WrapZ * 4);
		FUN_0067d830(NULL, var1->f32WrapXZ, 0.0f, 0.0f);
	}
	njPopMatrix(1);
	njPushMatrix(NULL);
	___njSetTextureNum(var1->u8StripArrayNo + 15);
	for (var3 = 0; var3 < var1->u8WrapX; var3++)
	{
		njDrawTexture3DExSetData(DAT_060dd8c8[var1->u8StripArrayNo][0], var1->u8WrapZ * 4);
		FUN_0067d830(NULL, var1->f32WrapXZ, 0.0f, 0.0f);
	}
	njPopMatrix(1);
	njPopMatrix(1);
	njDrawTexture3DExEnd();
	npSetZCompare();
	njSetZUpdateMode(1);
}

// FUNCTION: SADX 0x007f7a20
void InitIndirectEffect3D_1()
{
	switch (ssActNumber)
	{
	case 0:
		gasPoolStat[0].f32x0 = -3000.0f;
		gasPoolStat[0].u8WrapX = 90;
		gasPoolStat[0].f32z0 = -1000.0f;
		gasPoolStat[0].u8WrapZ = 35;
		gasPoolStat[0].f32WrapXZ = 128.0f;
		gasPoolStat[0].f32TransScale = 40.0f;
		InitWaterSurface(0);
		gasPoolStat[0].s8AnimNo0 = 0;
		gasPoolStat[0].s8Frame0 = 4;
		break;
	case 1:
		gasPoolStat[0].f32x0 = 700.0f;
		gasPoolStat[0].u8WrapX = 60;
		gasPoolStat[0].f32z0 = -4850.0f;
		gasPoolStat[0].u8WrapZ = 35;
		gasPoolStat[0].f32y0 = -1.5f;
		gasPoolStat[0].f32WrapXZ = 128.0f;
		gasPoolStat[0].f32TransScale = 40.0f;
		InitWaterSurface(0);
		gasPoolStat[0].s8AnimNo0 = 0;
		gasPoolStat[0].s8Frame0 = 4;
		gasPoolStat[1].f32x0 = -630.0f;
		gasPoolStat[1].u8WrapX = 27;
		gasPoolStat[1].f32z0 = -2160.0f;
		gasPoolStat[1].u8WrapZ = 23;
		gasPoolStat[1].f32y0 = 540.0f;
		gasPoolStat[1].f32WrapXZ = 64.0f;
		gasPoolStat[1].f32TransScale = 10.0f;
		InitWaterSurface(1);
		gasPoolStat[1].s8AnimNo0 = 0;
		gasPoolStat[1].s8Frame0 = 4;
		break;
	case 2:
		gasPoolStat[0].f32x0 = 3500.0f;
		gasPoolStat[0].u8WrapX = 30;
		gasPoolStat[0].f32z0 = -500.0f;
		gasPoolStat[0].u8WrapZ = 30;
		gasPoolStat[0].f32y0 = -1.5f;
		gasPoolStat[0].f32WrapXZ = 128.0f;
		gasPoolStat[0].f32TransScale = 20.0f;
		InitWaterSurface(0);
		gasPoolStat[0].s8AnimNo0 = 0;
		gasPoolStat[0].s8Frame0 = 4;
		gasPoolStat[1].f32x0 = 5845.0f;
		gasPoolStat[1].u8WrapX = 10;
		gasPoolStat[1].f32z0 = 2050.0f;
		gasPoolStat[1].u8WrapZ = 10;
		gasPoolStat[1].f32y0 = -105.0f;
		gasPoolStat[1].f32WrapXZ = 64.0f;
		gasPoolStat[1].f32TransScale = 5.0f;
		InitWaterSurface(1);
		gasPoolStat[1].s8AnimNo0 = 0;
		gasPoolStat[1].s8Frame0 = 4;
		break;
	}
}
