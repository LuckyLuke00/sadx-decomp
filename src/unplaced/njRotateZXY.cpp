#include "decls.h"

// FUNCTION: SADX 0x0067e600
void njRotateZXY(NJS_MATRIX *m, Angle angx, Angle angy, Angle angz)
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

	if (m == NULL)
	{
		m = (NJS_MATRIX *)_nj_current_matrix_ptr_;
	}
	if (angy != 0)
	{
		var1 = njSin(angy);
		var2 = njCos(angy);
		var3 = (*m)[0];
		var4 = (*m)[1];
		var5 = (*m)[2];
		var6 = (*m)[3];
		(*m)[0] = var2 * var3 - var1 * (*m)[8];
		(*m)[1] = var2 * var4 - var1 * (*m)[9];
		(*m)[2] = var2 * var5 - var1 * (*m)[10];
		(*m)[3] = var2 * var6 - var1 * (*m)[11];
		(*m)[8] = var2 * (*m)[8] + var1 * var3;
		(*m)[9] = var2 * (*m)[9] + var1 * var4;
		(*m)[10] = var2 * (*m)[10] + var1 * var5;
		(*m)[11] = var2 * (*m)[11] + var1 * var6;
	}
	if (angx != 0)
	{
		var1 = njSin(angx);
		var2 = njCos(angx);
		var7 = (*m)[4];
		var8 = (*m)[5];
		var9 = (*m)[6];
		var10 = (*m)[7];
		(*m)[4] = var2 * var7 + var1 * (*m)[8];
		(*m)[5] = var2 * var8 + var1 * (*m)[9];
		(*m)[6] = var2 * var9 + var1 * (*m)[10];
		(*m)[7] = var2 * var10 + var1 * (*m)[11];
		(*m)[8] = var2 * (*m)[8] - var1 * var7;
		(*m)[9] = var2 * (*m)[9] - var1 * var8;
		(*m)[10] = var2 * (*m)[10] - var1 * var9;
		(*m)[11] = var2 * (*m)[11] - var1 * var10;
	}
	if (angz != 0)
	{
		var1 = njSin(angz);
		var2 = njCos(angz);
		var3 = (*m)[0];
		var4 = (*m)[1];
		var5 = (*m)[2];
		var6 = (*m)[3];
		(*m)[0] = var2 * var3 + var1 * (*m)[4];
		(*m)[1] = var2 * var4 + var1 * (*m)[5];
		(*m)[2] = var2 * var5 + var1 * (*m)[6];
		(*m)[3] = var2 * var6 + var1 * (*m)[7];
		(*m)[4] = var2 * (*m)[4] - var1 * var3;
		(*m)[5] = var2 * (*m)[5] - var1 * var4;
		(*m)[6] = var2 * (*m)[6] - var1 * var5;
		(*m)[7] = var2 * (*m)[7] - var1 * var6;
	}
}
