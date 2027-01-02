#include "decls.h"
#include "../advertise.h"

extern void *_nj_material_callback_;
extern int DAT_01c6ed40[10][2];
extern unsigned long wraps[4];
extern unsigned long blendfct[8];
extern void (**_nj_basic_df_[8])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);
extern void (**_nj_basic_df_cm_[8])(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);

// FUNCTION: SADX 0x0042b670
void _njBeginModel(void)
{
	union NJS_COLOR var1;
	unsigned long var2;

	stSetBaseMatrix((float (*)[16])_nj_current_matrix_ptr_);
	g_pRenderDevice->SetRenderState(2, 0);
	g_pSOCRender->SetMaterialSourceEnable(0, false);
	g_pSOCRender->SetMaterialSourceEnable(1, false);
	_nj_basic_cull_ = (enum _D3DCULL)1;
	var2 = _nj_control_3d_flag_;
	if ((var2 & 0x10) != 0)
	{
		_nj_basic_attr_ |= 2;
		var1.argb.b = (unsigned char)(_nj_constant_material_.b * 255.0f);
		var1.argb.g = (unsigned char)(_nj_constant_material_.g * 255.0f);
		var1.argb.r = (unsigned char)(_nj_constant_material_.r * 255.0f);
		var1.argb.a = (unsigned char)(_nj_constant_material_.a * 255.0f);
		_nj_basic_constant_color_ = var1.color;
	}
	else if ((var2 & 0x20) != 0)
	{
		if (_nj_constant_material_.b != 0.0f || _nj_constant_material_.g != 0.0f || _nj_constant_material_.r != 0.0f || _nj_constant_material_.a != 0.0f)
		{
			_nj_basic_attr_ |= 4;
		}
	}
}

// FUNCTION: SADX 0x0042b7e0
void _njEndModel(void)
{
	if ((_nj_basic_attr_ & 1) != 0)
	{
		_gjTextureResetEnv();
		_nj_basic_attr_ &= ~1;
	}
	_nj_basic_attr_ &= ~6;
}

// FUNCTION: SADX 0x0042b810
void _njTransformObject(struct obj *param_1, void (*param_2)(struct NJS_MODEL *))
{
	unsigned long var1;
	do
	{
		var1 = param_1->evalflags;
		if ((var1 & 7) == 7)
		{
			if ((var1 & 8) == 0)
			{
				param_2(param_1->model);
			}
			if ((var1 & 0x10) == 0)
			{
				_njTransformObject(param_1->child, param_2);
			}
		}
		else
		{
			njPushMatrixEx();
			if ((var1 & 1) == 0)
			{
				njTranslateEx((NJS_VECTOR *)param_1->pos);
			}
			if ((var1 & 2) == 0)
			{
				njRotateEx((long *)&param_1->ang, var1 & 0x20);
			}
			if ((var1 & 4) == 0)
			{
				njScaleEx((NJS_VECTOR *)param_1->scl);
			}
			if ((var1 & 8) == 0)
			{
				param_2(param_1->model);
			}
			if ((var1 & 0x10) == 0)
			{
				_njTransformObject(param_1->child, param_2);
			}
			njPopMatrixEx();
		}
		param_1 = param_1->sibling;
	} while (param_1);
}

// FUNCTION: SADX 0x0042b8c0
int ConvertD3DBlendToMagic(int param_1)
{
	if ((unsigned int)(param_1 - 1) <= 8)
	{
		return DAT_01c6ed40[param_1 - 1][1];
	}
	return 0;
}

// FUNCTION: SADX 0x0042b8e0
unsigned long _njCalcOffsetMaterial(const union NJS_COLOR *param_1)
{
	struct NJS_ARGB var1;
	union NJS_COLOR var2;

	var1.a = param_1->argb.a * 0.003921569f;
	var1.r = param_1->argb.r * 0.003921569f;
	var1.g = param_1->argb.g * 0.003921569f;
	var1.b = param_1->argb.b * 0.003921569f;
	var1.a = _nj_constant_material_.a + var1.a;
	if (1.0 < var1.a)
	{
		var1.a = 1.0f;
	}
	else if (var1.a < 0.0f)
	{
		var1.a = 0.0f;
	}
	var1.r = _nj_constant_material_.r + var1.r;
	if (1.0 < var1.r)
	{
		var1.r = 1.0f;
	}
	else if (var1.r < 0.0f)
	{
		var1.r = 0.0f;
	}
	var1.g = _nj_constant_material_.g + var1.g;
	if (1.0 < var1.g)
	{
		var1.g = 1.0f;
	}
	else if (var1.g < 0.0f)
	{
		var1.g = 0.0f;
	}
	var1.b = _nj_constant_material_.b + var1.b;
	if (1.0 < var1.b)
	{
		var1.b = 1.0f;
	}
	else if (var1.b < 0.0f)
	{
		var1.b = 0.0f;
	}
	var2.argb.b = (unsigned char)(var1.b * 255.0f);
	var2.argb.g = (unsigned char)(var1.g * 255.0f);
	var2.argb.r = (unsigned char)(var1.r * 255.0f);
	var2.argb.a = (unsigned char)(var1.a * 255.0f);
	return var2.color;
}

// FUNCTION: SADX 0x0042ba90
void njSetMaterialCallBackFunc(void (*param_1)(void))
{
	_nj_material_callback_ = param_1;
}

// FUNCTION: SADX 0x0042baa0
void _njSetMaterial(struct NJS_MATERIAL *param_1)
{
	unsigned long var1;
	unsigned long var2;
	union NJS_COLOR var3;
	unsigned long var4;
	unsigned long var5;
	unsigned long var6;
	unsigned long var7;
	unsigned long var8;

	var1 = _nj_basic_attr_;
	var2 = _nj_control_3d_flag_;
	if ((var1 & 2) != 0)
	{
		var3.color = _nj_basic_constant_color_;
	}
	else if ((var1 & 4) != 0)
	{
		var3.color = _njCalcOffsetMaterial(&param_1->diffuse);
	}
	else
	{
		var3.color = param_1->diffuse.color;
	}
	_nj_basic_diff_ = param_1->diffuse.color;
	_nj_basic_color_ = var3.color;
	g_pSOCRender->FUN_0041ad90(var3);
	g_pSOCRender->FUN_0041ae30(var3);
	g_pSOCRender->FUN_0041aed0(param_1->specular);
	g_pSOCRender->FUN_004199f0(param_1->exponent);
	var4 = param_1->attrflags;
	if ((var2 & 4) != 0)
	{
		var4 = (var4 & _nj_constant_attr_and_) | _nj_constant_attr_or_;
	}
	if ((var4 & 0x200000) != 0)
	{
		var5 = wraps[((var4 & 0x8000) | ((var4 >> 1) & 0x10000)) >> 15];
		var6 = wraps[((var4 & 0x10000) | ((var4 >> 1) & 0x20000)) >> 16];
		var7 = blendfct[var4 >> 29];
		var8 = blendfct[(var4 >> 26) & 7];
		switch (var6)
		{
		case 1:
			g_pSOCRender->SetSamplerState(1, 0);
			break;
		case 2:
			g_pSOCRender->SetSamplerState(1, 1);
			break;
		case 3:
			g_pSOCRender->SetSamplerState(1, 2);
			break;
		}
		switch (var5)
		{
		case 1:
			g_pSOCRender->SetSamplerState(2, 0);
			break;
		case 2:
			g_pSOCRender->SetSamplerState(2, 1);
			break;
		case 3:
			g_pSOCRender->SetSamplerState(2, 2);
			break;
		}
		g_pRenderDevice->SetRenderState(8, ConvertD3DBlendToMagic(var7));
		g_pRenderDevice->SetRenderState(9, ConvertD3DBlendToMagic(var8));
		stSetTexture((unsigned long)(unsigned short)param_1->attr_texId);
	}
	else
	{
		stResetTexture();
	}
	if ((var4 & 0x2000000) != 0)
	{
		g_pSOCRender->SetLightEnable(false);
	}
	else
	{
		g_pSOCRender->SetLightEnable(true);
	}
	if ((var4 & 0x400000) != 0)
	{
		if ((var1 & 1) == 0)
		{
			_gjTextureSetEnv();
			_nj_basic_attr_ |= 1;
		}
	}
	else if ((var1 & 1) != 0)
	{
		_gjTextureResetEnv();
		_nj_basic_attr_ &= ~1;
	}
	if ((var4 & 0x100000) != 0)
	{
		_gjTrans3D((enum GJ_DEV_BLEND)2);
	}
	else
	{
		_gjTrans3D((enum GJ_DEV_BLEND)0);
	}
}

// FUNCTION: SADX 0x0042bcb0
void _njDrawModel(struct NJS_MODEL *param_1)
{
	struct NJS_POINT3 *var1;
	struct NJS_POINT3 *var2;
	struct NJS_MESHSET *var3;
	struct NJS_MATERIAL *var4;
	void (*var5)(void);
	void (***var6)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);
	int var7;
	int var8;
	int var9;
	struct NJS_MATERIAL *var14;
	void (**var13)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);
	void (*var11)(struct NJS_MESHSET *, struct NJS_POINT3 *, struct NJS_POINT3 *);

	stPreCalcMatrix();
	stSetMatrixLocalToCamera();
	var1 = param_1->points;
	var2 = param_1->normals;
	var3 = param_1->meshsets;
	var4 = param_1->mats;
	var7 = 0x3fff;
	var5 = (void (*)(void))_nj_material_callback_;
	if ((_nj_basic_attr_ & 0x10) != 0)
	{
		var6 = _nj_basic_df_cm_;
	}
	else
	{
		var6 = _nj_basic_df_;
	}
	for (var8 = param_1->nbMeshset; var8 != 0; var8--, var3++)
	{
		var9 = 0;
		if (var3->vertuv != NULL)
		{
			var9 += 1;
		}
		if (var3->vertcolor != NULL)
		{
			var9 += 2;
		}
		if (var2 != NULL)
		{
			var9 += 4;
		}
		var13 = var6[var9];
		var11 = var13[var3->type_matId >> 14];
		if (var7 != (var3->type_matId & 0x3fff))
		{
			var7 = var3->type_matId & 0x3fff;
			var14 = &var4[var7];
			_njSetMaterial(var14);
			if (var5 != NULL)
			{
				var5();
			}
			g_pSOCRender->ShaderSet();
			g_pSOCRender->SetDeviceShader(false);
			g_pSOCRender->CommitDeviceShader(false);
		}
		var11(var3, var1, var2);
	}
	stResetMatrix();
}
