#include "decls.h"
extern unsigned long matctr;
extern NJS_MATRIX DAT_05cced18[0x80];

// FUNCTION: SADX 0x00571750
long GetMMMatrix(unsigned long srcnmb, float (*ansmat)[16])
{
	if (srcnmb >= matctr)
	{
		return 0;
	}
	njSetMatrix((NJS_MATRIX *)ansmat, &DAT_05cced18[srcnmb]);
	return 1;
}
