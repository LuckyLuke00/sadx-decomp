#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x004307f0
void _gjBlendInit(void)
{
	g_pRenderDevice->SetRenderState(5, 1);
	g_pRenderDevice->SetRenderState(6, 0);
	g_pRenderDevice->SetRenderState(11, 0);
	g_pRenderDevice->SetRenderState(10, 6);
	g_pRenderDevice->SetRenderState(7, 0);
	g_pSOCRender->SetMaterialSourceEnable(0, true);
	g_pSOCRender->SetMaterialSourceEnable(1, true);
	g_pSOCRender->SetMaterialSourceEnable(2, true);
	g_pSOCRender->SetMaterialSourceEnable(3, true);
	g_pSOCRender->SetSpecularEnable(false);
	g_pRenderDevice->SetRenderState(1, 1);
}

// FUNCTION: SADX 0x004308a0
void _gjTrans2D(int param_1)
{
	if (param_1 != 0)
	{
		g_pRenderDevice->SetRenderState(7, 1);
		g_pSOCRender->SetAlphaOP(0);
	}
	else
	{
		g_pRenderDevice->SetRenderState(7, 0);
		g_pSOCRender->SetAlphaOP(2);
	}
}

// FUNCTION: SADX 0x004308e0
void _gjTrans3D(enum GJ_DEV_BLEND param_1)
{
	switch (param_1)
	{
	case 0:
		g_pRenderDevice->SetRenderState(7, 0);
		g_pSOCRender->SetAlphaOP(2);
		g_pRenderDevice->SetRenderState(6, 0);
		g_pRenderDevice->SetRenderState(11, 0);
		break;
	case 1:
		g_pRenderDevice->SetRenderState(7, 1);
		g_pSOCRender->SetAlphaOP(1);
		g_pRenderDevice->SetRenderState(6, 0);
		g_pRenderDevice->SetRenderState(11, 0);
		break;
	case 2:
		g_pRenderDevice->SetRenderState(7, 1);
		g_pSOCRender->SetAlphaOP(0);
		g_pRenderDevice->SetRenderState(6, 1);
		g_pRenderDevice->SetRenderState(11, 16);
		break;
	}
}
