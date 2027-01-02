#include "decls.h"

extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);

// FUNCTION: SADX 0x00436240
void njMultiMatrix(NJS_MATRIX *md, NJS_MATRIX *ms)
{
	NJS_MATRIX var1;
	float *var2;
	float *var3;
	float *var4;

	if (md == NULL)
	{
		memcpy(var1, (float *)_nj_current_matrix_ptr_, 0x40);
		var2 = (float *)_nj_current_matrix_ptr_;
	}
	else
	{
		memcpy(var1, md, 0x40);
		var2 = *md;
	}
	var4 = *ms;
	var3 = var1;
	var2[0] = var4[0] * var3[0] + var4[1] * var3[4] + var4[2] * var3[8] + var4[3] * var3[12];
	var2[1] = var4[0] * var3[1] + var4[1] * var3[5] + var4[2] * var3[9] + var4[3] * var3[13];
	var2[2] = var4[0] * var3[2] + var4[1] * var3[6] + var4[2] * var3[10] + var4[3] * var3[14];
	var2[3] = var4[0] * var3[3] + var4[1] * var3[7] + var4[2] * var3[11] + var4[3] * var3[15];
	var2[4] = var4[4] * var3[0] + var4[5] * var3[4] + var4[6] * var3[8] + var4[7] * var3[12];
	var2[5] = var4[4] * var3[1] + var4[5] * var3[5] + var4[6] * var3[9] + var4[7] * var3[13];
	var2[6] = var4[4] * var3[2] + var4[5] * var3[6] + var4[6] * var3[10] + var4[7] * var3[14];
	var2[7] = var4[4] * var3[3] + var4[5] * var3[7] + var4[6] * var3[11] + var4[7] * var3[15];
	var2[8] = var4[8] * var3[0] + var4[9] * var3[4] + var4[10] * var3[8] + var4[11] * var3[12];
	var2[9] = var4[8] * var3[1] + var4[9] * var3[5] + var4[10] * var3[9] + var4[11] * var3[13];
	var2[10] = var4[8] * var3[2] + var4[9] * var3[6] + var4[10] * var3[10] + var4[11] * var3[14];
	var2[11] = var4[8] * var3[3] + var4[9] * var3[7] + var4[10] * var3[11] + var4[11] * var3[15];
	var2[12] = var4[12] * var3[0] + var4[13] * var3[4] + var4[14] * var3[8] + var4[15] * var3[12];
	var2[13] = var4[12] * var3[1] + var4[13] * var3[5] + var4[14] * var3[9] + var4[15] * var3[13];
	var2[14] = var4[12] * var3[2] + var4[13] * var3[6] + var4[14] * var3[10] + var4[15] * var3[14];
	var2[15] = var4[12] * var3[3] + var4[13] * var3[7] + var4[14] * var3[11] + var4[15] * var3[15];
}
