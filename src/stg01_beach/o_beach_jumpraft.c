#include "decls.h"

extern "C" double ceil(double param_1);

// GLOBAL: SADX 0x03a0c938
static struct CCL_INFO object_c_info[1];

// FUNCTION: SADX 0x007fef10
static void GetColli(struct task *tp, struct obj *pobj)
{
	struct taskwk *var1 = tp->twp;
	struct obj *var2 = GetMobileLandObject();
	long var3;

	var1->counter.ptr = var2;
	var2->scl[0] = 1.0f;
	var2->scl[1] = 1.0f;
	var2->scl[2] = 1.0f;
	var2->ang[0] = var1->ang.x;
	var2->ang[1] = var1->ang.y;
	var2->ang[2] = var1->ang.z;
	var2->pos[0] = var1->pos.x;
	var2->pos[1] = var1->pos.y;
	var2->pos[2] = var1->pos.z;
	var2->model = pobj->model;
	var2->child = pobj->child;
	var2->sibling = pobj->sibling;
	var3 = 1;
	if (!(var2->model->r > 20.0f))
	{
		if (var2->model->r > 10.0f)
		{
			var3 = 0x20000001;
		}
		else if (var2->model->r > 3.0f)
		{
			var3 = 0x40000001;
		}
		else
		{
			var3 = 0x60000001;
		}
	}
	RegisterCollisionEntry(var3, tp, var2);
}

// FUNCTION: SADX 0x007fefc0
static void Norm(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct obj *var2 = (struct obj *)var1->counter.ptr;

	var2->pos[0] = var1->pos.x;
	var2->pos[1] = var1->pos.y;
	var2->pos[2] = var1->pos.z;
	var2->ang[0] = var1->ang.x;
	var2->ang[1] = var1->ang.y;
	var2->ang[2] = var1->ang.z;
	if (CheckCollisionP(&var1->pos, var2->model->r + 16.0f))
	{
		var1->flag |= 0x100;
	}
	else
	{
		var1->flag &= ~0x100;
	}
	if (var1->cwp->flag & 1)
	{
		int var4;

		var1->cwp->flag &= ~1;
		for (var4 = 0; var4 < 2; var4++)
		{
			struct task *var3 = GetPlayerTaskPointer(var4);

			if (var3 != NULL && var1->cwp->hit_cwp->mytask == var3)
			{
				var1->smode = var4;
				var1->mode = 2;
			}
		}
	}
}

// FUNCTION: SADX 0x007ff070
static void Draw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		struct obj *var2 = (struct obj *)var1->value.ptr;

		SetObjectTexture();
		njPushMatrix(NULL);
		FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)var1->ang.z);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		ds_DrawModelClip(var2->model, 1.0f);
		njPushMatrix(NULL);
		FUN_0067d830(NULL, object_seaobj_jumpdai_hashira[0].pos[0], object_seaobj_jumpdai_hashira[0].pos[1], object_seaobj_jumpdai_hashira[0].pos[2]);
		if (object_seaobj_jumpdai_hashira[0].ang[2] != 0)
		{
			njRotateZ(NULL, (unsigned short)object_seaobj_jumpdai_hashira[0].ang[2]);
		}
		if (object_seaobj_jumpdai_hashira[0].ang[1] != 0)
		{
			njRotateY(NULL, (unsigned short)object_seaobj_jumpdai_hashira[0].ang[1]);
		}
		if (object_seaobj_jumpdai_hashira[0].ang[0] != 0)
		{
			njRotateX(NULL, (unsigned short)object_seaobj_jumpdai_hashira[0].ang[0]);
		}
		ds_DrawModelClip(object_seaobj_jumpdai_hashira[0].model, 1.0f);
		njPopMatrix(1);
		njPushMatrix(NULL);
		FUN_0067d830(NULL, object_seaobj_jumpdai_roller[0].pos[0], object_seaobj_jumpdai_roller[0].pos[1], object_seaobj_jumpdai_roller[0].pos[2]);
		if (object_seaobj_jumpdai_roller[0].ang[2] != 0)
		{
			njRotateZ(NULL, (unsigned short)object_seaobj_jumpdai_roller[0].ang[2]);
		}
		if (object_seaobj_jumpdai_roller[0].ang[1] != 0)
		{
			njRotateY(NULL, (unsigned short)object_seaobj_jumpdai_roller[0].ang[1]);
		}
		if (object_seaobj_jumpdai_roller[0].ang[0] != 0)
		{
			njRotateX(NULL, (unsigned short)object_seaobj_jumpdai_roller[0].ang[0]);
		}
		if ((int)(var1->wtimer * 65536.0 / -360.0) != 0)
		{
			njRotateX(NULL, (unsigned short)(var1->wtimer * 65536.0 / -360.0));
		}
		ds_DrawModelClip(object_seaobj_jumpdai_roller[0].model, 1.0f);
		njPopMatrix(1);
		njPopMatrix(1);
	}
	if (!ChkPause())
	{
		var1->wtimer += 5;
	}
}

// FOLD: the game's link folded this copy into the one of o_lost_jumpdai.c (0x00855000).
static void End(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	WithdrawCollisionEntry(tp, (struct obj *)var1->counter.ptr);
	ReleaseMobileLandObject((struct obj *)var1->counter.ptr);
}

// FUNCTION: SADX 0x007ff2a0
void ObjectBeachJump(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut(tp))
	{
		return;
	}
	switch (var1->mode)
	{
	case 0:
		{
			struct obj *var2 = object_seaobj_jumpdai_jumpdai;

			tp->dest = End;
			tp->disp = Draw;
			GetColli(tp, var2);
			CCL_Init(tp, object_c_info, 1, 4);
			var1->value.ptr = var2;
			var1->mode = 1;
		}
		break;
	case 1:
		if (!FUN_004c39c0(tp))
		{
			Norm(tp);
			EntryColliList(var1);
			ObjectSetupInput(var1, NULL);
		}
		if (FUN_004c39c0(tp))
		{
			njPrintC(0x110012, "<- -EXPRESS");
			njPrintC(0x110013, "<-V SPEED");
			njPrintC(0x110014, "<-NO_CONTROL TIME");
		}
		Draw(tp);
		break;
	case 2:
		{
			struct NJS_POINT3 v;
			long ang[3];

			v.x = 0.0f;
			v.y = 4.0f;
			v.z = 0.0f;
			dsPlay_oneshot(0x2e2, 0, 0, 0);
			v.x = var1->scl.x;
			ang[0] = var1->ang.x;
			ang[1] = var1->ang.y + 0x8000;
			ang[2] = var1->ang.z;
			unsigned long var3 = (float)ceil(var1->scl.y);

			SetVelocityAndRotationAndNoconTimeP(var1->smode, &v, ang, var3);
			VibShot(var1->smode, 4);
			var1->flag &= ~0x100;
			var1->mode = 3;
			var1->btimer = 10;
			Draw(tp);
		}
		break;
	case 3:
		if (var1->btimer-- == 0)
		{
			var1->mode = 1;
		}
		var1->flag &= ~0x100;
		Draw(tp);
		break;
	}
}
