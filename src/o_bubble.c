#include "decls.h"
void FUN_008d9be0(void *param_1, float param_2, float param_3);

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
void FUN_008d9e40(struct task *param_1);
extern void bubble_child_exec_appear(struct task *task_p);
extern void bubble_child_draw(struct task *task_p);
void bubble_small_init_work(struct bbl_small_taskwk *bbls_taskwk_p, long bbl_num);
void FUN_008d97e0(struct taskwk *param_1);
void FUN_008d9000(struct taskwk *param_1, float param_2);

// STUB: SADX 0x008d8930
void ObjectBubble(struct task *task_p)
{
}

// STUB: SADX 0x008d8a20
void ObjectBubbleSmall(struct task *bbls_task_p)
{
}

// STUB: SADX 0x008d8b00
void bubble_exec(struct task *task_p)
{
}

// STUB: SADX 0x008d8c40
void bubble_child_init(struct task *task_p)
{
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
	FUN_008d9be0((char *)local_8g + 0x20, *(float *)((char *)local_8g + 0x2c), *(float *)((char *)local_cg + 8));
}

// STUB: SADX 0x008d92b0
void bubble_small_draw(struct task *bbls_task_p)
{
}

// FUNCTION: SADX 0x008d93d0
void bubble_small_end(struct task *bbls_task_p)
{
	FUN_008d97e0(bbls_task_p->twp);
}

// STUB: SADX 0x008d93f0
long bubble_small_test_die(struct bbl_small_work *bbls_work_p)
{
	return (int)0;
}

// STUB: SADX 0x008d94c0
void bubble_small_init_work(struct bbl_small_taskwk *bbls_taskwk_p, long bbl_num)
{
}

// STUB: SADX 0x008d95b0
void bubble_small_new_work(struct bbl_small_taskwk *bbls_taskwk_p, float x, float z)
{
}

// STUB: SADX 0x008d9740
struct FUN_008d9740_0 *FUN_008d9740(struct FUN_008d9740_0 *param_1, struct FUN_008d9740_0 *param_2)
{
	return (struct FUN_008d9740_0 *)0;
}

// STUB: SADX 0x008d97e0
void FUN_008d97e0(struct taskwk *param_1)
{
}

// STUB: SADX 0x008d9820
void bubble_calc_move(enum bubble_mode mode, struct NJS_POINT3 *pos_p, long *ang_p, float radius, float jiku_x, float jiku_z, float spd_y)
{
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

// STUB: SADX 0x008d9b10
int FUN_008d9b10(int param_1, void *param_2, float param_3, float param_4, float param_5)
{
	return (int)0;
}

// STUB: SADX 0x008d9d80
void FUN_008d9d80(float *param_1)
{
}

// STUB: SADX 0x008d9e40
void FUN_008d9e40(struct task *param_1)
{
}

// STUB: SADX 0x008d9f50
void FUN_008d9f50(struct task *param_1)
{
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

// STUB: SADX 0x008da0e0
void bbl_ripple_exec(struct task *task_p)
{
}

// STUB: SADX 0x008da1a0
void bbl_ripple_draw(struct task *task_p)
{
}
