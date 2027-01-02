#include "decls.h"
extern "C" double atan2(double v, double u);

// FUNCTION: SADX 0x008036c0
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetObjectTexture();
	njPushMatrix(NULL);
	njTranslateV(NULL, &var1->pos);
	if (var1->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)var1->ang.z);
	}
	if (var1->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)var1->ang.x);
	}
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	FUN_0067d830(NULL, 0.0f, 0.0f, -160.0f);
	if (var1->mode == 0)
	{
		___dsDrawShapeMotion(object_seaobj_oruka_oruka, motion_seaobj_oruka_swim, shape_seaobj_oruka_swim, var1->counter.f);
	}
	else
	{
		___dsDrawShapeMotion(object_seaobj_oruka_oruka, motion_seaobj_jump_1, shape_seaobj_jump_1, var1->counter.f);
	}
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00803780
static void Destructor(struct task *tp)
{
	orFreePathOruka(tp);
	VibShot(0, 0);
}

// FUNCTION: SADX 0x008037a0
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	float local_108;
	float local_110;
	float var2 = var1->timer.f;

	var2 += var1->value.f;

	if (var2 >= pathtag_sakana01.totallen)
	{
		var1->mode = 6;
	}
	else
	{
		struct pathinfo local_f8[3];

		local_f8[0].onpathpos = var2;
		local_f8[1].onpathpos = var2 - 100.0f - 100.0f;
		local_f8[2].onpathpos = var2 - 100.0f;
		GetStatusOnPath(&pathtag_sakana01, &local_f8[0]);
		GetStatusOnPath(&pathtag_sakana01, &local_f8[1]);
		GetStatusOnPath(&pathtag_sakana01, &local_f8[2]);
		local_108 = local_f8[0].pos.y;
		local_110 = local_f8[1].pos.y;
		var1->pos.x = local_f8[0].pos.x;
		var1->pos.y = local_f8[0].pos.y;
		var1->pos.z = local_f8[0].pos.z;
		var1->ang.x = local_f8[2].slangax;
		var1->ang.z = local_f8[2].slangaz;
		var1->ang.y = atan2(local_f8[0].pos.x - local_f8[1].pos.x, local_f8[0].pos.z - local_f8[1].pos.z) * 65536.0 / 6.283184;
		var1->timer.f = var2;
	}
	switch (var1->mode)
	{
	case 0:
		if (var1->pos.y > -1.5f)
		{
			struct NJS_POINT3 local_104;

			local_104.x = 1.0f;
			local_104.y = 1.0f;
			local_104.z = 1.0f;
			var1->mode = 1;
			CreateBeachWatertube(&var1->pos, &local_104, 1.0f);
			VibConvergence(0, 7, 0x3b, 6);
			orCreateRippleSource(var1->pos.x, var1->pos.z, 0.0f, 8.0f, 20.0f);
			dsPlay_oneshot_Dolby(0x2f, 0, 0, 100, 0x78, tp->twp);
		}
		else if (var1->value.f < 4.0f)
		{
			var1->value.f += 0.1f;
		}
		break;
	case 1:
		if (local_108 > local_110)
		{
			break;
		}
		var1->mode = 2;
		break;
	case 2:
		if (var1->pos.y < -1.5f)
		{
			struct NJS_POINT3 local_104;

			local_104.x = 1.0f;
			local_104.y = 1.0f;
			local_104.z = 1.0f;
			var1->mode = 0;
			CreateBeachWatertube(&var1->pos, &local_104, 1.0f);
			orCreateRippleSource(var1->pos.x, var1->pos.z, 0.0f, 8.0f, 20.0f);
			dsPlay_oneshot_Dolby(0x2f, 0, 0, 100, 0x78, tp->twp);
		}
		break;
	case 6:
		FreeTask(tp);
		break;
	}
	var1->counter.f += 0.1f;
	if (var1->counter.f >= 30.0f)
	{
		var1->counter.f -= 30.0f;
	}
	Disp(tp);
}

// FUNCTION: SADX 0x00803a60
void ObjectBeachPathoruka(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->counter.f = 0.0f;
	var1->ang.y = 0;
	var1->timer.f = 330.0f;
	var1->ang.x = 0;
	var1->ang.z = 0;
	var1->value.f = 4.0f;
	var1->mode = 1;
	var1->smode = 4;
	FUN_004c39c0(tp);
	tp->exec = Exec;
	tp->disp = Disp;
	tp->dest = Destructor;
	SetFreeCameraMode(0);
}
