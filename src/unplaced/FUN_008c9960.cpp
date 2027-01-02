#include "decls.h"
#include <math.h>
extern float _nj_unit_matrix_[16];
struct taskwk;
struct Angle3;
extern struct obj object_hakoirimusume[1];

// FUNCTION: SADX 0x008c9960
void FUN_008c9960(struct NJS_POINT3 *param_1, struct Angle3 *param_2)
{
	njPushMatrix(0);
	FUN_0067d830(0, param_1->x, param_1->y, param_1->z);
	if (param_2->z != 0)
	{
		njRotateZ(0, (unsigned short)param_2->z);
	}
	if (param_2->x != 0)
	{
		njRotateX(0, (unsigned short)param_2->x);
	}
	if (param_2->y != 0)
	{
		njRotateY(0, (unsigned short)param_2->y);
	}
	___dsDrawObject(&object_hakoirimusume[0]);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x008c9a00
bool FUN_008c9a00(struct task *param_1)
{
	struct taskwk *local_10;
	struct task *local_ci;
	int local_8g;

	local_10 = param_1->twp;
	local_8g = 0;
	for (local_ci = param_1->ctp; local_ci != 0; local_ci = local_ci->next)
	{
		if (local_ci->exec == (void (*)( task *))DestroyTask && local_ci->twp->timer.b[1] == 1)
		{
			return 0;
		}
	}
	return 1;
}

// FUNCTION: SADX 0x008c9a60
bool FUN_008c9a60(struct task *param_1)
{
	struct taskwk *local_14;
	struct task *local_10;
	signed char local_9;
	int local_8g;

	local_14 = param_1->twp;
	local_8g = 0;
	for (local_10 = param_1->ctp; local_10 != 0; local_10 = local_10->next)
	{
		if (local_10->twp->mode == 3)
		{
			local_9 = GetUserFlag(param_1);
			local_9 |= local_10->twp->timer.b[0];
			SetUserFlag(param_1, (unsigned char)local_9);
		}
	}
	return 1;
}

// FUNCTION: SADX 0x008c9ae0
void FUN_008c9ae0(struct NJS_POINT3 *param_1, struct taskwk *param_2, int param_3)
{
	struct NJS_POINT3 local_14;

	local_14.x = 0.0f;
	local_14.y = 0.0f;
	local_14.z = 0.0f;
	if (param_3 % 2 != 0)
	{
		local_14.z = (float)ceil(param_3 / 2.0) * param_2->scl.y;
	}
	else
	{
		local_14.z = -param_2->scl.y * (float)param_3 / 2.0f;
	}
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	njTranslateV(0, &param_2->pos);
	if (param_2->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)param_2->ang.z);
	}
	if (param_2->ang.x != 0)
	{
		njRotateX(0, (unsigned short)param_2->ang.x);
	}
	if (param_2->ang.y != 0)
	{
		njRotateY(0, (unsigned short)param_2->ang.y);
	}
	njCalcVector(0, &local_14, param_1);
	njAddVector(param_1, &param_2->pos);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x008c9c00
void FUN_008c9c00(struct NJS_POINT3 *param_1, struct taskwk *param_2, int param_3)
{
	struct NJS_POINT3 local_14;
	local_14.x = 0.0;
	local_14.y = 0.0;
	local_14.z = 0.0;
	local_14.z = (float)(njCos((long)(param_3 * 360.0 / param_2->scl.x * 65536.0 / 360.0)) * param_2->scl.y);
	local_14.x = (float)(njSin((long)(param_3 * 360.0 / param_2->scl.x * 65536.0 / 360.0)) * param_2->scl.y);
	njPushMatrix(&_nj_unit_matrix_);
	njTranslateV(0, &param_2->pos);
	if (param_2->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)param_2->ang.z);
	}
	if (param_2->ang.x != 0)
	{
		njRotateX(0, (unsigned short)param_2->ang.x);
	}
	if (param_2->ang.y != 0)
	{
		njRotateY(0, (unsigned short)param_2->ang.y);
	}
	njCalcVector(0, &local_14, param_1);
	njAddVector(param_1, &param_2->pos);
	njPopMatrix(1);
}
