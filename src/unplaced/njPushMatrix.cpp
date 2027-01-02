#include "decls.h"

extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
extern int _nj_stack_size_;

// FUNCTION: SADX 0x00430b70
void njPushMatrix(NJS_MATRIX *m)
{
	NJS_MATRIX *var1;

	if (_nj_stack_size_ < _nj_max_stack_size_)
	{
		var1 = (NJS_MATRIX *)_nj_current_matrix_ptr_ + 1;
		if (m == NULL)
		{
			memcpy(var1, (NJS_MATRIX *)_nj_current_matrix_ptr_, 0x40);
		}
		else
		{
			memcpy(var1, m, 0x40);
		}
		_nj_current_matrix_ptr_ += 0x40;
		_nj_stack_size_++;
	}
}
