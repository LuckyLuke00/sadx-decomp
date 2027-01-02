#include "decls.h"
#include "../advertise.h"
#include "../SteamManager.h"

// GLOBAL: SADX 0x05ad9ab8
static int DAT_05ad9ab8;

// FUNCTION: SADX 0x004303f0
void _gjRender2DSet(void)
{
	g_pRenderDevice->SetRenderState(2, 0);
	g_pSOCRender->SetLightEnable(false);
	g_pSOCRender->SetMaterialSourceEnable(1, false);
	if (g_bUseFILTER_POINT)
	{
		g_pSOCRender->SetSamplerState(5, 1);
		g_pSOCRender->SetSamplerState(6, 1);
		g_pSOCRender->SetSamplerState(7, 1);
	}
	else
	{
		g_pSOCRender->SetSamplerState(5, 2);
		g_pSOCRender->SetSamplerState(6, 2);
		g_pSOCRender->SetSamplerState(7, 2);
	}
}

// FUNCTION: SADX 0x00430480
void _gjRender2DReset(void)
{
	g_pSOCRender->SetSamplerState(5, 2);
	g_pSOCRender->SetSamplerState(6, 2);
	g_pSOCRender->SetSamplerState(7, 2);
}

// FUNCTION: SADX 0x004304b0
void _gjRender3DSet(void)
{
	g_pRenderDevice->SetRenderState(2, 0);
	g_pSOCRender->SetLightEnable(false);
	g_pSOCRender->SetMaterialSourceEnable(1, false);
}

// FUNCTION: SADX 0x004304e0
void _gjBeforeRender(void)
{
	if ((DAT_05ad9ab8 & 1) == 0)
	{
		unsigned int var1;
		unsigned int var2;

		DAT_05ad9ab8 |= 1;
		g_pSOCRender->BeginScene();
		njColorBlendingMode(0, 8);
		njColorBlendingMode(1, 6);
		if (_st_d3d_vertexbuff_local_ != NULL)
		{
			g_pRenderDevice->GetRenderState(5, &var1);
			g_pRenderDevice->GetRenderState(4, &var2);
			g_pRenderDevice->SetRenderState(5, 0);
			g_pRenderDevice->SetRenderState(4, 7);
			njDrawPolygon2D(&_nj_system_bg_p2c_, 4, -1.0f, 0x22);
			g_pRenderDevice->SetRenderState(5, var1);
			g_pRenderDevice->SetRenderState(4, var2);
		}
		g_bNeedPresent = false;
	}
}

// FUNCTION: SADX 0x004305c0
void _gjDoneRender(void)
{
	if ((DAT_05ad9ab8 & 1) != 0)
	{
		unsigned int var1;
		unsigned int var2;

		DAT_05ad9ab8 &= ~1;
		stUserClippingOff();
		njColorBlendingMode(0, 8);
		njColorBlendingMode(1, 6);
		g_pRenderDevice->GetRenderState(5, &var1);
		g_pRenderDevice->GetRenderState(4, &var2);
		g_pRenderDevice->SetRenderState(5, 0);
		g_pRenderDevice->SetRenderState(4, 7);
		gjPrintFlush(1);
		g_pRenderDevice->SetRenderState(5, var1);
		g_pRenderDevice->SetRenderState(4, var2);
		g_pSOCRender->EndScene();
	}
}

// FUNCTION: SADX 0x00430680
void _gjSwapBuffers(void)
{
	g_pSOCRender->Present();
	g_pSOCRender->FUN_004207c0();
	g_pSOCRender->FUN_004207f0();
}

// FUNCTION: SADX 0x004306b0
void _gjRenderClear(void)
{
	int var1;

	if (_st_d3d_flag_ & 1)
	{
		g_pSOCRender->Clear(0, NULL, 7, 0xff000000, 1.0f, 0);
	}
	else
	{
		g_pSOCRender->Clear(0, NULL, 3, 0xff000000, 1.0f, 0);
	}
	for (var1 = 0; var1 != 9; var1++)
	{
		FUN_007d21b0(&_st_d3d_vs_[var1]);
	}
}

// FUNCTION: SADX 0x00430700
void _gjWaitVsync(void)
{
	stHWWaitVSync();
}

// FUNCTION: SADX 0x00430710
void _gjExecServer(void)
{
	njExecWaitVsyncFunc();
	FUN_00405f00()->Update();
	UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCAudioSystem>::s_Instance)->Update();
	STEAM::SteamManager::FUN_00418940()->FUN_004189f0();
	STEAM::StatsAchievementsManager::FUN_00418a40()->FUN_00418bf0();
	FUN_004035c0();
	stHWVSyncServer();
}
