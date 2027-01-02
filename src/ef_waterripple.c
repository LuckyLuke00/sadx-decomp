#include "decls.h"

extern struct obj DAT_05a53104;
static void ObjectWaterripple(struct task *tp);
void ObjectWaterripple(struct task *tp);
static void Disp(struct task *tp);

// FUNCTION: SADX 0x005708f0
void CreateWaterripple(struct NJS_POINT3 *pos, struct NJS_POINT3 *vec, float scl)
{
	struct task *local_8g = CreateElementalTask(2, 6, ObjectWaterripple);
	struct taskwk *local_cg = local_8g->twp;

	local_cg->pos = *pos;
	local_cg->value.f = vec->x;
	local_cg->timer.f = vec->z;
	local_cg->scl.x = scl;
	local_cg->scl.y = 1.0f;
	local_cg->counter.f = -0.5f;
}

// FUNCTION: SADX 0x00570970
void ObjectWaterripple(struct task *tp)
{
	struct taskwk *local_8;

	local_8 = tp->twp;
	*(char *)local_8 = 0;
	tp->exec = _Exec;
	tp->disp = Disp;
	tp->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
}

// FUNCTION: SADX 0x005709b0
void _Exec(struct task *tp)
{
	struct taskwk *local_10;
	float local_8g;
	float local_cj;

	local_10 = tp->twp;
	switch (local_10->mode)
	{
		case 0:
			local_8g = local_10->scl.x + local_10->value.f;
			if (local_8g > local_10->timer.f)
			{
				local_10->mode = 1;
				local_10->counter.f = -0.5;
			}
			local_10->scl.x = local_8g;
			break;
		case 1:
			local_cj = local_10->counter.f;
			local_10->scl.x += local_10->value.f;
			local_cj -= 0.019999999552965164;
			if (-1.0 > local_cj)
			{
				local_10->mode = 2;
			}
			local_10->counter.f = local_cj;
			break;
		case 2:
			FreeTask(tp);
			break;
	}
	Disp(tp);
}

// FUNCTION: SADX 0x00570a90
static void Disp(struct task *tp)
{
	struct NJS_ARGB local_1c;
	struct taskwk *local_8g;

	local_8g = tp->twp;
	if (loop_count != 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, &local_8g->pos);
	if (local_8g->counter.f > 0.0f)
	{
		local_1c.b = local_8g->counter.f;
		local_1c.g = local_1c.b;
		local_1c.r = local_1c.g;
	}
	else
	{
		local_1c.b = -local_8g->counter.f;
		local_1c.g = local_1c.b;
		local_1c.r = local_1c.g;
	}
	SaveConstantAttr();
	OnConstantAttr(0, 0x100000);
	SetMaterial(0.0f, local_1c.r, local_1c.g, local_1c.b);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	FUN_0067d2d0(0, local_8g->scl.x, 1.0f, local_8g->scl.x);
	late_z_ofs___ = -17952.0f;
	late_DrawObject(&DAT_05a53104, 0);
	late_z_ofs___ = 0.0f;
	ResetMaterial();
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	LoadConstantAttr();
	njPopMatrix(1);
}
