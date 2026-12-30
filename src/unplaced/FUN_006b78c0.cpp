#include "decls.h"

struct FUN_006b78c0_0
{
	struct obj *field_0x0;
	void *field_0x4;
};

// GLOBAL: SADX 0x060b91e0
static struct FUN_006b78c0_0 ObjInfo[7];

// FUNCTION: SADX 0x006b78c0
void FUN_006b78c0(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;
	struct forcewk *var2 = param_1->fwp;
	struct obj *var3;
	struct obj *var4;

	var2->pos_spd.x = 0.0f;
	var2->pos_spd.y = 0.0f;
	var2->pos_spd.z = 0.0f;
	((int *)var2)[1] = 0;
	((int *)var2)[2] = 0;
	((int *)var2)[3] = 0;
	var4 = ObjInfo[var1->btimer].field_0x0;
	var3 = GetMobileLandObject();
	var1->counter.ptr = var3;
	var3->evalflags = var4->evalflags;
	var3->scl[0] = 1.0f;
	var3->scl[1] = 1.0f;
	var3->scl[2] = 1.0f;
	var3->ang[0] = 0;
	var3->ang[1] = var1->ang.y;
	var3->ang[2] = 0;
	var3->pos[0] = var4->pos[0] + var1->pos.x;
	var3->pos[1] = var4->pos[1] + var1->pos.y;
	var3->pos[2] = var4->pos[2] + var1->pos.z;
	var3->model = var4->model;
	var3->child = 0;
	var3->sibling = 0;
	RegisterCollisionEntry(0x40000000, param_1, var3);
}

// STUB: SADX 0x006b7990
void FUN_006b7990(struct task *tp)
{
}

// FUNCTION: SADX 0x006b7a00
void __fastcall FUN_006b7a00(struct task *param_1, struct task *param_2)
{
	struct taskwk *var1 = param_2->twp;
	unsigned char var2 = (unsigned char)var1->scl.x;
	var1->btimer = var2;
	if (var2 >= 7)
	{
		var1->btimer = 6;
	}
	FUN_006b78c0(param_2);
}
