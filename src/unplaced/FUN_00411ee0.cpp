#include "decls.h"
#include <windows.h>
#include "FUN_00411ee0.h"

static wchar_t *FUN_00411fc0(const wchar_t *param_1, HKEY &param_2);

// FUNCTION: SADX 0x00411ee0
bool FUN_00411ee0_0::FUN_00411ee0()
{
	HKEY var1 = NULL;
	if (RegOpenKeyW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\SEGA\\Sonic Adventure DX", &var1) == ERROR_SUCCESS)
	{
		wchar_t *var2 = FUN_00411fc0(L"locale", var1);

		if (var2 != NULL)
		{
			unsigned int var3 = _wtoi(var2);

			switch (var3)
			{
			case 0x407:
			case 0x409:
			case 0x40c:
			case 0x410:
			case 0x411:
			case 0xc0a:
				field_0x20c = var3;
				break;
			}
			delete var2;
		}
	}

	var1 = NULL;
	if (RegOpenKeyW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\SEGA\\Sonic Adventure DX", &var1) == ERROR_SUCCESS)
	{
		wchar_t *var5 = FUN_00411fc0(L"save_location", var1);

		if (var5 != NULL)
		{
			wcscpy_s(field_0x2, 260, var5);
			delete var5;
		}
	}
	return true;
}

// FUNCTION: SADX 0x00411fc0
static wchar_t *FUN_00411fc0(const wchar_t *param_1, HKEY &param_2)
{
	wchar_t var1[1024];
	DWORD var2 = sizeof(var1);

	wchar_t *var3 = NULL;
	memset(var1, 0, sizeof(var1));
	if (RegQueryValueExW(param_2, param_1, NULL, NULL, (BYTE *)var1, &var2) == ERROR_SUCCESS)
	{
		var3 = new wchar_t[var2];
		memcpy(var3, var1, var2 * 2);
	}
	return var3;
}
