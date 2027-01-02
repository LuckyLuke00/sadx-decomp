#include "decls.h"

extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
extern int _nj_stack_size_;

// FUNCTION: SADX 0x00425990
void njInitMatrix(NJS_MATRIX *m, Sint32 n, Int flag)
{
	_nj_base_matrix_ptr_ = m;
	_nj_matrix_flag_ = flag;
	_nj_max_stack_size_ = n;
	_nj_current_matrix_ptr_ = (int)m;
	_nj_stack_size_ = 1;
	memcpy(m, _nj_unit_matrix_, 0x40);
	(*_nj_base_matrix_ptr_)[0] = -(*_nj_base_matrix_ptr_)[0];
	(*_nj_base_matrix_ptr_)[5] = -(*_nj_base_matrix_ptr_)[5];
}
