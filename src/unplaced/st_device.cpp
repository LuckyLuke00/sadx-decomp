#include "decls.h"
#include "../advertise.h"
#include "../ConfigManager.h"

namespace Magic
{
namespace RenderCore
{
bool InitRenderCore(RenderDevice *param_1);
}
}

extern bool g_bIsWideScreen;
extern class SOCRender *g_pSOCRender;
extern class Magic::RenderCore::RenderDevice *g_pRenderDevice;
extern struct HWND__ *hWindow;
extern unsigned int _st_depthtbl_;

// GLOBAL: SADX 0x05a92374
int DAT_05a92374 = 1;

// FUNCTION: SADX 0x00419570
void SOCCreateDevice(void)
{
	Magic::RenderCore::VideoDevice *var1 = CreateVideoDevice();
	g_bIsWideScreen = var1->IsWideScreen();
	DeviceConfig_t var2;
	var2.m_BackBufferFormat = DAT_05a92374 ? 3 : 4;
	var2.m_DepthStencilFormat = 0x17;
	var2.m_BackBufferWidth = DAT_05ab8338;
	var2.m_BackBufferHeight = DAT_05ab833c;
	g_bIsWideScreen = (float)DAT_05ab8338 / (float)DAT_05ab833c > 4.0f / 3.0f;
	var2.m_hWnd = hWindow;
	var2.m_IsFullScreen = _st_d3d_windowed_ == 0;
	ConfigManager::FUN_0040efd0();
	var2.m_IsVSyn = DAT_05ab15b0.field_0x104.field_0x4 == 1;
	var2.m_pUserData = 0;
	g_pRenderDevice = CreateRenderDevice(var1, &var2);
	Magic::RenderCore::InitRenderCore(g_pRenderDevice);
	g_pSOCRender = new SOCRender();
	SOCCreateInputLayout();
	DeleteVideoDevice(var1);
}

// FUNCTION: SADX 0x00419690
void _stCreateDevice(void)
{
	SOCCreateDevice();
}

// FUNCTION: SADX 0x004196a0
void _stSetDepthHigh(void)
{
	_st_depthtbl_ = 0x1c6e3f4;
}
