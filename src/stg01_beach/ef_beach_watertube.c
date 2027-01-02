#include "decls.h"
static void Exec(struct task *tp);
static void Disp(struct task *tp);

// GLOBAL: SADX 0x03a0ce08
static struct obj *objs[2];

// FUNCTION: SADX 0x00803ad0
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		struct NJS_ARGB var2;

		___njSetTexture(&texlist_water_tube);
		njPushMatrix(NULL);
		SaveControl3D();
		SaveConstantAttr();
		OnControl3D(0x20);
		___njColorBlendingMode(0, 8);
		___njColorBlendingMode(1, 6);
		OnConstantAttr(0, 0x100000);
		var2.b = var1->counter.f * 0.4f;
		SetMaterial(0.0f, var2.b, var2.b, var2.b);
		njTranslateV(NULL, &var1->pos);
		FUN_0067d2d0(NULL, var1->scl.x, var1->scl.y, var1->scl.x);
		var2.b = var1->counter.f;
		SetMaterial(0.0f, var2.b, var2.b, var2.b);
		___dsDrawObject(objs[0]);
		___dsDrawObject(objs[1]);
		OffControl3D(0x20);
		ResetMaterial();
		LoadConstantAttr();
		LoadControl3D();
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x00803bf0
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->wtimer++;
	switch (var1->mode)
	{
	case 0:
		{
			float var3 = var1->wtimer;
			float var2;

			var1->scl.x += var1->value.f * 0.03f;
			var1->scl.y = var3 * var1->timer.f * var1->timer.f * var1->value.f + 0.001f;
			if (var1->scl.y > var1->value.f * 0.4f * 0.1f)
			{
				var1->counter.f = 1.0f;
				var1->mode = 1;
				var1->wtimer = 0;
			}
			var1->scl.z += 1.0f;
			var2 = var1->value.f * 5.0f;
			if (var2 > 5.0f)
			{
				var2 = 5.0f;
			}
			if (var1->scl.z++ < var2)
			{
				struct NJS_POINT3 v;

				v.x = 0.0f;
				v.z = 0.0f;
				v.y = var1->timer.f * 1.5f * 1.5f;
				CreateSnow(&var1->pos, &v, (var1->value.f * 2.0f + 1.0f) * 0.5f);
				var1->scl.z = 0.0f;
			}
		}
		break;
	case 1:
		{
			float var5 = var1->value.f;
			float var4;

			var1->scl.y -= 0.001f;
			var4 = var1->counter.f - 0.01f;
			if (var4 < -0.5f)
			{
				var1->mode = 2;
			}
			var1->scl.x += var1->value.f * 0.03f;
			var1->counter.f = var4;
			var1->value.f = var5;
		}
		break;
	case 2:
		FreeTask(tp);
		break;
	}
	if (var1->scl.y < 0.1f)
	{
		var1->scl.y = 0.1f;
	}
	Disp(tp);
}

// FUNCTION: SADX 0x00803db0
void ObjectBeachWatertube(struct task *tp)
{
	tp->twp->mode = 0;
	tp->exec = Exec;
	tp->disp = Disp;
	tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
}

// FUNCTION: SADX 0x00803dd0
void CreateBeachWatertube(struct NJS_POINT3 *pos, struct NJS_POINT3 *vec, float scl)
{
	struct task *var1 = CreateElementalTask(3, 3, ObjectBeachWatertube);
	struct taskwk *var2 = var1->twp;
	struct motionwk *var3 = var1->mwp;
	var2->pos.x = pos->x;
	var2->pos.y = pos->y;
	var2->pos.z = pos->z;
	var3->spd.x = vec->x;
	var3->spd.y = 0.0f;
	var3->spd.z = vec->z;
	var2->scl.x = 2.0f * scl;
	var2->scl.y = 0.0f;
	var2->scl.z = 0.0f;
	var2->counter.f = scl * 0.10000000149011612;
	var2->value.f = scl;
	var2->timer.f = 0.1f;
}
