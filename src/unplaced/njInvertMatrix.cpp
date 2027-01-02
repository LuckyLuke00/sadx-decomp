#include "decls.h"

extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);

// FUNCTION: SADX 0x004364a0
Bool njInvertMatrix(NJS_MATRIX *m)
{
	NJS_MATRIX var1;
	float var2;
	float *var3;

	if (m == NULL)
	{
		m = (NJS_MATRIX *)_nj_current_matrix_ptr_;
	}
	var2 = njDetMatrix(m);
	if (var2 != 0.0f)
	{
		var2 = 1.0f / var2;
		memcpy(var1, m, 0x40);
		var3 = var1;
		(*m)[0] = (var3[5] * var3[10] * var3[15] + var3[6] * var3[11] * var3[13] + var3[7] * var3[9] * var3[14] - var3[7] * var3[10] * var3[13] - var3[6] * var3[9] * var3[15] - var3[5] * var3[11] * var3[14]) * var2;
		(*m)[1] = -((var3[1] * var3[10] * var3[15] + var3[2] * var3[11] * var3[13] + var3[3] * var3[9] * var3[14] - var3[3] * var3[10] * var3[13] - var3[2] * var3[9] * var3[15] - var3[1] * var3[11] * var3[14]) * var2);
		(*m)[2] = (var3[1] * var3[6] * var3[15] + var3[2] * var3[7] * var3[13] + var3[3] * var3[5] * var3[14] - var3[3] * var3[6] * var3[13] - var3[2] * var3[5] * var3[15] - var3[1] * var3[7] * var3[14]) * var2;
		(*m)[3] = -((var3[1] * var3[6] * var3[11] + var3[2] * var3[7] * var3[9] + var3[3] * var3[5] * var3[10] - var3[3] * var3[6] * var3[9] - var3[2] * var3[5] * var3[11] - var3[1] * var3[7] * var3[10]) * var2);
		(*m)[4] = -((var3[4] * var3[10] * var3[15] + var3[6] * var3[11] * var3[12] + var3[7] * var3[8] * var3[14] - var3[7] * var3[10] * var3[12] - var3[6] * var3[8] * var3[15] - var3[4] * var3[11] * var3[14]) * var2);
		(*m)[5] = (var3[0] * var3[10] * var3[15] + var3[2] * var3[11] * var3[12] + var3[3] * var3[8] * var3[14] - var3[3] * var3[10] * var3[12] - var3[2] * var3[8] * var3[15] - var3[0] * var3[11] * var3[14]) * var2;
		(*m)[6] = -((var3[0] * var3[6] * var3[15] + var3[2] * var3[7] * var3[12] + var3[3] * var3[4] * var3[14] - var3[3] * var3[6] * var3[12] - var3[2] * var3[4] * var3[15] - var3[0] * var3[7] * var3[14]) * var2);
		(*m)[7] = (var3[0] * var3[6] * var3[11] + var3[2] * var3[7] * var3[8] + var3[3] * var3[4] * var3[10] - var3[3] * var3[6] * var3[8] - var3[2] * var3[4] * var3[11] - var3[0] * var3[7] * var3[10]) * var2;
		(*m)[8] = (var3[4] * var3[9] * var3[15] + var3[5] * var3[11] * var3[12] + var3[7] * var3[8] * var3[13] - var3[7] * var3[9] * var3[12] - var3[5] * var3[8] * var3[15] - var3[4] * var3[11] * var3[13]) * var2;
		(*m)[9] = -((var3[0] * var3[9] * var3[15] + var3[1] * var3[11] * var3[12] + var3[3] * var3[8] * var3[13] - var3[3] * var3[9] * var3[12] - var3[1] * var3[8] * var3[15] - var3[0] * var3[11] * var3[13]) * var2);
		(*m)[10] = (var3[0] * var3[5] * var3[15] + var3[1] * var3[7] * var3[12] + var3[3] * var3[4] * var3[13] - var3[3] * var3[5] * var3[12] - var3[1] * var3[4] * var3[15] - var3[0] * var3[7] * var3[13]) * var2;
		(*m)[11] = -((var3[0] * var3[5] * var3[11] + var3[1] * var3[7] * var3[8] + var3[3] * var3[4] * var3[9] - var3[3] * var3[5] * var3[8] - var3[1] * var3[4] * var3[11] - var3[0] * var3[7] * var3[9]) * var2);
		(*m)[12] = -((var3[4] * var3[9] * var3[14] + var3[5] * var3[10] * var3[12] + var3[6] * var3[8] * var3[13] - var3[6] * var3[9] * var3[12] - var3[5] * var3[8] * var3[14] - var3[4] * var3[10] * var3[13]) * var2);
		(*m)[13] = (var3[0] * var3[9] * var3[14] + var3[1] * var3[10] * var3[12] + var3[2] * var3[8] * var3[13] - var3[2] * var3[9] * var3[12] - var3[1] * var3[8] * var3[14] - var3[0] * var3[10] * var3[13]) * var2;
		(*m)[14] = -((var3[0] * var3[5] * var3[14] + var3[1] * var3[6] * var3[12] + var3[2] * var3[4] * var3[13] - var3[2] * var3[5] * var3[12] - var3[1] * var3[4] * var3[14] - var3[0] * var3[6] * var3[13]) * var2);
		(*m)[15] = (var3[0] * var3[5] * var3[10] + var3[1] * var3[6] * var3[8] + var3[2] * var3[4] * var3[9] - var3[2] * var3[5] * var3[8] - var3[1] * var3[4] * var3[10] - var3[0] * var3[6] * var3[9]) * var2;
		return 1;
	}
	else
	{
		(*m)[0] = 3.4e38f;
		(*m)[1] = 3.4e38f;
		(*m)[2] = 3.4e38f;
		(*m)[3] = 3.4e38f;
		(*m)[4] = 3.4e38f;
		(*m)[5] = 3.4e38f;
		(*m)[6] = 3.4e38f;
		(*m)[7] = 3.4e38f;
		(*m)[8] = 3.4e38f;
		(*m)[9] = 3.4e38f;
		(*m)[10] = 3.4e38f;
		(*m)[11] = 3.4e38f;
		(*m)[12] = 3.4e38f;
		(*m)[13] = 3.4e38f;
		(*m)[14] = 3.4e38f;
		(*m)[15] = 3.4e38f;
		return 0;
	}
}
