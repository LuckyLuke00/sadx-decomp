#include "decls.h"

// FUNCTION: SADX 0x00432d10
void njScaleEx(NJS_VECTOR *v)
{
	NJS_MATRIX *var1;

	var1 = (NJS_MATRIX *)_nj_current_matrix_ptr_;
	(*var1)[0] *= v->x;
	(*var1)[1] *= v->x;
	(*var1)[2] *= v->x;
	(*var1)[3] *= v->x;
	(*var1)[4] *= v->y;
	(*var1)[5] *= v->y;
	(*var1)[6] *= v->y;
	(*var1)[7] *= v->y;
	(*var1)[8] *= v->z;
	(*var1)[9] *= v->z;
	(*var1)[10] *= v->z;
	(*var1)[11] *= v->z;
}
