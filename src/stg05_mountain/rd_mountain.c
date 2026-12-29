#include "decls.h"
extern short ssActNumber;
extern struct obj object_soto_ec_kazecolijon_ec_kazecolijon[1];
extern struct ___stcFog *pFogTable_Stg05[3];
extern struct ___stcClip *pClipSky_Stg05[3];
extern struct ___stcClip *pClipMap_Stg05[3];
extern struct NJS_POINT3 *pScale_Stg05[3];

// FUNCTION: SADX 0x00827ac0
void SetTableBg_mountain(int c_level)
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Stg05[local_8][c_level];
	gClipSky = pClipSky_Stg05[local_8][c_level];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Stg05[local_8][c_level];
	gSkyScale = pScale_Stg05[local_8][c_level];
}

// FUNCTION: SADX 0x00827b70
void mt_gdcontrol(struct task *tp)
{
	struct taskwk *var1;

	var1 = tp->twp;
	if (EV_CheckCansel())
	{
		return;
	}
	var1->wtimer--;
	if ((short)var1->wtimer < 0)
	{
		ADXTaskInit();
		if (GetPlayerNumber() != 2)
		{
			BGM_Play(var1->mode);
		}
		DestroyTask(tp);
	}
}

// FUNCTION: SADX 0x00827e80
void Object_Mountain_KN_Display(struct task *tp)
{
	tp->twp->timer.ptr = object_soto_ec_kazecolijon_ec_kazecolijon;
}

// STUB: SADX 0x008284e0
void Object_Mountain_Knuckles(struct task *tp)
{
}

// STUB: SADX 0x00828560
void Object_Mountain_CL_Display(struct task *tp)
{
}
