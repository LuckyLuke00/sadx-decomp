#pragma once

// D3DX functions that the game imports from d3dx9_43.dll. The compiler has no D3DX header.
struct D3DXMATRIX
{
	D3DXMATRIX() {}
	union
	{
		struct
		{
			float _11, _12, _13, _14;
			float _21, _22, _23, _24;
			float _31, _32, _33, _34;
			float _41, _42, _43, _44;
		};
		float m[4][4];
	};
};

struct D3DXVECTOR4
{
	D3DXVECTOR4() {}
	float x;
	float y;
	float z;
	float w;
};

extern "C" D3DXMATRIX *__stdcall D3DXMatrixMultiply(D3DXMATRIX *pOut, const D3DXMATRIX *pM1, const D3DXMATRIX *pM2);
extern "C" D3DXMATRIX *__stdcall D3DXMatrixInverse(D3DXMATRIX *pOut, float *pDeterminant, const D3DXMATRIX *pM);
extern "C" D3DXMATRIX *__stdcall D3DXMatrixPerspectiveFovLH(D3DXMATRIX *pOut, float fovy, float Aspect, float zn, float zf);
extern "C" D3DXVECTOR4 *__stdcall D3DXVec4Transform(D3DXVECTOR4 *pOut, const D3DXVECTOR4 *pV, const D3DXMATRIX *pM);
