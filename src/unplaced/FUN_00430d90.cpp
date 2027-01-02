#include <windows.h>
#include "decls.h"

// GLOBAL: SADX 0x05ad9b10
static OSVERSIONINFOA DAT_05ad9b10;

// FUNCTION: SADX 0x00430d90
void stHWOsVerInit(void)
{
	DAT_05ad9b10.dwOSVersionInfoSize = sizeof(DAT_05ad9b10);
	GetVersionExA(&DAT_05ad9b10);
}

// FUNCTION: SADX 0x00430db0
int FUN_00430db0()
{
	return DAT_05ad9b10.dwPlatformId == VER_PLATFORM_WIN32_NT;
}
