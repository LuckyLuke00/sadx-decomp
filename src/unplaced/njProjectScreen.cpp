#include "decls.h"

extern struct NJS_SCREEN _nj_screen_;

// FUNCTION: SADX 0x0067d190
void njProjectScreen(NJS_MATRIX *m, NJS_POINT3 *p3, NJS_POINT2 *p2)
{
	float var1;
	float var2;
	float var3;
	float var4;
	float var5;
	float var6;
	float var7;
	float var8;

	if (m == NULL)
	{
		m = (NJS_MATRIX *)_nj_current_matrix_ptr_;
	}
	var1 = p3->x;
	var2 = p3->y;
	var3 = p3->z;
	var5 = (*m)[5] * var2 + (*m)[1] * var1 + (*m)[9] * var3 + (*m)[13];
	var6 = (*m)[6] * var2 + (*m)[2] * var1 + (*m)[10] * var3 + (*m)[14];
	if (var6 != 0.0f)
	{
		var7 = 1.0f / var6;
		var8 = _nj_screen_.dist;
		var4 = (*m)[4] * var2 + (*m)[0] * var1 + (*m)[8] * var3 + (*m)[12];
		p2->x = var4 * var8 * var7 + _nj_screen_.cx;
		p2->y = var5 * var8 * var7 + _nj_screen_.cy;
	}
	else
	{
		p2->x = _nj_screen_.cx;
		p2->y = _nj_screen_.cy;
	}
}
