#include "decls.h"
#include "../advertise.h"

using namespace Magic::MATH;

// FUNCTION: SADX 0x00429530
void FUN_00429530(void)
{
	Matrix4<float> var1 = *(Matrix4<float>*)_nj_current_matrix_ptr_;

	g_pSOCRender->SetViewMatrix(var1);
	*(Matrix4<float>*)_st_d3d_camera_ = *(Matrix4<float>*)_nj_current_matrix_ptr_;
	FUN_004272f0()->MatrixInverse((Matrix4<float>*)_st_d3d_camerainv_, NULL, (Matrix4<float>*)_nj_current_matrix_ptr_);
}
