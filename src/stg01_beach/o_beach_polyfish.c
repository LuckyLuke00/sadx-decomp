#include "decls.h"
#include "../unplaced/FUN_00500c70.h"

extern "C" double atan2(double v, double u);
extern "C" double fabs(double param_1);
extern "C" int rand(void);

struct FUN_007fac30_0
{
	struct NJS_POINT3 field_0x0;
	struct NJS_POINT3 field_0xc;
	int field_0x18;
	short field_0x1c;
	short field_0x1e;
	short field_0x20;
	short field_0x22;
	short field_0x24;
	short field_0x26;
};

struct FUN_007fad60_0
{
	short field_0x0;
};

// FUNCTION: SADX 0x007faa80
static void DrawRectangle(struct NJS_POINT3 *size)
{
	float var1 = size->x * 0.1f;
	float var2 = size->y * 0.1f;
	float var3 = size->z * 0.1f;

	if (loop_count == 0)
	{
		njPushMatrix(NULL);
		FUN_0067d2d0(NULL, var1 * 2.0f, var2 * 2.0f, var3 * 2.0f);
		SetMaterial(0.03f, 0.0f, 1.0f, 0.0f);
		ds_DrawObjectClip(object_no_name_cuuube01_cuuube01, FUN_00500c70((float)(var1 * 2.0f), (float)(var2 * 2.0f), (float)(var3 * 2.0f)));
		njPopMatrix(1);
		ResetMaterial();
	}
}

// FUNCTION: SADX 0x007fab90
static long CalcCamAngY(struct NJS_POINT3 *opos, struct taskwk *twp)
{
	struct NJS_POINT3 pos;

	njPushMatrix(&_nj_unit_matrix_);
	njTranslateV(NULL, &twp->pos);
	if (twp->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)twp->ang.y);
	}
	njCalcPoint(NULL, opos, &pos);
	njPopMatrix(1);
	return -twp->ang.y - (int)(-(atan2((double)(camera_twp->pos.x - pos.x), (double)(camera_twp->pos.z - pos.z)) * 65536.0) / 6.283184);
}

// FUNCTION: SADX 0x007fac30
static void PlaceOsakana(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	int var2 = var1->counter.w[0];
	float var3 = var1->scl.x;
	struct FUN_007fac30_0 *var4 = (struct FUN_007fac30_0 *)var1->value.ptr;
	float var5 = var1->scl.y;
	float var6 = var1->scl.z;
	int var7;
	int var8;
	float *var9;

	for (var7 = 0; var7 < var2; var7++, var4++)
	{
		var9 = &var4->field_0x0.x;
		*var9++ = ((float)(rand() / 32768.0) - 0.5f) * var3 * 2.0f;
		*var9++ = ((float)(rand() / 32768.0) - 0.5f) * var5 * 2.0f;
		*var9 = ((float)(rand() / 32768.0) - 0.5f) * var6 * 2.0f;
		var9 = &var4->field_0xc.x;
		*var9++ = 0.0f;
		*var9++ = 0.0f;
		*var9 = 0.0f;
		var8 = rand() % 3 + 1;
		if (var8 == 3)
		{
			var8 = rand() % 3 + 1;
		}
		var4->field_0x24 = var8;
		var4->field_0x26 = (float)(rand() / 32768.0) * 200.0f;
		var4->field_0x20 = 0;
		var4->field_0x22 = 0;
		var4->field_0x1c = 0;
		var4->field_0x1e = 0;
	}
}

// FUNCTION: SADX 0x007fad60
static void Object_beach_osakana_Draw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct FUN_007fac30_0 *var2;
	int var3;

	if (CheckRangeOutWithR(tp, (var1->timer.f + 400.0f) * (var1->timer.f + 400.0f) + 10.0f) || loop_count > 0
		|| !dsCheckView(var1->pos.x, var1->pos.y, var1->pos.z, njScalor(&var1->scl) + 20.0f))
	{
		return;
	}
	SetObjectTexture();
	var3 = var1->counter.w[1];
	njPushMatrix(NULL);
	njTranslateV(NULL, &var1->pos);
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	var2 = (struct FUN_007fac30_0 *)var1->value.ptr;
	njPushMatrix(NULL);
	while (var3--)
	{
		struct FUN_007fad60_0 var4;
		float var5;

		var4.field_0x0 = var2->field_0x18 - var2->field_0x1c;
		if (var4.field_0x0 > 0)
		{
			var4.field_0x0 -= 0x4000;
		}
		else
		{
			var4.field_0x0 += 0x4000;
		}
		var5 = var4.field_0x0 * 0.2f;
		njTranslateV(NULL, &var2->field_0x0);
		UNKNOWN_ROTATE_Y_MACRO(NULL, var2->field_0x1c + (int)var5);
		if (var2->field_0x20 != 0)
		{
			njRotateX(NULL, (unsigned short)var2->field_0x20);
		}
		switch (var2->field_0x24 & 3)
		{
		case 1:
			ds_DrawModelClip(object_seaobj_fish00_fish00->model, 1.0f);
			break;
		case 2:
			ds_DrawModelClip(object_seaobj_fish01_fish01->model, 1.0f);
			break;
		case 3:
			ds_DrawModelClip(object_seaobj_fish02_fish02->model, 1.0f);
			break;
		}
		njPopMatrixEx();
		njPushMatrixEx();
		var2++;
	}
	njPopMatrix(2);
}

// DIFF: code: the game adds the old depth straight from memory, keeps one angle step as an addition and uses other stack slots.
// FUNCTION: SADX 0x007faf50
static void Object_beach_osakana_Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	float var2;
	float var3;
	struct FUN_007fac30_0 *var6;

	if (CheckRangeOutWithR(tp, (var1->timer.f + 400.0f) * (var1->timer.f + 400.0f) + 10.0f))
	{
		return;
	}
	if (FUN_004c39c0(tp))
	{
		njPrintC(0x120012, "cnt:");
		njPrintD(0x180012, var1->ang.z & 0xff, 4);
		njPrintC(0x120013, "Suisou Scale.x");
		njPrintC(0x120014, "Suisou Scale.y");
		njPrintC(0x120015, "Suisou Scale.z");
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		DrawRectangle(&var1->scl);
		njPopMatrix(1);
		return;
	}
	if (!dsCheckView(var1->pos.x, var1->pos.y, var1->pos.z, njScalor(&var1->scl) + 16.0f))
	{
		return;
	}
	var2 = njSqrt((camera_twp->pos.x - var1->pos.x) * (camera_twp->pos.x - var1->pos.x) + (camera_twp->pos.y - var1->pos.y) * (camera_twp->pos.y - var1->pos.y) + (camera_twp->pos.z - var1->pos.z) * (camera_twp->pos.z - var1->pos.z));
	if (var2 > var1->timer.f + 105.0f)
	{
		var3 = (var1->timer.f + 400.0f - var2) / (var1->timer.f + 400.0f - (var1->timer.f + 105.0f));
		if (var3 < 0.0f)
		{
			var3 = 0.0f;
		}
		var1->counter.w[1] = (int)(var1->counter.w[0] * var3);
	}
	else
	{
		var1->counter.w[1] = var1->counter.w[0];
	}
	Object_beach_osakana_Draw(tp);
	if (var1->counter.w[1] != 0)
	{
		int var20 = var1->counter.w[1];
		float local_14 = playertwp[0]->pos.x - var1->pos.x;
		float local_10 = playertwp[0]->pos.y - var1->pos.y;
		float local_c = playertwp[0]->pos.z - var1->pos.z;
		float local_2c = camera_twp->pos.x - var1->pos.x;
		float local_28 = camera_twp->pos.y - var1->pos.y;
		float local_24 = camera_twp->pos.z - var1->pos.z;
		float local_20 = var1->scl.x;
		float local_1c = var1->scl.y;
		float local_18 = var1->scl.z;

		var6 = (struct FUN_007fac30_0 *)var1->value.ptr;
		while (var20--)
		{
			float *var19;
			short var8 = var6->field_0x26 - 1;
			int var9 = var1->wtimer + var20;
			float var7;
			float var10;
			float var11;
			float var12;
			float var13;
			float var14;
			float var15;
			float var16;
			float var17;

			if (var8 <= 0)
			{
				var8 = 0;
			}
			var19 = &var6->field_0x0.x;
			var7 = *var19++;
			var10 = *var19++;
			var11 = *var19++;
			var12 = *var19++;
			var13 = *var19++;
			var14 = *var19;
			var7 += var12;
			var10 += var13;
			var11 += var14;
			if ((float)fabs(var7) >= local_20)
			{
				var7 -= var12;
				var12 = -var12;
			}
			if ((float)fabs(var10) >= local_1c)
			{
				var10 -= var13;
				var13 = -var13;
			}
			if ((float)fabs(var11) >= local_18)
			{
				var11 -= var14;
				var14 = -var14;
			}
			*var19-- = var14 * 0.98f;
			*var19-- = (var13 + 0.00001f) * 0.85f;
			*var19-- = var12 * 0.98f;
			*var19-- = var11;
			*var19-- = var10;
			*var19 = var7;
			if ((var6->field_0x24 & 4) != 0)
			{
				var15 = local_2c - var6->field_0x0.x;
				var16 = local_28 - var6->field_0x0.y;
				var17 = local_24 - var6->field_0x0.z;
				if (var15 * var15 + var16 * var16 + var17 * var17 < 10000.0f)
				{
					var6->field_0x24 &= ~4;
				}
				else if ((var9 & 7) != 0)
				{
					var9 >>= 3;
				}
				else
				{
					var6->field_0x26 = var8;
					var6++;
					continue;
				}
			}
			if ((var9 & 7) == 0)
			{
				float *var19 = &var6->field_0x0.x;
				float var30 = *var19++;
				float var31 = *var19++;
				float var32 = *var19++;
				float var33 = *var19++;
				float var34 = *var19++;
				float var35 = *var19;

				if (var8 == 0)
				{
					var15 = var30 - local_14;
					var16 = var31 - local_10;
					var17 = var32 - local_c;
					var2 = var15 * var15 + var16 * var16 + var17 * var17;
					if (var2 < 900.0f)
					{
						var8 = (float)(rand() / 32768.0) * 200.0f * 0.5f;
						var2 = 0.7f / njSqrt(var2);
						var33 = var2 * var15;
						var34 = var2 * var16;
						var35 = var2 * var17;
					}
					else
					{
						var2 = var33 * var33 + var34 * var34 + var35 * var35;
						if (var2 <= 0.0001f)
						{
							var8 = (float)(rand() / 32768.0) * 200.0f;
							var33 += ((float)(rand() / 32768.0) - 0.5f) * 2.0f * 0.7f;
							var34 += ((float)(rand() / 32768.0) - 0.5f) * 2.0f * 0.7f;
							var35 += ((float)(rand() / 32768.0) - 0.5f) * 2.0f * 0.7f;
						}
						else
						{
							var15 = var30 - local_2c;
							var16 = var31 - local_28;
							var17 = var32 - local_24;
							var2 = var15 * var15 + var16 * var16 + var17 * var17;
							if (var2 > 10000.0f)
							{
								var6->field_0x24 |= 4;
							}
						}
					}
					if ((float)(rand() / 32768.0) < 0.06666667f)
					{
						var33 += ((float)(rand() / 32768.0) - 0.5f) * 2.0f * 0.02f;
						var34 += ((float)(rand() / 32768.0) - 0.5f) * 0.02f;
						var35 += ((float)(rand() / 32768.0) - 0.5f) * 2.0f * 0.02f;
					}
				}
				var19 = &var6->field_0xc.x;
				*var19++ = var33;
				*var19++ = var34;
				*var19 = var35;
			}
			{
				float *var19 = &var6->field_0xc.x;
				float var36 = *var19++;
				float var37 = *var19++;
				float var38 = *var19;
				var14 = (float)fabs(var38);

				if (var14 > 0.0f && (var9 & 3) == 0)
				{
					var6->field_0x22 = -(atan2((double)var37, (double)var14) * 65536.0) / 6.283184;
					var6->field_0x1e = atan2((double)var36, (double)var38) * 65536.0 / 6.283184;
				}
			}
			var6->field_0x20 += (unsigned short)((short)(var6->field_0x22 - var6->field_0x20) * 0.12f);
			var6->field_0x1c += (unsigned short)((short)(var6->field_0x1e - var6->field_0x1c) * 0.12f);
			if ((var9 & 3) == 0)
			{
				var15 = (short)(CalcCamAngY(&var6->field_0x0, var1) - var6->field_0x18) * 0.8f;
				var6->field_0x18 += (int)var15;
			}
			var6->field_0x26 = var8;
			var6++;
		}
	}
	var1->wtimer++;
}

// FOLD: the game's link folded this copy into the one of o_mountain_breakstep.cpp (0x008310d0).
static void Object_beach_osakana_End(struct task *tp)
{
	Free(tp->twp->value.ptr);
}

// FUNCTION: SADX 0x007fb7e0
static void Object_beach_osakana_Init(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	int var2 = var1->ang.z & 0xff;
	float *var3;
	float var4;

	if (FUN_004c39c0(tp))
	{
		var2 = 1;
	}
	var3 = &var1->scl.x;
	var4 = *var3++;
	if (var4 < *var3++)
	{
		var4 = var3[-1];
	}
	if (var4 < *var3)
	{
		var4 = *var3;
	}
	var1->timer.f = var4;
	if (CheckRangeOutWithR(tp, (var4 + 400.0f) * (var4 + 400.0f) + 10.0f))
	{
		return;
	}
	tp->disp = Object_beach_osakana_Draw;
	tp->exec = Object_beach_osakana_Exec;
	tp->dest = Object_beach_osakana_End;
	var1->counter.w[0] = var2;
	var1->counter.w[1] = 0;
	var1->value.ptr = MAlloc(var2 * sizeof(struct FUN_007fac30_0));
	PlaceOsakana(tp);
	var1->wtimer = 0;
}

// FUNCTION: SADX 0x007fb8b0
void Object_beach_osakana(struct task *tp)
{
	Object_beach_osakana_Init(tp);
}
