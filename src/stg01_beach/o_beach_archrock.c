#include "decls.h"
extern "C" int rand(void);

static void PieceDisp(struct task *tp);

// GLOBAL: SADX 0x03a0c2e8
static struct obj *objs_b[8];

// GLOBAL: SADX 0x03a0c340
static struct obj **objs_list[3];

// GLOBAL: SADX 0x03a0c34c
static struct CCL_INFO object_c_info[1];

// FUNCTION: SADX 0x007f9480
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		if (FUN_004c39c0(tp))
		{
			njPushMatrix(NULL);
			FUN_0067d830(NULL, 0.0f, 0.0f, 73.0f);
			ds_DrawObjectClip(objs_list[0][0], 1.0f);
			njPopMatrix(1);
			njPushMatrix(NULL);
			FUN_0067d830(NULL, 0.0f, 0.0f, -57.0f);
			ds_DrawObjectClip(objs_list[2][0], 1.0f);
			njPopMatrix(1);
		}
		FUN_0067d830(NULL, 0.0f, 110.0f, 0.0f);
		ds_DrawObjectClip(objs_list[1][0], 1.0f);
		njPopMatrix(1);
	}
}

// FOLD: the game's link folded this copy into the one of o_beach_pier.c (0x007fd710).
static void PieceDisp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetObjectTexture();
	njPushMatrix(NULL);
	njTranslateV(NULL, &var1->pos);
	if (var1->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)var1->ang.x);
	}
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	___dsDrawModel(((struct obj *)var1->timer.ptr)->model);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x007f95b0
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
	switch (var1->mode)
	{
	case 0:
		var4 += var7;
		var5 += var8;
		var6 += var9;
		var7 *= 0.995f;
		var8 -= 0.1f;
		var9 *= 0.995f;
		var1->ang.x += 500;
		var1->ang.z += 800;
		if (var5 < -1.5f)
		{
			var1->mode = 2;
		}
		break;
	case 2:
		var4 += var7;
		var5 -= 0.1f;
		var6 += var9;
		var7 *= 0.97f;
		var9 *= 0.97f;
		break;
	}
	*var2++ = var4;
	*var2++ = var5;
	*var2 = var6;
	*var3++ = var7;
	*var3++ = var8;
	*var3 = var9;
	PieceDisp(tp);
}

// FUNCTION: SADX 0x007f96e0
static void PieceInit(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->wtimer = 0;
	var1->mode = 0;
	tp->exec = PieceExec;
	tp->disp = PieceDisp;
	tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
}

// FUNCTION: SADX 0x007f9710
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOutWithR(tp, 1000000.0f))
	{
		return;
	}
	switch (var1->mode)
	{
	case 0:
		{
			struct task *var2;

			for (var2 = tp->ctp; var2; var2 = var2->next)
			{
				if (var2->twp->mode)
				{
					var1->wtimer = 0;
					var1->mode = 1;
				}
			}
		}
		Disp(tp);
		break;
	case 1:
		if (++var1->wtimer > 8)
		{
			float local_14;
			float local_10;
			float local_c;
			long var4;
			int var7;

			local_14 = var1->pos.x;
			var4 = var1->ang.y;
			local_10 = var1->pos.y;
			local_c = var1->pos.z;
			for (var7 = 1; var7 < 8; var7++)
			{
				struct taskwk *var5 = CreateChildTask(2, PieceInit, tp)->twp;
				struct obj *var6 = objs_b[var7];

				var5->timer.ptr = var6;
				var5->ang.x = 0;
				var5->ang.y = var4;
				var5->ang.z = 0;
				var5->pos.x = var6->pos[0] + local_14;
				var5->pos.y = var6->pos[1] + local_10 + 110.0f;
				var5->pos.z = var6->pos[2] + local_c;
				var5->scl.x = ((float)(rand() / 32768.0) - 0.5) * 3.4f;
				var5->scl.y = (float)(rand() / 32768.0) * 3.0;
				var5->scl.z = ((float)(rand() / 32768.0) - 0.5) * 3.4f;
			}
			var1->mode = 3;
			tp->disp = NULL;
		}
		Disp(tp);
		break;
	}
	if (FUN_004c39c0(tp) == 0)
	{
		EntryColliList(var1);
	}
	LoopTaskC(tp);
}

// FUNCTION: SADX 0x007f98c0
void ObjectBeachArchrock(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->counter.f = 0.0f;
	var1->mode = 0;
	if (FUN_004c39c0(tp) == 0)
	{
		float var2;
		float local_10;
		float local_c;
		float var3;
		float var4;
		struct taskwk *var5;

		CCL_Init(tp, object_c_info, 1, 4);
		SET_COLLI_RANGE(var1->cwp, 150.0f);
		var2 = var1->pos.x;
		local_10 = var1->pos.y;
		local_c = var1->pos.z;
		var3 = njSin(var1->ang.y);
		var4 = njCos(var1->ang.y);
		var5 = CreateChildTask(3, ObjectBeachBigrockC, tp)->twp;
		var5->scl.y = 0.0f;
		var5->pos.x = var3 * 73.0f + var2;
		var5->pos.y = local_10;
		var5->pos.z = var4 * 73.0f + local_c;
		var5 = CreateChildTask(3, ObjectBeachBigrockC, tp)->twp;
		var5->scl.y = 1.0f;
		var5->pos.x = var2 - var3 * 57.0f;
		var5->pos.y = local_10;
		var5->pos.z = local_c - var4 * 57.0f;
	}
	tp->exec = Exec;
	tp->disp = Disp;
	tp->dest = ExplosionRockDestructor;
}
