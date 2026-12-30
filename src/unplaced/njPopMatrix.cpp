#include "decls.h"
extern int _nj_current_matrix_ptr_;
extern int _nj_stack_size_;

// FUNCTION: SADX 0x0067d800
void njPopMatrix(Uint32 n)
{
	if (_nj_stack_size_ - n != 0)
	{
		_nj_current_matrix_ptr_ += -n << 6;
		_nj_stack_size_ -= n;
	}
}
