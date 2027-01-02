#include "decls.h"
void _njGetMotionLinearKeysShort(const struct NJS_MKEY_SA *param_1, Uint32 param_2, Float param_3, const struct NJS_MKEY_SA **param_4, const struct NJS_MKEY_SA **param_5, Float *param_6);
void _njGetMotionLinearKeys(const void *param_1, Uint32 param_2, Uint32 param_3, Float param_4, const void **param_5, const void **param_6, Float *param_7);
Uint32 _njMotionSearchKey(const void *param_1, Uint32 param_2, Uint32 param_3, Float param_4);

// GLOBAL: SADX 0x01c76fa4
void (*_nj_motion_int_f3_func_table_[3])(const void *, Uint32, Float, void *) = { njMotionIntLinearF3, njMotionIntOverhauserF3, njMotionIntLinearF3_IgnZ };

// GLOBAL: SADX 0x01c76fb0
void (*_nj_motion_int_a3_func_table_[4])(const void *, Uint32, Float, void *) = { njMotionIntLinearA3, njMotionIntLinearA3, njMotionIntLinearA3, njMotionIntLinearA3Short };

// GLOBAL: SADX 0x01c76fc0
void (*_nj_motion_int_a1_func_table_[3])(const void *, Uint32, Float, void *) = { njMotionIntLinearA1, njMotionIntLinearA1, njMotionIntLinearA1 };

// FUNCTION: SADX 0x00432640
void njMotionIntLinearF3(const void *param_1, Uint32 param_2, Float param_3, void *param_4)
{
	const struct NJS_MKEY_F *local_8;
	const struct NJS_MKEY_F *local_c;
	Float local_10;

	_njGetMotionLinearKeys(param_1, sizeof(struct NJS_MKEY_F), param_2, param_3, (const void **)&local_8, (const void **)&local_c, &local_10);
	((NJS_POINT3 *)param_4)->x = (local_c->key[0] - local_8->key[0]) * local_10 + local_8->key[0];
	((NJS_POINT3 *)param_4)->y = (local_c->key[1] - local_8->key[1]) * local_10 + local_8->key[1];
	((NJS_POINT3 *)param_4)->z = (local_c->key[2] - local_8->key[2]) * local_10 + local_8->key[2];
}

// FUNCTION: SADX 0x004326b0
void njMotionIntLinearF3_IgnZ(const void *param_1, Uint32 param_2, Float param_3, void *param_4)
{
	const struct NJS_MKEY_F *local_8;
	const struct NJS_MKEY_F *local_c;
	Float local_10;

	_njGetMotionLinearKeys(param_1, sizeof(struct NJS_MKEY_F), param_2, param_3, (const void **)&local_8, (const void **)&local_c, &local_10);
	((NJS_POINT3 *)param_4)->x = (local_c->key[0] - local_8->key[0]) * local_10 + local_8->key[0];
	((NJS_POINT3 *)param_4)->y = (local_c->key[1] - local_8->key[1]) * local_10 + local_8->key[1];
	((NJS_POINT3 *)param_4)->z = 0.0f;
}

// FUNCTION: SADX 0x00432720
void njMotionIntLinearA1(const void *param_1, Uint32 param_2, Float param_3, void *param_4)
{
	const struct NJS_MKEY_SI32 *local_8;
	const struct NJS_MKEY_SI32 *local_c;
	Float local_14;

	_njGetMotionLinearKeys(param_1, sizeof(struct NJS_MKEY_SI32), param_2, param_3, (const void **)&local_8, (const void **)&local_c, &local_14);
	*(Angle *)param_4 = (Angle)((Sint16)(local_c->key - local_8->key) * local_14 + local_8->key);
}

// FUNCTION: SADX 0x00432780
void njMotionIntLinearA3(const void *param_1, Uint32 param_2, Float param_3, void *param_4)
{
	const struct NJS_MKEY_A *local_8;
	const struct NJS_MKEY_A *local_c;
	Float local_14;

	_njGetMotionLinearKeys(param_1, sizeof(struct NJS_MKEY_A), param_2, param_3, (const void **)&local_8, (const void **)&local_c, &local_14);
	((Angle *)param_4)[0] = (Angle)((Sint16)(local_c->key[0] - local_8->key[0]) * local_14 + local_8->key[0]);
	((Angle *)param_4)[1] = (Angle)((Sint16)(local_c->key[1] - local_8->key[1]) * local_14 + local_8->key[1]);
	((Angle *)param_4)[2] = (Angle)((Sint16)(local_c->key[2] - local_8->key[2]) * local_14 + local_8->key[2]);
}

// FUNCTION: SADX 0x00432820
void njMotionIntLinearA3Short(const void *param_1, Uint32 param_2, Float param_3, void *param_4)
{
	const struct NJS_MKEY_SA *local_8;
	const struct NJS_MKEY_SA *local_c;
	Float local_14;

	_njGetMotionLinearKeysShort((const struct NJS_MKEY_SA *)param_1, param_2, param_3, &local_8, &local_c, &local_14);
	((Angle *)param_4)[0] = (Angle)((Sint16)(local_c->key[0] - local_8->key[0]) * local_14 + local_8->key[0]);
	((Angle *)param_4)[1] = (Angle)((Sint16)(local_c->key[1] - local_8->key[1]) * local_14 + local_8->key[1]);
	((Angle *)param_4)[2] = (Angle)((Sint16)(local_c->key[2] - local_8->key[2]) * local_14 + local_8->key[2]);
}

// FUNCTION: SADX 0x004328e0
void njMotionIntOverhauserF3(const void *param_1, Uint32 param_2, Float param_3, void *param_4)
{
	const struct NJS_MKEY_F *var1;
	const struct NJS_MKEY_F *var2;
	const struct NJS_MKEY_F *var3;
	const struct NJS_MKEY_F *var4;
	Uint32 var5;
	Float local_c[2];
	Float var6;
	Float var7;
	Float var8;
	Float var9;
	Float var10;
	Float var11;
	Float var12;

	local_c[0] = 1.0f;
	var5 = _njMotionSearchKey(param_1, sizeof(struct NJS_MKEY_F), param_2, param_3);
	var1 = (const struct NJS_MKEY_F *)param_1 + (var5 + param_2 - 1) % param_2;
	var2 = (const struct NJS_MKEY_F *)param_1 + var5;
	var3 = (const struct NJS_MKEY_F *)param_1 + (var5 + 1) % param_2;
	var4 = (const struct NJS_MKEY_F *)param_1 + (var5 + 2) % param_2;
	local_c[1] = var3->keyframe - var2->keyframe;
	var6 = (param_3 - var2->keyframe) / local_c[(Sint32)(var3->keyframe - var2->keyframe) > 0];
	var7 = var6 * var6;
	var8 = var7 * var6;
	var9 = (2.0 * var7 - var8 - var6) * 0.5;
	var10 = 1.5 * var8 - 2.5 * var7 + 1.0;
	var11 = 2.0 * var7 - 1.5 * var8 + 0.5 * var6;
	var12 = (var8 - var7) * 0.5;
	((NJS_POINT3 *)param_4)->x = var2->key[0] * var10 + var1->key[0] * var9 + var3->key[0] * var11 + var4->key[0] * var12;
	((NJS_POINT3 *)param_4)->y = var2->key[1] * var10 + var1->key[1] * var9 + var3->key[1] * var11 + var4->key[1] * var12;
	((NJS_POINT3 *)param_4)->z = var2->key[2] * var10 + var1->key[2] * var9 + var3->key[2] * var11 + var4->key[2] * var12;
}
