#include "decls.h"
#include "../___now/___draw.h"
static void Object_beach_taki_Exec(struct task *tp);
static void Object_beach_taki_Draw(struct task *tp);

// GLOBAL: SADX 0x03a0c3e0
static int takipapam_fallspeed;

struct FUN_007f9b20_0
{
	struct NJS_MODEL field_0x0;
	struct NJS_MESHSET field_0x2c[3];
	struct NJS_TEX field_0x80[3][50];
};

// FUNCTION: SADX 0x007f9b20
static void Object_beach_taki_Draw(struct task *tp)
{
	struct taskwk *var1;
	struct NJS_MODEL *var2;
	struct FUN_007f9b20_0 *var3;
	struct NJS_MESHSET *var4;
	unsigned short *var5;
	unsigned short *var6;
	int var7;
	float var8;
	int var9;
	int var10;

	if (CheckRangeOutWithR(tp, 1440000.0f) || loop_count != 0)
	{
		return;
	}
	SetObjectTexture();
	SaveControl3D();
	njControl3D(0x10);
	SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
	njPushMatrixEx();
	var2 = object_sea02_taki_taki[0].model;
	var1 = tp->twp;
	var7 = (unsigned char)((takipapam_fallspeed + 8) * var1->wtimer);
	njTranslateV(NULL, &var1->pos);
	if (var1->ang.y != 0)
	{
		njRotateY(NULL, (unsigned short)var1->ang.y);
	}
	var8 = FUN_004a1e90(&var1->scl.x) + 1.0f;
	FUN_0067d2d0(NULL, var1->scl.x + 1.0f, var1->scl.y + 1.0f, var1->scl.z + 1.0f);
	var3 = (struct FUN_007f9b20_0 *)late_alloca(sizeof(struct FUN_007f9b20_0));
	if (var3 == NULL)
	{
		late_DrawModelClip(var2, 0, var8);
		return;
	}
	var4 = var2->meshsets;
	var3->field_0x0 = *var2;
	var3->field_0x0.meshsets = var3->field_0x2c;
	var3->field_0x2c[0] = var4[0];
	var3->field_0x2c[1] = var4[1];
	var3->field_0x2c[2] = var4[2];
	var3->field_0x2c[0].vertuv = (union NJS_COLOR *)var3->field_0x80[0];
	var3->field_0x2c[1].vertuv = (union NJS_COLOR *)var3->field_0x80[1];
	var3->field_0x2c[2].vertuv = (union NJS_COLOR *)var3->field_0x80[2];
	var6 = (unsigned short *)var3->field_0x80[0];
	for (var9 = 0; var9 < 3; var9++)
	{
		var5 = (unsigned short *)var4[var9].vertuv;
		for (var10 = 0; var10 < 50; var10++)
		{
			var6[0] = var5[0];
			var6[1] = var5[1] - var7;
			var6 += 2;
			var5 += 2;
		}
	}
	late_DrawModelClip(&var3->field_0x0, 0, var8);
	njPopMatrixEx();
	ResetMaterial();
	LoadControl3D();
}

// FUNCTION: SADX 0x007f9cf0
static void Object_beach_taki_Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	if (CheckRangeOutWithR(tp, 1440000.0f))
	{
		return;
	}
	if (FUN_004c39c0(tp))
	{
		njPrintC(0x120010, "TakiSpeed:");
		njPrintD(0x200010, (signed char)var1->ang.x + takipapam_fallspeed & 0xff, 3);
	}
	Object_beach_taki_Draw(tp);
	var1->wtimer++;
}

// FUNCTION: SADX 0x007f9d60
void Object_beach_taki(struct task *tp)
{
	if (CheckRangeOutWithR(tp, 1440000.0f) == 0)
	{
		tp->disp = Object_beach_taki_Draw;
		tp->exec = Object_beach_taki_Exec;
		tp->dest = (void (__cdecl *)(struct task *))FUN_007d21b0;
		tp->twp->wtimer = 0;
	}
}
