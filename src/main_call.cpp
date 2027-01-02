#include "decls.h"
#include <windows.h>
#include <gdiplus.h>
#include <stdio.h>
#include "advertise.h"
#include "ConfigManager.h"
#include "SteamManager.h"
#include "unplaced/FUN_00411ee0.h"

extern struct NJS_VERTEX_BUF VertexBuff[0x6000];
extern float ShapeBuff[6144];
extern int DAT_01c6e430;
extern int DAT_01c6e434;
extern NJS_MATRIX MatrixBuff[0x80];
extern struct NJS_TEXMEMLIST TexBuff[];


// GLOBAL: SADX 0x05a922d8
struct NES_LIB_PARAM nesparam = {
	"SONICTEAM",
	"Sonic Adventure DX",
	".\\SYSTEM",
	"BUP\\",
	1,
	49,
	5,
	3,
	1.0f,
	0.85f,
	8000,
	4000,
	8000,
	12000,
	24000,
	4000,
	4000,
	12000,
	64000,
	0,
	960,
	720
};

// GLOBAL: SADX 0x06276c44
static HMODULE DAT_06276c44;

// GLOBAL: SADX 0x06298d2c
static ULONG_PTR DAT_06298d2c;

struct FUN_00405830_0
{
	unsigned int field_0x0;
	int field_0x4;
	int field_0x8;
	int field_0xc;
};

// GLOBAL: SADX 0x05ab16c8
static FUN_00405830_0 DAT_05ab16c8 = { 1, 0, 0, 0 };

void SOCInitRender();
void initinit();
void exitexit();

void FUN_004b6140();

// FUNCTION: SADX 0x00405390
void SOCInit(void *param)
{
	DAT_06276c44 = LoadLibraryA("imm32.dll");
	if (DAT_06276c44 != NULL)
	{
		BOOL (WINAPI *var1)(DWORD) = (BOOL (WINAPI *)(DWORD))GetProcAddress(DAT_06276c44, "ImmDisableIME");

		var1(0);
	}
	gFogEmu.u8Emulation &= ~1;
	Set3Dmode(1);
	ClipLevel = 0;
	voicevolchange(0);
	FUN_004c3330(0);
	g_pSOCRender->LoadFont();
	g_pSOCRender->InitPalette();
	g_pSOCRender->CreateRenderTarget();
	g_pSOCRender->LoadCommonTexture();
	FUN_00405ed0();
	initinit();
	SetClip_BossRobo(ClipLevel);
	SetClip_BossChaos6A(ClipLevel);
	SetClip_BossChaos6B(ClipLevel);
	SetClip_BossChaosE101R(ClipLevel);
	SetClip_0100(ClipLevel);
	SetClip_1002(ClipLevel);
	SetClip_0500(ClipLevel);
	SetClip_EC00(ClipLevel);
	SetClip_EC01(ClipLevel);
	SetClip_EC31(ClipLevel);
	njInitCamera(&View);
	FontInitialLoading();
}

// FUNCTION: SADX 0x004054a0
void SOCInitRender()
{
	switch (UNKNOWN_GET_INSTANCE_INLINE()->field_0x20c)
	{
	case 0x40c:
		Language = 2;
		Speech = 2;
		break;
	case 0x407:
		Language = 4;
		Speech = 1;
		break;
	case 0x410:
		Language = 5;
		Speech = 5;
		break;
	case 0x409:
		Language = 1;
		Speech = 1;
		break;
	default:
		Language = 1;
		Speech = 1;
		break;
	case 0xc0a:
		Language = 3;
		Speech = 3;
		break;
	case 0x411:
		Language = 0;
		Speech = 0;
		break;
	}
	nesparam.Count = 1;
	DAT_05ab8338 = 1920;
	DAT_05ab833c = 1080;

	const FUN_0040e8f0_3 *var1 = ConfigManager::FUN_0040efd0()->UNKNOWN_GET_DISPLAY_INLINE();

	if (var1 != NULL)
	{
		DAT_05ab8338 = var1->field_0x4;
		DAT_05ab833c = var1->field_0x0;
	}
	DAT_025d4f40 = 2.0f;
	ConfigManager::FUN_0040efd0();
	DAT_025acd74 = DAT_05ab15b0.field_0x10.field_0xf0 / 100.0;
	ConfigManager::FUN_0040efd0();
	DAT_025acd78 = DAT_05ab15b0.field_0x10.field_0xe8 / 100.0;
	ConfigManager::FUN_0040efd0();
	DAT_025acd7c = DAT_05ab15b0.field_0x10.field_0xec / 100.0;
	DAT_05b42a90 = Language;
	Speech = Language != 0;
	if (Language == 5)
	{
		Language = 1;
	}
	ConfigManager::FUN_0040efd0();
	nesparam.Windowed = DAT_05ab15b0.field_0x104.field_0xc;
	DAT_01c6e430 = DAT_05ab8338;
	DAT_01c6e434 = DAT_05ab833c;
	nesparam.Width = DAT_05ab833c / 3 * 4;
	nesparam.Height = DAT_05ab833c;
	ScreenRaitoX = (float)nesparam.Width / 640.0f;
	ScreenRaitoY = (float)nesparam.Height / 480.0f;
	neInitLibrary(&nesparam);
}

// FUNCTION: SADX 0x00405830
int main()
{
	Gdiplus::GdiplusStartup(&DAT_06298d2c, (Gdiplus::GdiplusStartupInput *)&DAT_05ab16c8, NULL);

	ConfigManager *var1 = ConfigManager::FUN_0040efd0();

	if (!var1->field_0x120)
	{
		var1->FUN_004111b0();
	}
	Gdiplus::GdiplusShutdown(DAT_06298d2c);
	SOCInitRender();
	SOCInit(NULL);
	printf("SocRenderLogo\n");
	SocRenderLogo();
	printf("SocRenderLogo out\n");
	njSetCamera(&View);
	_prolog();
	printf("_prolog out\n");
	exitexit();
	DestroyFilenameString();
	Title2Exit(0);
	neExitLibrary();
	if (DAT_06276c44 != NULL)
	{
		FreeLibrary(DAT_06276c44);
	}
	ConfigManager::FUN_0040efd0()->FUN_0040f080();
	STEAM::SteamManager::FUN_00418940()->FUN_00418a00();
	STEAM::StatsAchievementsManager::FUN_00418a40();
	printf("return 0\n");
	return 0;
}

// FUNCTION: SADX 0x004059d0
void initinit()
{
	njInitTextureBuffer((signed char *)VertexBuff, 0x40000);
	njInitVertexBuffer(-0x20, 0, 0x160000, 0, 0x38000);
	njInitPrint(0, 0, 0);
	njPrintSize(0xc);
	njInit3D(VertexBuff, 0x6000);
	njInitShape(ShapeBuff);
	njInitMatrix(MatrixBuff, 0x80, 0);
	njInitTexture(TexBuff, 0x800);
	syTmrGenStart();
	njControl3D(8);
	___njSetBackColor(0, 0, 0);
	FUN_007d21b0(1);
	UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCAudioSystem>::s_Instance)->Initialize();
	FUN_00405f00()->Initialize(Magic::Base::App::Get("hInstance"), Magic::Base::App::Get("hWnd"));
}

// FUNCTION: SADX 0x00405b40
void exitexit()
{
	FUN_004b6140();
	___njReleaseTextureAll();
	FUN_00405f00()->Finalize();
	UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCAudioSystem>::s_Instance)->Finalize();
	syTmrGenStop();
	njExitTexture();
	njExitPrint();
}
