#include "decls.h"

extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
extern int _nj_stack_size_;

// FUNCTION: SADX 0x00433770
void njPushMatrixEx(void)
{
	if (_nj_stack_size_ < _nj_max_stack_size_)
	{
		memcpy((NJS_MATRIX *)_nj_current_matrix_ptr_ + 1, (NJS_MATRIX *)_nj_current_matrix_ptr_, 0x40);
		_nj_current_matrix_ptr_ += 0x40;
		_nj_stack_size_++;
	}
}
