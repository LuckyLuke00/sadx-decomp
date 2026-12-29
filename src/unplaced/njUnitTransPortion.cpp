#include "decls.h"
extern int _nj_current_matrix_ptr_;

// FUNCTION: SADX 0x0067da10
void njUnitTransPortion(int m)
{
	if (m == 0)
	{
		m = _nj_current_matrix_ptr_;
	}
	*(float *)((char *)m + 0x30) = 0.0f;
	*(float *)((char *)m + 0x34) = 0.0f;
	*(float *)((char *)m + 0x38) = 0.0f;
	*(float *)((char *)m + 0x3c) = 1.0f;
}
