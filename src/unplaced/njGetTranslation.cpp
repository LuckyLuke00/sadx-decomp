#include "decls.h"
extern int _nj_current_matrix_ptr_;

// FUNCTION: SADX 0x0067d490
void njGetTranslation(NJS_MATRIX *m, NJS_POINT3 *p)
{
	if (m == 0)
	{
		m = (NJS_MATRIX *)_nj_current_matrix_ptr_;
	}
	p->x = (*m)[12];
	p->y = (*m)[13];
	p->z = (*m)[14];
}
