#include "decls.h"
#include "../advertise.h"

extern "C" void *memcpy(void *param_1, const void *param_2, unsigned int param_3);
extern int _nj_stack_size_;

// FUNCTION: SADX 0x00424240
void njSetCamera(NJS_CAMERA *param_1)
{
	float var1;
	float var2;
	float var3;
	float var10;
	float var8;
	float var4;
	float *var11;
	double var12;
	float var5;
	float var6;
	float var7;
	float var9;

	var1 = njSin(-param_1->roll);
	var2 = njCos(-param_1->roll);
	var3 = param_1->vx * param_1->vx + param_1->vz * param_1->vz;
	var4 = njSqrt(var3);
	var5 = 1.0f / njSqrt(param_1->vy * param_1->vy + var3);
	var6 = var5 * var4;
	var7 = var5 * param_1->vy;
	if (var3 > 1.0e-6f)
	{
		var8 = 1.0f / njSqrt(var3);
		var9 = var8 * param_1->vz;
		var10 = -param_1->vx * var8;
	}
	else
	{
		var9 = 1.0f;
		var10 = 0.0f;
	}
	_nj_camera_matrix_[0] = var9 * var2 - var7 * var1 * var10;
	_nj_camera_matrix_[1] = var7 * var2 * var10 + var9 * var1;
	_nj_camera_matrix_[2] = (-var6) * var10;
	_nj_camera_matrix_[3] = 0.0f;
	_nj_camera_matrix_[4] = -var1 * var6;
	_nj_camera_matrix_[5] = var6 * var2;
	_nj_camera_matrix_[6] = var7;
	_nj_camera_matrix_[7] = 0.0f;
	_nj_camera_matrix_[8] = var2 * var10 + var7 * var1 * var9;
	_nj_camera_matrix_[9] = var1 * var10 - var7 * var2 * var9;
	_nj_camera_matrix_[10] = var9 * var6;
	_nj_camera_matrix_[11] = 0.0f;
	_nj_camera_matrix_[12] = (-param_1->px) * _nj_camera_matrix_[0] + (-param_1->py) * _nj_camera_matrix_[4] + (-param_1->pz) * _nj_camera_matrix_[8];
	_nj_camera_matrix_[13] = (-param_1->px) * _nj_camera_matrix_[1] + (-param_1->py) * _nj_camera_matrix_[5] + (-param_1->pz) * _nj_camera_matrix_[9];
	_nj_camera_matrix_[14] = (-param_1->px) * _nj_camera_matrix_[2] + (-param_1->py) * _nj_camera_matrix_[6] + (-param_1->pz) * _nj_camera_matrix_[10];
	_nj_camera_matrix_[15] = 1.0f;
	var11 = *_nj_base_matrix_ptr_;
	_nj_current_matrix_ptr_ = (int)var11;
	_nj_stack_size_ = 1;
	var11[0] = -_nj_camera_matrix_[0];
	var11[1] = -_nj_camera_matrix_[1];
	var11[2] = _nj_camera_matrix_[2];
	var11[3] = 0.0f;
	var11[4] = -_nj_camera_matrix_[4];
	var11[5] = -_nj_camera_matrix_[5];
	var11[6] = _nj_camera_matrix_[6];
	var11[7] = 0.0f;
	var11[8] = -_nj_camera_matrix_[8];
	var11[9] = -_nj_camera_matrix_[9];
	var11[10] = _nj_camera_matrix_[10];
	var11[11] = 0.0f;
	var11[12] = -_nj_camera_matrix_[12];
	var11[13] = -_nj_camera_matrix_[13];
	var11[14] = _nj_camera_matrix_[14];
	var11[15] = 1.0f;
	memcpy(_nj_view_matrix_, _nj_base_matrix_ptr_, 0x40);
	var12 = (float)_st_d3d_viewport_.Width;
	_nj_screen_.dist = (var12 / (njTan(param_1->ang / 2) * 2.0));
	_nj_near_clip_ = -param_1->n_clip;
	_nj_far_clip_ = -param_1->f_clip;
	stSetPerspectiveProjection(param_1->ang * 6.283184 / 65536.0, _nj_near_clip_, _nj_far_clip_);
}
