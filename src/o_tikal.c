#include "decls.h"
#include "ghmath.h"
#include <stdlib.h>
extern int loop_count;
extern struct ___stcFogEmu gFogEmu;
extern int tikal_sw;
extern float late_z_ofs___;
extern long tikal_int;
extern struct NJS_SPRITE sprite_o_tikal;
void tikal_draw_sprite(struct NJS_SPRITE *spr_p, struct NJS_POINT3 *pos_p, struct NJS_ARGB *argb_p, long frame, float scale);
void tikal_draw(struct task *param_1);
void tikal_draw(struct task *param_1);
void tikal_end(struct task *param_1);
void FUN_005bb200(struct task *param_1);
void tikal_draw(struct task *param_1);
void tikal_end(struct task *param_1);
void FUN_005bb200(struct task *param_1);
void FUN_005bb200(struct task *param_1);
extern void tikal_tubu_draw(struct task *task_p);
void tikal_tubu_draw(struct task *task_p);
void tikal_draw(struct task *param_1);
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
void tikal_illusion_draw(struct task *task_p);
void tikal_draw(struct task *param_1);
void tikal_end(struct task *param_1);
void tikal_illusion_exec(struct task *param_1);
void FUN_005bb910(struct task *param_1, struct NJS_POINT3 *param_2, struct NJS_ARGB *param_3, int param_4);

// FUNCTION: SADX 0x005bb090
struct task *TikalMake(struct task *par_task_p, struct task **child_task_pp, struct NJS_POINT3 *pos_p)
{
	struct taskwk *local_cg;
	struct task *local_8g;

	local_8g = CreateChildTask(2, tikal_exec, par_task_p);
	if (local_8g != 0)
	{
		local_cg = local_8g->twp;
		FUN_005bb200(local_8g);
		*(int *)((char *)local_cg + 0x34) = (int)child_task_pp;
		*(int *)((char *)local_cg + 0x30) = (int)pos_p;
		tikal_int = (EV_CheckCansel() != 0) + 1;
	}
	return local_8g;
}

// FUNCTION: SADX 0x005bb100
void TikalSetParameter(struct task *tikal_task_p, float scale, float alpha)
{
	struct taskwk *local_8;

	if (tikal_task_p != NULL)
	{
		local_8 = tikal_task_p->twp;
		local_8->counter.f = alpha;
		local_8->scl.x = scale;
	}
}

// FUNCTION: SADX 0x005bb130
void TikalSetIllusion(struct task *tikal_task_p)
{
	struct taskwk *local_8g;
	struct task *local_cg;

	if (tikal_task_p != 0)
	{
		local_8g = tikal_task_p->twp;
		local_cg = CreateElementalTask(2, 6, tikal_illusion_exec);
		if (local_cg != 0)
		{
			FUN_005bb910(local_cg, &local_8g->pos, (struct NJS_ARGB *)&local_8g->counter, (int)(signed char)local_8g->btimer);
		}
	}
}

// FUNCTION: SADX 0x005bb190
void TikalGotoTarget(struct NJS_POINT3 *from_p, struct NJS_POINT3 *target_p, float speed)
{
	njSubVector(target_p, from_p);
	ghUnitVector(target_p, target_p);
	target_p->x = target_p->x * speed;
	target_p->y = target_p->y * speed;
	target_p->z = target_p->z * speed;
	njAddVector(from_p, target_p);
}

// FUNCTION: SADX 0x005bb200
void FUN_005bb200(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (UNKNOWN_CONDITION)
	{
		return;
	}
	*(float *)((char *)local_8 + 0x14) = 1.0f;
	local_8->value.f = 1.0f;
	local_8->timer.f = 1.0f;
	local_8->counter.f = 1.0f;
	local_8->scl.x = 4.0f;
	param_1->exec = tikal_exec;
	param_1->disp = tikal_draw;
	param_1->dest = tikal_end;
}

// FUNCTION: SADX 0x005bb270
void tikal_exec(struct task *task_p)
{
	float local_18;
	struct task *local_14;
	float local_10;
	float local_ci;
	struct taskwk *local_8g;

	local_8g = task_p->twp;
	local_8g->ang.y = (tikal_int << 0xa) + local_8g->ang.y;
	local_8g->ang.z = (tikal_int << 0xc) + local_8g->ang.z;
	local_10 = njSin(local_8g->ang.y);
	local_ci = njCos(local_8g->ang.y);
	local_18 = tikal_int * 0.25f * local_10;
	local_8g->pos.z = local_18;
	local_8g->pos.x = local_18;
	local_10 = njSin(local_8g->ang.z);
	local_ci = njCos(local_8g->ang.z);
	local_8g->pos.y = tikal_int * 0.25f * local_10;
	if ((tikal_int == 1 ? (signed char)++local_8g->btimer >> 1 : (signed char)++local_8g->btimer) > 7)
	{
		local_8g->btimer = 0;
	}
	njAddVector(&local_8g->pos, (struct NJS_POINT3 *)*(int *)((char *)local_8g + 0x30));
	if (local_8g->counter.f > 0.05f && local_8g->scl.x > 0.25f)
	{
		local_14 = CreateElementalTask(2, 6, tikal_tubu_exec);
		if (local_14 != 0)
		{
			tikal_tubu_init(local_14, &local_8g->pos, local_8g->scl.x, local_8g->counter.f);
		}
		if (tikal_int == 2)
		{
			if (EV_CheckCansel() == 0)
			{
				tikal_int = 1;
			}
			local_14 = CreateElementalTask(2, 6, tikal_tubu_exec);
			if (local_14 != 0)
			{
				tikal_tubu_init(local_14, &local_8g->pos, local_8g->scl.x, local_8g->counter.f);
			}
		}
	}
	tikal_draw(task_p);
}

// FUNCTION: SADX 0x005bb470
void tikal_tubu_init(struct task *task_p, struct NJS_POINT3 *pos_p, float scale, float alpha)
{
	struct taskwk *local_8;

	local_8 = task_p->twp;
	if (UNKNOWN_CONDITION)
	{
		return;
	}
	local_8->pos = *pos_p;
	local_8->pos.y -= scale * 0.4f;
	local_8->wtimer = 0x3c / tikal_int;
	local_8->scl.x = (0.5f - (float)(rand() / 32768.0)) * 0.1f;
	local_8->scl.z = (0.5f - (float)(rand() / 32768.0)) * 0.1f;
	local_8->scl.y = tikal_int * -0.1f * (float)(rand() / 32768.0);
	local_8->counter.f = alpha;
	*(float *)((char *)local_8 + 0x14) = 1.0f;
	local_8->value.f = 1.0f;
	local_8->timer.f = 1.0f;
	local_8->ang.y = 0x4000;
	task_p->disp = tikal_tubu_draw;
	task_p->dest = (void (*)( task *))FUN_005b5aa0;
}

// FUNCTION: SADX 0x005bb590
void tikal_tubu_exec(struct task *task_p)
{
	struct taskwk *local_8;

	local_8 = task_p->twp;
	local_8->scl.x *= tikal_int == 1 ? 0.999f : 0.99800104f;
	local_8->scl.z *= tikal_int == 1 ? 0.999f : 0.99800104f;
	if (tikal_int * -0.4f < local_8->scl.y)
	{
		local_8->scl.y = tikal_int * -0.01f * (float)tikal_int + local_8->scl.y;
	}
	njAddVector(&local_8->pos, &local_8->scl);
	local_8->ang.y = 0xc000 / (0x3c / tikal_int) + local_8->ang.y;
	local_8->counter.f -= 1.0f / (0x3c / tikal_int);
	local_8->value.f = local_8->counter.f * local_8->counter.f;
	local_8->timer.f = 1.0f - local_8->value.f + local_8->counter.f;
	*(float *)((char *)local_8 + 0x14) = (njSin(local_8->ang.y) + 1.0f) * 0.5f;
	if ((short)--local_8->wtimer == 0 || local_8->counter.f < 0.0f)
	{
		DestroyTask(task_p);
		return;
	}
	tikal_tubu_draw(task_p);
}

// FUNCTION: SADX 0x005bb730
void tikal_tubu_draw(struct task *task_p)
{
	struct taskwk *local_8;

	local_8 = task_p->twp;
	tikal_draw_sprite(&sprite_tikal_tubu, (NJS_POINT3 *)((char *)local_8 + 0x20), (NJS_ARGB *)((char *)local_8 + 8), 0, 0.03125f);
}

// FUNCTION: SADX 0x005bb770
void tikal_draw(struct task *param_1)
{
	struct taskwk *local_8g = param_1->twp;
	long local_cg;

	if (tikal_int == 1)
	{
		local_cg = (long)(signed char)local_8g->btimer >> 1;
	}
	else
	{
		local_cg = (long)(signed char)local_8g->btimer;
	}
	tikal_draw_sprite(&sprite_o_tikal, &local_8g->pos, (NJS_ARGB *)((char *)local_8g + 8), local_cg, local_8g->scl.x * 0.03125f);
}

// FUNCTION: SADX 0x005bb7e0
void tikal_end(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if (*(int *)((char *)local_8 + 0x34) != 0)
	{
		*(int *)*(int *)((char *)local_8 + 0x34) = 0;
	}
}

// FUNCTION: SADX 0x005bb810
void tikal_dispSwitch(int sw)
{
	tikal_sw = sw;
}

// FUNCTION: SADX 0x005bb820
void tikal_draw_sprite(struct NJS_SPRITE *spr_p, struct NJS_POINT3 *pos_p, struct NJS_ARGB *argb_p, long frame, float scale)
{
	if (loop_count != 0)
	{
		return;
	}
	___njSetConstantMaterial(argb_p);
	spr_p->p = *pos_p;
	spr_p->sx = scale;
	spr_p->sy = scale;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	if (((gFogEmu.u8Emulation & 2) >> 1) != 0 && (gFogEmu.u8Emulation & 1) != 0)
	{
		___njFogDisable();
	}
	if (tikal_sw != 0)
	{
		late_z_ofs___ = 20048.0f;
	}
	late_DrawSprite3D(spr_p, frame, 0x32, 1);
	late_z_ofs___ = 0.0f;
	if (((gFogEmu.u8Emulation & 2) >> 1) != 0 && (gFogEmu.u8Emulation & 1) != 0)
	{
		___njFogEnable();
	}
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	ResetMaterial();
}

// FUNCTION: SADX 0x005bb910
void FUN_005bb910(struct task *param_1, struct NJS_POINT3 *param_2, struct NJS_ARGB *param_3, int param_4)
{
	struct taskwk *local_8g;

	local_8g = param_1->twp;
	local_8g->btimer = param_4;
	local_8g->pos = *param_2;
	local_8g->counter.f = 0.3f;
	local_8g->timer.f = param_3->r;
	local_8g->value.f = (float)(param_3->g * 0.0);
	*(float *)((char *)local_8g + 0x14) = (float)(param_3->b * 0.0);
	local_8g->wtimer = (signed char)(60 / tikal_int * 0.33f);
	local_8g->scl.x = 4.0f;
	param_1->disp = tikal_illusion_draw;
	param_1->dest = 0;
}

// FUNCTION: SADX 0x005bb9d0
void tikal_illusion_exec(struct task *param_1)
{
	struct taskwk *local_8;

	local_8 = param_1->twp;
	if ((short)--local_8->wtimer != 0)
	{
		local_8->counter.f -= 1.0f / (0x3c / tikal_int * 0.33f) * (1.0f / (0x3c / tikal_int * 0.33f)) * (0x3c / tikal_int * 0.33f - (float)(short)local_8->wtimer);
		if (local_8->counter.f < 0.0f)
		{
			DestroyTask(param_1);
		}
		else
		{
			tikal_illusion_draw(param_1);
		}
		return;
	}
	DestroyTask(param_1);
}

// FUNCTION: SADX 0x005bbac0
void tikal_illusion_draw(struct task *task_p)
{
	struct taskwk *local_8g = task_p->twp;

	tikal_draw_sprite(&sprite_tikal_tubu, &local_8g->pos, (NJS_ARGB *)((char *)local_8g + 8), 0, local_8g->scl.x * 0.125f);
}
