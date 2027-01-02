#include "decls.h"
#include "unplaced/FUN_004fd8e0.h"
#include <stdlib.h>
void bubble_crush_init(struct NJS_POINT3 *pos_p, float radius, float colli_height);

// GLOBAL: SADX 0x04c6a490
static struct NJS_SPRITE sprite_o_bubble;

extern struct NJS_ARGB default_argb;
struct task *CreateElementalTask(unsigned short im, long level, void (*exec)(struct task *));
void DestroyTask(struct task *tp);
void *MAlloc(unsigned int size);
void FUN_005b5aa0(...);
void bbl_ripple_exec(struct task *task_p);
void bbl_ripple_draw(struct task *task_p);
void bubble_small_init_work(struct bbl_small_taskwk *bbls_taskwk_p, long bbl_num);
void bubble_small_init_work(struct bbl_small_taskwk *bbls_taskwk_p, long bbl_num);
extern void ___njColorBlendingMode(int, int);
void bbl_ripple_set(struct NJS_POINT3 *pos_p, float speed, float fade, float size);
void bubble_crush_exec(struct task *task_p);
extern void bubble_child_exec_appear(struct task *task_p);
extern void bubble_child_draw(struct task *task_p);
extern struct obj DAT_05a53104;
extern struct NJS_ARGB DAT_060e2978;
void bubble_small_init_work(struct bbl_small_taskwk *bbls_taskwk_p, long bbl_num);
void FUN_008d97e0(struct bbl_small_taskwk *param_1);
void FUN_008d9000(struct taskwk *param_1, float param_2);

// FUNCTION: SADX 0x008d8930
void ObjectBubble(struct task *task_p)
{
	struct taskwk *local_8;

	local_8 = task_p->twp;
	if (UNKNOWN_CONDITION)
	{
		return;
	}
	if (ssStageNumber == 0xc && ssActNumber == 0 && usPlayer == 7 && aquarium_bottom_y <= -80.0f && task_p->ocp->pObjEditEntry->ypos < -49.0f && task_p->ocp->pObjEditEntry->xpos > 500.0f)
	{
		return;
	}
	if ((bubble_get_ceil_floor(&local_8->counter.f, 0, local_8->pos.x, local_8->pos.y + local_8->scl.y, local_8->pos.z) & 2) != 0)
	{
		local_8->wtimer = 0x258;
		task_p->exec = bubble_exec;
		task_p->disp = 0;
		task_p->dest = (void (*)( task *))FUN_005b5aa0;
	}
}

// FUNCTION: SADX 0x008d8a20
void ObjectBubbleSmall(struct task *bbls_task_p)
{
	struct taskwk *local_8;

	local_8 = bbls_task_p->twp;
	if (UNKNOWN_CONDITION)
	{
		return;
	}
	if (ssStageNumber == 0xc && ssActNumber == 0 && usPlayer == 7 && aquarium_bottom_y <= -80.0f && bbls_task_p->ocp->pObjEditEntry->ypos < -49.0f && bbls_task_p->ocp->pObjEditEntry->xpos > 500.0f)
	{
		return;
	}
	if (local_8->scl.z > 0.99f)
	{
		bubble_small_init_work((struct bbl_small_taskwk *)local_8, (long)local_8->scl.z);
		local_8->scl.z = 0.0f;
	}
	bbls_task_p->exec = bubble_small_exec;
	bbls_task_p->disp = 0;
	bbls_task_p->dest = bubble_small_end;
}

// FUNCTION: SADX 0x008d8b00
void bubble_exec(struct task *task_p)
{
	struct NJS_POINT3 edit_pos;
	struct taskwk *local_8g;

	local_8g = task_p->twp;
	if (CheckRangeOut(task_p) != 0)
	{
		return;
	}
	if ((short)++local_8g->wtimer > 0x258)
	{
		CreateChildTask(2, bubble_child_init, task_p);
		local_8g->wtimer = 0;
	}
	if (FUN_004c39c0(task_p) != 0)
	{
		edit_pos = local_8g->pos;
		edit_pos.y += local_8g->scl.y;
		bubble_get_ceil_floor(&local_8g->counter.f, 0, local_8g->pos.x, local_8g->pos.y + local_8g->scl.y, local_8g->pos.z);
		njPrintC(0x110014, "<-COLLI SEARCH OFFSET");
		njPrint(0x40017, "COLLISION HEIGHT %f", local_8g->counter.f);
		DispSphere(&edit_pos, 1.0f);
	}
	LoopTaskC(task_p);
}

// FUNCTION: SADX 0x008d8c40
void bubble_child_init(struct task *task_p)
{
	float local_18;
	float local_14;
	float local_10;
	struct taskwk *local_ci;
	const float *local_8g;

	local_ci = task_p->twp;
	local_8g = &bubble_data_tbl[1].radius_min;
	if (UNKNOWN_CONDITION)
	{
		return;
	}
	local_18 = (float)((float)(rand() / 32768.0));
	local_14 = (local_8g[1] - *local_8g) * local_18 + *local_8g;
	local_ci->value.f = (local_8g[4] - local_8g[3]) * local_18 + local_8g[3];
	local_10 = (1.0f - local_18 * local_18) * (local_8g[6] - local_8g[5]) + local_8g[5];
	local_ci->scl.x = 0.0f;
	local_ci->timer.f = local_14 * local_10 * 0.1f;
	local_ci->scl.z = local_10;
	local_ci->ang.z = 0x4b0;
	CCL_Init(task_p, bubble_colli_info, 1, 4);
	task_p->exec = bubble_child_exec_appear;
	task_p->disp = bubble_child_draw;
	task_p->dest = (void (*)( task *))FUN_005b5aa0;
}

// FUNCTION: SADX 0x008d8d30
void bubble_child_exec_appear(struct task *task_p)
{
	struct taskwk *local_cg;
	struct taskwk *local_8g;
	local_cg = task_p->ptp->twp;
	local_8g = task_p->twp;
	local_8g->scl.x = local_8g->scl.x + local_8g->timer.f;
	FUN_008d9000(local_8g, local_8g->scl.x);
	bubble_child_exec(task_p);
	if (local_cg->pos.y + 10.0f < local_8g->pos.y)
	{
		task_p->exec = bubble_child_exec;
	}
}

// FUNCTION: SADX 0x008d8db0
void bubble_child_exec(struct task *task_p)
{
	float local_18;
	float local_14;
	struct taskwk *local_10;
	struct taskwk *local_ci;
	float local_8g;

	local_10 = task_p->ptp->twp;
	local_ci = task_p->twp;
	local_8g = local_10->counter.f;
	local_ci->ang.x += 0x38e;
	local_18 = njSin(local_ci->ang.x);
	local_14 = njCos(local_ci->ang.x);
	local_ci->scl.y = (local_18 * 0.5f + 0.5f) * 0.14999998f + 0.85f;
	bubble_calc_move((enum bubble_mode)1, &local_ci->pos, &local_ci->ang.y, local_ci->value.f, local_10->pos.x, local_10->pos.z, local_ci->scl.z);
	if ((local_ci->cwp->flag & 1) != 0 && local_ci->cwp->hit_cwp->id == 0)
	{
		FUN_008d9050(task_p, local_ci->cwp->hit_cwp->mytask->twp->counter.b[0]);
		DestroyTask(task_p);
		return;
	}
	if (local_ci->scl.x * 0.6f + local_ci->pos.y >= local_8g)
	{
		local_ci->pos.y = local_8g;
		bbl_ripple_set(&local_ci->pos, 0.05f, 0.5f, local_ci->scl.x * 0.2f);
		DestroyTask(task_p);
		return;
	}
	if (--local_ci->ang.z < 0)
	{
		DestroyTask(task_p);
		return;
	}
	EntryColliList(local_ci);
	bubble_child_draw(task_p);
}

// FUNCTION: SADX 0x008d8f80
void bubble_child_draw(struct task *task_p)
{
	struct taskwk *local_8;
	local_8 = task_p->twp;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	bubble_draw_sprite(&local_8->pos, (struct NJS_ARGB *)0, local_8->scl.x, local_8->scl.y * local_8->scl.x);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x008d9000
void FUN_008d9000(struct taskwk *param_1, float param_2)
{
	struct CCL_INFO *local_8;
	local_8 = param_1->cwp->info;
	local_8->a = param_2;
	SET_COLLI_RANGE(param_1->cwp, (float)(param_2 + 8.0));
}

// FUNCTION: SADX 0x008d9050
void FUN_008d9050(void *param_1, unsigned char param_2)
{
	void *local_cg;
	void *local_8g;
	local_cg = *(void **)((char *)(*(void **)((char *)param_1 + 8)) + 0x20);
	local_8g = *(void **)((char *)param_1 + 0x20);
	SetInputP(param_2, 0x24);
	bubble_crush_init((struct NJS_POINT3 *)((char *)local_8g + 0x20), *(float *)((char *)local_8g + 0x2c), *(float *)((char *)local_cg + 8));
}

// FUNCTION: SADX 0x008d90b0
void bubble_small_exec(struct task *bbls_task_p)
{
	int local_14;
	float local_10;
	struct bbl_small_work *local_ci;
	struct bbl_small_taskwk *local_8g;

	local_8g = (struct bbl_small_taskwk *)bbls_task_p->twp;
	if (CheckRangeOutWithR(bbls_task_p, (local_8g->radius + 410.0f) * (local_8g->radius + 410.0f)) != 0)
	{
		return;
	}
	local_10 = local_8g->freq;
	while (local_10 > 0.0f)
	{
		if ((float)(rand() / 32768.0) < local_10)
		{
			bubble_small_new_work(local_8g, local_8g->pos.x, local_8g->pos.z);
		}
		local_10 -= 1.0f;
	}
	if (loop_count == 0)
	{
		local_14 = local_8g->bbls_count;
		local_ci = local_8g->top_list_p;
		if (local_14 > 0)
		{
			do
			{
				if (bubble_small_test_die(local_ci) != 0)
				{
					local_ci = FUN_008d9740(local_8g, local_ci);
					continue;
				}
				bubble_calc_move((enum bubble_mode)0, (struct NJS_POINT3 *)local_ci, &local_ci->yuragi_ang, local_ci->yuragi_r, local_ci->yuragi_x, local_ci->yuragi_z, local_ci->y_spd);
				local_ci = local_ci->next;
			} while (--local_14 != 0 && local_ci != 0);
		}
		bubble_small_draw(bbls_task_p);
	}
	if (FUN_004c39c0(bbls_task_p) != 0)
	{
		if (local_8g->bbl_max > 0.99f)
		{
			FUN_008d97e0(local_8g);
			bubble_small_init_work(local_8g, (long)local_8g->bbl_max);
			local_8g->bbl_max = 0.0f;
		}
		njPrintC(0x110013, "<-RANGE");
		njPrintC(0x110014, "<-FREQUENCY");
		njPrint(0x110015, "<-MAX (DISP %d)", local_8g->bbls_count);
	}
}

// FUNCTION: SADX 0x008d92b0
void bubble_small_draw(struct task *bbls_task_p)
{
	float local_14;
	int local_10;
	void *local_ci;
	struct taskwk *local_8g;

	local_8g = bbls_task_p->twp;
	if (loop_count != 0 || CheckRangeOutWithR(bbls_task_p, (local_8g->scl.x + 410.0f) * (local_8g->scl.x + 410.0f)) != 0)
	{
		return;
	}
	else
	{
		local_ci = (void *)local_8g->value.l;
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 0xa);
		___njSetConstantMaterial(&default_argb);
		local_10 = (short)local_8g->wtimer;
		if (local_10 > 0)
		{
			do
			{
				local_14 = *(float *)((char *)local_ci + 0xc) * 0.03125f;
				sprite_o_bubble.p = *(struct NJS_POINT3 *)((char *)local_ci);
				sprite_o_bubble.sx = local_14;
				sprite_o_bubble.sy = local_14;
				___njDrawSprite3D(&sprite_o_bubble, 0, 0x32);
				local_ci = (void *)*(int *)((char *)local_ci + 0x30);
			} while (--local_10 != 0);
		}
		ResetMaterial();
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
	}
}

// FUNCTION: SADX 0x008d93d0
void bubble_small_end(struct task *bbls_task_p)
{
	FUN_008d97e0((struct bbl_small_taskwk *)bbls_task_p->twp);
}

// FUNCTION: SADX 0x008d93f0
long bubble_small_test_die(struct bbl_small_work *bbls_work_p)
{
	struct NJS_POINT3 player_pos;
	int local_cg;
	struct bbl_small_work *local_8g;

	local_8g = bbls_work_p;
	if (local_8g->pos.y >= bbls_work_p->ceil)
	{
		return 1;
	}
	if (--bbls_work_p->life < 0)
	{
		return 1;
	}
	for (local_cg = 0; local_cg <= 1; local_cg++)
	{
		GetPlayerPosition((unsigned char)local_cg, 0, &player_pos, 0);
		if (FUN_004fd8e0(&player_pos.x, &local_8g->pos.x) < (bbls_work_p->radius + 2.0f) * (bbls_work_p->radius + 2.0f))
		{
			return 1;
		}
	}
	return 0;
}

// FUNCTION: SADX 0x008d94c0
void bubble_small_init_work(struct bbl_small_taskwk *bbls_taskwk_p, long bbl_num)
{
	struct bbl_small_work *local_10;
	int local_ci;
	struct bbl_small_work *local_8g;

	bbls_taskwk_p->top_list_p = 0;
	if (bbl_num > 0)
	{
		local_8g = (struct bbl_small_work *)CAlloc(bbl_num, 0x34);
		if (local_8g != 0)
		{
			local_10 = local_8g;
			local_10->prev = 0;
			local_10->next = local_10 + 1;
			local_10++;
			for (local_ci = 1; local_ci < bbl_num; local_ci++)
			{
				local_10->prev = local_10 - 1;
				local_10->next = local_10 + 1;
				local_10++;
			}
			local_8g[bbl_num - 1].next = 0;
			bbls_taskwk_p->bbls_count = 0;
			bbls_taskwk_p->free_list_p = local_8g;
			bbls_taskwk_p->bbls_work_p = local_8g;
			return;
		}
	}
	bbls_taskwk_p->bbls_count = -1;
	bbls_taskwk_p->free_list_p = 0;
	bbls_taskwk_p->bbls_work_p = 0;
}

// FUNCTION: SADX 0x008d95b0
void bubble_small_new_work(struct bbl_small_taskwk *bbls_taskwk_p, float x, float z)
{
	float local_10;
	const struct bubble_data *local_ci;
	struct bbl_small_work *local_8g;

	local_8g = bbls_taskwk_p->free_list_p;
	if (local_8g != 0 && (bubble_get_ceil_floor(&local_8g->ceil, &local_8g->pos.y, x, bbls_taskwk_p->pos.y, z) & 6) == 6)
	{
		bbls_taskwk_p->bbls_count++;
		bbls_taskwk_p->free_list_p = local_8g->next;
		local_8g->next = bbls_taskwk_p->top_list_p;
		local_8g->prev = 0;
		if (bbls_taskwk_p->top_list_p != 0)
		{
			bbls_taskwk_p->top_list_p->prev = local_8g;
		}
		bbls_taskwk_p->top_list_p = local_8g;
		local_8g->yuragi_x = (float)(rand() / 32768.0) * bbls_taskwk_p->radius * 2.0f - bbls_taskwk_p->radius + x;
		local_8g->yuragi_z = (float)(rand() / 32768.0) * bbls_taskwk_p->radius * 2.0f - bbls_taskwk_p->radius + z;
		local_ci = bubble_data_tbl;
		local_10 = (float)((float)(rand() / 32768.0));
		local_8g->radius = (local_ci->radius_max - local_ci->radius_min) * local_10 + local_ci->radius_min;
		local_8g->yuragi_r = (local_ci->yuragi_max - local_ci->yuragi_min) * local_10 + local_ci->yuragi_min;
		local_8g->y_spd = (1.0f - local_10 * local_10) * (local_ci->y_spd_max - local_ci->y_spd_min) + local_ci->y_spd_min;
		local_8g->life = 0x4b0;
	}
}

// FUNCTION: SADX 0x008d9740
struct bbl_small_work *FUN_008d9740(struct bbl_small_taskwk *param_1, struct bbl_small_work *param_2)
{
	struct bbl_small_work *local_10;
	struct bbl_small_work *local_ci;
	struct bbl_small_work *local_8g;

	local_10 = param_1->free_list_p;
	local_8g = param_2->prev;
	local_ci = param_2->next;
	if (param_1->top_list_p == param_2)
	{
		param_1->top_list_p = local_ci;
	}
	if (local_8g != 0)
	{
		local_8g->next = local_ci;
	}
	if (local_ci != 0)
	{
		local_ci->prev = local_8g;
	}
	param_2->prev = 0;
	param_2->next = local_10;
	if (local_10 != 0)
	{
		local_10->prev = param_2;
	}
	param_1->free_list_p = param_2;
	param_1->bbls_count--;
	return local_ci;
}

// FUNCTION: SADX 0x008d97e0
void FUN_008d97e0(struct bbl_small_taskwk *param_1)
{
	Free(param_1->bbls_work_p);
	param_1->bbls_count = -1;
	param_1->free_list_p = 0;
	param_1->top_list_p = 0;
	param_1->bbls_work_p = 0;
}

// FUNCTION: SADX 0x008d9820
void bubble_calc_move(enum bubble_mode mode, struct NJS_POINT3 *pos_p, long *ang_p, float radius, float jiku_x, float jiku_z, float spd_y)
{
	float local_10;
	long local_ci;
	float local_8g;

	local_ci = (long)((float)(rand() / 32768.0) * (float)bubble_data_tbl[mode].yuragi_angspd * 2.0f - (float)bubble_data_tbl[mode].yuragi_angspd);
	*ang_p += local_ci;
	local_10 = njSin(*ang_p);
	local_8g = njCos(*ang_p);
	pos_p->x = radius * local_8g + jiku_x;
	pos_p->z = radius * local_10 + jiku_z;
	pos_p->y += spd_y;
}

// FUNCTION: SADX 0x008d98c0
void bubble_draw_sprite(struct NJS_POINT3 *pos_p, struct NJS_ARGB *argb_p, float scale_x, float scale_y)
{
	if (loop_count != 0)
	{
		return;
	}
	if (argb_p == NULL)
	{
		argb_p = &default_argb;
	}
	___njSetConstantMaterial(argb_p);
	sprite_o_bubble.p = *pos_p;
	sprite_o_bubble.sx = scale_x * 0.03125f;
	sprite_o_bubble.sy = scale_y * 0.03125f;
	___njDrawSprite3D(&sprite_o_bubble, 0, 0x32);
	ResetMaterial();
}

// FUNCTION: SADX 0x008d9940
long bubble_get_ceil_floor(float *ceil_p, float *floor_p, float x, float y, float z)
{
	struct NJS_POINT3 local_84;
	struct obj *local_78;
	struct task *local_74;
	int local_70;
	struct _OBJ_LANDCOLL *local_6c;
	float local_68i;
	struct zxsdwstr shadow_xz;
	int local_ci;
	float local_8g;

	local_ci = 0;
	UNKNOWN_VECTOR_SET_MACRO(shadow_xz.pos, x, y, z);
	ListGroundForCollision(x, y, z, 20.0f);
	local_68i = 1000000.0f;
	local_8g = -1000000.0f;
	local_70 = numLandCollList;
	local_6c = LandCollList;
	if (local_70 != 0)
	{
		do
		{
			local_78 = local_6c->pObject;
			local_74 = local_6c->pTask;
			if (FUN_008d9b10(local_74, local_78, x, y, z) != 0 && CL_ColPolCheckZxShadow(&shadow_xz, local_78, local_6c->slAttribute) != 0)
			{
				local_84.y = shadow_xz.upper.onpos;
				local_84.z = shadow_xz.lower.onpos;
				if (local_74 != 0)
				{
					local_84.x = local_74->fwp->pos_spd.y;
					local_84.y += local_84.x;
					local_84.z += local_84.x;
				}
				if (shadow_xz.upper.findflag != 0 && y < local_84.y && local_84.y < local_68i)
				{
					local_68i = local_84.y;
					local_ci |= 2;
				}
				if (shadow_xz.lower.findflag != 0 && y > local_84.z && local_84.z > local_8g)
				{
					local_8g = local_84.z;
					local_ci |= 4;
				}
			}
			local_6c++;
		} while (local_70-- != 0);
	}
	if (ceil_p != 0)
	{
		*ceil_p = local_68i;
	}
	if (floor_p != 0)
	{
		*floor_p = local_8g;
	}
	return local_ci;
}

// FUNCTION: SADX 0x008d9b10
int FUN_008d9b10(struct task *param_1, struct obj *param_2, float param_3, float param_4, float param_5)
{
	float local_1c;
	float local_18;
	float local_14;
	float local_10;
	float local_ci;
	float local_8g;

	if (param_1 == 0)
	{
		return 1;
	}
	local_14 = param_2->pos[0] - param_3;
	local_18 = param_2->pos[2] - param_5;
	local_10 = local_14 * local_14 + local_18 * local_18;
	local_8g = param_2->scl[0] >= param_2->scl[1] ? param_2->scl[0] : param_2->scl[1];
	if (local_8g < param_2->scl[2])
	{
		local_8g = param_2->scl[2];
	}
	local_1c = param_2->model->r * param_2->model->r;
	local_ci = local_8g * local_8g * local_1c;
	if (local_10 < local_ci)
	{
		return 1;
	}
	return 0;
}

struct FUN_008d9be0_0
{
	struct NJS_POINT3 field_0x0;
	struct NJS_POINT3 field_0xc;
	float field_0x18;
	int field_0x1c;
};

struct FUN_008d9be0_1
{
	float field_0x0;
	float field_0x4;
};

// PLACEHOLDER: UNKNOWN_BUBBLE_SCALE_MACRO: likely a macro, since the code is a do-while (0) block that sets a vector to a multiple of another.
#define UNKNOWN_BUBBLE_SCALE_MACRO(param_1, param_2, param_3) \
	do \
	{ \
		(param_1).x = (param_3) * (param_2).x; \
		(param_1).y = (param_3) * (param_2).y; \
		(param_1).z = (param_3) * (param_2).z; \
	} while (0)

// PLACEHOLDER: UNKNOWN_BUBBLE_SUM_MACRO: likely a macro, since the code is a do-while (0) block that sets a vector to the sum of two others.
#define UNKNOWN_BUBBLE_SUM_MACRO(param_1, param_2, param_3) \
	do \
	{ \
		(param_1).x = (param_2).x + (param_3).x; \
		(param_1).y = (param_2).y + (param_3).y; \
		(param_1).z = (param_2).z + (param_3).z; \
	} while (0)

// FUNCTION: SADX 0x008d9be0
void bubble_crush_init(struct NJS_POINT3 *pos_p, float radius, float colli_height)
{
	struct NJS_POINT3 vec;
	int local_14s;
	struct FUN_008d9be0_0 *local_10l;
	struct FUN_008d9be0_1 *local_ci;
	struct task *local_8g;

	local_8g = CreateElementalTask(0, 6, bubble_crush_exec);
	if (local_8g != 0)
	{
		local_10l = (struct FUN_008d9be0_0 *)MAlloc(4 * sizeof(struct FUN_008d9be0_0));
		local_ci = (struct FUN_008d9be0_1 *)MAlloc(sizeof(struct FUN_008d9be0_1));
		if (local_10l != 0 && local_ci != 0)
		{
			local_14s = 4;
			local_8g->awp = (struct anywk *)local_10l;
			local_8g->mwp = (struct motionwk *)local_ci;
			local_ci->field_0x4 = 1.0f;
			local_ci->field_0x0 = colli_height;
			do
			{
				local_10l->field_0x1c = 1;
				local_10l->field_0x18 = (float)(rand() / 32768.0) * 1.3f + 0.2f;
				bubble_crush_set_data(&vec);
				UNKNOWN_BUBBLE_SCALE_MACRO(local_10l->field_0xc, vec, 0.1f);
				UNKNOWN_BUBBLE_SCALE_MACRO(vec, vec, local_10l->field_0x18);
				UNKNOWN_BUBBLE_SUM_MACRO(local_10l->field_0x0, vec, *pos_p);
				local_10l++;
			} while (--local_14s != 0);
			return;
		}
		Free(local_ci);
		Free(local_10l);
		DestroyTask(local_8g);
	}
}

// FUNCTION: SADX 0x008d9d80
void bubble_crush_set_data(struct NJS_POINT3 *vec_p)
{
	float local_1c;
	float local_18;
	long local_14;
	float local_10;
	float local_ci;
	long local_8g;

	local_8g = (long)((float)(rand() / 32768.0) * 65536.0);
	local_10 = njSin(local_8g);
	local_1c = njCos(local_8g);
	local_14 = (long)((float)(rand() / 32768.0) * 32768.0);
	local_ci = njSin(local_14);
	local_18 = njCos(local_14);
	local_10 *= local_18;
	local_1c *= local_18;
	UNKNOWN_VECTOR_SET_MACRO(*vec_p, local_10, local_ci, local_1c);
}

// FUNCTION: SADX 0x008d9e40
void bubble_crush_exec(struct task *task_p)
{
	float local_18;
	int local_14;
	int local_10;
	struct FUN_008d9be0_0 *local_ci;
	struct FUN_008d9be0_1 *local_8g;

	local_ci = (struct FUN_008d9be0_0 *)task_p->awp;
	local_8g = (struct FUN_008d9be0_1 *)task_p->mwp;
	local_10 = 1;
	local_8g->field_0x4 -= 0.033333335f;
	if (local_8g->field_0x4 > 0.0f)
	{
		local_18 = local_8g->field_0x0;
		local_14 = 4;
		do
		{
			if (local_ci->field_0x1c != 0)
			{
				UNKNOWN_VECTOR_ADD_MACRO(local_ci->field_0x0, local_ci->field_0xc);
				local_ci->field_0x0.y += 0.15f;
				if (local_ci->field_0x0.y > local_18)
				{
					local_ci->field_0x1c = 0;
				}
				else
				{
					local_10 = 0;
				}
			}
			local_ci++;
		} while (--local_14 != 0);
	}
	if (local_10 != 0)
	{
		DestroyTask(task_p);
		return;
	}
	bubble_crush_draw(task_p);
}

// FUNCTION: SADX 0x008d9f50
void bubble_crush_draw(struct task *task_p)
{
	float local_2cg;
	struct FUN_008d9be0_0 *local_28;
	int local_24;
	struct NJS_ARGB argb;
	struct FUN_008d9be0_1 *local_ci;
	float local_8g;

	local_24 = 4;
	local_28 = (struct FUN_008d9be0_0 *)task_p->awp;
	local_ci = (struct FUN_008d9be0_1 *)task_p->mwp;
	local_8g = local_ci->field_0x4;
	argb.a = 1.0f;
	argb.r = local_8g;
	argb.g = local_8g;
	argb.b = local_8g;
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	do
	{
		if (local_28->field_0x1c != 0)
		{
			local_2cg = local_28->field_0x18;
			bubble_draw_sprite(&local_28->field_0x0, &argb, local_2cg, local_2cg);
		}
		local_28++;
	} while (--local_24 != 0);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
}

// FUNCTION: SADX 0x008da020
void bbl_ripple_set(struct NJS_POINT3 *pos_p, float speed, float fade, float size)
{
	struct task *local_8g;
	struct anywk *local_cg;
	local_8g = CreateElementalTask(0, 6, bbl_ripple_exec);
	local_8g->disp = bbl_ripple_draw;
	local_8g->dest = (void (__cdecl *)(struct task *))FUN_005b5aa0;
	local_8g->awp = (struct anywk *)MAlloc(0x24);
	if (local_8g->awp != NULL)
	{
		local_cg = local_8g->awp;
		*(struct NJS_POINT3 *)((char *)local_cg) = *pos_p;
		local_cg->work.f[6] = speed;
		local_cg->work.f[7] = size;
		local_cg->work.f[8] = size;
		local_cg->work.f[5] = fade;
		local_cg->work.ul[3] = 0;
		local_cg->work.f[4] = (fade + 1.0f) / 30.0f;
	}
	else
	{
		DestroyTask(local_8g);
	}
}

// FUNCTION: SADX 0x008da0e0
void bbl_ripple_exec(struct task *task_p)
{
	float local_10;
	struct anywk *local_ci;
	float local_8g;

	local_ci = task_p->awp;
	local_8g = local_ci[2].work.f[0] + local_ci[1].work.f[2];
	local_ci[2].work.f[0] = local_8g;
	local_10 = local_ci[1].work.f[1];
	local_10 -= local_ci[1].work.f[0];
	if (local_10 < -0.9f)
	{
		DestroyTask(task_p);
		return;
	}
	if (++local_ci->work.ul[3] == 0xf)
	{
		bbl_ripple_set((struct NJS_POINT3 *)local_ci, local_ci[1].work.f[2], local_10, local_ci[1].work.f[3]);
	}
	local_ci[1].work.f[1] = local_10;
	bbl_ripple_draw(task_p);
}

// FUNCTION: SADX 0x008da1a0
void bbl_ripple_draw(struct task *task_p)
{
	float local_10;
	float local_ci;
	struct anywk *local_8g;

	local_8g = task_p->awp;
	if (loop_count != 0)
	{
		return;
	}
	SetRegularTexture();
	njPushMatrix(0);
	njTranslateV(0, (struct NJS_POINT3 *)local_8g);
	SaveConstantAttr();
	OnConstantAttr(0, 0x100000);
	local_ci = local_8g[1].work.f[1];
	DAT_060e2978.r = local_ci;
	DAT_060e2978.g = local_ci;
	DAT_060e2978.b = local_ci;
	___njSetConstantMaterial(&DAT_060e2978);
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 0xa);
	local_10 = local_8g[2].work.f[0];
	FUN_0067d2d0(0, local_10, 1.0f, local_10);
	njDrawObject(&DAT_05a53104);
	ResetMaterial();
	___njColorBlendingMode(0, 8);
	___njColorBlendingMode(1, 6);
	LoadConstantAttr();
	njPopMatrix(1);
}
