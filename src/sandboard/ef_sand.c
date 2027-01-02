#include "decls.h"
struct sp_task *SpCreateTask(struct sp_link *link, void (*exec)(struct sp_task *, struct sp_link *));
extern struct particle_entry SandParticleEntry;
extern "C" int rand(void);
void effectSand(struct sp_task *task_p, struct sp_link *link_p);

// FUNCTION: SADX 0x007e6ff0
void effectSand(struct sp_task *task_p, struct sp_link *link_p)
{
	task_p->no = (short)task_p->frame;
	if (task_p->no > 7)
	{
		task_p->no = 7;
		SpFreeTask(task_p);
		return;
	}
	struct particle_info *var1 = (struct particle_info *)task_p->work[0].ptr;
	float var2 = 1.0f - var1->friction;
	task_p->frame += var1->animspd;
	task_p->scl += var1->sclspd;
	struct NJS_POINT3 *var3 = &task_p->spd;
	var3->x *= var2;
	var3->y = var3->y * var2 + var1->yacc;
	var3->z *= var2;
	struct NJS_POINT3 *var4 = &task_p->pos;
	var4->x += var3->x;
	var4->y += var3->y;
	var4->z += var3->z;
}

// FUNCTION: SADX 0x007e7090
void CreateSand2(struct particle_info *effect_p)
{
	struct sp_task *var1;
	float var2;
	var1 = SpCreateTask(SandParticleEntry.link, effectSand);
	if (var1 != 0)
	{
		var2 = (float)rand() * 3.0517578125e-05;
		var1->ang = 0x1000 - (int)(var2 * -4096.0);
		var2 = (float)rand() * 3.0517578125e-05;
		var1->frame = var2 * 4.0;
		var1->scl = effect_p->scl;
		var1->pos = effect_p->pos;
		var1->spd = effect_p->velo;
		var1->argb = effect_p->argb;
		var1->work[0].ptr = effect_p;
	}
}
