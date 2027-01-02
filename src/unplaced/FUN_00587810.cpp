#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00587810
void FUN_00587810()
{
	if (g_PauseTipsTex != 0)
	{
		PopDrawTexture(g_PauseTipsTex);
		delete g_PauseTipsTex;
		g_PauseTipsTex = 0;
	}
	if (g_PauseTipsTex2 != 0)
	{
		PopDrawTexture(g_PauseTipsTex2);
		delete g_PauseTipsTex2;
		g_PauseTipsTex2 = 0;
	}
	if (g_MenuTipsTex2 != 0)
	{
		PopDrawTexture(g_MenuTipsTex2);
		delete g_MenuTipsTex2;
		g_MenuTipsTex2 = 0;
	}
	if (g_LoadingTipOnTex != 0)
	{
		PopDrawTexture(g_LoadingTipOnTex);
		delete g_LoadingTipOnTex;
		g_LoadingTipOnTex = 0;
	}
}
