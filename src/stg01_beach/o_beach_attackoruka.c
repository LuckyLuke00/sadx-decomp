#include "decls.h"
extern "C" int rand(void);

// GLOBAL: SADX 0x03a0cd78
static struct CCL_INFO object_c_info[2];

// FUNCTION: SADX 0x00802c30
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetObjectTexture();
	njPushMatrix(NULL);
	FUN_0067d830(NULL, var1->pos.x, var1->value.f + var1->pos.y, var1->pos.z);
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	if (var1->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)var1->ang.z);
	}
	if (var1->mode == 2)
	{
		___dsDrawShapeMotion(object_seaobj_oruka_oruka, motion_seaobj_oruka_swim, shape_seaobj_oruka_swim, var1->counter.f);
	}
	else
	{
		___dsDrawShapeMotion(object_seaobj_oruka_oruka, motion_seaobj_oruka_attack, shape_seaobj_oruka_attack, var1->counter.f);
	}
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00802ce0
static void Destructor(struct task *tp)
{
	orFreeAttackOruka(tp);
	VibShot(0, 0);
}

// DIFF: code: the game adds the timer behind the value that it loads first, and keeps the camera position in another stack slot.
// FUNCTION: SADX 0x00802d00
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;
	float var4;
	float var5;
	float var6;
	float var7;
	float var8;
	float var9;
	float var16;
	float var17;
	float var18;
	float var20;
	float var21;
	float var22;
	float var23;
	float var24;
	float var25;
	float var26;
	long var36;
	int var10;
	int var11;
	int var12;

	{
		float *var13 = &camera_twp->pos.x;
		float *var14 = &var1->pos.x;
		float var27 = *var13++;
		float var28;
		float var29;

		var28 = var27 - *var14++;
		var29 = *var13++ - *var14++;
		var27 = *var13 - *var14;
		var4 = var27 * var27 + var29 * var29 + var28 * var28;
	}
	if (var4 > 1000000.0f)
	{
		FreeTask(tp);
		return;
	}
	switch (var1->mode)
	{
	case 1:
		var1->value.f += var2->spd.y;
		if (var1->value.f >= 0.0f)
		{
			var1->cwp->info[1].attr &= ~0x10;
			var1->value.f = 0.0f;
			var1->mode = 4;
		}
		break;
	case 3:
		var6 = var2->height;
		var1->counter.f += var1->timer.f;
		var1->ang.y += var2->ang_spd.y;
		var6 += var1->timer.f;
		var1->value.f = var6 * var6 * var2->weight + var2->rad;
		if (var1->counter.f >= 8.0f)
		{
			struct NJS_POINT3 local_20;
			struct NJS_POINT3 local_14;

			var1->mode = 4;
			var6 = -10.0f;
			var2->weight = -1.0f;
			var2->rad = var1->value.f + 100.0f;
			local_14.x = 1.0f;
			local_14.y = 1.0f;
			local_14.z = 1.0f;
			local_20.x = attackoruka_head_pos.x + 0.0f;
			local_20.y = -1.5f;
			local_20.z = attackoruka_head_pos.z + 40.0f;
			CreateBeachWatertube(&local_20, &local_14, 1.0f);
			VibConvergence(0, 7, 0x3b, 6);
		}
		var2->height = var6;
		break;
	case 4:
		var6 = var2->height;
		var1->counter.f += var1->timer.f;
		var1->ang.z += var2->ang_spd.z;
		var6 += var1->timer.f;
		var1->value.f = var6 * var6 * var2->weight + var2->rad;
		if (var1->counter.f >= 18.0f)
		{
			var1->mode = 5;
			var1->timer.f = 0.3f;
			var6 = 0.0f;
			var2->weight = -var1->value.f / 144.0f;
			var2->rad = var1->value.f;
			var1->wtimer = 0;
		}
		var2->height = var6;
		break;
	case 5:
		var6 = var2->height;
		var1->counter.f += var1->timer.f;
		var1->ang.y -= var2->ang_spd.y;
		var1->ang.z += var2->ang_spd.z;
		var6 += var1->timer.f;
		var1->value.f = var6 * var6 * var2->weight + var2->rad;
		if (var1->counter.f >= 30.0f)
		{
			struct NJS_POINT3 local_14;
			struct NJS_POINT3 local_20;

			var1->counter.f -= 30.0f;
			var1->mode = 3;
			var1->timer.f = 0.2f;
			var1->value.f = 0.0f;
			var6 = -8.0f;
			var2->ang_spd.y = -var2->ang_spd.y;
			var2->weight = 0.625f;
			var2->ang_spd.z = -var2->ang_spd.z;
			var2->rad = -40.0f;
			var1->smode++;
			var1->wtimer = 0;
			local_20.x = 1.0f;
			local_20.y = 1.0f;
			local_20.z = 1.0f;
			local_14.x = attackoruka_head_pos.x + 0.0f;
			local_14.y = -1.5f;
			local_14.z = attackoruka_head_pos.z + 0.0f;
			CreateBeachWatertube(&local_14, &local_20, 1.0f);
			dsPlay_oneshot_Dolby(0x2f, 0, 0, 100, 0x78, tp->twp);
			if (OrukaFlag == 1)
			{
				var1->mode = 2;
				var12 = var1->ang.y;
				var25 = njSin(var12);
				var26 = njCos(var12);
				var2->spd.x = var25 * 3.0f;
				var2->spd.z = var26 * 3.0f;
				var2->spd.y = -2.5f;
			}
		}
		var2->height = var6;
		break;
	case 2:
		var1->pos.x += var2->spd.x;
		var1->pos.z += var2->spd.z;
		var1->value.f += var2->spd.y;
		var1->counter.f += 0.4f;
		if (var1->counter.f > 30.0f)
		{
			var1->counter.f -= 30.0f;
		}
		if (var1->value.f <= -350.0f)
		{
			FreeTask(tp);
		}
		SetFreeCameraMode(1);
		break;
	}
	var7 = var1->counter.f;
	var8 = njRoundOff(var7);
	var9 = var7 - var8;
	var10 = var8;
	if (var10 == 29)
	{
		var11 = 0;
	}
	else
	{
		var11 = var10 + 1;
	}
	var12 = rot_seaobj_oruka_attack_oruka_attack[var10].key[0] * (1.0f - var9) + rot_seaobj_oruka_attack_oruka_attack[var11].key[0] * var9;
	njPushMatrix(NULL);
	{
		struct NJS_POINT3 var37;

		var37.x = 0.0f;
		var37.y = -5.0f;
		var37.z = 120.0f;
		njUnitMatrix(NULL);
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		if (var12 != 0)
		{
			njRotateX(NULL, (unsigned short)var12);
		}
		njCalcVector(NULL, &var37, &attackoruka_head_pos);
	}
	{
		float *var32 = &var1->pos.x;

		attackoruka_head_pos.x += *var32++;
		attackoruka_head_pos.y += *var32++ + var1->value.f;
		attackoruka_head_pos.z += *var32;
	}
	njPopMatrix(1);
	if (var1->mode == 1)
	{
		attackoruka_head_pos.x = 0.0f;
		attackoruka_head_pos.y = -100000.0f;
		attackoruka_head_pos.z = 0.0f;
	}
	if (OrukaFlag == 1)
	{
		var2->work.f = 2.0f;
	}
	else
	{
		struct NJS_POINT3 local_20;

		GetPlayerPosition(0, 0, &local_20, NULL);
		var16 = local_20.x - var1->pos.x;
		var17 = var16 * var16;
		var16 = local_20.z - var1->pos.z;
		var5 = var16 * var16 + var17;
		var5 = njSqrt(var5);
		if (var5 > 400.0f)
		{
			if (var2->work.f < 12.0f)
			{
				var2->work.f += 0.1f;
			}
		}
		else if (var5 > 200.0f)
		{
			if (var2->work.f < 6.0f)
			{
				var2->work.f += 0.1f;
			}
			else
			{
				var2->work.f -= 0.1f;
			}
		}
		else if (var2->work.f > 1.0f)
		{
			var2->work.f -= 0.1f;
		}
		else
		{
			var2->work.f = 1.0f;
		}
	}
	if (var2->work.f != 0.0f)
	{
		var18 = var2->acc.x * var2->work.f;
		var5 = var2->work.f * var2->acc.z;
		var36 = var1->ang.y - var2->ang_aim.y;
		var20 = njSin(var36) * (1.8f / var2->work.f);
		var21 = var20 * var5;
		var22 = var20 * -var18;
	}
	else
	{
		var18 = 0.0f;
		var5 = 0.0f;
		var36 = var1->ang.y - var2->ang_aim.y;
		var20 = njSin(var36) * 1.8f;
		var21 = var2->acc.z * var20;
		var22 = var20 * -var2->acc.x;
	}
	var18 += var21;
	var5 += var22;
	attackoruka_vector.x = var18;
	attackoruka_vector.y = 0.0f;
	attackoruka_vector.z = var5;
	{
		float *var33 = &var1->pos.x;

		*var33 += var18;
		var33 += 2;
		*var33 += var5;
	}
	if (var1->flag & 8)
	{
		if (FUN_004f1c80(var1->cwp->hit_cwp->mytask) == 0)
		{
			SetVelocityP(0, var2->acc.x * 8.0f, 2.0f, var2->acc.z * 8.0f);
		}
	}
	{
		struct CCL_INFO *var15 = var1->cwp->info;

		var15->center.x = attackoruka_head_pos.x;
		var15->center.y = attackoruka_head_pos.y;
		var15->center.z = attackoruka_head_pos.z;
	}
	EntryColliList(var1);
	var1->wtimer++;
	if (var1->wtimer > 18 && var1->mode != 2)
	{
		var23 = ((float)(rand() / 32768.0) - 0.5f) * 250.0f;
		var24 = ((float)(rand() / 32768.0) - 0.5f) * 250.0f;
		orCreateRippleSource(var23 + attackoruka_head_pos.x, var24 + attackoruka_head_pos.z, 0.0f, 1.0f, 13.0f);
		var1->wtimer = 0;
	}
	Disp(tp);
}

// FUNCTION: SADX 0x00803550
void ObjectBeachAttackoruka(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;
	float var3;
	float var4;
	float var5;
	long var6;

	var1->value.f = 0.0f;
	var1->mode = 1;
	var1->counter.f = 8.0f;
	var1->timer.f = 0.3f;
	var2->height = -10.0f;
	var2->weight = -1.0f;
	var2->rad = 100.0f;
	var2->acc.x = njSin(var1->ang.y);
	var2->acc.y = 0.0f;
	var2->acc.z = njCos(var1->ang.y);
	var2->ang_aim.y = var1->ang.y;
	var2->ang_spd.z = 0x48;
	var2->ang_spd.y = 0x50;
	var1->ang.y += 0xc80;
	var3 = var2->ang_spd.z * 10.0f / 0.3f;
	var1->ang.z = -var3;
	var2->spd.x = 0.0f;
	var2->spd.z = 0.0f;
	var2->spd.y = 10.0f;
	var1->value.f = -100.0f;
	var2->work.f = 0.0f;
	var6 = var1->ang.y - var2->ang_aim.y;
	var5 = njSin(var6) * 1.8f;
	var3 = var2->acc.z * var5;
	var4 = var5 * -var2->acc.x;
	var1->pos.x -= var3 * 10.0f;
	var1->wtimer = 18;
	var1->pos.z -= var4 * 10.0f;
	CCL_Init(tp, object_c_info, 2, 2);
	SET_COLLI_RANGE(var1->cwp, 150.0f);
	var1->cwp->info[1].attr |= 0x10;
	tp->exec = Exec;
	tp->disp = Disp;
	tp->dest = Destructor;
	SetFreeCameraMode(0);
}
