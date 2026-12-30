#include "decls.h"
extern int _nj_current_matrix_ptr_;

// FUNCTION: SADX 0x004333e0
void njTranslateEx(NJS_VECTOR *v)
{
	float local_8;
	float var1;
	float local_c;
	float *var2;

	local_8 = v->x;
	var1 = v->y;
	local_c = v->z;
	var2 = (float *)_nj_current_matrix_ptr_;
	var2[12] = var1 * var2[4] + local_8 * var2[0] + local_c * var2[8] + var2[12];
	var2[13] = var2[5] * var1 + var2[1] * local_8 + var2[9] * local_c + var2[13];
	var2[14] = var2[6] * var1 + var2[2] * local_8 + var2[10] * local_c + var2[14];
	var2[15] = var2[7] * var1 + var2[3] * local_8 + var2[11] * local_c + var2[15];
}
