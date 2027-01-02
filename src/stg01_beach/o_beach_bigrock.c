#include "decls.h"
#include "../___now/___draw.h"
extern "C" double atan2(double v, double u);

// GLOBAL: SADX 0x03a0c43c
static long piece_num[2];

// GLOBAL: SADX 0x03a0c444
static struct obj **objs_list[2];

// GLOBAL: SADX 0x03a0c450
static struct CCL_INFO object_c_info[2];

// FUNCTION: SADX 0x007fa190
static void Disp(struct task *tp)
{
	struct motionwk *var2 = tp->mwp;
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		if (var2->ang_aim.y != 0)
		{
			njRotateY(NULL, (unsigned short)var2->ang_aim.y);
		}
		if (var2->ang_aim.x != 0)
		{
			njRotateX(NULL, (unsigned short)var2->ang_aim.x);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		ds_DrawObjectClip(objs_list[var1->smode][0], 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x007fa230
static void PieceDisp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		if (var1->ang.z != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.z);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		ds_DrawModelClip(((struct obj *)var1->timer.ptr)->model, 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x007fa2c0
static void PieceExec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	float *var2;
	float *var3;
	float var4;
	float var5;
	float var6;
	float var7;
	float var8;
	float var9;

	var2 = &var1->pos.x;
	var3 = &var1->scl.x;
	var4 = *var2++;
	var5 = *var2++;
	var6 = *var2;
	var7 = *var3++;
	var8 = *var3++;
	var9 = *var3;
	var2 -= 2;
	var3 -= 2;
	if (var1->mode != 0)
	{
		if (var1->mode == 3)
		{
			var4 += var7;
			var5 -= 0.1f;
			var6 += var9;
			var7 *= 0.97f;
			var9 *= 0.97f;
		}
	}
	else
	{
		var4 += var7;
		var5 += var8;
		var6 += var9;
		var1->ang.x += 500;
		var7 *= 0.995f;
		var8 -= 0.1f;
		var9 *= 0.995f;
		if (var5 < -1.5f)
		{
			var1->mode = 3;
		}
	}
	*var2++ = var4;
	*var2++ = var5;
	*var2 = var6;
	*var3++ = var7;
	*var3++ = var8;
	*var3 = var9;
	PieceDisp(tp);
}

// FUNCTION: SADX 0x007fa3f0
static void PieceInit(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->wtimer = 0;
	var1->mode = 0;
	tp->exec = PieceExec;
	tp->disp = PieceDisp;
	tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
}

// FUNCTION: SADX 0x007fa420
static void ExecChild(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;

	switch (var1->mode)
	{
	case 0:
		{
			struct NJS_POINT3 local_14;
			struct NJS_POINT3 local_20;
			float var3;
			float var4;
			float var5;
			float var6;
			float var7;
			float var8;
			float var16;

			var3 = attackoruka_head_pos.x;
			var4 = attackoruka_head_pos.z;
			var5 = var1->pos.x;
			var6 = var1->pos.z;
			var7 = var3 - var5;
			var8 = var4 - var6;
			var16 = var7 * var7 + var8 * var8;
			if (var16 < 4900.0f)
			{
				float var17;
				float var18;
				float var11;
				long var12;
				float var9;
				float var10;

				local_20.x = attackoruka_vector.x;
				local_20.z = attackoruka_vector.z;
				var17 = var5 - var3;
				var18 = var6 - var4;
				var11 = var17 * local_20.z - var18 * local_20.x;
				if (var11 < 0.0f)
				{
					local_14.x = -local_20.z;
					local_14.z = local_20.x;
				}
				else
				{
					local_14.x = local_20.z;
					local_14.z = -local_20.x;
				}
				local_14.y = 0.0f;
				local_20.x = var17;
				local_20.y = 0.0f;
				local_20.z = var18;
				___njUnitVector(&local_14);
				___njUnitVector(&local_20);
				var9 = local_20.x * 2.0 + local_14.x * 5.0;
				var10 = local_20.z * 2.0 + local_14.z * 5.0;
				var2->spd.x = var9 * 0.01f;
				var2->spd.z = var10 * 0.01f;
				var12 = (long)(atan2((double)var9, (double)var10) * 65536.0 / 6.283184);
				var2->ang_aim.y = var12;
				var1->ang.y -= var12;
				var2->ang_aim.x = 0;
				var1->counter.f = 70.0f;
				var1->mode = 1;
				dsPlay_oneshot(0x2b, 0, 0, 0);
			}
		}
		EntryColliList(var1);
		Disp(tp);
		break;
	case 1:
		{
			float var3;
			long var21;

			var21 = var2->ang_aim.x + (long)var1->counter.f;
			var2->ang_aim.x = var21;
			var1->counter.f += njSin(var21) * 30.0;
			var3 = njCos(var21);
			var1->pos.x += var2->spd.x;
			var1->pos.z += var2->spd.z;
			if (var3 * 80.0 < 15.0 - var1->pos.y)
			{
				float var5 = var1->pos.x;
				float var6 = var1->pos.y;
				float var7 = var1->pos.z;
				struct obj **var10 = objs_list[var1->smode];
				long var9 = var1->ang.y;
				long var22 = var2->ang_aim.x;
				long var23 = var2->ang_aim.y;
				long var24 = piece_num[var1->smode];
				int var19;

				njPushMatrix(NULL);
				njUnitMatrix(NULL);
				if (var23 != 0)
				{
					njRotateY(NULL, (unsigned short)var23);
				}
				if (var22 != 0)
				{
					njRotateX(NULL, (unsigned short)var22);
				}
				if (var9 != 0)
				{
					njRotateY(NULL, (unsigned short)var9);
				}
				for (var19 = 1; var19 < var24; var19++)
				{
					struct NJS_POINT3 local_14;
					struct NJS_POINT3 local_20;
					struct task *var20 = CreateChildTask(2, PieceInit, tp);
					struct taskwk *var12 = var20->twp;
					struct obj *var13 = var10[var19];
					float var14;
					float var15;

					var12->timer.ptr = var13;
					var12->ang.x = var22;
					var12->ang.y = var9;
					var12->ang.z = var23;
					local_14.x = var13->pos[0];
					local_14.y = var13->pos[1];
					local_14.z = var13->pos[2];
					njCalcVector(NULL, &local_14, &local_20);
					var14 = local_20.x + var5;
					var15 = local_20.z + var7;
					var12->pos.x = var14;
					var12->pos.y = local_20.y + var6;
					var12->pos.z = var15;
					var12->scl.x = (var14 - var5) * 0.01f;
					var12->scl.y = -0.5f;
					var12->scl.z = (var15 - var7) * 0.01f;
				}
				njPopMatrix(1);
				LoopTaskC(tp);
				var1->mode = 2;
				var1->wtimer = 0;
				tp->disp = NULL;
			}
		}
		Disp(tp);
		break;
	case 2:
		if (++var1->wtimer > 400)
		{
			var1->mode = 4;
			FreeTaskC(tp);
		}
		else
		{
			LoopTaskC(tp);
		}
		break;
	}
}

// FUNCTION: SADX 0x007fa890
void ObjectBeachBigrockC(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;

	var1->mode = 0;
	var1->smode = (unsigned char)var1->scl.y % 2;
	var1->counter.f = 0.0f;
	var2->ang_aim.x = 0;
	var2->ang_aim.y = 0;
	CCL_Init(tp, &object_c_info[var1->smode], 1, 4);
	SET_COLLI_RANGE(var1->cwp, 150.0f);
	tp->exec = ExecChild;
	tp->disp = Disp;
	tp->dest = ExplosionRockDestructor;
}

// FUNCTION: SADX 0x007fa930
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOutWithR(tp, 1000000.0f))
	{
		return;
	}
	if (FUN_004c39c0(tp))
	{
		var1->smode = (unsigned char)var1->scl.y % 2;
		njPrintC(0x110014, "-> KIND OF ROCK");
		Disp(tp);
	}
	else
	{
		ExecChild(tp);
	}
}

// FUNCTION: SADX 0x007fa9c0
void ObjectBeachBigrock(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;

	var1->mode = 0;
	var1->smode = (unsigned char)var1->scl.y % 2;
	var1->counter.f = 0.0f;
	var1->ang.x = 0;
	var1->ang.z = 0;
	var2->ang_aim.x = 0;
	var2->ang_aim.y = 0;
	if (FUN_004c39c0(tp) == 0)
	{
		CCL_Init(tp, &object_c_info[var1->smode], 1, 4);
		SET_COLLI_RANGE(var1->cwp, 150.0f);
	}
	tp->exec = Exec;
	tp->disp = Disp;
	tp->dest = ExplosionRockDestructor;
}
