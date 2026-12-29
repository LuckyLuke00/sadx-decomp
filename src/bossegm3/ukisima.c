#include "decls.h"
extern struct task *egm3_ukisima_ptr[2][8];
extern signed char egm3_ukisima_exist[2][8];
extern int loop_count;
extern struct NJS_TEXLIST *egm3_texlist_list[4];
void FUN_0067d830(float *param_1, float param_2, float param_3, float param_4);

// GLOBAL: SADX 0x060bb3e0
static long uki_z;

// GLOBAL: SADX 0x060bb3f4
static long DAT_060bb3f4;

// FUNCTION: SADX 0x006d5890
void UkisimaDraw(struct task *tp)
{
	struct taskwk *var1;
	struct anywk *var2;
	float *var3;

	var1 = tp->twp;
	var2 = tp->awp;
	if (loop_count == 0)
	{
		SaveConstantAttr();
		___njSetTexture(egm3_texlist_list[0]);
		SaveControl3D();
		njControl3D(0x10);
		SetMaterial(1.0f, 1.0f, 1.0f, 1.0f);
		var3 = (float *)0;
		njPushMatrix((NJS_MATRIX *)var3);
		FUN_0067d830(var3, var1->pos.x, var1->pos.y, var1->pos.z);
		if (var1->ang.y != 0)
		{
			njRotateY((NJS_MATRIX *)var3, (unsigned short)var1->ang.y);
		}
		ds_DrawObjectClip((struct obj *)var2->work.ptr[0], 1.0f);
		njPopMatrix(1);
		ResetMaterial();
		LoadControl3D();
		LoadConstantAttr();
	}
}

// FUNCTION: SADX 0x006d5950
void UkisimaExit(struct task *tp)
{
	struct anywk *var1 = tp->awp;

	if (var1->work.ptr[1] != 0)
	{
		WithdrawCollisionEntry(tp, (struct obj *)var1->work.ptr[1]);
		ReleaseMobileLandObject((struct obj *)var1->work.ptr[1]);
		var1->work.ptr[1] = 0;
	}
}

// FUNCTION: SADX 0x006d5980
void KowareUkisimaDraw(struct task *tp)
{
	struct taskwk *var1;
	struct anywk *var2;

	var1 = tp->twp;
	var2 = tp->awp;
	if (loop_count == 0)
	{
		SaveConstantAttr();
		njPushMatrix(NULL);
		FUN_0067d830(NULL, var1->pos.x, var1->pos.y, var1->pos.z);
		if (var1->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)var1->ang.z);
		}
		if (var1->ang.y != 0)
		{
			njRotateY(NULL, (unsigned short)var1->ang.y);
		}
		if (var1->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)var1->ang.x);
		}
		if ((*((unsigned char *)var2 + 0x20) & 0x10) == 0)
		{
			___njSetTexture(egm3_texlist_list[2]);
			ds_DrawModelClip(model_koware[*(unsigned long *)((char *)var2 + 0x20) & 0xf], 1.0f);
		}
		else
		{
			___njSetTexture(egm3_texlist_list[3]);
			ds_DrawModelClip(model_koware_side[*(unsigned long *)((char *)var2 + 0x20) & 0xf], 1.0f);
		}
		njPopMatrix(1);
		LoadConstantAttr();
	}
}

// FUNCTION: SADX 0x006d5a60
long UkisimaExist(float x, float z)
{
	long var1 = ((long)((z + 480.0f) / 120.0f));
	if ((unsigned long)var1 <= 7)
	{
		if ((x > -320.0f) && (x < -200.0f))
		{
			DAT_060bb3f4 = 0;
			uki_z = var1;
			return egm3_ukisima_exist[0][var1];
		}
		if ((x > 200.0f) && (x < 320.0f))
		{
			DAT_060bb3f4 = 1;
			uki_z = var1;
			return egm3_ukisima_exist[1][var1];
		}
	}
	return 0;
}

// FUNCTION: SADX 0x006d5c40
void UkisimaBreak(float x, float z)
{
	if (UkisimaExist(x, z) != 0)
	{
		egm3_ukisima_ptr[DAT_060bb3f4][uki_z]->twp->btimer = 2;
		egm3_ukisima_exist[DAT_060bb3f4][uki_z] = 0;
	}
}
