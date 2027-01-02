#include "decls.h"

// DIFF: code: the game keeps one zero on the float stack for two tests and compares two flags the other way round.
// FUNCTION: SADX 0x0067dbc0
void njRotate(NJS_MATRIX *m, NJS_VECTOR *v, Angle ang)
{
	float var1;
	float var2;
	float var3;
	float var4;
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
	float var15;
	float var16;
	float var17;
	float var18;
	float var19;

	var1 = v->x;
	var2 = v->y;
	var3 = v->z;
	var4 = njSqrt(var2 * var2 + var3 * var3);
	if ((var3 == 0.0f) & (var2 != 0.0f))
	{
		if (var2 > 0.0f)
		{
			var6 = 1.0f;
		}
		else
		{
			var6 = -1.0f;
		}
		var7 = 0.0f;
	}
	else if (var2 == 0.0f)
	{
		var6 = 0.0f;
		if (var3 > 0.0f)
		{
			var7 = 1.0f;
		}
		else
		{
			var7 = -1.0f;
		}
	}
	else
	{
		var5 = 1.0f / var4;
		var6 = var2 * var5;
		var7 = var3 * var5;
	}
	if ((var4 == 0.0f) & (0.0f != var1))
	{
		if (var1 > 0.0f)
		{
			var8 = 1.0f;
		}
		else
		{
			var8 = -1.0f;
		}
		var9 = 0.0f;
	}
	else if (var1 == 0.0f)
	{
		var8 = 0.0f;
		if (var4 > 0.0f)
		{
			var9 = 1.0f;
		}
		else
		{
			var9 = -1.0f;
		}
	}
	else
	{
		var8 = var1;
		var9 = var4;
	}
	if (m == NULL)
	{
		m = (NJS_MATRIX *)_nj_current_matrix_ptr_;
	}
	var16 = (*m)[4];
	var17 = (*m)[5];
	var18 = (*m)[6];
	var19 = (*m)[7];
	(*m)[4] = var7 * var16 + (-var6) * (*m)[8];
	(*m)[5] = var7 * var17 + (-var6) * (*m)[9];
	(*m)[6] = var7 * var18 + (-var6) * (*m)[10];
	(*m)[7] = var7 * var19 + (-var6) * (*m)[11];
	(*m)[8] = var7 * (*m)[8] - (-var6) * var16;
	(*m)[9] = var7 * (*m)[9] - (-var6) * var17;
	(*m)[10] = var7 * (*m)[10] - (-var6) * var18;
	(*m)[11] = var7 * (*m)[11] - (-var6) * var19;
	var12 = (*m)[0];
	var13 = (*m)[1];
	var14 = (*m)[2];
	var15 = (*m)[3];
	(*m)[0] = var9 * var12 - var8 * (*m)[8];
	(*m)[1] = var9 * var13 - var8 * (*m)[9];
	(*m)[2] = var9 * var14 - var8 * (*m)[10];
	(*m)[3] = var9 * var15 - var8 * (*m)[11];
	(*m)[8] = var9 * (*m)[8] + var8 * var12;
	(*m)[9] = var9 * (*m)[9] + var8 * var13;
	(*m)[10] = var9 * (*m)[10] + var8 * var14;
	(*m)[11] = var9 * (*m)[11] + var8 * var15;
	var10 = njSin(ang);
	var11 = njCos(ang);
	var12 = (*m)[0];
	var13 = (*m)[1];
	var14 = (*m)[2];
	var15 = (*m)[3];
	(*m)[0] = var11 * var12 + var10 * (*m)[4];
	(*m)[1] = var11 * var13 + var10 * (*m)[5];
	(*m)[2] = var11 * var14 + var10 * (*m)[6];
	(*m)[3] = var11 * var15 + var10 * (*m)[7];
	(*m)[4] = var11 * (*m)[4] - var10 * var12;
	(*m)[5] = var11 * (*m)[5] - var10 * var13;
	(*m)[6] = var11 * (*m)[6] - var10 * var14;
	(*m)[7] = var11 * (*m)[7] - var10 * var15;
	var12 = (*m)[0];
	var13 = (*m)[1];
	var14 = (*m)[2];
	var15 = (*m)[3];
	(*m)[0] = var9 * var12 - (-var8) * (*m)[8];
	(*m)[1] = var9 * var13 - (-var8) * (*m)[9];
	(*m)[2] = var9 * var14 - (-var8) * (*m)[10];
	(*m)[3] = var9 * var15 - (-var8) * (*m)[11];
	(*m)[8] = var9 * (*m)[8] + (-var8) * var12;
	(*m)[9] = var9 * (*m)[9] + (-var8) * var13;
	(*m)[10] = var9 * (*m)[10] + (-var8) * var14;
	(*m)[11] = var9 * (*m)[11] + (-var8) * var15;
	var16 = (*m)[4];
	var17 = (*m)[5];
	var18 = (*m)[6];
	var19 = (*m)[7];
	(*m)[4] = var7 * var16 + var6 * (*m)[8];
	(*m)[5] = var7 * var17 + var6 * (*m)[9];
	(*m)[6] = var7 * var18 + var6 * (*m)[10];
	(*m)[7] = var7 * var19 + var6 * (*m)[11];
	(*m)[8] = var7 * (*m)[8] - var6 * var16;
	(*m)[9] = var7 * (*m)[9] - var6 * var17;
	(*m)[10] = var7 * (*m)[10] - var6 * var18;
	(*m)[11] = var7 * (*m)[11] - var6 * var19;
}
