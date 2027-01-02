#include "decls.h"

// FUNCTION: SADX 0x00432d90
void njRotateEx(Angle *ang, Sint32 lv)
{
	NJS_MATRIX *var1;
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

	var1 = (NJS_MATRIX *)_nj_current_matrix_ptr_;
	if (lv != 0)
	{
		if (ang[1] != 0)
		{
			var2 = njSin(ang[1]);
			var3 = njCos(ang[1]);
			var4 = (*var1)[0];
			var5 = (*var1)[1];
			var6 = (*var1)[2];
			var7 = (*var1)[3];
			(*var1)[0] = var3 * var4 - var2 * (*var1)[8];
			(*var1)[1] = var3 * var5 - var2 * (*var1)[9];
			(*var1)[2] = var3 * var6 - var2 * (*var1)[10];
			(*var1)[3] = var3 * var7 - var2 * (*var1)[11];
			(*var1)[8] = var3 * (*var1)[8] + var2 * var4;
			(*var1)[9] = var3 * (*var1)[9] + var2 * var5;
			(*var1)[10] = var3 * (*var1)[10] + var2 * var6;
			(*var1)[11] = var3 * (*var1)[11] + var2 * var7;
		}
		if (ang[0] != 0)
		{
			var2 = njSin(ang[0]);
			var3 = njCos(ang[0]);
			var8 = (*var1)[4];
			var9 = (*var1)[5];
			var10 = (*var1)[6];
			var11 = (*var1)[7];
			(*var1)[4] = var3 * var8 + var2 * (*var1)[8];
			(*var1)[5] = var3 * var9 + var2 * (*var1)[9];
			(*var1)[6] = var3 * var10 + var2 * (*var1)[10];
			(*var1)[7] = var3 * var11 + var2 * (*var1)[11];
			(*var1)[8] = var3 * (*var1)[8] - var2 * var8;
			(*var1)[9] = var3 * (*var1)[9] - var2 * var9;
			(*var1)[10] = var3 * (*var1)[10] - var2 * var10;
			(*var1)[11] = var3 * (*var1)[11] - var2 * var11;
		}
		if (ang[2] != 0)
		{
			var2 = njSin(ang[2]);
			var3 = njCos(ang[2]);
			var4 = (*var1)[0];
			var5 = (*var1)[1];
			var6 = (*var1)[2];
			var7 = (*var1)[3];
			(*var1)[0] = var3 * var4 + var2 * (*var1)[4];
			(*var1)[1] = var3 * var5 + var2 * (*var1)[5];
			(*var1)[2] = var3 * var6 + var2 * (*var1)[6];
			(*var1)[3] = var3 * var7 + var2 * (*var1)[7];
			(*var1)[4] = var3 * (*var1)[4] - var2 * var4;
			(*var1)[5] = var3 * (*var1)[5] - var2 * var5;
			(*var1)[6] = var3 * (*var1)[6] - var2 * var6;
			(*var1)[7] = var3 * (*var1)[7] - var2 * var7;
		}
	}
	else
	{
		if (ang[2] != 0)
		{
			var2 = njSin(ang[2]);
			var3 = njCos(ang[2]);
			var4 = (*var1)[0];
			var5 = (*var1)[1];
			var6 = (*var1)[2];
			var7 = (*var1)[3];
			(*var1)[0] = var3 * var4 + var2 * (*var1)[4];
			(*var1)[1] = var3 * var5 + var2 * (*var1)[5];
			(*var1)[2] = var3 * var6 + var2 * (*var1)[6];
			(*var1)[3] = var3 * var7 + var2 * (*var1)[7];
			(*var1)[4] = var3 * (*var1)[4] - var2 * var4;
			(*var1)[5] = var3 * (*var1)[5] - var2 * var5;
			(*var1)[6] = var3 * (*var1)[6] - var2 * var6;
			(*var1)[7] = var3 * (*var1)[7] - var2 * var7;
		}
		if (ang[1] != 0)
		{
			var2 = njSin(ang[1]);
			var3 = njCos(ang[1]);
			var4 = (*var1)[0];
			var5 = (*var1)[1];
			var6 = (*var1)[2];
			var7 = (*var1)[3];
			(*var1)[0] = var3 * var4 - var2 * (*var1)[8];
			(*var1)[1] = var3 * var5 - var2 * (*var1)[9];
			(*var1)[2] = var3 * var6 - var2 * (*var1)[10];
			(*var1)[3] = var3 * var7 - var2 * (*var1)[11];
			(*var1)[8] = var3 * (*var1)[8] + var2 * var4;
			(*var1)[9] = var3 * (*var1)[9] + var2 * var5;
			(*var1)[10] = var3 * (*var1)[10] + var2 * var6;
			(*var1)[11] = var3 * (*var1)[11] + var2 * var7;
		}
		if (ang[0] != 0)
		{
			var2 = njSin(ang[0]);
			var3 = njCos(ang[0]);
			var8 = (*var1)[4];
			var9 = (*var1)[5];
			var10 = (*var1)[6];
			var11 = (*var1)[7];
			(*var1)[4] = var3 * var8 + var2 * (*var1)[8];
			(*var1)[5] = var3 * var9 + var2 * (*var1)[9];
			(*var1)[6] = var3 * var10 + var2 * (*var1)[10];
			(*var1)[7] = var3 * var11 + var2 * (*var1)[11];
			(*var1)[8] = var3 * (*var1)[8] - var2 * var8;
			(*var1)[9] = var3 * (*var1)[9] - var2 * var9;
			(*var1)[10] = var3 * (*var1)[10] - var2 * var10;
			(*var1)[11] = var3 * (*var1)[11] - var2 * var11;
		}
	}
}
