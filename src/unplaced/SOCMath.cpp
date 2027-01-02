#include "decls.h"
#include <d3dx9math.h>
#include <math.h>
#include "../advertise.h"

using namespace Magic::MATH;

// FUNCTION: SADX 0x00434c30
void SOCMath::MatrixIdentity(Matrix4<float>* param_1)
{
	param_1->m[3][2] = 0.0f;
	param_1->m[3][1] = 0.0f;
	param_1->m[3][0] = 0.0f;
	param_1->m[2][3] = 0.0f;
	param_1->m[2][1] = 0.0f;
	param_1->m[2][0] = 0.0f;
	param_1->m[1][3] = 0.0f;
	param_1->m[1][2] = 0.0f;
	param_1->m[1][0] = 0.0f;
	param_1->m[0][3] = 0.0f;
	param_1->m[0][2] = 0.0f;
	param_1->m[0][1] = 0.0f;
	param_1->m[3][3] = 1.0f;
	param_1->m[2][2] = 1.0f;
	param_1->m[1][1] = 1.0f;
	param_1->m[0][0] = 1.0f;
}

// FUNCTION: SADX 0x00434c70
void SOCMath::MatrixPerspectiveFovLH(Matrix4<float>* param_1, float param_2, float param_3, float param_4, float param_5)
{
	Matrix4<float> var1;

	D3DXMatrixPerspectiveFovLH((D3DXMATRIX*)&var1, param_2, param_3, param_4, param_5);
	*param_1 = var1;
}

// FUNCTION: SADX 0x00434d20
void SOCMath::MatrixInverse(Matrix4<float>* param_1, float* param_2, const Matrix4<float>* param_3)
{
	Matrix4<float> var1;

	D3DXMatrixInverse((D3DXMATRIX*)&var1, NULL, (const D3DXMATRIX*)param_3);
	*param_1 = var1;
}

// FUNCTION: SADX 0x00434d50
float SOCMath::Vec3LengthSq(const Vector3<float>* param_1)
{
	Vector3<float> var1 = *param_1;

	return var1.LengthSquared();
}

// DIFF: code: one product has its operands the other way round.
// FUNCTION: SADX 0x00434e60
void SOCMath::Vec3Project(Vector3<float>* param_1, const Vector3<float>* param_2, const _SOCViewport* param_3, const Matrix4<float>* param_4, const Matrix4<float>* param_5, const Matrix4<float>* param_6)
{
	Vector3<float> var1 = *param_2;
	Vector4<float> var2(var1, 1.0f);
	Vector4<float> var3;
	Vector4<float> var4;
	Vector4<float> var5;

	D3DXVec4Transform((D3DXVECTOR4*)&var3, (const D3DXVECTOR4*)&var2, (const D3DXMATRIX*)param_6);
	D3DXVec4Transform((D3DXVECTOR4*)&var4, (const D3DXVECTOR4*)&var3, (const D3DXMATRIX*)param_5);
	D3DXVec4Transform((D3DXVECTOR4*)&var5, (const D3DXVECTOR4*)&var4, (const D3DXMATRIX*)param_4);
	var5.Homogenize();
	param_1->x = (var5.x + 1.0f) * 0.5 * (float)param_3->Width + (float)param_3->X;
	param_1->y = (1.0f - var5.y) * 0.5 * (float)param_3->Height + (float)param_3->Y;
	param_1->z = (param_3->MaxZ - param_3->MinZ) * var5.z + param_3->MinZ;
}

// FUNCTION: SADX 0x00434f80
void SOCMath::Vec3Normalize(Vector3<float>* param_1, const Vector3<float>* param_2)
{
	Vector3<float> var1 = *param_2;

	*param_1 = Normalize(var1);
}
