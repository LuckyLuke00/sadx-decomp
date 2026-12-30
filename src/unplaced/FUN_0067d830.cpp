#include "decls.h"
extern int _nj_current_matrix_ptr_;

// FUNCTION: SADX 0x0067d830
void FUN_0067d830(float *param_1, float param_2, float param_3, float param_4)
{
	if (param_1 == NULL)
	{
		param_1 = (float *)_nj_current_matrix_ptr_;
	}
	param_1[12] += param_2 * param_1[0] + param_3 * param_1[4] + param_4 * param_1[8];
	param_1[13] += param_2 * param_1[1] + param_3 * param_1[5] + param_4 * param_1[9];
	param_1[14] += param_2 * param_1[2] + param_3 * param_1[6] + param_4 * param_1[10];
	param_1[15] += param_2 * param_1[3] + param_3 * param_1[7] + param_4 * param_1[11];
}
