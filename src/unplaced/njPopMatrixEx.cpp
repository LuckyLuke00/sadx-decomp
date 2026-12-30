#include "decls.h"
extern int _nj_current_matrix_ptr_;
extern int _nj_stack_size_;

// FUNCTION: SADX 0x00430990
void njPopMatrixEx(void)
{
	if (_nj_stack_size_ > 0)
	{
		_nj_current_matrix_ptr_ -= 0x40;
		_nj_stack_size_--;
	}
}
