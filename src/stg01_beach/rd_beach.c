#include "decls.h"
#include "../advertise.h"
static void ExecuteBg(struct task *tp);
static void DisplayBg(struct task *tp);

static void SetTableBg();

// FOLD: the game's link folded this copy into the one of rd_chaos4.c (0x006eded0).
static void Beach_BGM_Control(struct task *tp)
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

// FUNCTION: SADX 0x007f54f0
static void RdBeachInit(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct task *var2;
	unsigned char var3;

	InitIndirectEffect3D_1();
	ResetFreeCamera();
	dsPlay_iloop(0x3b2, -1, 8, 0);
	dsPlay_iloop(0x3b4, -1, 8, 0);
	var3 = (unsigned char)ssActNumber;
	if (var3 == 0)
	{
		orInitOrukaSequence();
		var2 = CreateElementalTask(2, 3, Object_beach_asiato);
		if (var2 != NULL)
		{
			var2->twp->scl.x = 0.0f;
		}
		CreateElementalTask(10, 3, BeachTexAnimAct1);
		CreateElementalTask(10, 3, BeachTexAnimWaveAct1);
		var2 = CreateElementalTask(2, 0, Beach_BGM_Control);
		var2->twp->mode = 0x1c;
		var2->twp->wtimer = 10;
		var1->mode = 1;
	}
	else if (var3 == 1)
	{
		var2 = CreateElementalTask(2, 3, Object_beach_asiato);
		if (var2 != NULL)
		{
			var2->twp->scl.x = 0.0f;
		}
		CreateBeachWaveBG(2);
		CreateElementalTask(10, 1, BeachTexAnimSandAct2);
		CreateElementalTask(10, 1, BeachTexAnimWaveAct2);
		CreateElementalTask(10, 1, BeachTexAnimWtAct2);
		var2 = CreateElementalTask(2, 0, Beach_BGM_Control);
		var2->twp->mode = 0x1d;
		var2->twp->wtimer = 10;
		var1->mode = 2;
		if (GetPlayerNumber() == 2)
		{
			SetChangeGameMode(1);
		}
		if (GetPlayerNumber() == 0)
		{
			struct taskwk *var4 = playertwp[0];

			if (var4 != NULL)
			{
				var4->flag &= ~0x800;
			}
		}
	}
	else if (var3 == 2)
	{
		var2 = CreateElementalTask(2, 3, Object_beach_asiato);
		if (var2 != NULL)
		{
			var2->twp->scl.x = 0.0f;
		}
		CreateBeachWaveBG(3);
		CreateElementalTask(10, 1, BeachTexAnimSandAct3);
		CreateElementalTask(10, 1, BeachTexAnimWaveAct3);
		CreateElementalTask(10, 1, BeachTexAnimWtAct3);
		var2 = CreateElementalTask(2, 0, Beach_BGM_Control);
		var2->twp->mode = 0x1e;
		var2->twp->wtimer = 10;
		var1->mode = 3;
	}
	else
	{
		var1->mode = 1;
	}
}

// FUNCTION: SADX 0x007f56d0
static void SetTableBg()
{
	gFog = pFogTable_Stg01[(unsigned char)ssActNumber][ClipLevel];
	gClipSky = pClipSky_Stg01[(unsigned char)ssActNumber][ClipLevel];
	gClipSky.f32Far -= 1000.0;
	gClipMap = pClipMap_Stg01[(unsigned char)ssActNumber][ClipLevel];
	gSkyScale = pScale_Stg01[(unsigned char)ssActNumber][ClipLevel];
}

// FUNCTION: SADX 0x007f5780
static void DestructBg(struct task *tp)
{
	switch (tp->twp->mode)
	{
	case 4:
	case 5:
		DestructBeachWaveBG();
		if (!SeqCheckFlag(0xa6))
		{
			ReleasePlayersTexture(2);
		}
		break;
	case 7:
	case 8:
		DestructBeachWaveBG();
		___njFogDisable();
		break;
	}
	___njFogDisable();
}

// FUNCTION: SADX 0x007f57f0
static void FUN_007f57f0(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;
	struct taskwk *var2 = playertwp[0];
	float var3;

	if (var2 == NULL)
	{
		return;
	}
	var3 = (5746.0 - var2->pos.x) * (5746.0 - var2->pos.x) + (406.0 - var2->pos.y) * (406.0 - var2->pos.y) + (655.0 - var2->pos.z) * (655.0 - var2->pos.z);
	if (njSqrt(var3) < 22.0f)
	{
		var1->mode = 0;
		ADX_Close();
		LandChangeStage(1);
		AddSetStage(1);
		AddCameraStage(1);
		AdvanceAct(1);
		SetPlayerInitialPosition(var2);
	}
}

// FUNCTION: SADX 0x007f5880
void Rd_Beach(struct task *tp)
{
	switch (tp->twp->mode)
	{
	case 0:
		RdBeachInit(tp);
		break;
	case 1:
		FUN_007f57f0(tp);
		break;
	case 4:
		{
			unsigned short var1 = ssActNumber & 0xff;

			if (var1 == 0)
			{
				orDestructOrukaSequence();
			}
			else if (var1 == 2)
			{
				SetChangeGameMode(1);
			}
		}
		break;
	}
}

// FUNCTION: SADX 0x007f58d0
static void DisplayBg(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct taskwk *var2 = playertwp[0];
	unsigned long zwrite;

	SaveControl3D();
	OnControl3D(2);
	OffControl3D(0x40);
	switch (var1->mode)
	{
	case 0:
		___njSetBackColor(0x3946, 0x3946, 0x3946);
		SetTableBg();
		var1->mode = 1;
	case 1:
		___njClipZ(gClipSky.f32Near, gClipSky.f32Far);
		___njFogDisable();
		njPushMatrix(NULL);
		FUN_0067d830(NULL, camera_twp->pos.x, 0.0f, camera_twp->pos.z);
		___njSetTexture(&texlist_bg_beach);
		njScaleV(NULL, &gSkyScale);
		___dsDrawObject(object_sea_nbg_nbg);
		___dsDrawObject(object_sea_nbg3_nbg3);
		FUN_0067d2d0(NULL, 1.0f, 1.0f, 1.0f);
		njPopMatrix(1);
		___njFogEnable();
		___njClipZ(gClipMap.f32Near, gClipMap.f32Far);
		{
			struct NJS_POINT3 local_14;

			local_14.x = 10000.0f;
			local_14.y = 4000.0f;
			local_14.z = -590.0f;
			DrawLensFlare(&local_14);
		}
		{
			struct NJS_POINT3 local_14;

			local_14.x = -1500.0f;
			local_14.y = 3000.0f;
			local_14.z = 4000.0f;
			DrawLensFlare(&local_14);
		}
		break;
	case 2:
	case 5:
	case 8:
		DestructBg(tp);
		var1->mode = 0;
		break;
	case 3:
		___njSetBackColor(0x3946, 0x3946, 0x3946);
		SetTableBg();
		if (!SeqCheckFlag(0xa6))
		{
			LoadPlayersTexture(2);
		}
		var1->mode = 4;
	case 4:
		{
			float var3;

			___njClipZ(gClipSky.f32Near, gClipSky.f32Far);
			var3 = (var2->pos.x - 6235.0) * (var2->pos.x - 6235.0) + (var2->pos.y - 0.0) * (var2->pos.y - 0.0) + (var2->pos.z - -2275.0) * (var2->pos.z - -2275.0);
			if (njSqrt(var3) < 1000.0)
			{
				struct NJS_POINT3 local_14;

				local_14.x = 17000.0f;
				local_14.y = 3500.0f;
				local_14.z = -2000.0f;
				DrawLensFlare(&local_14);
			}
		}
		___njFogDisable();
		njPushMatrix(NULL);
		FUN_0067d830(NULL, camera_twp->pos.x, 0.0f, camera_twp->pos.z);
		___njSetTexture(&texlist_bg_beach);
		njScaleV(NULL, &gSkyScale);
		___dsDrawObject(object_sea_nbg_nbg);
		g_pRenderDevice->GetRenderStateRaw(5, (unsigned int *)&zwrite);
		g_pRenderDevice->SetRenderState(5, 0);
		___dsDrawObject(object_sea_nbg3_nbg3);
		g_pRenderDevice->SetRenderStateRaw(5, zwrite);
		FUN_0067d2d0(NULL, 1.0f, 1.0f, 1.0f);
		njPopMatrix(1);
		___njFogEnable();
		___njClipZ(gClipMap.f32Near, gClipMap.f32Far);
		break;
	case 6:
		___njSetBackColor(0x444cff, 0x444cff, 0x444cff);
		SetTableBg();
		var1->mode = 7;
		break;
	case 7:
		{
			struct NJS_POINT3 local_14;

			local_14.x = 6158.0f;
			local_14.y = 3500.0f;
			local_14.z = 2385.0f;
			DrawLensFlare(&local_14);
		}
		___njClipZ(gClipSky.f32Near, gClipSky.f32Far);
		___njFogDisable();
		njPushMatrix(NULL);
		FUN_0067d830(NULL, camera_twp->pos.x, 0.0f, camera_twp->pos.z);
		___njSetTexture(&texlist_bg_beach);
		njScaleV(NULL, &gSkyScale);
		___dsDrawObject(object_sea_nbg_nbg);
		___dsDrawObject(object_sea_nbg3_nbg3);
		FUN_0067d2d0(NULL, 1.0f, 1.0f, 1.0f);
		njPopMatrix(1);
		___njFogEnable();
		___njClipZ(gClipMap.f32Near, gClipMap.f32Far);
		break;
	default:
		Free(tp);
		break;
	}
	LoadControl3D();
}

// FUNCTION: SADX 0x007f5d40
static void ExecuteBg(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	unsigned short var2 = ssStageNumber << 8 | ssActNumber;
	unsigned short var3 = var2 & 0xff;

	if ((var2 & 0xff00) != 0x100)
	{
		FreeTask(tp);
		return;
	}
	if (var1->mode / 3 != var3)
	{
		if (var1->mode % 3 == 1)
		{
			var1->mode++;
		}
		else if (var1->mode % 3 == 0)
		{
			var1->mode = var3 * 3;
		}
	}
	DisplayBg(tp);
}

// FUNCTION: SADX 0x007f5dc0
void Bg_Beach(struct task *tp)
{
	tp->exec = ExecuteBg;
	tp->disp = DisplayBg;
	tp->dest = DestructBg;
}
