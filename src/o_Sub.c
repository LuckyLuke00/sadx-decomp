#include "decls.h"
#include <stdlib.h>
extern "C" double atan2(double v, double u);
extern short ssStageNumber;
extern short ssActNumber;
long CheckCollisionP(struct NJS_POINT3 *vp, float d);
struct sParabola;
extern struct obj object_Arrow_Y[];
extern struct obj object_Arrow_Z[];
extern int loop_count;
extern struct obj object_sphere01[];

// FUNCTION: SADX 0x0056e3d0
unsigned long ChkCollisionSpeed(struct taskwk *twp, struct anywk *awp)
{
	struct colliwk *local_cg;
	struct CCL_INFO *local_8g;

	if ((twp->flag & 4) == 0)
	{
		twp->btimer &= ~1;
		return 0;
	}
	else
	{
		local_cg = twp->cwp->hit_cwp;
		local_8g = local_cg->info + twp->cwp->hit_num;
		if ((twp->btimer & 1) == 0)
		{
			twp->btimer |= 1;
			awp->work.f[0] = local_8g->center.x;
			awp->work.f[1] = local_8g->center.y;
			awp->work.f[2] = local_8g->center.z;
			awp->work.ul[3] = (unsigned long)local_8g;
			return 0;
		}
		else
		{
			if ((int)local_8g != awp->work.ul[3])
			{
				twp->btimer &= ~1;
				return 0;
			}
			awp->work.f[0] = local_8g->center.x - awp->work.f[0];
			awp->work.f[1] = local_8g->center.y - awp->work.f[1];
			awp->work.f[2] = local_8g->center.z - awp->work.f[2];
			awp->work.ul[3] = (unsigned long)local_cg->mytask;
			return 1 << local_cg->mytask->twp->counter.b[1];
		}
	}
}

// FUNCTION: SADX 0x0056e500
void DispVectorXYV(struct NJS_POINT3 *bp, struct NJS_POINT3 *vec)
{
	long ang[3];
	float local_18;

	if (loop_count != 0)
		return;
	local_18 = njSqrt(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
	GetAngleXYV(vec, &ang[0], &ang[1]);
	njPushMatrix(0);
	njTranslateV(0, bp);
	if (ang[0] != 0)
		njRotateX(0, (unsigned short)ang[0]);
	if (ang[1] != 0)
		njRotateY(0, (unsigned short)ang[1]);
	FUN_0067d2d0(0, 1.0f, 1.0f, local_18);
	___dsDrawObject(object_Arrow_Z);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x0056e600
void GetAngleXYV(const struct NJS_POINT3 *vec, long *ang_x, long *ang_y)
{
	*ang_x = -((long)(atan2(vec->y, vec->z) * 65536.0 / 6.283184));
	*ang_y = ((long)(atan2(vec->x, njSqrt(vec->y * vec->y + vec->z * vec->z)) * 65536.0 / 6.283184));
}

// FUNCTION: SADX 0x0056e6a0
void DispVectorZXV(struct NJS_POINT3 *bp, struct NJS_POINT3 *vec)
{
	long ang[3];
	float local_18;

	if (loop_count != 0)
		return;
	local_18 = njSqrt(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
	GetAngleZXV(vec, &ang[0], &ang[2]);
	njPushMatrix(0);
	njTranslateV(0, bp);
	if (ang[2] != 0)
		njRotateZ(0, (unsigned short)ang[2]);
	if (ang[0] != 0)
		njRotateX(0, (Uint16)ang[0]);
	FUN_0067d2d0(0, 1.0f, local_18, 1.0f);
	___dsDrawObject(object_Arrow_Y);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x0056e7a0
void DispSphere(struct NJS_POINT3 *bp, float scale)
{
	if (loop_count != 0)
		return;
	scale = scale * 0.1f;
	njPushMatrix(0);
	njTranslateV(0, bp);
	FUN_0067d2d0(0, scale, scale, scale);
	___dsDrawObject(object_sphere01);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x0056e810
long ChkItemInPercent(float *tbl)
{
	float local_ci;
	float local_8g;

	for (local_8g = (float)((float)(rand() / 32768.0)); (local_ci = *tbl++) != 0.0f; tbl++)
	{
		local_8g -= local_ci;
		if (local_8g >= 0.0f)
		{
			continue;
		}
		return (long)*tbl;
	}
	return 0;
}

// FUNCTION: SADX 0x0056e890
long MakePopUpItem(struct taskwk *twp, long kind)
{
	long local_8;
	local_8 = 0;
	switch (kind)
	{
	case 1:
		RingNumRunning(twp->pos.x, twp->pos.y, twp->pos.z, 1);
		break;
	case 2:
		RingNumRunning(twp->pos.x, twp->pos.y, twp->pos.z, 5);
		break;
	case 3:
		RingNumRunning(twp->pos.x, twp->pos.y, twp->pos.z, 10);
		break;
	case 4:
		PutItem_ItemBox(&twp->pos, 4);
		break;
	case 6:
		PutItem_ItemBox(&twp->pos, 6);
		break;
	}
	return 1;
}

// FUNCTION: SADX 0x0056e990
struct obj *EntryMobileLandCollsion(struct task *tp, struct NJS_MODEL *model)
{
	struct obj *local_cg;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	local_cg = GetMobileLandObject();
	if (local_cg != 0)
	{
		local_cg->evalflags = 0x10;
		local_cg->scl[0] = 1.0f;
		local_cg->scl[1] = 1.0f;
		local_cg->scl[2] = 1.0f;
		local_cg->pos[0] = local_8g->pos.x;
		local_cg->pos[1] = local_8g->pos.y;
		local_cg->pos[2] = local_8g->pos.z;
		local_cg->ang[0] = local_8g->ang.x;
		local_cg->ang[1] = local_8g->ang.y;
		local_cg->ang[2] = local_8g->ang.z;
		local_cg->model = model;
		local_cg->child = 0;
		local_cg->sibling = 0;
		RegisterCollisionEntry(0, tp, local_cg);
		return local_cg;
	}
	local_8g->btimer = local_8g->btimer | 2;
	return 0;
}

// FUNCTION: SADX 0x0056ea70
void SetMobileLandCollsionData(struct taskwk *twp, struct obj *op)
{
	if ((twp->btimer & 2) != 0)
	{
		return;
	}
	if (CheckCollisionP(&twp->pos, op->model->r + 20.0) != 0)
	{
		twp->flag = twp->flag | 0x100;
		op->pos[0] = twp->pos.x;
		op->pos[1] = twp->pos.y;
		op->pos[2] = twp->pos.z;
		op->ang[0] = twp->ang.x;
		op->ang[1] = twp->ang.y;
		op->ang[2] = twp->ang.z;
	}
	else
	{
		twp->flag = twp->flag & ~0x100;
	}
}

// FUNCTION: SADX 0x0056eb30
void CharColliOn(struct taskwk *twp)
{
	struct CCL_INFO *local_10;
	int local_8g;
	unsigned short local_cj;
	local_cj = twp->cwp->nbInfo;
	local_10 = twp->cwp->info;
	for (local_8g = 0; local_8g < (int)local_cj; local_8g++)
	{
		local_10->attr &= ~0x10;
		local_10++;
	}
}

// FUNCTION: SADX 0x0056eb90
void CharColliOff(struct taskwk *twp)
{
	struct CCL_INFO *local_10;
	int local_8g;
	unsigned short local_cj;
	local_cj = twp->cwp->nbInfo;
	local_10 = twp->cwp->info;
	for (local_8g = 0; local_8g < (int)local_cj; local_8g++)
	{
		local_10->attr |= 0x10;
		local_10++;
	}
}

// FUNCTION: SADX 0x0056ebf0
void LoopAnimation(struct NJS_ACTION *anm, float *fnum, float anm_speed)
{
	*fnum += anm_speed;
	if (*fnum < 0.0)
	{
		*fnum += (float)anm->motion->nbFrame;
	}
	else if (*fnum >= (float)anm->motion->nbFrame)
	{
		*fnum -= (float)anm->motion->nbFrame;
	}
}

// FUNCTION: SADX 0x0056ec80
long csnDistPlayer(struct NJS_POINT3 *my_pos, float rad)
{
	float local_18;
	int local_14;
	int local_10;
	float *local_ci;
	struct task *local_8g;

	local_14 = 0;
	for (local_10 = 0; local_10 < 2; local_10++)
	{
		local_8g = GetPlayerTaskPointer((unsigned char)local_10);
		if (local_8g == 0)
		{
			continue;
		}
		local_ci = &local_8g->twp->cwp->info->center.x;
		VecTemp0.x = *local_ci - my_pos->x;
		local_ci++;
		VecTemp0.y = *local_ci - my_pos->y;
		local_ci++;
		VecTemp0.z = *local_ci - my_pos->z;
		local_ci++;
		local_18 = njScalor2(&VecTemp0.x);
		if (rad > local_18)
		{
			local_14 = 1 << local_10 | local_14;
		}
	}
	return local_14;
}

// STUB: SADX 0x0056ed60
void MakeParabolaInitSpeed(struct sParabola *para)
{
}

// STUB: SADX 0x0056ee90
long ChkParabolaEnd(struct sParabola *para)
{
	return (long)0;
}

// FUNCTION: SADX 0x0056ef80
long ChkStageAction()
{
	unsigned short local_8;
	local_8 = (unsigned short)((((short)ssStageNumber << 8) | (short)ssActNumber) >> 8 & 0xff);
	if ((int)local_8 >= 0 && local_8 < 0x0f)
		return 1;
	return 0;
}
