#include "decls.h"
extern struct ___stcClip gClipMap;
extern struct ___stcClip gClipSky;
void ___njClipZ(float param_1, float param_2);
void ___njFogEnable();
void ___njFogDisable();
void Dsp_Air();

// FUNCTION: SADX 0x006ede20
void FUN_006ede20()
{
	unsigned char local_8 = (unsigned char)ssActNumber;
	gFog = pFogTable_Chaos04[local_8][ClipLevel];
	gClipSky = pClipSky_Chaos04[local_8][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Chaos04[local_8][ClipLevel];
	gSkyScale = pScale_Chaos04[local_8][ClipLevel];
}

// FUNCTION: SADX 0x006eded0
static void chaos_gdcontrol(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	var1->wtimer--;
	if ((short)var1->wtimer < 0)
	{
		ADXTaskInit();
		BGM_Play(var1->mode);
		DestroyTask(tp);
	}
}

// FUNCTION: SADX 0x006edf00
void RdChaos4_Dsp_Air(struct task *tp)
{
	___njFogDisable();
	___njClipZ(gClipSky.f32Near, gClipSky.f32Far);
	Dsp_Air();
	___njClipZ(gClipMap.f32Near, gClipMap.f32Far);
	___njFogEnable();
}

// FUNCTION: SADX 0x006edf50
void Bg_Chaos4(struct task *tp)
{
	struct taskwk *var1;

	var1 = tp->twp;
	___njClipZ(gClipSky.f32Near, gClipSky.f32Far);
	switch (var1->mode)
	{
	case 0:
		___njSetBackColor(0x1040, 0x401074, 0x807474);
		var1->mode = 1;
		___njFogDisable();
		Dsp_Air();
		___njFogEnable();
		break;
	case 1:
		___njFogDisable();
		Dsp_Air();
		___njFogEnable();
		break;
	case 2:
		var1->mode = 0;
		break;
	default:
		Free(tp);
		break;
	}
	___njClipZ(gClipMap.f32Near, gClipMap.f32Far);
}

// FUNCTION: SADX 0x006edfe0
static void RdChaos4Init(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct task *var2;

	FUN_006ede20();
	SleepTimer();
	TubeCounterInit();
	setChaos4();
	LoadEffectTexture();
	Chaos4EffectInit();
	SetDisplayBossName("Chaos 4", -1, 0xf0, 0x78);
	var1->mode = 2;
	var2 = CreateElementalTask(2, 0, chaos_gdcontrol);
	var2->twp->mode = 0x14;
	var2->twp->wtimer = 5;
	tp->disp = RdChaos4_Dsp_Air;
	if (GetCountKilledPlayer() == 0)
	{
		Chaos4TikalSet(1);
	}
}

// FUNCTION: SADX 0x006ee060
void Rd_Chaos4(struct task *tp)
{
	struct taskwk *var1 = tp->twp;

	SetFreeCameraMode(0);
	switch (var1->mode)
	{
	case 0:
		var1->mode = 1;
		break;
	case 1:
		RdChaos4Init(tp);
		break;
	case 3:
		ADX_Close();
		late_suimen_draw_flag = 0;
		CHAOS_SetChaosNo(0);
		___njFogDisable();
		break;
	}
}
