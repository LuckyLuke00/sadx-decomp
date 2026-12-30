#include "decls.h"
extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);

// FUNCTION: SADX 0x0067d3f0
void njGetMatrix(NJS_MATRIX *m)
{
	memcpy(m, (float *)_nj_current_matrix_ptr_, 0x40);
}
