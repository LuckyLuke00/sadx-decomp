#include "decls.h"

extern int _nj_motinfo_ptr_;

// FUNCTION: SADX 0x0067e860
void njGetCameraMotion(const NJS_CAMERA *param_1, const NJS_MOTION *param_2, NJS_CMOTION_DATA *param_3, Float param_4)
{
	Float *var1;
	Float *var2;
	Angle *var3;
	Angle *var4;
	int var5;

	var1 = param_3->pos;
	var2 = param_3->vect;
	var3 = param_3->roll;
	var4 = param_3->ang;
	njSetCurMotionInfoSlot(0);
	njStartMotionEx((struct NJS_MOTION const *)param_2, param_4);
	var5 = *(int *)(_nj_motinfo_ptr_ + 0x20);
	if ((var5 & 1) != 0)
	{
		if (_njGetMotionFloat3(var1) == 0)
		{
			var1[0] = param_1->px;
			var1[1] = param_1->py;
			var1[2] = param_1->pz;
		}
	}
	else
	{
		var1[0] = param_1->px;
		var1[1] = param_1->py;
		var1[2] = param_1->pz;
	}
	if ((var5 & 2) != 0)
	{
		*(int *)(_nj_motinfo_ptr_ + 0x1c) += 1;
	}
	if ((var5 & 4) != 0)
	{
		*(int *)(_nj_motinfo_ptr_ + 0x1c) += 1;
	}
	if ((var5 & 0x40) != 0)
	{
		if (_njGetMotionFloat3(var2) != 0)
		{
			var2[0] -= var1[0];
			var2[1] -= var1[1];
			var2[2] -= var1[2];
		}
		else
		{
			var2[0] = param_1->vx;
			var2[1] = param_1->vy;
			var2[2] = param_1->vz;
		}
	}
	else if ((var5 & 8) != 0)
	{
		if (_njGetMotionFloat3(var2) == 0)
		{
			var2[0] = param_1->vx;
			var2[1] = param_1->vy;
			var2[2] = param_1->vz;
		}
	}
	else
	{
		var2[0] = param_1->vx;
		var2[1] = param_1->vy;
		var2[2] = param_1->vz;
	}
	if ((var5 & 0x10) != 0)
	{
		*(int *)(_nj_motinfo_ptr_ + 0x1c) += 1;
	}
	if ((var5 & 0x20) != 0)
	{
		*(int *)(_nj_motinfo_ptr_ + 0x1c) += 1;
	}
	if ((var5 & 0x80) != 0 && _njGetMotionAngle1(var3) == 0)
	{
		*var3 = param_1->roll;
	}
	if ((var5 & 0x100) != 0)
	{
		if (_njGetMotionAngle1(var4) == 0)
		{
			*var4 = param_1->ang;
		}
	}
	else
	{
		*var4 = param_1->ang;
	}
}
