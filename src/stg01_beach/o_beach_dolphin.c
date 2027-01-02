#include "decls.h"
#include "../___now/___draw.h"
extern "C" int rand(void);

void EffectBeachDrop(struct task *tp);
// GLOBAL: SADX 0x03a0c1d0
static struct CCL_INFO dol_colli[1];
// GLOBAL: SADX 0x060cea40
static unsigned char dolphin_id;
// GLOBAL: SADX 0x060cea44
static float dolphin_num;

// FUNCTION: SADX 0x007f8a30
static void Draw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (var1->counter.f >= motion_seaobj_dol_swim[0].nbFrame - 1)
	{
		var1->counter.f = 0.0f;
	}
	SetObjectTexture();
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	njPushMatrix(NULL);
	FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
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
	if (var1->scl.z < 0.0f)
	{
		___dsDrawShapeMotion(object_seaobj_dolphin_dolphin, motion_seaobj_dol_jump, shape_seaobj_dol_jump, var1->counter.f);
	}
	else
	{
		___dsDrawShapeMotion(object_seaobj_dolphin_dolphin, motion_seaobj_dol_jump2, shape_seaobj_dol_jump2, var1->counter.f);
	}
	njPopMatrix(1);
	ResetMaterial();
	LoadControl3D();
}

// FUNCTION: SADX 0x007f8b40
static void Jump2(struct task *tp)
{
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;
	struct taskwk *var1 = tp->twp;
	struct anywk *var2 = tp->awp;
	float var3;
	int var7;

	local_20.x = 0.0f;
	local_20.y = 7.0f;
	local_20.z = 13.0f;
	njPushMatrix(&_nj_unit_matrix_);
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	njCalcVector(NULL, &local_20, &local_14);
	njPopMatrix(1);
	var1->counter.f += 0.17777778f;
	var3 = var1->counter.f * 0.035f;
	var1->pos.y += var3 * 17.0f - var1->counter.f * 0.035f * var1->counter.f;
	var1->pos.x += njSin(var1->ang.y) * 2.7f;
	var1->pos.z += njCos(var1->ang.y) * 2.7f;
	var1->wtimer++;
	if (var1->wtimer < 2 && var1->wtimer < 5)
	{
		struct NJS_POINT3 local_44;
		struct NJS_POINT3 local_34;

		local_44 = var1->pos;
		local_34.x = 0.0f;
		local_34.y = 1.0f;
		local_34.z = 0.0f;
		local_44.x += njSin((int)(var1->wtimer * 30 * 65536.0 / 360.0)) * 4.0f;
		local_44.y += 3.0f;
		local_44.z += njCos((int)(var1->wtimer * 30 * 65536.0 / 360.0)) * 4.0f;
		CreateBeachWatertube(&local_44, &local_34, 0.25f);
	}
	if (var1->wtimer < 0x50)
	{
		var2->work.f[3] += 1.0f;
		if (var2->work.f[3] > 3.0f)
		{
			for (var7 = 0; var7 < 4; var7++)
			{
				struct task *var4 = CreateElementalTask(2, 2, EffectBeachDrop);

				if (var4 != NULL)
				{
					struct taskwk *var5 = var4->twp;
					float var6 = (float)((float)(rand() / 32768.0));

					var5->pos.x = var1->pos.x + local_14.x - njSin((int)(var6 * 360.0 * 65536.0 / 360.0)) * 10.0f;
					var5->pos.y = var1->pos.y + local_14.y;
					var5->pos.z = var1->pos.z + local_14.z + njCos((int)(var6 * 360.0 * 65536.0 / 360.0)) * 10.0f;
					var5->scl.x = var6 + 1.0f;
					var5->counter.f = njSin(var1->ang.y - (int)(-(var6 * 360.0 * 65536.0) / 360.0)) * 0.8f;
					var5->value.f = var6;
					var5->timer.f = njCos(var1->ang.y - (int)(-(var6 * 360.0 * 65536.0) / 360.0)) * -0.8f;
					if (var7 == 1 && 10 < var1->wtimer && var1->wtimer < 30)
					{
						var5->scl.z = -1.0f;
					}
				}
			}
			var2->work.f[3] = 0.0f;
		}
	}
	if (var2->work.f[1] > var1->pos.y)
	{
		struct NJS_POINT3 local_44;
		struct NJS_POINT3 local_34;

		local_44 = var1->pos;
		local_34.x = 0.0f;
		local_34.y = 1.0f;
		local_34.z = 0.0f;
		local_44.y += 12.0f;
		CreateBeachWatertube(&local_44, &local_34, 0.25f);
		var1->pos.x = var2->work.f[0];
		var1->pos.y = var2->work.f[1];
		var1->pos.z = var2->work.f[2];
		var1->mode = 3;
	}
}

// FUNCTION: SADX 0x007f8f00
void ObjectBeachDolphin(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct anywk *var2 = tp->awp;

	if (CheckRangeOutWithR(tp, 3240000.0f))
	{
		return;
	}
	if (FUN_004c39c0(tp))
	{
		njPrintC(0x110013, "<-ID_NUMBER");
		njPrintC(0x110014, "<-ID");
		njPrintC(0x110015, "<-MOTION -A +B");
	}
	if (FUN_004c39c0(tp) || CheckEditMode())
	{
		Draw(tp);
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->disp = Draw;
		var1->timer.w[0] = 0;
		var2->work.f[1] = var1->pos.y;
		var2->work.f[0] = var1->pos.x;
		var2->work.f[2] = var1->pos.z;
		var1->mode = 1;
		break;
	case 1:
		if ((unsigned char)var1->scl.y == dolphin_id && (unsigned char)var1->scl.x < dolphin_num)
		{
			var1->mode = 2;
			dsPlay_oneshot_Dolby(0x30, 0, 0, 100, 0x78, tp->twp);
		}
		var1->wtimer = 0;
		var1->counter.f = 8.0f;
		break;
	case 2:
		if (FUN_004c39c0(tp) == 0)
		{
			Jump2(tp);
		}
		Draw(tp);
		break;
	case 3:
		DeadOut(tp);
		break;
	}
}

// FUNCTION: SADX 0x007f90a0
void ObjectBeachDolSw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	unsigned char local_19;
	unsigned char var3;

	if (CheckRangeOut(tp))
	{
		return;
	}
	switch (var1->mode)
	{
	case 0:
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		CCL_Init(tp, dol_colli, 1, 4);
		var1->mode = 2;
		break;
	case 2:
		if (FUN_004c39c0(tp))
		{
			njPrintC(0x110014, "<- ID");
			njPrintC(0x110013, "<- SCALE");
		}
		var1->cwp->info->a = (var1->scl.x + 1.0f) * 14.0f;
		if (FUN_004c39c0(tp) || CheckEditMode())
		{
			struct NJS_POINT3 var2;

			var2.x = var1->scl.x + 1.0f;
			njPushMatrix(NULL);
			FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
			FUN_0067d2d0(NULL, var2.x, var2.x, var2.x);
			___dsDrawObject(object_sphere01);
			njPopMatrix(1);
		}
		if (var1->cwp->flag & 1)
		{
			var1->cwp->flag &= ~1;
			dolphin_id = (unsigned char)var1->scl.y;
			GetTime(&local_19, &var3);
			dolphin_num = (unsigned char)var1->scl.z;
		}
		else
		{
			EntryColliList(var1);
		}
		break;
	case 3:
		FreeTask(tp);
		break;
	}
}
