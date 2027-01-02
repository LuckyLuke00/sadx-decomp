#include "decls.h"
#include <windows.h>
#include "../advertise.h"
#include "../ConfigManager.h"
#include "../SteamManager.h"
extern int DAT_01c6e85c;
extern __int64 DAT_05ab8280;
extern void (*DAT_05ab8288[32])(void);
extern __int64 DAT_05ab8310;
extern __int64 DAT_05ab8318;
extern __int64 DAT_05ab8328;
int main();
int FUN_00422bb0(void);
extern struct HWND__ *hWindow;
extern struct HINSTANCE__ *DAT_05ab4660;
extern int _st_d3d_windowed_;
extern Magic::Base::Mutex *DAT_05ab8334;
extern const char *DAT_01c6e850;
extern int DAT_05ab8338;
extern int DAT_05ab833c;
extern int DAT_05ab8340;
extern int DAT_05ab8344;
extern struct HWND__ *DAT_05ab8348;

// GLOBAL: SADX 0x05ab830c
static int DAT_05ab830c;

// GLOBAL: SADX 0x05ab8324
static const char *DAT_05ab8324;

// GLOBAL: SADX 0x05ab8330
static int DAT_05ab8330;

// FUNCTION: SADX 0x00422600
void _stHWForceInit(void)
{
	int var1;

	for (var1 = 0; var1 < 32; var1++)
	{
		DAT_05ab8288[var1] = NULL;
	}
}

// FUNCTION: SADX 0x004226b0
void _stHWStartIntTimer(void)
{
	QueryPerformanceFrequency((LARGE_INTEGER *)&DAT_05ab8310);
	QueryPerformanceCounter((LARGE_INTEGER *)&DAT_05ab8328);
	DAT_05ab8318 = DAT_05ab8310 / 1000;
}

// FUNCTION: SADX 0x004226f0
void stHWSetVSync(int param_1)
{
	DAT_01c6e85c = param_1;
	DAT_05ab8280 = param_1 * DAT_05ab8310 / 60;
}

// FUNCTION: SADX 0x00422730
void stHWWaitVSync(void)
{
	__int64 var1;

	if (DAT_05ab8310 == 0)
	{
		QueryPerformanceFrequency((LARGE_INTEGER *)&DAT_05ab8310);
		DAT_05ab8280 = DAT_05ab8310 / 60;
		DAT_05ab8318 = DAT_05ab8310 / 1000;
	}
	do
	{
		QueryPerformanceCounter((LARGE_INTEGER *)&var1);
	} while (DAT_05ab8280 > var1 - DAT_05ab8328);
	QueryPerformanceCounter((LARGE_INTEGER *)&DAT_05ab8328);
}

// FUNCTION: SADX 0x004227d0
static LRESULT __stdcall FUN_004227d0(HWND param_1, UINT param_2, WPARAM param_3, LPARAM param_4)
{
	switch (param_2)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	case WM_CANCELMODE:
		if (_st_d3d_windowed_ == 0)
		{
			UNKNOWN_NO_CODE();
		}
		break;
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
		return 1;
	}
	return DefWindowProcA(param_1, param_2, param_3, param_4);
}

// FUNCTION: SADX 0x00422820
static void FUN_00422820(HINSTANCE param_1, int param_2)
{
	WNDCLASSA var1;
	DWORD var2;

	var1.style = 0;
	var1.lpfnWndProc = FUN_004227d0;
	var1.cbClsExtra = 0;
	var1.cbWndExtra = 0;
	var1.hInstance = param_1;
	var1.hIcon = LoadIconA(DAT_05ab4660, MAKEINTRESOURCEA(101));
	var1.hCursor = LoadCursorA(NULL, (LPCSTR)IDC_ARROW);
	var1.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	var1.lpszMenuName = NULL;
	var1.lpszClassName = FUN_00430e30();
	if (RegisterClassA(&var1))
	{
		var2 = _st_d3d_windowed_ ? WS_OVERLAPPEDWINDOW : WS_POPUP | WS_SYSMENU;
		DAT_05ab8340 = (GetSystemMetrics(SM_CXSCREEN) - DAT_05ab8338) / 2;
		DAT_05ab8344 = (GetSystemMetrics(SM_CYSCREEN) - DAT_05ab833c) / 2;
		DAT_05ab8348 = hWindow = CreateWindowExA(0, FUN_00430e30(), FUN_00430e30(), var2, DAT_05ab8340, DAT_05ab8344, DAT_05ab8338, DAT_05ab833c, NULL, NULL, DAT_05ab4660, NULL);
		Magic::Base::App::Set("hWnd", hWindow);
		ShowWindow(hWindow, param_2);
		UpdateWindow(hWindow);
		SetForegroundWindow(hWindow);
	}
}

// FUNCTION: SADX 0x00422950
void FUN_00422950(void)
{
	MSG var1;

	while (PeekMessageA(&var1, hWindow, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&var1);
		DispatchMessageA(&var1);
	}
	DAT_05ab830c = var1.wParam;
}

// FUNCTION: SADX 0x004229d0
void FUN_004229d0(void)
{
	FUN_00430d20(FUN_00422950);
	SetForegroundWindow(hWindow);
}

// FUNCTION: SADX 0x004229f0
void _stScreenSaverInit(void)
{
	int local_8;
	SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 0, &local_8, 0);
}

// FUNCTION: SADX 0x00422a10
void _stScreenSaverFinish(void)
{
	int local_8;
	SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 1, &local_8, 0);
}

// GLOBAL: SADX 0x01c6e820
static void (*DAT_01c6e820[8])(void) = {
	stHWOsVerInit,
	stHWVSyncInit,
	(void (*)(void))FUN_007d21b0,
	_stHWStartIntTimer,
	_stHWForceInit,
	_stScreenSaverInit,
	(void (*)(void))FUN_007d21b0,
	(void (*)(void))stOptionInit,
};

// GLOBAL: SADX 0x01c6e840
static void (*DAT_01c6e840[4])(void) = {
	(void (*)(void))FUN_007d21b0,
	(void (*)(void))FUN_007d21b0,
	_stScreenSaverFinish,
	(void (*)(void))FUN_007d21b0,
};

// FUNCTION: SADX 0x00422a30
void _stHWFinish(void)
{
	unsigned int var1;

	for (var1 = 0; var1 != 4; var1++)
	{
		DAT_01c6e840[var1]();
	}
	PostQuitMessage(0);
	FUN_00422950();
}

// FUNCTION: SADX 0x00422ad0
void stHWInit(void)
{
	unsigned int var1;

	FUN_00422820(DAT_05ab4660, DAT_05ab8330);
	for (var1 = 0; var1 != 8; var1++)
	{
		DAT_01c6e820[var1]();
	}
	ShowCursor(_st_d3d_windowed_);
	SetForegroundWindow(hWindow);
}

// FUNCTION: SADX 0x00422b20
void stHWFinish(void)
{
	_stHWFinish();
	if (DAT_05ab8334 != NULL)
	{
		delete DAT_05ab8334;
		DAT_05ab8334 = NULL;
	}
	FUN_007d21b0();
}

// FUNCTION: SADX 0x00422b50
void FUN_00422b50(void)
{
	int var2;

	for (var2 = 0; var2 != 32; var2++)
	{
		if (DAT_05ab8288[var2] != NULL)
		{
			DAT_05ab8288[var2]();
		}
	}
	_stHWFinish();
	if (DAT_05ab8334 != NULL)
	{
		delete DAT_05ab8334;
		DAT_05ab8334 = NULL;
	}
}

// FUNCTION: SADX 0x00422ba0
void FUN_00422ba0(void)
{
	FUN_00422b50();
	exit(0);
}

// FUNCTION: SADX 0x00422bb0
int FUN_00422bb0(void)
{
	DAT_05ab8334 = new Magic::Base::Mutex(DAT_01c6e850, false);
	return 1;
}

// FUNCTION: SADX 0x00422c80
int WINAPI WinMain(HINSTANCE param_1, HINSTANCE param_2, LPSTR param_3, int param_4)
{
	HWND var1;

	DAT_05ab4660 = param_1;
	hWindow = NULL;
	DAT_05ab8324 = param_3;
	DAT_05ab830c = -1;
	DAT_05ab8330 = param_4;
	if (*param_3 != 'L')
	{
		var1 = FindWindowA("QWidget", "Dreamcast Collection");
		if (var1 != NULL)
		{
			MessageBoxA(NULL, "Dreamcast Collection games is running!", "WARNING!", MB_ICONWARNING);
			SetForegroundWindow(var1);
			return 0;
		}
		var1 = FindWindowA("Sonic Adventure DX", "Sonic Adventure DX");
		if (var1 != NULL)
		{
			MessageBoxA(NULL, "Dreamcast Collection games is running!", "WARNING!", MB_ICONWARNING);
			SetForegroundWindow(var1);
			return 0;
		}
		var1 = FindWindowA("Crazy Taxi", "Crazy Taxi");
		if (var1 != NULL)
		{
			MessageBoxA(NULL, "Dreamcast Collection games is running!", "WARNING!", MB_ICONWARNING);
			SetForegroundWindow(var1);
			return 0;
		}
		var1 = FindWindowA("SEGA Bass Fishing", "SEGA Bass Fishing");
		if (var1 != NULL)
		{
			MessageBoxA(NULL, "Dreamcast Collection games is running!", "WARNING!", MB_ICONWARNING);
			SetForegroundWindow(var1);
			return 0;
		}
		var1 = FindWindowA("Space Channel 5 Part 2", "Space Channel 5 Part 2");
		if (var1 != NULL)
		{
			MessageBoxA(NULL, "Dreamcast Collection games is running!", "WARNING!", MB_ICONWARNING);
			SetForegroundWindow(var1);
			return 0;
		}
	}
	if (STEAM::SteamManager::FUN_00418940()->FUN_00418a20())
	{
		return -1;
	}
	ConfigManager::FUN_0040efd0()->FUN_0040f070();
	STEAM::SteamManager::FUN_00418940()->FUN_004189c0();
	STEAM::StatsAchievementsManager::FUN_00418a40()->FUN_0040ae00();
	Magic::Base::App::Set("hInstance", param_1);
	if (FUN_00422bb0())
	{
		main();
	}
	STEAM::StatsAchievementsManager::FUN_00418a40()->FUN_007d21b0();
	STEAM::SteamManager::FUN_00418940()->FUN_00418a00();
	ConfigManager::FUN_0040efd0()->FUN_0040f080();
	return DAT_05ab830c;
}
