#include "decls.h"
#include <d3dx9math.h>
#include <string.h>
#include "../advertise.h"

using namespace Magic::MATH;

// GLOBAL: SADX 0x01c6e760
float _st_d3d_unitmatrix_[16] = {
	1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 1.0f
};

// FUNCTION: SADX 0x0042b570
void stSetMatrixLocalToCamera(void)
{
	g_pSOCRender->SetWorldMatrix(*(Matrix4<float>*)_st_d3d_mtx_ltoc_);
}

// FUNCTION: SADX 0x0042b590
void stResetMatrix(void)
{
	g_pSOCRender->SetWorldMatrix(*(Matrix4<float>*)_st_d3d_unitmatrix_);
}

// FUNCTION: SADX 0x0042b5b0
void stPreCalcMatrix(void)
{
	D3DXMATRIX var1;

	D3DXMatrixMultiply(&var1, (D3DXMATRIX*)_nj_current_matrix_ptr_, (D3DXMATRIX*)_st_d3d_camerainv_);
	*(D3DXMATRIX*)_st_d3d_mtx_ltoc_ = var1;
	D3DXMatrixMultiply(&var1, (D3DXMATRIX*)_nj_current_matrix_ptr_, (D3DXMATRIX*)_st_d3d_mtx_base_inv_);
	*(D3DXMATRIX*)_st_d3d_mtx_local_ = var1;
}

// FUNCTION: SADX 0x0042b610
void stSetBaseMatrix(float (*param_1)[16])
{
	D3DXMATRIX var1;

	D3DXMatrixMultiply(&var1, (D3DXMATRIX*)param_1, (D3DXMATRIX*)_st_d3d_camerainv_);
	*(D3DXMATRIX*)_st_d3d_mtx_mtoc_ = var1;
	FUN_004272f0()->MatrixInverse((Matrix4<float>*)_st_d3d_mtx_base_inv_, NULL, (Matrix4<float>*)param_1);
}
