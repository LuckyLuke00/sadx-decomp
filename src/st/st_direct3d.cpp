#include "decls.h"
#include <d3dx9math.h>
#include "../advertise.h"
void FUN_00426740(void);
void FUN_00426820(void);
extern unsigned long _nj_control_3d_flag_;
extern int _st_d3d_flag_;
extern int _st_d3d_vertexbuff_num_;
extern void (*DAT_01c774e0[19])(int);
extern int _st_d3d_quad_color_;

struct FUN_004296f0_0
{
	float field_0x0;
	float field_0x4;
	float field_0x8;
	float field_0xc;
	unsigned long field_0x10;
};

// GLOBAL: SADX 0x05ab45f0
static void *DAT_05ab45f0;

// GLOBAL: SADX 0x01c6eb84
Uint32 DAT_01c6eb84[9] = { 8000, 4000, 8000, 12000, 24000, 4000, 4000, 12000, 12000 };
// GLOBAL: SADX 0x01c6eba8
unsigned int DAT_01c6eba8[9] = { 28, 12, 24, 20, 32, 16, 28, 24, 36 };
// GLOBAL: SADX 0x01c6ebcc
unsigned long DAT_01c6ebcc[9] = { 0x144, 0x2, 0x12, 0x102, 0x112, 0x42, 0x52, 0x142, 0x152 };
// GLOBAL: SADX 0x01c6ebf0
const char *DAT_01c6ebf0[9] = {
	"PolyBuff_QUAD",
	"PolyBuff_CS",
	"PolyBuff_CS_N",
	"PolyBuff_CS_UVN",
	"PolyBuff_CS_UVN_N",
	"PolyBuff_CS_D8",
	"PolyBuff_CS_N_D8",
	"PolyBuff_CS_UVN_D8",
	"PolyBuff_CS_UVN_N_D8",
};

struct FUN_00427310_0
{
	struct NJS_POINT3 field_0x0;
	unsigned long field_0xc;
};

// FUNCTION: SADX 0x00426490
void stInitVertex(unsigned long param_1, unsigned long param_2, void *param_3)
{
	int var1;

	DAT_05ab45f0 = param_3;
	_st_d3d_vertexbuff_local_ = _SOCMalloc(param_2 * 36, "..\\src\\st\\st_direct3d.cpp", 250);
	for (var1 = 0; var1 != 9; var1++)
	{
		stVSCreate(&_st_d3d_vs_[var1], DAT_01c6eb84[var1], DAT_01c6eba8[var1], DAT_01c6ebcc[var1], DAT_01c6ebf0[var1]);
	}
	for (var1 = 0; var1 != 128; var1++)
	{
		_st_d3d_draw_data[var1] = 0;
	}
}

// FUNCTION: SADX 0x00426520
void stFinishVertex(void)
{
	int var1;

	for (var1 = 0; var1 != 128; var1++)
	{
		_st_d3d_draw_data[var1] = 0;
	}
	for (var1 = 0; var1 != 9; var1++)
	{
		stVSRelease(&_st_d3d_vs_[var1]);
	}
	_SOCFree(_st_d3d_vertexbuff_local_, "..\\src\\st\\st_direct3d.cpp", 287);
	_st_d3d_vertexbuff_local_ = 0;
}

// FUNCTION: SADX 0x00426570
void stSetQuadColor(unsigned long param_1)
{
	_st_d3d_quad_color_ = param_1;
}

// FUNCTION: SADX 0x00426580
void FUN_00426580(int param_1)
{
	int var2;

	while ((var2 = *(int *)param_1, (var2 & 0xffff) != 0xff))
	{
		if ((var2 & 0x8000) == 0)
		{
			_st_d3d_vertexbuff_num_ = 0;
		}
		DAT_01c774e0[(*(int *)param_1 & 0xff) - 0x20](param_1);
		param_1 += *(short *)(param_1 + 2) * 4 + 4;
	}
}

#pragma optimize("", off)

#pragma optimize("", off)

#pragma optimize("", off)
// STUB: SADX 0x00426740
void FUN_00426740(void)
{
}
#pragma optimize("", on)
#pragma optimize("", on)
#pragma optimize("", on)

// FUNCTION: SADX 0x00426980
void FUN_00426980(void)
{
	int var1;

	for (var1 = 0; var1 != 9; var1++)
	{
		stVSRelease(&_st_d3d_vs_[var1]);
	}
}

// FUNCTION: SADX 0x004269a0
void FUN_004269a0(void)
{
	int var1;

	for (var1 = 0; var1 != 9; var1++)
	{
		stVSCreate(&_st_d3d_vs_[var1], DAT_01c6eb84[var1], DAT_01c6eba8[var1], DAT_01c6ebcc[var1], DAT_01c6ebf0[var1]);
	}
	for (var1 = 0; var1 != 128; var1++)
	{
		_st_d3d_draw_data[var1] = 0;
	}
}

// FUNCTION: SADX 0x00426a20
void stDirect3DFinish(void)
{
	FUN_007d21b0();
	FUN_007d21b0();
	stTextureFinish();
	FUN_007d21b0();
	g_pSOCRender->EndScene();
	if (g_pSOCRender != 0)
	{
		delete g_pSOCRender;
	}
}

// STUB: SADX 0x00426ec0
void stChunkDrawVlistD8(long *param_1)
{
}

// STUB: SADX 0x00427210
void _stSetChunkMaterialD(unsigned long *param_1)
{
}

// STUB: SADX 0x00427230
void _stSetChunkMaterialA(unsigned long *param_1)
{
}

// STUB: SADX 0x00427250
void _stSetChunkMaterialDA(unsigned long *param_1)
{
}

// STUB: SADX 0x00427270
void _stSetChunkMaterialS(unsigned long *param_1)
{
}

// STUB: SADX 0x00427290
void _stSetChunkMaterialDS(unsigned long *param_1)
{
}

// STUB: SADX 0x004272b0
void _stSetChunkMaterialAS(unsigned long *param_1)
{
}

// STUB: SADX 0x004272d0
void _stSetChunkMaterialDAS(unsigned long *param_1)
{
}

// FUNCTION: SADX 0x00427310
void stDrawLine3D(struct NJS_POINT3COL *param_1)
{
	int var1;
	int var2;
	struct NJS_POINT3 *var3;
	union NJS_COLOR *var4;
	struct FUN_00427310_0 *var5;

	stPreCalcMatrix();
	stSetMatrixLocalToCamera();
	var1 = param_1->num;
	if (var1 > 1)
	{
		var5 = (struct FUN_00427310_0 *)_st_d3d_vertexbuff_local_;
		if (var5 != 0)
		{
			var3 = param_1->p;
			var4 = param_1->col;
			for (var2 = var1; var2 != 0; var2--, var5++, var3++, var4++)
			{
				var5->field_0x0 = *var3;
				var5->field_0xc = var4->color;
			}
			stResetTexture();
			g_pSOCRender->SetFVF(0x42);
			g_pSOCRender->DrawPrimitiveDirectly(0x42, 1, var1 / 2, _st_d3d_vertexbuff_local_, sizeof(struct FUN_00427310_0));
		}
	}
	stResetMatrix();
}

// FUNCTION: SADX 0x004273a0
void stDrawModel(long *param_1, short *param_2)
{
	stPreCalcMatrix();
	if (param_1 != 0)
	{
		FUN_00426580((int)param_1);
		int var1 = _nj_control_3d_flag_;
		if ((var1 & 0x10) != 0)
		{
			FUN_00426740();
			_st_d3d_flag_ = _st_d3d_flag_ | 0x200;
		}
		else if ((var1 & 0x20) != 0)
		{
			FUN_00426820();
			_st_d3d_flag_ = _st_d3d_flag_ | 0x200;
		}
		else
		{
			_st_d3d_flag_ = _st_d3d_flag_ & 0xfffffdff;
		}
	}
	if (param_2 != 0)
	{
		stDrawPlist(param_2);
	}
}

// FUNCTION: SADX 0x004293c0
void stUserClippingOff(void)
{
	Magic::MATH::Matrix4<float> var1;

	if (_st_d3d_cache_.field_0x1c == 1)
	{
		*(Magic::MATH::Matrix4<float> *)_st_d3d_view_ = *(Magic::MATH::Matrix4<float> *)_st_d3d_unitmatrix_;
		_st_d3d_cache_.field_0x1c = 0;
		_st_d3d_cache_.field_0x20 = (float)_st_d3d_viewport_.X;
		_st_d3d_cache_.field_0x24 = (float)_st_d3d_viewport_.Y;
		_st_d3d_cache_.field_0x28 = (float)(_st_d3d_viewport_.Width - 1) + _st_d3d_cache_.field_0x20;
		_st_d3d_cache_.field_0x2c = (float)(_st_d3d_viewport_.Height - 1) + _st_d3d_cache_.field_0x24;
		g_pSOCRender->SetViewport(&_st_d3d_viewport_);
		D3DXMatrixMultiply((D3DXMATRIX *)&var1, (D3DXMATRIX *)_st_d3d_view_, (D3DXMATRIX *)_st_d3d_projection_);
		g_pSOCRender->SetProjectionMatrix(var1);
	}
}

// FUNCTION: SADX 0x004294a0
float _stCalcRHWtoZ(float param_1)
{
	Magic::MATH::Vector3<float> var1;
	Magic::MATH::Vector3<float> var2;

	if (param_1 < 1.5259021893143654e-05f)
	{
		var1.z = 65535.0f;
	}
	else
	{
		var1.z = 1.0f / param_1;
	}
	var1.x = 0.0f;
	var1.y = 0.0f;
	FUN_004272f0()->Vec3Project(&var2, &var1, &_st_d3d_viewport_, (const Magic::MATH::Matrix4<float> *)_st_d3d_projection_, (const Magic::MATH::Matrix4<float> *)_st_d3d_unitmatrix_, (const Magic::MATH::Matrix4<float> *)_st_d3d_unitmatrix_);
	if (1.0f < var2.z)
	{
		return 1.0f;
	}
	return var2.z;
}

// FUNCTION: SADX 0x004295a0
void stDrawTexture(struct NJS_TEXTURE_VTX *param_1, int param_2)
{
	int var1;
	struct FUN_004295a0_0 *var2;
	float var3;

	if (param_2 > 2)
	{
		var2 = (struct FUN_004295a0_0 *)_st_d3d_vertexbuff_local_;
		for (var1 = param_2; var1 != 0; var1--)
		{
			var3 = _stCalcRHWtoZ(param_1->z);
			var2->field_0x0 = param_1->x + 0.5;
			var2->field_0x4 = param_1->y + 0.5;
			var2->field_0x8 = var3;
			var2->field_0xc = 1.0f;
			var2->field_0x14 = param_1->u;
			var2->field_0x18 = param_1->v;
			var2->field_0x10 = param_1->col;
			param_1++;
			var2++;
		}
		g_pSOCRender->SetSamplerState(1, 2);
		g_pSOCRender->SetSamplerState(2, 2);
		g_pSOCRender->SetFVF(0x144);
		g_pSOCRender->DrawPrimitiveDirectly(0x144, 4, param_2 - 2, _st_d3d_vertexbuff_local_, sizeof(struct FUN_004295a0_0));
	}
}

// FUNCTION: SADX 0x004296f0
void stDrawLine2D(struct NJS_POINT2COL *param_1, float param_2)
{
	int var1;
	int var2;
	struct NJS_POINT2 *var3;
	union NJS_COLOR *var4;
	struct FUN_004296f0_0 *var5;
	float var6;

	var1 = param_1->num;
	if (var1 > 1)
	{
		var5 = (struct FUN_004296f0_0 *)_st_d3d_vertexbuff_local_;
		var3 = param_1->p;
		var4 = param_1->col;
		for (var2 = var1; var2 != 0; var2--, var5++, var4++, var3++)
		{
			var6 = _stCalcRHWtoZ(param_2);
			var5->field_0x0 = var3->x + 0.5;
			var5->field_0x4 = var3->y + 0.5;
			var5->field_0x8 = var6;
			var5->field_0xc = 1.0f;
			var5->field_0x10 = var4->color;
		}
		stResetTexture();
		g_pSOCRender->SetFVF(0x44);
		g_pSOCRender->DrawPrimitiveDirectly(0x44, 2, var1 - 1, _st_d3d_vertexbuff_local_, sizeof(struct FUN_004296f0_0));
	}
}

// FUNCTION: SADX 0x00429830
void stDrawTriangleList2D(struct NJS_POINT2COL *param_1, float param_2)
{
	int var1;
	int var2;
	struct NJS_POINT2 *var3;
	union NJS_COLOR *var4;
	struct FUN_004296f0_0 *var5;
	float var6;

	var1 = param_1->num;
	if (var1 > 2)
	{
		var5 = (struct FUN_004296f0_0 *)_st_d3d_vertexbuff_local_;
		var3 = param_1->p;
		var4 = param_1->col;
		for (var2 = var1; var2 != 0; var2--, var5++, var4++, var3++)
		{
			var6 = _stCalcRHWtoZ(param_2);
			var5->field_0x0 = var3->x + 0.5;
			var5->field_0x4 = var3->y + 0.5;
			var5->field_0x8 = var6;
			var5->field_0xc = 1.0f;
			var5->field_0x10 = var4->color;
		}
		stResetTexture();
		g_pSOCRender->SetFVF(0x44);
		g_pSOCRender->DrawPrimitiveDirectly(0x44, 3, var1 / 3, _st_d3d_vertexbuff_local_, sizeof(struct FUN_004296f0_0));
	}
}

// FUNCTION: SADX 0x00429980
void stDrawTriangleFan2D(struct NJS_POINT2COL *param_1, float param_2)
{
	int var1;
	int var2;
	struct NJS_POINT2 *var3;
	union NJS_COLOR *var4;
	struct FUN_004296f0_0 *var5;
	float var6;

	var1 = param_1->num;
	if (var1 > 2)
	{
		var5 = (struct FUN_004296f0_0 *)_st_d3d_vertexbuff_local_;
		var3 = param_1->p;
		var4 = param_1->col;
		for (var2 = var1; var2 != 0; var2--, var5++, var4++, var3++)
		{
			var6 = _stCalcRHWtoZ(param_2);
			var5->field_0x0 = var3->x + 0.5;
			var5->field_0x4 = var3->y + 0.5;
			var5->field_0x8 = var6;
			var5->field_0xc = 1.0f;
			var5->field_0x10 = var4->color;
		}
		stResetTexture();
		g_pSOCRender->SetFVF(0x44);
		g_pSOCRender->DrawPrimitiveDirectly(0x44, 5, var1 - 2, _st_d3d_vertexbuff_local_, sizeof(struct FUN_004296f0_0));
	}
}

// FUNCTION: SADX 0x00429ac0
void stDrawTriangleStrip2D(struct NJS_POINT2COL *param_1, float param_2)
{
	int var1;
	int var2;
	struct NJS_POINT2 *var3;
	union NJS_COLOR *var4;
	struct FUN_004296f0_0 *var5;
	float var6;

	var1 = param_1->num;
	if (var1 > 2)
	{
		var5 = (struct FUN_004296f0_0 *)_st_d3d_vertexbuff_local_;
		var3 = param_1->p;
		var4 = param_1->col;
		for (var2 = var1; var2 != 0; var2--, var5++, var4++, var3++)
		{
			var6 = _stCalcRHWtoZ(param_2);
			var5->field_0x0 = var3->x + 0.5;
			var5->field_0x4 = var3->y + 0.5;
			var5->field_0x8 = var6;
			var5->field_0xc = 1.0f;
			var5->field_0x10 = var4->color;
		}
		stResetTexture();
		g_pSOCRender->SetFVF(0x44);
		g_pSOCRender->DrawPrimitiveDirectly(0x44, 4, var1 - 2, _st_d3d_vertexbuff_local_, sizeof(struct FUN_004296f0_0));
	}
}

// FUNCTION: SADX 0x00429d40
void stDirect3DInit(void)
{
	int var1;

	stHWSetVSync(1);
	for (var1 = 0; var1 != 128; var1++)
	{
		_st_d3d_draw_data[var1] = 0;
	}
	_st_d3d_flag_ = 0;
	for (var1 = 0; var1 != 9; var1++)
	{
		_st_d3d_vs_[var1].field_0x0 = NULL;
	}
	_stCreateDevice();
	stFogInit();
	stTextureInit();
	FUN_007d21b0();
	gjLightInit();
	_gjBlendInit();
	_gjTextureInit();
	FUN_007d21b0();
	if (_st_d3d_flag_ & 1)
	{
		g_pSOCRender->Clear(0, NULL, 7, 0, 1.0f, 0);
	}
	else
	{
		g_pSOCRender->Clear(0, NULL, 3, 0, 1.0f, 0);
	}
	g_pSOCRender->GetViewport(&_st_d3d_viewport_);
	g_pSOCRender->FUN_0041a6c0();
}
