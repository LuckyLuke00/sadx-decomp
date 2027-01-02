#include "decls.h"
#include <windows.h>
#include <dbt.h>
#include "../advertise.h"

// GLOBAL: SADX 0x060eea70
static WNDPROC DAT_060eea70;

// GLOBAL: SADX 0x06276c30
static HWND DAT_06276c30;

extern struct NES_LIB_PARAM nesparam;
extern int giExit;
extern int DAT_05a92378;
extern int DAT_05ab8338;
extern int DAT_05ab833c;
extern struct HWND__ *hWindow;
extern bool DAT_06298e08;

// GLOBAL: SADX 0x062994b0
static HDEVNOTIFY DAT_062994b0;

// GLOBAL: SADX 0x05a9237c
static GUID DAT_05a9237c = { 0xa5dcbf10, 0x6530, 0x11d2, { 0x90, 0x1f, 0x00, 0xc0, 0x4f, 0xb9, 0x51, 0xed } };

int FUN_006411b0();
extern int DAT_05ab8340;
extern int DAT_05ab8344;
void FUN_004ab220();
void FUN_004ab240();

// FUNCTION: SADX 0x00405c20
static int FUN_00405c20(HWND param_1)
{
	DEV_BROADCAST_DEVICEINTERFACE_A var1;

	ZeroMemory(&var1, sizeof(var1));
	var1.dbcc_size = sizeof(var1);
	var1.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	var1.dbcc_classguid = DAT_05a9237c;
	DAT_062994b0 = RegisterDeviceNotificationA(param_1, &var1, DEVICE_NOTIFY_WINDOW_HANDLE);
	return DAT_062994b0 != NULL;
}

// FUNCTION: SADX 0x00405cc0
static LRESULT CALLBACK FUN_00405cc0(HWND param_1, UINT param_2, WPARAM param_3, LPARAM param_4)
{
	switch (param_2)
	{
	case WM_CREATE:
		FUN_00405c20(param_1);
		break;
	case WM_CLOSE:
		UnregisterDeviceNotification(DAT_062994b0);
		break;
	case WM_DESTROY:
		giExit = 1;
		break;
	case WM_ACTIVATEAPP:
		if (param_3 != WA_ACTIVE && param_3 != WA_CLICKACTIVE)
		{
			DAT_05a92378 = 0;
			dsPause_all();
			FUN_004ab220();
		}
		else
		{
			DAT_05a92378 = 1;
			dsRelease_all();
			FUN_004ab240();
		}
		break;
	case WM_GETMINMAXINFO:
	{
		MINMAXINFO *var1 = (MINMAXINFO *)param_4;

		var1->ptMinTrackSize.x = DAT_05ab8338;
		var1->ptMinTrackSize.y = DAT_05ab833c;
		var1->ptMaxTrackSize.x = DAT_05ab8338;
		var1->ptMaxTrackSize.y = DAT_05ab833c;
		break;
	}
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
	{
		bool var2 = ((unsigned long)param_4 >> 29) & 1;

		switch (param_3)
		{
		case VK_RETURN:
			if (var2)
			{
				g_pSOCRender->FUN_0041a7f0();
			}
			break;
		case VK_F4:
			if (var2)
			{
				SendMessageA(param_1, WM_DESTROY, 0, 0);
			}
			break;
		}
		return 1;
	}
	case WM_DEVICECHANGE:
		switch (param_3)
		{
		case DBT_DEVNODES_CHANGED:
		case DBT_DEVICEARRIVAL:
		case DBT_DEVICEREMOVECOMPLETE:
			DAT_06298e08 = true;
			break;
		}
		break;
	case WM_EXITSIZEMOVE:
	{
		RECT var3;

		if (GetWindowRect(hWindow, &var3))
		{
			DAT_05ab8340 = var3.left;
			DAT_05ab8344 = var3.top;
		}
		break;
	}
	}
	if (FUN_006411b0() == 1)
	{
		return 1;
	}
	return CallWindowProcA(DAT_060eea70, param_1, param_2, param_3, param_4);
}

// FUNCTION: SADX 0x00405ed0
void FUN_00405ed0()
{
	DAT_06276c30 = FindWindowA(NULL, nesparam.AppName);
	DAT_060eea70 = (WNDPROC)SetWindowLongA(DAT_06276c30, GWL_WNDPROC, (LONG)FUN_00405cc0);
}
