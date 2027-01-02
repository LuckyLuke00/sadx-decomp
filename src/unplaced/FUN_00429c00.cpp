#include "decls.h"
#include <d3dx9math.h>
#include <math.h>
#include "../advertise.h"

using namespace Magic::MATH;

// FUNCTION: SADX 0x00429c00
void stSetPerspectiveProjection(float param_1, float param_2, float param_3)
{
	float var1;
	Matrix4<float> var2;
	Matrix4<float> var3;

	var1 = (float)_st_d3d_viewport_.Width / (float)_st_d3d_viewport_.Height;
	param_1 = param_1 * 0.5;
	param_1 = tan(param_1);
	param_1 = param_1 / var1;
	param_1 = atan(param_1);
	param_1 = param_1 * 2.0f;
	FUN_004272f0()->MatrixIdentity(&var2);
	var2.m[1][1] = -1.0f;
	FUN_004272f0()->MatrixPerspectiveFovLH((Matrix4<float>*)_st_d3d_perspective_, param_1, var1, 1.0f, param_3);
	D3DXMatrixMultiply((D3DXMATRIX*)&var3, (D3DXMATRIX*)&var2, (D3DXMATRIX*)_st_d3d_perspective_);
	*(Matrix4<float>*)_st_d3d_projection_ = var3;
	D3DXMatrixMultiply((D3DXMATRIX*)&var3, (D3DXMATRIX*)_st_d3d_view_, (D3DXMATRIX*)_st_d3d_projection_);
	g_pSOCRender->SetProjectionMatrix(var3);
	FUN_00429530();
}
