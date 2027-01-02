#include "decls.h"
#include "../advertise.h"
#include <string.h>
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
extern int lig_curGjPaletteNo___;
extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
extern unsigned long LSPAL_0[10][512];
static __inline void lig_flashPalette(int no);
void lig_calcPalette(int no);
void FUN_00598720(int param_1);
void FUN_00405380(int param_1);
void FUN_00598740(int);
void dsSetLight(float param_1, float param_2, float param_3);

extern struct _D3DLIGHT9 light;
extern struct NJS_POINT3 CasinoVector;
extern long c_roty;
extern long c_rotz;
void SetLight2();

// STUB: SADX 0x00597ce0
void lig_setLight(struct NJS_POINT3 *v, float r, float g, float b, float spe, float dif, float amb)
{
}

// STUB: SADX 0x00597ea0
void dsScaleLight(float a)
{
}

// STUB: SADX 0x00597f10
void dsReScaleLight()
{
}

// FUNCTION: SADX 0x00597f60
void lig_setLight4gjpalNo(int c)
{
	dsSetLight(ds_pool[0], ds_pool[1], ds_pool[2]);
}

// FUNCTION: SADX 0x00597f90
void FUN_00597f90()
{
	lig_calcPalette(0);
	lig_calcPalette(2);
	lig_calcPalette(4);
	lig_calcPalette(6);
	FUN_00405380(0);
}

// FUNCTION: SADX 0x00597fd0
void lig_resetGjPaletteNo(int no)
{
	FUN_00598720((no & 0x7f) >> 1);
}

// FUNCTION: SADX 0x00598310
void ___dsSetPalette(long param_1)
{
	struct LE_LIGHT_ENV *local_24;
	int local_20;
	Magic::MATH::Vector3<float> local_1c;
	int local_10;
	int local_ci;
	int local_8g = 0;
	UNKNOWN_PALETTE_MACRO(param_1 / 2);
	memset(&light, 0, sizeof(light));
	get_stg_act(&local_ci, &local_10);
	light.Type = D3DLIGHT_DIRECTIONAL;
	le_set_env(local_ci, local_10);
	if (loop_count != 0)
	{
		return;
	}
	local_24 = &le_ctrl;
	switch (param_1)
	{
	case 0:
		for (local_20 = 0; local_20 < 4; local_20++)
		{
			int local_2c;
			struct LE_LIGHT_ENV *local_28g = &le_env[local_20];
			if (local_28g->flgs & 1)
			{
				local_2c = 0;
				if (local_20 == 0)
				{
					local_2c = 0;
					g_pSOCRender->SetAmbientLight(local_2c);
					light.Ambient.r = local_28g->ambR;
					light.Ambient.g = local_28g->ambG;
					light.Ambient.b = local_28g->ambB;
					light.Diffuse.r = local_28g->r * local_28g->dif;
					light.Diffuse.g = local_28g->g * local_28g->dif;
					light.Diffuse.b = local_28g->b * local_28g->dif;
					light.Diffuse.a = 1.0f;
					light.Specular.r = local_28g->spe;
					light.Specular.g = local_28g->spe;
					light.Specular.b = local_28g->spe;
				}
				else
				{
					light.Diffuse.r = local_28g->r * local_28g->dif;
					light.Diffuse.g = local_28g->g * local_28g->dif;
					light.Diffuse.b = local_28g->b * local_28g->dif;
					light.Diffuse.a = 1.0f;
				}
				if (ssStageNumber == 9 && ssActNumber == 0)
				{
					struct NJS_POINT3 local_48 = local_28g->vec;
					struct NJS_POINT3 local_3cg;
					njPushMatrixEx();
					njUnitMatrix(0);
					if (c_roty != 0)
					{
						njRotateY(0, (unsigned short)c_roty);
					}
					if (c_rotz != 0)
					{
						njRotateZ(0, (unsigned short)c_rotz);
					}
					njCalcVector(0, &local_48, &local_3cg);
					njPopMatrixEx();
					CasinoVector = local_3cg;
					light.Direction.x = CasinoVector.x;
					light.Direction.y = CasinoVector.y;
					light.Direction.z = CasinoVector.z;
				}
				else
				{
					local_1c.x = local_28g->vec.x;
					local_1c.y = local_28g->vec.y;
					local_1c.z = local_28g->vec.z;
					FUN_004272f0()->Vec3Normalize((Magic::MATH::Vector3<float> *)&light.Direction, &local_1c);
				}
				g_pSOCRender->SetLight(local_20, &light);
				g_pSOCRender->LightEnable(local_20, true);
				g_pSOCRender->SetLightEnable(true);
				if (local_ci == 19)
				{
					g_pSOCRender->SetSpecularEnable(true);
				}
				else
				{
					g_pSOCRender->SetSpecularEnable(false);
				}
				g_pRenderDevice->SetRenderState(7, 1);
				g_pRenderDevice->SetRenderState(1, 1);
				g_pSOCRender->SetColorVertexEnable(true);
			}
			else
			{
				g_pSOCRender->LightEnable(local_20, false);
				g_pSOCRender->SetLightEnable(false);
			}
		}
		break;
	case 2:
		le_set_paenv(local_ci, local_10, 0);
		SetLight2();
		break;
	case 4:
		le_set_paenv(local_ci, local_10, 6);
		SetLight2();
		break;
	case 6:
		if (local_ci == 19)
		{
			break;
		}
		le_set_paenv(local_ci, local_10, 8);
		SetLight2();
		break;
	}
}

// FUNCTION: SADX 0x00598720
void FUN_00598720(int param_1)
{
	lig_curGjPaletteNo___ = param_1;
	FUN_00405380((unsigned short)param_1);
}

// STUB: SADX 0x00598740
void FUN_00598740(int param_1)
{
}

// FUNCTION: SADX 0x00598890
static __inline void lig_flashPalette(int no)
{
	int local_8g;
	int local_cg;

	local_8g = no & 0x7f;
	local_cg = lig_curGjPaletteNo___;
	if (local_8g == 0 || local_8g == 2 || local_8g == 4 || local_8g == 6)
	{
		lig_calcPalette(no);
		UNKNOWN_PALETTE_MACRO(local_cg);
	}
}

// FUNCTION: SADX 0x005988f0
void FUN_005988f0()
{
	int local_8;
	for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1)
	{
		FUN_00598740(local_8);
	}
}

// STUB: SADX 0x00598920
void lig_fillOffsetPalette(int no, unsigned long spe, int num)
{
}

// FUNCTION: SADX 0x005989a0
void lig_cpyPalette(int dstNo, int srcNo)
{
	memcpy(LSPAL_0[dstNo], LSPAL_0[srcNo], 0x800);
	lig_flashPalette(dstNo);
}

// STUB: SADX 0x005989e0
void lig_supplementPalette(int no, int src1, int src2, float fmix1)
{
}

// FUNCTION: SADX 0x00598b00
void lig_convHalfBrightPalette(int no, float rate)
{
	int local_8g;
	int local_cg;
	for (local_8g = 0; local_8g < 256; local_8g++)
	{
		local_cg = LSPAL_0[no][local_8g * 2];
		LSPAL_0[no][local_8g * 2] = ((unsigned int)local_cg >> 1) & 0x7f7f7f | 0xff000000;
		LSPAL_0[no][local_8g * 2 + 1] = 0xff000000;
	}
}
