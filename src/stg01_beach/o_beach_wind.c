#include "decls.h"

// GLOBAL: SADX 0x03a0c150
static struct NJS_POINT3COL cursor_cub[1];
// GLOBAL: SADX 0x03a0c1c0
static struct NJS_POINT3COL cursor_center[1];

// FUNCTION: SADX 0x007f84b0
void ObjectBeachWind(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct taskwk *var2;
	struct motionwk2 *var3;
	float var4;
	float var5;
	float var6;
	float var7;
	float var8;
	float var9;
	float var10;
	float var11;
	float var12;
	float var13;
	float var14;
	float var15;
	float var16;
	float var17;
	unsigned char var18;

	var1->btimer = 1;
	if (CheckRangeOut(tp))
	{
		return;
	}
	var4 = var1->pos.y + var1->scl.y * 0.5f;
	var5 = var1->pos.y - var1->scl.y * 0.5f;
	if (var1->mode == 0 || var1->mode == 9)
	{
		if (var1->scl.x < 10.0f)
		{
			var1->scl.x = 10.0f;
		}
		else if (var1->scl.x > 200.0f)
		{
			var1->scl.x = 200.0f;
		}
		if (var1->scl.y < 10.0f)
		{
			var1->scl.y = 10.0f;
		}
		else if (var1->scl.y > 200.0f)
		{
			var1->scl.y = 200.0f;
		}
		if (var1->scl.z < 10.0f)
		{
			var1->scl.z = 10.0f;
		}
		else if (var1->scl.z > 200.0f)
		{
			var1->scl.z = 200.0f;
		}
		if ((var1->ang.x & 0xff) < 1)
		{
			var1->ang.x = 1;
		}
		else if ((var1->ang.x & 0xff) > 8)
		{
			var1->ang.x = 8;
		}
	}
	switch (var1->mode)
	{
	case 0:
		var1->counter.l = 0;
		var1->mode = 2;
		var1->value.b[0] = 0;
		break;
	case 2:
		for (var18 = 0, var2 = playertwp[0], var3 = playermwp[0]; var18 < 2; var18++, var2++, var3++)
		{
			if (var2 != NULL)
			{
				if (var2->pos.y > var4 || var2->pos.y < var5)
				{
					var1->counter.b[var18] = 0;
					continue;
				}
				var8 = njCos(var1->ang.y) * var1->scl.x;
				var9 = njSin(var1->ang.y) * var1->scl.x;
				var10 = -njSin(var1->ang.y) * var1->scl.z;
				var11 = njCos(var1->ang.y) * var1->scl.z;
				var12 = var8 * 0.5f;
				var13 = var9 * 0.5f;
				var14 = var10 * 0.5f;
				var15 = var11 * 0.5f;
				var16 = var2->pos.x - (var1->pos.x + var12 + var14);
				var17 = var2->pos.z - (var1->pos.z + var13 + var15);
				if (var16 * -var11 - var17 * -var10 < 0.0f)
				{
					var1->counter.b[var18] = 0;
					continue;
				}
				var16 = var2->pos.x - (var1->pos.x + var12 - var14);
				var17 = var2->pos.z - (var1->pos.z + var13 - var15);
				if (var16 * -var9 - var17 * -var8 < 0.0f)
				{
					var1->counter.b[var18] = 0;
					continue;
				}
				var16 = var2->pos.x - (var1->pos.x - var12 - var14);
				var17 = var2->pos.z - (var1->pos.z - var13 - var15);
				if (var16 * var11 - var17 * var10 < 0.0f)
				{
					var1->counter.b[var18] = 0;
					continue;
				}
				var16 = var2->pos.x - (var1->pos.x - var12 + var14);
				var17 = var2->pos.z - (var1->pos.z - var13 + var15);
				if (var16 * var9 - var17 * var8 < 0.0f)
				{
					var1->counter.b[var18] = 0;
					continue;
				}
				if (++var1->counter.b[var18] > 0x20)
				{
					var1->counter.b[var18] = 0x20;
				}
				if (var1->counter.b[var18] > 2)
				{
					var6 = ((float)(var1->ang.x & 0xff) - ((struct playerwk *)var3->work.ptr)->spd.y) * 0.1f;
				}
				else
				{
					var6 = 0.0f;
				}
				SetAscendPowerP(var18, 0.0f, var6, 0.0f);
			}
		}
		break;
	case 9:
		if (FUN_004c39c0(tp) == 0)
		{
			var1->mode = 0;
		}
		njPushMatrix(NULL);
		njTranslateV(NULL, &var1->pos);
		___njDrawLine3D(cursor_center, 12, 0);
		UNKNOWN_ROTATE_Y_MACRO(NULL, -var1->ang.y);
		FUN_0067d2d0(NULL, var1->scl.x, var1->scl.y, var1->scl.z);
		___njDrawLine3D(cursor_cub, 12, 0);
		njPopMatrix(1);
		var1->timer.b[2] += var1->ang.x;
		for (var7 = (var1->timer.b[2] & 0x7f) + var5; var7 < var4; var7 += 128.0f)
		{
			njPushMatrix(NULL);
			FUN_0067d830(NULL, var1->pos.x, var7, var1->pos.z);
			UNKNOWN_ROTATE_Y_MACRO(NULL, -var1->ang.y);
			FUN_0067d2d0(NULL, var1->scl.x, 0.0f, var1->scl.z);
			___njDrawLine3D(cursor_cub, 12, 0);
			njPopMatrix(1);
		}
		njPrintC(0x110010, "<- POWER{ 1-10}");
		njPrintC(0x110011, "<- COLLIRotateY");
		njPrintC(0x110013, "<- COLLISIZE X");
		njPrintC(0x110014, "<- COLLISIZE Y");
		njPrintC(0x110015, "<- COLLISIZE Z");
		return;
	}
	if (FUN_004c39c0(tp))
	{
		var1->mode = 9;
	}
}
