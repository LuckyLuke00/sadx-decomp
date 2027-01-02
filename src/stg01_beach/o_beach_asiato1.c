#include "decls.h"
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
extern "C" int rand(void);

struct FUN_007f6770_0
{
	struct NJS_POINT3 field_0x0;
	struct Angle3 field_0xc;
	struct NJS_MODEL *field_0x18;
};

struct FUN_007f6770_1
{
	struct FUN_007f6770_0 field_0x0[100];
	int field_0xaf0;
	int field_0xaf4;
	struct NJS_POINT3 field_0xaf8;
	struct NJS_POINT3 field_0xb04;
	struct NJS_POINT3 field_0xb10;
};

// GLOBAL: SADX 0x03a0bdd8
static struct ASIEXECINFO asiexecinfo[3];

// FUNCTION: SADX 0x007f6770
static void DrawAsiato(struct task *tp)
{
	struct FUN_007f6770_1 *var1 = (struct FUN_007f6770_1 *)tp->twp->value.ptr;
	int var2;
	int var3;
	float var4;
	struct FUN_007f6770_0 *var5;
	int var6;

	SetObjectTexture();
	var2 = var1->field_0xaf4;
	if (var2 != 0)
	{
		var3 = var1->field_0xaf0 + var2 - 1;
		if (var3 >= 100)
		{
			var3 -= 100;
		}
		var4 = 0.95f - 1.0f;
		var5 = &var1->field_0x0[var3];
		njPushMatrix(NULL);
		for (var6 = 0; var6 < var2; var6++)
		{
			njPopMatrixEx();
			njPushMatrixEx();
			SetMaterial(var4, 0.0f, 0.0f, 0.0f);
			njTranslateV(NULL, &var5->field_0x0);
			if (var5->field_0xc.z != 0)
			{
				njRotateZ(NULL, (unsigned short)var5->field_0xc.z);
			}
			if (var5->field_0xc.x != 0)
			{
				njRotateX(NULL, (unsigned short)var5->field_0xc.x);
			}
			UNKNOWN_ROTATE_Y_MACRO(NULL, var5->field_0xc.y + 0x8000);
			var4 -= 0.0095f;
			late_z_ofs___ = -37952.0f;
			late_DrawModel(var5->field_0x18, 4);
			late_z_ofs___ = 0.0f;
			var5--;
			var3--;
			if (var3 < 0)
			{
				var3 = 99;
				var5 = &var1->field_0x0[99];
			}
		}
		njPopMatrix(1);
		ResetMaterial();
	}
}

// FUNCTION: SADX 0x007f68b0
static void CalcAsiatoPos(int pnum, struct Angle3 *ang3, struct NJS_POINT3 *posright, struct NJS_POINT3 *posleft, struct NJS_POINT3 *ofsv)
{
	struct taskwk *var1 = playertwp[pnum];
	struct CCL_INFO *var2 = var1->cwp->info;
	struct playerwk *var3 = GetPlayerWorkPointer(pnum);
	struct NJS_POINT3 local_14;
	struct NJS_POINT3 local_20;
	float var4;

	local_20 = var3->rightfoot_pos;
	local_14 = var3->leftfoot_pos;
	var4 = (var2->center.x - var1->pos.x) * (var2->center.x - var1->pos.x) + (var2->center.y - var1->pos.y) * (var2->center.y - var1->pos.y) + (var2->center.z - var1->pos.z) * (var2->center.z - var1->pos.z);
	local_14.y = local_20.y = -njSqrt(var4);
	njPushMatrix(&_nj_unit_matrix_);
	njTranslateV(NULL, &var2->center);
	if (var1->ang.z != 0)
	{
		njRotateZ(NULL, (unsigned short)var1->ang.z);
	}
	if (var1->ang.x != 0)
	{
		njRotateX(NULL, (unsigned short)var1->ang.x);
	}
	UNKNOWN_ROTATE_Y_MACRO(NULL, 0x8000 - var1->ang.y);
	if (ofsv != NULL)
	{
		njTranslateV(NULL, ofsv);
	}
	njCalcPoint(NULL, &local_14, &local_14);
	njCalcPoint(NULL, &local_20, &local_20);
	njPopMatrix(1);
	*ang3 = var1->ang;
	ang3->y = 0x8000 - ang3->y;
	*posleft = local_14;
	*posright = local_20;
}

// FUNCTION: SADX 0x007f6a70
static void InsertAsiato(struct NJS_POINT3 *pos, struct Angle3 *ang3, struct obj *pobj, struct taskwk *twp)
{
	struct FUN_007f6770_1 *var1 = (struct FUN_007f6770_1 *)twp->value.ptr;
	int var2 = var1->field_0xaf4 + var1->field_0xaf0;
	struct FUN_007f6770_0 *var3;

	if (var2 >= 100)
	{
		var2 -= 100;
	}
	var3 = &var1->field_0x0[var2];
	var3->field_0x0 = *pos;
	var3->field_0x0.y += (float)(rand() / 32768.0) * 0.01f + 0.05f;
	var3->field_0xc = *ang3;
	var3->field_0x18 = pobj->model;
	if (var1->field_0xaf4 < 100)
	{
		var1->field_0xaf4++;
	}
	else
	{
		var1->field_0xaf0++;
		if (var1->field_0xaf0 >= 100)
		{
			var1->field_0xaf0 = 0;
		}
	}
}

// FUNCTION: SADX 0x007f6b20
static void InsertAsiatoC(struct NJS_POINT3 *pos, struct Angle3 *ang3, struct obj *pobj, struct taskwk *twp)
{
	struct xyyzzxsdwstr shadow;

	shadow.pos = *pos;
	shadow.pos.y += 1.0f;
	GetShadowPosXYZ(&shadow);
	if (shadow.hit[2].findflag != 0 && (shadow.hit[2].objatt & 0x100000) != 0)
	{
		struct NJS_POINT3 posa;
		struct Angle3 ang;

		posa = *pos;
		posa.y = shadow.hit[2].onpos;
		ang = *ang3;
		ang.x = shadow.hit[2].angx;
		ang.z = shadow.hit[2].angz;
		InsertAsiato(&posa, &ang, pobj, twp);
	}
}

// FUNCTION: SADX 0x007f6bf0
void NormAsiatoExec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	int var2 = var1->smode;
	struct playerwk *var3 = GetPlayerWorkPointer(var2);
	struct FUN_007f6770_1 *var5 = (struct FUN_007f6770_1 *)var1->value.ptr;
	struct ASIEXECINFO *var4 = &asiexecinfo[var1->mode];
	struct taskwk *var6;
	struct FUN_007f6770_0 *var7;
	struct Angle3 *var8;
	int var9;
	float var10;
	int var11;
	struct NJS_POINT3 local_20;
	struct Angle3 local_4c;
	struct NJS_POINT3 local_14;

	if (var1->counter.w[1] != (ssStageNumber << 8 | ssActNumber))
	{
		FreeTask(tp);
		return;
	}
	var6 = playertwp[var2];
	if (var6 == NULL || var3 == NULL)
	{
		return;
	}
	DrawAsiato(tp);
	var7 = NULL;
	var8 = NULL;
	if (var5->field_0xaf4 > 0)
	{
		var9 = var5->field_0xaf0 + var5->field_0xaf4 - 1;
		if (var9 >= 100)
		{
			var9 -= 100;
		}
		if (var9 < 0)
		{
			var9 = 99;
		}
		var7 = &var5->field_0x0[var9];
		var8 = &var7->field_0xc;
	}
	if ((var6->flag & 3) != 0)
	{
		CalcAsiatoPos(var2, &local_4c, &local_14, &local_20, &var4->asiofs);
		if (var6->mode == 0x1f && var4->pclobj != NULL && var4->pcrobj != NULL)
		{
			var11 = 0;
			if (var3->leftfoot_pos.y < var4->asiypos && (var3->attr & 0x100000) != 0
				&& (var10 = njSqrt((var5->field_0xaf8.x - local_20.x) * (var5->field_0xaf8.x - local_20.x) + (var5->field_0xaf8.y - local_20.y) * (var5->field_0xaf8.y - local_20.y) + (var5->field_0xaf8.z - local_20.z) * (var5->field_0xaf8.z - local_20.z))) > var4->asirange
				&& njSqrt((var5->field_0xb10.x - var6->pos.x) * (var5->field_0xb10.x - var6->pos.x) + (var5->field_0xb10.y - var6->pos.y) * (var5->field_0xb10.y - var6->pos.y) + (var5->field_0xb10.z - var6->pos.z) * (var5->field_0xb10.z - var6->pos.z)) > var4->asirange)
			{
				if (var7 != NULL && var4->asirange * 2.0f > var10 && var10 < 16.0f)
				{
					struct Angle3 local_38;
					struct NJS_POINT3 local_2c;

					{
						float *var12 = &local_2c.x;
						float *var13 = &var5->field_0xaf8.x;
						float *var14 = &local_20.x;

						*var12++ = *var13++ - *var14++;
						*var12++ = *var13++ - *var14++;
						*var12 = *var13 - *var14;
					}
					local_38.x = local_4c.x - var8->x;
					local_38.y = local_4c.y - var8->y;
					local_38.z = local_4c.z - var8->z;
					{
						float *var12 = &local_2c.x;

						*var12++ *= 0.5f;
						*var12++ *= 0.5f;
						*var12 *= 0.5f;
					}
					local_2c.x += local_20.x;
					local_2c.y += local_20.y;
					local_2c.z += local_20.z;
					{
						short *var12 = (short *)&local_38;
						float var13;

						var13 = var12[1];
						var12[1] = var13 * 0.5f;
						var13 = var12[3];
						var12[3] = var13 * 0.5f;
						var13 = var12[5];
						var12[5] = var13 * 0.5f;
					}
					local_38.x += var8->x;
					local_38.y += var8->y;
					local_38.z += var8->z;
					InsertAsiatoC(&local_2c, &local_38, var4->pclobj, var1);
					InsertAsiatoC(&local_20, &local_4c, var4->pclobj, var1);
				}
				else
				{
					InsertAsiatoC(&local_20, &local_4c, var4->pclobj, var1);
				}
				var11 = 1;
			}
			if (var3->rightfoot_pos.y < var4->asiypos && (var3->attr & 0x100000) != 0
				&& (var10 = njSqrt((var5->field_0xb04.x - local_14.x) * (var5->field_0xb04.x - local_14.x) + (var5->field_0xb04.y - local_14.y) * (var5->field_0xb04.y - local_14.y) + (var5->field_0xb04.z - local_14.z) * (var5->field_0xb04.z - local_14.z))) > var4->asirange
				&& njSqrt((var5->field_0xb10.x - var6->pos.x) * (var5->field_0xb10.x - var6->pos.x) + (var5->field_0xb10.y - var6->pos.y) * (var5->field_0xb10.y - var6->pos.y) + (var5->field_0xb10.z - var6->pos.z) * (var5->field_0xb10.z - var6->pos.z)) > var4->asirange)
			{
				if (var7 != NULL && var4->asirange * 2.0f > var10 && var10 < 16.0f)
				{
					struct Angle3 local_2c;
					struct NJS_POINT3 local_38;

					{
						float *var12 = &local_38.x;
						float *var13 = &var5->field_0xb04.x;
						float *var14 = &local_14.x;

						*var12++ = *var13++ - *var14++;
						*var12++ = *var13++ - *var14++;
						*var12 = *var13 - *var14;
					}
					local_2c.x = local_4c.x - var8->x;
					local_2c.y = local_4c.y - var8->y;
					local_2c.z = local_4c.z - var8->z;
					{
						float *var12 = &local_38.x;

						*var12++ *= 0.5f;
						*var12++ *= 0.5f;
						*var12 *= 0.5f;
					}
					local_38.x += local_14.x;
					local_38.y += local_14.y;
					local_38.z += local_14.z;
					{
						short *var12 = (short *)&local_2c;
						float var13;

						var13 = var12[1];
						var12[1] = var13 * 0.5f;
						var13 = var12[3];
						var12[3] = var13 * 0.5f;
						var13 = var12[5];
						var12[5] = var13 * 0.5f;
					}
					local_2c.x += var8->x;
					local_2c.y += var8->y;
					local_2c.z += var8->z;
					InsertAsiatoC(&local_38, &local_2c, var4->pcrobj, var1);
					InsertAsiatoC(&local_14, &local_4c, var4->pcrobj, var1);
				}
				else
				{
					InsertAsiatoC(&local_14, &local_4c, var4->pcrobj, var1);
				}
				var11 = 1;
			}
			if (var11 != 0)
			{
				var5->field_0xb10 = var6->pos;
			}
			var1->timer.w[0] &= ~3;
		}
		else
		{
			if (var3->leftfoot_pos.y < var4->asiypos && var3->leftfoot_pos.y < var5->field_0xaf8.y && var3->leftfoot_pos.y <= var3->rightfoot_pos.y)
			{
				var1->timer.w[0] |= 1;
			}
			else if (var3->leftfoot_pos.y > var5->field_0xaf8.y)
			{
				if ((var3->attr & 0x100000) != 0 && (var1->timer.w[0] & 1) != 0 && (var1->timer.w[0] & 2) == 0
					&& (var7 == NULL || njSqrt((var7->field_0x0.x - local_20.x) * (var7->field_0x0.x - local_20.x) + (var7->field_0x0.y - local_20.y) * (var7->field_0x0.y - local_20.y) + (var7->field_0x0.z - local_20.z) * (var7->field_0x0.z - local_20.z)) > var4->asirange))
				{
					InsertAsiatoC(&local_20, &local_4c, var4->plobj, var1);
					var5->field_0xb10 = var6->pos;
				}
				var1->timer.w[0] &= ~1;
			}
			if (var3->rightfoot_pos.y < var4->asiypos && var3->rightfoot_pos.y < var5->field_0xb04.y && var3->leftfoot_pos.y >= var3->rightfoot_pos.y)
			{
				var1->timer.w[0] |= 2;
			}
			else if (var3->rightfoot_pos.y > var5->field_0xb04.y)
			{
				if ((var3->attr & 0x100000) != 0 && (var1->timer.w[0] & 2) != 0 && (var1->timer.w[0] & 1) == 0
					&& (var7 == NULL || njSqrt((var7->field_0x0.x - local_14.x) * (var7->field_0x0.x - local_14.x) + (var7->field_0x0.y - local_14.y) * (var7->field_0x0.y - local_14.y) + (var7->field_0x0.z - local_14.z) * (var7->field_0x0.z - local_14.z)) > var4->asirange))
				{
					InsertAsiatoC(&local_14, &local_4c, var4->probj, var1);
					var5->field_0xb10 = var6->pos;
				}
				var1->timer.w[0] &= ~2;
			}
		}
		var1->timer.w[0] &= ~4;
	}
	else
	{
		var1->timer.w[0] = 4;
	}
	var5->field_0xb04 = var3->rightfoot_pos;
	var5->field_0xaf8 = var3->leftfoot_pos;
}

// FOLD: the game's link folded this copy into the one of o_mountain_breakstep.cpp (0x008310d0).
static void End(struct task *tp)
{
	Free(tp->twp->value.ptr);
}

// FUNCTION: SADX 0x007f74c0
void Object_beach_asiato(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct taskwk *var2;

	var1->smode = var1->scl.x;
	if (var1->smode < 8)
	{
		var2 = playertwp[var1->smode];
		if (var2 != NULL)
		{
			var1->wtimer = 0;
			var1->counter.w[1] = ssStageNumber << 8 | ssActNumber;
			var1->timer.w[0] = 0;
			var1->value.ptr = MAlloc(sizeof(struct FUN_007f6770_1));
			((struct FUN_007f6770_1 *)var1->value.ptr)->field_0xaf0 = 0;
			((struct FUN_007f6770_1 *)var1->value.ptr)->field_0xaf4 = 0;
			((struct FUN_007f6770_1 *)var1->value.ptr)->field_0xb04 = var2->pos;
			((struct FUN_007f6770_1 *)var1->value.ptr)->field_0xaf8 = var2->pos;
			((struct FUN_007f6770_1 *)var1->value.ptr)->field_0xb10 = var2->pos;
			memset(var1->value.ptr, 0, sizeof(struct FUN_007f6770_1));
			switch (GetPlayerCharacterName(var1->smode))
			{
			case 6:
				var1->mode = 2;
				break;
			case 7:
				var1->mode = 1;
				break;
			default:
				var1->mode = 0;
				break;
			}
			tp->disp = DrawAsiato;
			tp->exec = asiexecinfo[var1->mode].exec;
			tp->dest = End;
		}
	}
}
