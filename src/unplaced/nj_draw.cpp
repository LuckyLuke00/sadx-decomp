#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00421470
void njDrawTexture(NJS_TEXTURE_VTX *param_1, Int param_2, Int param_3, Int param_4)
{
	_gjTrans2D(param_4);
	_gjRender2DSet();
	njSetTextureG(param_3);
	stDrawTexture(param_1, param_2);
	_gjRender2DReset();
}

// FUNCTION: SADX 0x004214a0
void njDrawTexture3DExStart(Int param_1)
{
	if (param_1 == 0)
	{
		_gjTrans3D((enum GJ_DEV_BLEND)0);
	}
	else
	{
		_gjTrans3D((enum GJ_DEV_BLEND)2);
	}
	_gjRender3DSet();
	g_pSOCRender->SetFVF(0x142);
	g_pSOCRender->SetSamplerState(1, 2);
	g_pSOCRender->SetSamplerState(2, 2);
}

// FUNCTION: SADX 0x004214f0
void njDrawTexture3DExEnd(void)
{
	FUN_007d21b0();
}

// FUNCTION: SADX 0x00421500
void njQuadTextureStart(Sint32 param_1)
{
	_gjTrans2D(param_1);
	_gjRender2DSet();
	g_pSOCRender->SetFVF(0x144);
	g_pSOCRender->SetSamplerState(1, 2);
	g_pSOCRender->SetSamplerState(2, 2);
}

// FUNCTION: SADX 0x00421550
void njQuadTextureEnd(void)
{
	_gjRender2DReset();
}

// FUNCTION: SADX 0x00421560
void njSetQuadTexture(Sint32 param_1, Uint32 param_2)
{
	stSetQuadColor(param_2);
	stSetTexture((unsigned long)param_1);
}

// DIFF: code: two sums for the second corner load their operands in the other order.
// FUNCTION: SADX 0x00421580
void njDrawQuadTextureEx(struct NJS_QUAD_TEXTURE_EX *param_1)
{
	struct FUN_004295a0_0 *var1;
	float var2;
	float var3;
	float var4;
	float var5;
	float var6;
	float var7;
	unsigned long var8;

	var2 = param_1->x + 0.5;
	var3 = param_1->y + 0.5;
	var4 = param_1->z;
	var5 = _stCalcRHWtoZ(var4);
	var6 = param_1->u;
	var7 = param_1->v;
	var8 = _st_d3d_quad_color_;
	var1 = (struct FUN_004295a0_0 *)_st_d3d_vertexbuff_local_;
	var1->field_0x0 = var2;
	var1->field_0x4 = var3;
	var1->field_0x8 = var5;
	var1->field_0xc = 1.0f;
	var1->field_0x10 = var8;
	var1->field_0x14 = var6;
	var1->field_0x18 = var7;
	var1++;
	var1->field_0x0 = param_1->vx1 + var2;
	var1->field_0x4 = var3 + param_1->vy1;
	var1->field_0x8 = var5;
	var1->field_0xc = 1.0f;
	var1->field_0x10 = var8;
	var1->field_0x14 = param_1->vu1 + var6;
	var1->field_0x18 = var7 + param_1->vv1;
	var1++;
	var2 += param_1->vx2;
	var3 += param_1->vy2;
	var6 += param_1->vu2;
	var7 += param_1->vv2;
	var1->field_0x0 = var2;
	var1->field_0x4 = var3;
	var1->field_0x8 = var5;
	var1->field_0xc = 1.0f;
	var1->field_0x10 = var8;
	var1->field_0x14 = var6;
	var1->field_0x18 = var7;
	var1++;
	var1->field_0x0 = param_1->vx1 + var2;
	var1->field_0x4 = param_1->vy1 + var3;
	var1->field_0x8 = var5;
	var1->field_0xc = 1.0f;
	var1->field_0x10 = var8;
	var1->field_0x14 = param_1->vu1 + var6;
	var1->field_0x18 = param_1->vv1 + var7;
	g_pSOCRender->DrawPrimitiveDirectly(0x144, 4, 2, _st_d3d_vertexbuff_local_, sizeof(struct FUN_004295a0_0));
}

// FUNCTION: SADX 0x004216c0
void njDrawLine2D(struct NJS_POINT2COL *param_1, int param_2, float param_3, unsigned long param_4)
{
	float var1;
	struct NJS_POINT2COL local_14;

	var1 = -1.0 / param_3;
	local_14 = *param_1;
	if (1.0 < var1)
	{
		var1 = 1.0;
	}
	if ((param_4 & 0x80000000) == 0)
	{
		local_14.tex = 0;
	}
	_gjTrans2D(param_4 & 0x40);
	_gjRender2DSet();
	stDrawLine2D(&local_14, var1);
	_gjRender2DReset();
}

// FUNCTION: SADX 0x00421740
void njDrawPolygon2D(struct NJS_POINT2COL *param_1, int param_2, float param_3, unsigned long param_4)
{
	struct NJS_POINT2COL local_14;

	local_14 = *param_1;
	local_14.num = param_2;
	if (param_2 > 2)
	{
		param_3 = -1.0 / param_3;
		if (1.0 < param_3)
		{
			param_3 = 1.0;
		}
		if ((param_4 & 0x80000000) == 0)
		{
			local_14.tex = 0;
		}
		_gjTrans2D(param_4 & 0x40);
		stResetTexture();
		_gjRender2DSet();
		stDrawTriangleFan2D(&local_14, param_3);
		_gjRender2DReset();
	}
}

// FUNCTION: SADX 0x004217d0
void njDrawSprite2D(struct NJS_SPRITE *param_1, int param_2, float param_3, unsigned long param_4)
{
	struct NJS_QUAD_TEXTURE_EX var1;
	struct NJS_POINT3 var2;
	struct NJS_TEXANIM *var3;
	union NJS_COLOR var4;
	float var5;
	float var6;
	float var7;
	float var8;
	float var9;
	float var10;
	float var11;
	float var12;
	float var13;
	float var14;

	if (param_1 != NULL && param_1->tlist != NULL)
	{
		njSetTexture(param_1->tlist);
		var3 = &param_1->tanim[param_2];
		var5 = var3->u1 * 0.003921569f;
		var6 = var3->v1 * 0.003921569f;
		var7 = var3->u2 * 0.003921569f;
		var8 = var3->v2 * 0.003921569f;
		var9 = -var3->cx;
		var10 = -var3->cy;
		var11 = var9 + var3->sx;
		var12 = var10 + var3->sy;
		var9 *= param_1->sx;
		var11 *= param_1->sx;
		var10 *= param_1->sy;
		var12 *= param_1->sy;
		if ((param_4 & 1) != 0)
		{
			njPushMatrix(&_nj_unit_matrix_);
			njRotateZ(NULL, param_1->ang);
			var2.x = var9;
			var2.y = var10;
			var2.z = 0.0f;
			njCalcVector(NULL, &var2, &var2);
			var1.x = param_1->p.x + var2.x;
			var1.y = param_1->p.y + var2.y;
			var1.z = -1.0 / param_3;
			var13 = var2.x;
			var14 = var2.y;
			var2.x = var11;
			var2.y = var10;
			var2.z = 0.0f;
			njCalcVector(NULL, &var2, &var2);
			var1.vx1 = var2.x - var13;
			var1.vy1 = var2.y - var14;
			var2.x = var9;
			var2.y = var12;
			var2.z = 0.0f;
			njCalcVector(NULL, &var2, &var2);
			var1.vx2 = var2.x - var13;
			var1.vy2 = var2.y - var14;
			njPopMatrixEx();
		}
		else
		{
			var1.x = param_1->p.x + var9;
			var1.y = param_1->p.y + var10;
			var1.z = -1.0 / param_3;
			var1.vx1 = var11 - var9;
			var1.vy1 = 0.0f;
			var1.vx2 = 0.0f;
			var1.vy2 = var12 - var10;
		}
		if ((param_4 & 4) != 0)
		{
			float var15 = var5;
			var5 = var7;
			var7 = var15;
		}
		if ((param_4 & 8) != 0)
		{
			float var16 = var6;
			var6 = var8;
			var8 = var16;
		}
		var1.u = var5;
		var1.v = var6;
		var1.vu1 = var7 - var5;
		var1.vv1 = 0.0f;
		var1.vu2 = 0.0f;
		var1.vv2 = var8 - var6;
		if ((param_4 & 2) != 0)
		{
			var4.argb.b = (unsigned char)(_nj_constant_material_.b * 255.0f);
			var4.argb.g = (unsigned char)(_nj_constant_material_.g * 255.0f);
			var4.argb.r = (unsigned char)(_nj_constant_material_.r * 255.0f);
			var4.argb.a = (unsigned char)(_nj_constant_material_.a * 255.0f);
		}
		else
		{
			var4.color = 0xffffffff;
		}
		njQuadTextureStart((param_4 & 0x20) == 0x20);
		njSetQuadTexture(var3->texid, var4.color);
		njDrawQuadTextureEx(&var1);
		njQuadTextureEnd();
	}
}

// DIFF: code: the game keeps the first corner on the float stack across the scale branch.
// FUNCTION: SADX 0x00421b30
void njDrawSprite3D(struct NJS_SPRITE *param_1, int param_2, unsigned long param_3)
{
	struct NJS_POINT3 var1;
	struct NJS_TEXANIM *var2;
	union NJS_COLOR var4;
	float var5;
	float var6;
	float var7;
	float var8;
	float var9;
	float var10;
	float var11;
	float var12;
	float var13;

	if (param_1 != NULL && param_1->tlist != NULL)
	{
		var2 = &param_1->tanim[param_2];
		njSetTexture(param_1->tlist);
		njSetTextureNum(var2->texid);
		var5 = -var2->cx;
		var6 = -var2->cy;
		var7 = var5 + var2->sx;
		var8 = var6 + var2->sy;
		if ((param_3 & 0x10) != 0)
		{
			njCalcPoint(NULL, &param_1->p, &var1);
			if (!(var1.z > 0.0f))
			{
				return;
			}
			var13 = _nj_screen_.dist / var1.z;
			var1.x = var1.x * var13 + _nj_screen_high_.cx;
			var1.y = var1.y * var13 + _nj_screen_high_.cy;
			var5 *= var13;
			var6 *= var13;
			var7 *= var13;
			var8 *= var13;
		}
		else
		{
			var1.x = param_1->p.x;
			var1.y = param_1->p.y;
			var1.z = param_1->p.z;
		}
		var5 = var5 * param_1->sx + var1.x;
		var6 = var6 * param_1->sy + var1.y;
		var7 = var7 * param_1->sx + var1.x;
		var8 = var8 * param_1->sy + var1.y;
		var9 = var2->u1 * 0.003921569f;
		var10 = var2->v1 * 0.003921569f;
		var11 = var2->u2 * 0.003921569f;
		var12 = var2->v2 * 0.003921569f;
		if ((param_3 & 2) != 0)
		{
			var4.argb.b = (unsigned char)(_nj_constant_material_.b * 255.0f);
			var4.argb.g = (unsigned char)(_nj_constant_material_.g * 255.0f);
			var4.argb.r = (unsigned char)(_nj_constant_material_.r * 255.0f);
			var4.argb.a = (unsigned char)(_nj_constant_material_.a * 255.0f);
		}
		else
		{
			var4.color = 0xffffffff;
		}
		if ((param_3 & 4) != 0)
		{
			float var15 = var9;
			var9 = var11;
			var11 = var15;
		}
		if ((param_3 & 8) != 0)
		{
			float var16 = var10;
			var10 = var12;
			var12 = var16;
		}
		g_pSOCRender->SetSamplerState(1, 2);
		g_pSOCRender->SetSamplerState(2, 2);
		_gjRender3DSet();
		if ((param_3 & 0x10) != 0)
		{
			struct FUN_004295a0_0 *var17;
			float var18;

			if ((param_3 & 0x20) != 0)
			{
				_gjTrans2D(2);
			}
			else
			{
				_gjTrans2D(0);
			}
			var17 = (struct FUN_004295a0_0 *)_st_d3d_vertexbuff_local_;
			if (var1.z < 1.5259021893143654e-05f)
			{
				var18 = 0.0f;
			}
			else
			{
				var18 = _stCalcRHWtoZ(1.0f / var1.z);
			}
			var17->field_0x0 = var5;
			var17->field_0x4 = var6;
			var17->field_0x8 = var18;
			var17->field_0xc = 1.0f;
			var17->field_0x10 = var4.color;
			var17->field_0x14 = var9;
			var17->field_0x18 = var10;
			var17++;
			var17->field_0x0 = var7;
			var17->field_0x4 = var6;
			var17->field_0x8 = var18;
			var17->field_0xc = 1.0f;
			var17->field_0x10 = var4.color;
			var17->field_0x14 = var11;
			var17->field_0x18 = var10;
			var17++;
			var17->field_0x0 = var5;
			var17->field_0x4 = var8;
			var17->field_0x8 = var18;
			var17->field_0xc = 1.0f;
			var17->field_0x10 = var4.color;
			var17->field_0x14 = var9;
			var17->field_0x18 = var12;
			var17++;
			var17->field_0x0 = var7;
			var17->field_0x4 = var8;
			var17->field_0x8 = var18;
			var17->field_0xc = 1.0f;
			var17->field_0x10 = var4.color;
			var17->field_0x14 = var11;
			var17->field_0x18 = var12;
			g_pSOCRender->SetFVF(0x144);
			g_pSOCRender->DrawPrimitiveDirectly(0x144, 4, 2, _st_d3d_vertexbuff_local_, sizeof(struct FUN_004295a0_0));
			FUN_007d21b0();
		}
		else
		{
			struct FUN_0042c090_0 *var19;

			stPreCalcMatrix();
			if ((param_3 & 0x20) != 0)
			{
				_gjTrans3D((enum GJ_DEV_BLEND)2);
			}
			else
			{
				_gjTrans3D((enum GJ_DEV_BLEND)0);
			}
			stSetMatrixLocalToCamera();
			var19 = (struct FUN_0042c090_0 *)_st_d3d_vertexbuff_local_;
			var19->field_0x0.x = var5;
			var19->field_0x0.y = var6;
			var19->field_0x0.z = var1.z;
			var19->field_0xc = var4.color;
			var19->field_0x10 = var9;
			var19->field_0x14 = var10;
			var19++;
			var19->field_0x0.x = var7;
			var19->field_0x0.y = var6;
			var19->field_0x0.z = var1.z;
			var19->field_0xc = var4.color;
			var19->field_0x10 = var11;
			var19->field_0x14 = var10;
			var19++;
			var19->field_0x0.x = var5;
			var19->field_0x0.y = var8;
			var19->field_0x0.z = var1.z;
			var19->field_0xc = var4.color;
			var19->field_0x10 = var9;
			var19->field_0x14 = var12;
			var19++;
			var19->field_0x0.x = var7;
			var19->field_0x0.y = var8;
			var19->field_0x0.z = var1.z;
			var19->field_0xc = var4.color;
			var19->field_0x10 = var11;
			var19->field_0x14 = var12;
			g_pSOCRender->SetFVF(0x142);
			g_pSOCRender->DrawPrimitiveDirectly(0x142, 4, 2, _st_d3d_vertexbuff_local_, sizeof(struct FUN_0042c090_0));
			stResetMatrix();
			FUN_007d21b0();
		}
	}
}

// FUNCTION: SADX 0x00421ff0
void njDrawLine3D(struct NJS_POINT3COL *param_1, int param_2, unsigned long param_3)
{
	struct NJS_POINT3COL local_14;

	local_14 = *param_1;
	if ((param_3 & 0x80000000) == 0)
	{
		local_14.tex = 0;
	}
	if ((param_3 & 0x40) != 0)
	{
		_gjTrans3D((enum GJ_DEV_BLEND)2);
	}
	else
	{
		_gjTrans3D((enum GJ_DEV_BLEND)0);
	}
	_gjRender3DSet();
	stDrawLine3D(&local_14);
	FUN_007d21b0();
}

// FUNCTION: SADX 0x00422050
void njDrawQuadTexture(struct NJS_QUAD_TEXTURE *param_1, float param_2)
{
	struct NJS_QUAD_TEXTURE_EX var1;

	var1.x = param_1->x1;
	var1.y = param_1->y1;
	var1.z = param_2;
	var1.vx1 = param_1->x2 - param_1->x1;
	var1.vy1 = 0.0f;
	var1.vx2 = 0.0f;
	var1.vy2 = param_1->y2 - param_1->y1;
	var1.u = param_1->u1;
	var1.v = param_1->v1;
	var1.vu1 = param_1->u2 - param_1->u1;
	var1.vv1 = 0.0f;
	var1.vu2 = 0.0f;
	var1.vv2 = param_1->v2 - param_1->v1;
	njDrawQuadTextureEx(&var1);
}

// FUNCTION: SADX 0x004220c0
void njDrawTriangle2D(struct NJS_POINT2COL *param_1, int param_2, float param_3, unsigned long param_4)
{
	struct NJS_POINT2COL local_14;

	if ((param_4 & 1) != 0)
	{
		njDrawPolygon2D(param_1, param_2 + 2, param_3, param_4);
		return;
	}
	param_3 = -1.0 / param_3;
	local_14 = *param_1;
	if (1.0 < param_3)
	{
		param_3 = 1.0;
	}
	if ((param_4 & 0x80000000) == 0)
	{
		local_14.tex = 0;
	}
	_gjTrans2D(param_4 & 0x40);
	stResetTexture();
	_gjRender2DSet();
	if ((param_4 & 2) != 0)
	{
		local_14.num = (unsigned long)(param_2 + 2);
		stDrawTriangleStrip2D(&local_14, param_3);
	}
	else
	{
		local_14.num = (unsigned long)(param_2 * 3);
		stDrawTriangleList2D(&local_14, param_3);
	}
	_gjRender2DReset();
}

// FUNCTION: SADX 0x004221a0
void njDrawTexture3DExSetData(NJS_TEXTURE_VTX *param_1, Int param_2)
{
	int var1;
	struct FUN_0042c090_0 *var2;

	if (param_2 > 2)
	{
		stPreCalcMatrix();
		stSetMatrixLocalToCamera();
		var2 = (struct FUN_0042c090_0 *)_st_d3d_vertexbuff_local_;
		for (var1 = param_2; var1 != 0; var1--)
		{
			var2->field_0x0 = *(struct NJS_POINT3 *)param_1;
			var2->field_0x10 = param_1->u;
			var2->field_0x14 = param_1->v;
			var2->field_0xc = param_1->col;
			param_1++;
			var2++;
		}
		g_pSOCRender->DrawPrimitiveDirectly(0x142, 4, param_2 - 2, _st_d3d_vertexbuff_local_, sizeof(struct FUN_0042c090_0));
		stResetMatrix();
	}
}

// FUNCTION: SADX 0x00422220
static void FUN_00422220(struct NJS_POINT3COL *param_1, int param_2)
{
	struct NJS_POINT3 *var1;
	union NJS_COLOR *var2;
	struct FUN_0042bdc0_0 *var3;

	var1 = param_1->p;
	var3 = (struct FUN_0042bdc0_0 *)_st_d3d_vertexbuff_local_;
	var2 = param_1->col;
	while (param_2 != 0)
	{
		var3->field_0x0 = *var1;
		var3->field_0xc = var2->color;
		var3++;
		param_2--;
		var1++;
		var2++;
	}
}

// FUNCTION: SADX 0x00422260
static void FUN_00422260(struct NJS_POINT3COL *param_1, int param_2)
{
	struct NJS_POINT3 *var1;
	union NJS_COLOR *var2;
	union NJS_COLOR *var3;
	struct FUN_0042c090_0 *var4;

	var1 = param_1->p;
	var4 = (struct FUN_0042c090_0 *)_st_d3d_vertexbuff_local_;
	var2 = param_1->col;
	var3 = param_1->tex;
	while (param_2 != 0)
	{
		var4->field_0x0 = *var1;
		var4->field_0x10 = var3->tex.u * 0.003921569f;
		var4->field_0x14 = var3->tex.v * 0.003921569f;
		var4->field_0xc = var2->color;
		var4++;
		param_2--;
		var1++;
		var2++;
		var3++;
	}
}

// FUNCTION: SADX 0x00422330
void njDrawPolygon3D(struct NJS_POINT3COL *param_1, int param_2, unsigned long param_3)
{
	struct NJS_POINT3COL local_14;
	int var1;
	int var2;

	local_14 = *param_1;
	local_14.num = param_2;
	if (param_2 > 2)
	{
		if ((param_3 & 0x40) != 0)
		{
			_gjTrans3D((enum GJ_DEV_BLEND)2);
		}
		else
		{
			_gjTrans3D((enum GJ_DEV_BLEND)0);
		}
		_gjRender3DSet();
		stPreCalcMatrix();
		stSetMatrixLocalToCamera();
		if ((param_3 & 0x80000000) == 0)
		{
			stResetTexture();
			FUN_00422220(&local_14, param_2);
			var1 = 0x42;
			var2 = sizeof(struct FUN_0042bdc0_0);
		}
		else
		{
			FUN_00422260(&local_14, param_2);
			var1 = 0x142;
			var2 = sizeof(struct FUN_0042c090_0);
		}
		g_pSOCRender->SetFVF(var1);
		g_pSOCRender->DrawPrimitiveDirectly(var1, 5, param_2 - 2, _st_d3d_vertexbuff_local_, var2);
		stResetMatrix();
		FUN_007d21b0();
	}
}

// FUNCTION: SADX 0x004223f0
void njDrawTriangle3D(struct NJS_POINT3COL *param_1, int param_2, unsigned long param_3)
{
	int var1;
	int var2;
	int var3;

	if (param_1 != NULL)
	{
		if (param_2 > 2)
		{
			_gjRender3DSet();
			stPreCalcMatrix();
			stSetMatrixLocalToCamera();
			if ((param_3 & 0x40) != 0)
			{
				_gjTrans3D((enum GJ_DEV_BLEND)2);
			}
			else
			{
				_gjTrans3D((enum GJ_DEV_BLEND)0);
			}
			if ((param_3 & 0x80000000) == 0)
			{
				stResetTexture();
				FUN_00422220(param_1, param_2);
				var1 = 0x42;
				var2 = sizeof(struct FUN_0042bdc0_0);
			}
			else
			{
				FUN_00422260(param_1, param_2);
				var1 = 0x142;
				var2 = sizeof(struct FUN_0042c090_0);
			}
			if ((param_3 & 2) != 0)
			{
				var3 = 5;
			}
			else
			{
				var3 = 6;
			}
			g_pSOCRender->SetFVF(var1);
			switch (var3)
			{
			case 5:
				g_pSOCRender->DrawPrimitiveDirectly(var1, 4, param_2 - 2, _st_d3d_vertexbuff_local_, var2);
				break;
			case 6:
				g_pSOCRender->DrawPrimitiveDirectly(var1, 5, param_2 - 2, _st_d3d_vertexbuff_local_, var2);
				break;
			}
			stResetMatrix();
			FUN_007d21b0();
		}
	}
}
