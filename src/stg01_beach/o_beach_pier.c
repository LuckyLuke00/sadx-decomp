#include "decls.h"
#include "../___now/___draw.h"
extern "C" int rand(void);

// GLOBAL: SADX 0x03a0c60c
static long piece_num[2];

// GLOBAL: SADX 0x03a0c614
static struct obj **objs_list[2];

// GLOBAL: SADX 0x03a0c6e0
static struct CCL_INFO *c_infos[2];

// FUNCTION: SADX 0x007fd630
static void Disp(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetObjectTexture();
	if (loop_count == 0)
	{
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
		ds_DrawObjectClip(objs_list[var1->smode][0], 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x007fd6d0
static void Destructor(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	FreeTaskC(tp);
	if (var1->counter.ptr)
	{
		WithdrawCollisionEntry(tp, (struct obj *)var1->counter.ptr);
		ReleaseMobileLandObject((struct obj *)var1->counter.ptr);
	}
}

// FUNCTION: SADX 0x007fd710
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

// FUNCTION: SADX 0x007fd780
static void PieceExec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;
	float *var3;
	float *var4;
	float var5;
	float var6;
	float var7;
	float var8;
	float var9;
	float var10;

	var3 = &var1->pos.x;
	var4 = &var2->spd.x;
	var5 = *var3++;
	var6 = *var3++;
	var7 = *var3;
	var8 = *var4++;
	var9 = *var4++;
	var10 = *var4;
	var3 -= 2;
	var4 -= 2;
	switch (var1->mode)
	{
	case 2:
		if (--var1->wtimer == 0)
		{
			var1->wtimer = 0;
			var1->mode = 3;
		}
		PieceDisp(tp);
		break;
	case 3:
		var5 += var8;
		var6 += var9;
		var7 += var10;
		var9 -= 0.1f;
		var1->ang.y += var2->ang_spd.y;
		var1->ang.x += var2->ang_spd.x;
		if (var9 < 0.0f)
		{
			var1->mode = 4;
		}
		PieceDisp(tp);
		break;
	case 4:
		var5 += var8;
		var6 += var9;
		var7 += var10;
		var9 -= 0.1f;
		var1->ang.y += var2->ang_spd.y;
		var1->ang.x += var2->ang_spd.x;
		if (var6 <= -1.5f)
		{
			var9 = -0.7f;
			var1->mode = 5;
			var1->wtimer = 0;
		}
		PieceDisp(tp);
		break;
	case 5:
		if (++var1->wtimer > 120)
		{
			var1->mode = 6;
		}
		var5 += var8;
		var6 += var9;
		var7 += var10;
		var8 *= 0.93f;
		var10 *= 0.93f;
		PieceDisp(tp);
		break;
	case 6:
		tp->disp = NULL;
		break;
	}
	*var3++ = var5;
	*var3++ = var6;
	*var3 = var7;
	*var4++ = var8;
	*var4++ = var9;
	*var4 = var10;
}

// FUNCTION: SADX 0x007fd960
static void PieceInit(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct motionwk *var2 = tp->mwp;
	float var3;
	float var4;
	float var5;

	var1->value.f = 0.0f;
	var1->wtimer = 0;
	var3 = (float)((float)(rand() / 32768.0));
	var1->mode = 2;
	if (var3 > 0.6f)
	{
		var1->wtimer = 0;
		var1->mode = 3;
	}
	else if (var3 > 0.75f)
	{
		var1->wtimer = 2;
	}
	else if (var3 > 0.95f)
	{
		var1->wtimer = 3;
	}
	else
	{
		var1->wtimer = 5;
	}
	var4 = tp->ptp->twp->scl.x;
	var5 = tp->ptp->twp->scl.z;
	var2->spd.x = (float)(rand() / 32768.0) * var4 * 1.8f;
	var2->spd.y = (float)(rand() / 32768.0) * 1.5 + 2.5;
	var2->spd.z = (float)(rand() / 32768.0) * var5 * 1.8f;
	var2->ang_spd.y = (long)(((float)(rand() / 32768.0) - 0.5) * 1800.0);
	var2->ang_spd.x = (long)(((float)(rand() / 32768.0) - 0.5) * 3000.0);
	tp->exec = PieceExec;
	tp->disp = PieceDisp;
	tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
	PieceDisp(tp);
}

// FUNCTION: SADX 0x007fdb10
static void Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOutWithR(tp, 250000.0f))
	{
		return;
	}
	if (FUN_004c39c0(tp))
	{
		var1->smode = (unsigned char)var1->scl.y % 2;
		njPrintC(0x110014, "-> KIND OF PIER");
		Disp(tp);
		return;
	}
	switch (var1->mode)
	{
	case 0:
		{
			struct NJS_POINT3 *var2 = &var1->pos;
			float var3;
			float var4;
			float var5;
			float var6;
			float var7;
			float var8;
			float var9;
			float *var20;
			float var21;
			float var22;
			float var23;

			if (CheckCollisionP(var2, 50.0f))
			{
				var1->flag |= 0x100;
			}
			else
			{
				var1->flag &= ~0x100;
			}
			var3 = attackoruka_head_pos.x;
			var21 = attackoruka_head_pos.y;
			var4 = attackoruka_head_pos.z;
			var20 = &var1->pos.x;
			var5 = *var20++;
			var22 = *var20++;
			var6 = *var20;
			var7 = var3 - var5;
			var8 = var21 - var22;
			var9 = var4 - var6;
			var23 = var7 * var7 + var8 * var8 + var9 * var9;
			if (var23 < 5625.0f)
			{
				struct NJS_POINT3 local_10;
				struct NJS_POINT3 local_1c;
				long var11 = piece_num[var1->smode];
				struct obj **var10 = objs_list[var1->smode];
				float var25;
				float var26;
				float var14;
				long var15;
				float local_24;
				float local_28;
				float local_2c;
				int var28;

				local_1c.x = attackoruka_vector.x;
				local_1c.z = attackoruka_vector.z;
				var25 = var5 - var3;
				var26 = var6 - var4;
				var14 = var25 * local_1c.z - var26 * local_1c.x;
				if (var14 < 0.0f)
				{
					local_10.x = -local_1c.z;
					local_10.z = local_1c.x;
				}
				else
				{
					local_10.x = local_1c.z;
					local_10.z = -local_1c.x;
				}
				local_1c.x = var25;
				local_1c.y = 0.0f;
				local_10.y = 0.0f;
				local_1c.z = var26;
				___njUnitVector(&local_10);
				___njUnitVector(&local_1c);
				var1->mode = 1;
				var1->wtimer = 0;
				var1->flag &= ~0x100;
				var1->scl.x = local_1c.x * 1.2f + local_10.x * 2.9f;
				var1->scl.z = local_1c.z * 1.2f + local_10.z * 2.9f;
				tp->disp = NULL;
				if (CheckPlayerRideOnMobileLandObjectP(0, tp))
				{
					float var16 = njCos(var1->ang.y);
					float var17 = njSin(var1->ang.y);

					var23 = var17 * attackoruka_vector.x + var16 * attackoruka_vector.z;
					if (var23 < 0.0f)
					{
						var16 *= -1.0;
						var17 *= -1.0;
					}
					SetVelocityP(0, var17 * 8.0, 2.0f, var16 * 8.0);
				}
				local_24 = var1->pos.x;
				local_28 = var1->pos.y;
				local_2c = var1->pos.z;
				var15 = var1->ang.y;
				for (var28 = 1; var28 < var11; var28++)
				{
					struct task *var27 = CreateChildTask(3, PieceInit, tp);
					struct taskwk *var18 = var27->twp;
					struct obj *var19 = var10[var28];

					var18->timer.ptr = var19;
					var18->ang.y = var15;
					var18->pos.x = var19->pos[0] + local_24;
					var18->pos.y = var19->pos[1] + local_28;
					var18->pos.z = var19->pos[2] + local_2c;
				}
				if (pier_se_flag == 0)
				{
					dsPlay_oneshot(0x2a, 0, 0, 0);
					pier_se_flag = 2;
				}
				else
				{
					pier_se_flag--;
				}
			}
			EntryColliList(var1);
			Disp(tp);
		}
		break;
	case 1:
		if (++var1->wtimer > 300)
		{
			var1->mode = 6;
			FreeTaskC(tp);
		}
		else
		{
			LoopTaskC(tp);
		}
		break;
	}
}

// FUNCTION: SADX 0x007fdf00
void ObjectBeachPier(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct forcewk *var2 = tp->fwp;

	var1->smode = (unsigned char)var1->scl.y % 2;
	var1->mode = 0;
	var1->wtimer = 0;
	var2->pos_spd.x = 0.0f;
	var2->pos_spd.y = 0.0f;
	var2->pos_spd.z = 0.0f;
	var2->ang_spd.x = 0;
	var2->ang_spd.y = 0;
	var2->ang_spd.z = 0;
	if (FUN_004c39c0(tp) == 0)
	{
		struct obj *var3 = GetMobileLandObject();

		var1->counter.ptr = var3;
		var3->scl[0] = 1.0f;
		var3->scl[1] = 1.0f;
		var3->scl[2] = 1.0f;
		var3->evalflags = 0x10;
		var3->ang[0] = 0;
		var3->ang[1] = var1->ang.y;
		var3->ang[2] = 0;
		var3->pos[0] = var1->pos.x;
		var3->pos[1] = var1->pos.y;
		var3->pos[2] = var1->pos.z;
		var3->model = object_col_pier_pier[0].model;
		var3->child = 0;
		var3->sibling = 0;
		RegisterCollisionEntry(0x68000001, tp, var3);
		var1->flag |= 0x100;
		CCL_Init(tp, c_infos[var1->smode], 2, 4);
	}
	tp->exec = Exec;
	tp->disp = Disp;
	tp->dest = Destructor;
}
