#include "decls.h"
#include <string.h>

// FUNCTION: SADX 0x0067d9e0
void njUnitMatrix(NJS_MATRIX *m)
{
	if (m == NULL)
	{
		memcpy((NJS_MATRIX *)_nj_current_matrix_ptr_, &_nj_unit_matrix_, 0x40);
	}
	else
	{
		memcpy(m, &_nj_unit_matrix_, 0x40);
	}
}
