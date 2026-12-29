#include "decls.h"
extern struct NJS_SPRITE sprite_car_light;

// FUNCTION: SADX 0x0081a940
void ObjectCarManagerExit(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	FreeTaskC(tp);
	if ((var1->smode & 0x80) != 0)
	{
		dsStop_id((int)var1);
	}
}

// FUNCTION: SADX 0x0081c0f0
void ObjectCarExit(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct obj *var2 = (struct obj *)var1->value.ptr;
	if (var2 != 0)
	{
		WithdrawCollisionEntry(tp, var2);
		ReleaseMobileLandObject(var2);
	}
	if ((var1->mode & 0x80) != 0)
	{
		dsStop_id((int)var1);
	}
}

// STUB: SADX 0x0081c250
void ObjectHighwayCar(struct task *tp)
{
}

// FUNCTION: SADX 0x0081c430
void ObjectHighwayCarManager(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	sprite_car_light.sx = 0.2f;
	sprite_car_light.sy = 0.2f;
	sprite_car_light.tlist = &texlist_car_light;
	sprite_car_light.p.x = 0.0f;
	sprite_car_light.tanim = (struct NJS_TEXANIM *)&anim_car_light;
	sprite_car_light.p.y = 0.0f;
	sprite_car_light.p.z = 0.0f;
	CreateCar(tp);
	var1->smode = 0;
	var1->wtimer = 0;
	var1->counter.l = (int)tp->ctp;
	tp->dest = ObjectCarManagerExit;
	tp->exec = ObjectCarManagerRegular;
}
