#include "decls.h"
#include "../___now/___draw.h"
extern "C" double fabs(double param_1);
extern "C" int rand(void);
extern struct taskwk *camera_twp;
extern struct obj object_seaobj_kusa7_kusa7[1];
float FUN_007f6280(struct NJS_POINT3 *param_1);
extern int loop_count;

static void Norm(struct task *tp);
static void Check(struct task *tp);
static void CheckKusa(struct task *tp);

// FUNCTION: SADX 0x007fb8c0
static void Draw(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		FUN_0067d830((float *)0, var1->pos.x, var1->pos.y, var1->pos.z);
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
		if (var1->scl.z == 0.0f)
		{
			ds_DrawObjectClip(object_seaobj_kusa5_kusa5, 1.0f);
		}
		else if (var1->scl.z > 5.0f)
		{
			ds_DrawObjectClip(object_seaobj_kusa1_kusa1, 1.0f);
		}
		else
		{
			late_DrawObjectClipEx(object_seaobj_kusa8_kusa8, 1, 1.0f);
		}
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x007fb9c0
static void DrawM(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		FUN_0067d830((float *)0, var1->pos.x, var1->pos.y, var1->pos.z);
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
		ds_DrawModelClip(model_seaobj_kusa2_kusa2, 1.0f);
		njPushMatrix(NULL);
		ds_DrawObjectClip(object_seaobj_kusa2_kusa02_h, 1.0f);
		ds_DrawObjectClip(object_seaobj_kusa2_kusa02_g, 1.0f);
		ds_DrawObjectClip(object_seaobj_kusa2_kusa02_f, 1.0f);
		ds_DrawObjectClip(object_seaobj_kusa2_kusa02_e, 1.0f);
		ds_DrawObjectClip(object_seaobj_kusa2_kusa02_d, 1.0f);
		ds_DrawObjectClip(object_seaobj_kusa2_kusa02_c, 1.0f);
		ds_DrawObjectClip(object_seaobj_kusa2_kusa02_a, 1.0f);
		ds_DrawObjectClip(object_seaobj_kusa2_kusa02_b, 1.0f);
		njPopMatrix(1);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x007fbb10
static void Norm(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->counter.f += 3.5f;
	var1->scl.y -= 0.045f;
	var1->scl.x = njSin((int)(var1->counter.f * 65536.0 / 360.0)) * var1->scl.y;
}

// FUNCTION: SADX 0x007fbb60
void BeachFlyingLeaf(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	switch (var1->mode)
	{
	case 0:
		var1->wtimer = 600;
		var1->scl.x = (float)(rand() / 32768.0) - 0.5;
		var1->scl.z = (float)(rand() / 32768.0) - 0.5;
		var1->ang.y = (int)((float)(rand() / 32768.0) * 65536.0);
		var1->ang.x = (int)((float)(rand() / 32768.0) * 65536.0);
		var1->counter.w[0] = (int)(((float)(rand() / 32768.0) - 0.5) * 3276.8);
		var1->counter.w[1] = (int)(((float)(rand() / 32768.0) - 0.5) * 3276.8f);
		var1->btimer = ((float)(rand() / 32768.0) * 2.0f + 1.0f) * 16.0f;
		var1->mode = 3;
		break;
	case 3:
		var1->scl.x += njSin(var1->ang.y) * 0.1f;
		var1->scl.z += njCos(var1->ang.y) * 0.1f;
		var1->scl.y += njSin(var1->ang.x * 2) * 0.1f;
		if (var1->pos.y > var1->value.f)
		{
			var1->mode = 6;
		}
		break;
	case 6:
		var1->scl.y -= 0.1f;
		if (var1->scl.y < -0.67f)
		{
			var1->scl.y = -0.67f;
		}
		if (var1->pos.y < var1->value.f)
		{
			var1->mode = 3;
		}
		break;
	}
	var1->ang.x += (unsigned short)var1->counter.w[0];
	var1->ang.y += (unsigned short)var1->counter.w[1];
	var1->pos.x += var1->scl.x / 24.0;
	var1->pos.y += var1->scl.y / 10.0;
	var1->pos.z += var1->scl.z / 24.0;
	if (loop_count == 0)
	{
		float var2;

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
		var2 = (var1->btimer >> 1) * 0.0625;
		FUN_0067d2d0((float *)0, var2, var2, var2);
		ds_DrawObjectClip(object_seaobj_reaf_reaf, var2);
		njPopMatrix(1);
	}
	CheckRangeOut(tp);
	if (--var1->wtimer == 0)
	{
		FreeTask(tp);
	}
}

// FUNCTION: SADX 0x007fbed0
static void Check(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct NJS_POINT3 *var2 = (struct NJS_POINT3 *)tp->awp;
	float local_14;
	struct NJS_POINT3 vec;
	float var3 = (playertwp[0]->pos.x - var1->pos.x) * (playertwp[0]->pos.x - var1->pos.x) + (playertwp[0]->pos.y - var1->pos.y) * (playertwp[0]->pos.y - var1->pos.y) + (playertwp[0]->pos.z - var1->pos.z) * (playertwp[0]->pos.z - var1->pos.z);

	if (njSqrt(var3) < 20.0f)
	{
		if (GetPlayerRunningSpeed(0, &local_14) != 0)
		{
			if (local_14 < 0.2f)
			{
				return;
			}
			var2->x = var1->pos.x - playertwp[0]->pos.x;
			var2->y = var1->pos.x - playertwp[0]->pos.y;
			var2->z = var1->pos.x - playertwp[0]->pos.z;
			vec.x = var2->x;
			vec.y = var2->y;
			vec.z = var2->z;
			___njUnitVector(&vec);
			var2->x = vec.x;
			var2->y = vec.y;
			var2->z = vec.z;
			var1->mode = 2;
			var1->scl.y = 10.0f;
		}
	}
}

// FUNCTION: SADX 0x007fbfc0
void DrawKusa(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (loop_count == 0)
	{
		SetObjectTexture();
		njPushMatrix(NULL);
		FUN_0067d830((float *)0, var1->pos.x, var1->pos.y, var1->pos.z);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)(short)var1->ang.z);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		if (camera_twp != 0)
		{
			float var2 = FUN_007f6280(&var1->pos);

			if (var2 < 10000.0f)
			{
				late_DrawObjectClipMesh((struct obj *)&object_seaobj_kusa7_kusa7, 1, 1.0f);
				njPopMatrix(1);
				return;
			}
		}
		late_DrawObjectClip((struct obj *)&object_seaobj_kusa7_kusa7, 1, 1.0f);
		njPopMatrix(1);
	}
}

// FUNCTION: SADX 0x007fc0b0
static void CheckKusa(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	float local_c;
	float var2 = (playertwp[0]->pos.x - var1->pos.x) * (playertwp[0]->pos.x - var1->pos.x) + (playertwp[0]->pos.y - var1->pos.y) * (playertwp[0]->pos.y - var1->pos.y) + (playertwp[0]->pos.z - var1->pos.z) * (playertwp[0]->pos.z - var1->pos.z);

	if (njSqrt(var2) < 30.0)
	{
		if (GetPlayerRunningSpeed(0, &local_c) != 0)
		{
			if (local_c < 0.7f)
			{
				return;
			}
			if (var1->wtimer == 0)
			{
				int var6;

				for (var6 = 0; var6 < 2; var6++)
				{
					struct task *var3 = CreateElementalTask(2, 5, BeachFlyingLeaf);

					if (var3)
					{
						struct taskwk *var4 = var3->twp;
						float var5 = (float)((float)(rand() / 32768.0));

						var4->pos.x = var1->pos.x + var5 * 3.0;
						var4->pos.y = var1->pos.y;
						var4->pos.z = var1->pos.z + var5 * 3.0;
						var4->value.f = var1->pos.y + 10.0;
						var4->scl.y = (float)fabs(var5) * 3.0;
					}
				}
			}
			var1->wtimer++;
			if (var1->wtimer > 10)
			{
				var1->wtimer = 0;
			}
		}
	}
}

// FUNCTION: SADX 0x007fc1e0
void ObjectBeachTreeM(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut_L(tp) == 0)
	{
		switch (var1->mode)
		{
		case 0:
			tp->disp = DrawM;
			var1->mode = 1;
			break;
		case 1:
			DrawM(tp);
			FUN_004c39c0(tp);
			break;
		case 2:
			Norm(tp);
			if (var1->scl.y < 0.0f)
			{
				var1->scl.y = 0.0f;
				var1->counter.f = 0.0f;
				var1->mode = 1;
			}
			DrawM(tp);
			break;
		}
	}
}

// FUNCTION: SADX 0x007fc260
void ObjectBeachKusa(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut(tp) == 0)
	{
		switch (var1->mode)
		{
		case 0:
			tp->disp = Draw;
			var1->mode = 1;
			break;
		case 1:
			Draw(tp);
			if (FUN_004c39c0(tp) != 0)
			{
				njPrintC(0x110015, "<- OTHER MODEL 5 over");
			}
			if (FUN_004c39c0(tp) == 0)
			{
				if (var1->scl.z < 5.0f)
				{
					Check(tp);
				}
			}
			break;
		case 2:
			Norm(tp);
			if (var1->scl.y < 0.0f)
			{
				var1->counter.f = 0.0f;
				var1->mode = 1;
			}
			Draw(tp);
			break;
		}
	}
}

// FUNCTION: SADX 0x007fc320
void ObjectBeachKusaKusa(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOut(tp) == 0)
	{
		switch (var1->mode)
		{
		case 0:
			tp->disp = DrawKusa;
			var1->mode = 1;
			break;
		case 1:
			DrawKusa(tp);
			if (FUN_004c39c0(tp) == 0)
			{
				CheckKusa(tp);
			}
			break;
		}
	}
}
