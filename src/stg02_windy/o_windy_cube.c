#include "decls.h"

// GLOBAL: SADX 0x03b75698
static struct CCL_INFO object_c_info[7];

// FUNCTION: SADX 0x00808d10
void ObjectWindyCubeS(struct task *tp)
{
	tp->twp->counter.ptr = object_wvobj_cube_s_cube_s;
	if (!FUN_004c39c0(tp))
	{
		CCL_Init(tp, &object_c_info[0], 1, 4);
	}
	ObjectCCollision_setWZ(tp);
	ObjectCCollision(tp);
}

// FUNCTION: SADX 0x00808d50
void ObjectWindyCubeM(struct task *tp)
{
	tp->twp->counter.ptr = object_wvobj_cube_m_cube_m;
	if (!FUN_004c39c0(tp))
	{
		CCL_Init(tp, &object_c_info[1], 1, 4);
	}
	ObjectCCollision_setWZ(tp);
	ObjectCCollision(tp);
}

// FUNCTION: SADX 0x00808d90
void ObjectWindyCubeL(struct task *tp)
{
	tp->twp->counter.ptr = object_wvobj_cube_l_cube_l;
	if (!FUN_004c39c0(tp))
	{
		CCL_Init(tp, &object_c_info[2], 1, 4);
	}
	ObjectCCollision_setWZ(tp);
	ObjectCCollision(tp);
}

// FUNCTION: SADX 0x00808dd0
void ObjectWindyUkisima(struct task *tp)
{
	tp->twp->counter.ptr = object_wvobj_ukisima_ukisima;
	if (!FUN_004c39c0(tp))
	{
		CCL_Init(tp, object_uki_info, 2, 4);
	}
	ObjectCCollision(tp);
}

// FUNCTION: SADX 0x00808e10
void ObjectWindyBigFloot(struct task *tp)
{
	tp->twp->timer.ptr = object_windobj_bigfloot_bigfloot;
	ObjectGCollision(tp);
}

// FUNCTION: SADX 0x00808e30
void ObjectWindyTateiwaL(struct task *tp)
{
	tp->twp->counter.ptr = object_wvobj_tateiwa_l_tateiwa_l;
	if (!FUN_004c39c0(tp))
	{
		CCL_Init(tp, (struct CCL_INFO *)&object_c_info[4].kind, 3, 4);
	}
	ObjectCCollision_setWZ(tp);
	ObjectCCollision(tp);
}

// FUNCTION: SADX 0x00808e70
void ObjectWindyTateiwaS(struct task *tp)
{
	tp->twp->counter.ptr = object_wvobj_tateiwa_s_tateiwa_s;
	if (!FUN_004c39c0(tp))
	{
		CCL_Init(tp, &object_c_info[3], 1, 4);
	}
	ObjectCCollision_setWZ(tp);
	ObjectCCollision(tp);
}
