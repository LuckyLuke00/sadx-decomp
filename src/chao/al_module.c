#include <windows.h>
#include "decls.h"
#include "../advertise.h"
extern class IModule *ModuleCtrl[4];
extern void (*ModuleEpilog[4])();

// FUNCTION: SADX 0x00442570
void AL_InitModuleCtrl()
{
	ModuleCtrl[0] = 0;
	ModuleEpilog[0] = 0;
	ModuleCtrl[1] = 0;
	ModuleEpilog[1] = 0;
	ModuleCtrl[2] = 0;
	ModuleEpilog[2] = 0;
	ModuleCtrl[3] = 0;
	ModuleEpilog[3] = 0;
}

// FUNCTION: SADX 0x004425a0
void AL_ReleaseModule(enum EChaoModuleEntry kind)
{
	if (kind)
	{
		if (ModuleEpilog[kind])
		{
			ModuleEpilog[kind]();
		}
		ModuleEpilog[kind] = 0;
		if (ModuleCtrl[kind])
		{
			FUN_00403000()->FreeIModule(ModuleCtrl[kind]);
			ModuleCtrl[kind] = 0;
		}
	}
}

// FUNCTION: SADX 0x004425f0
void AL_LoadModule(char *filename, enum EChaoModuleEntry kind)
{
	char local_118[MAX_PATH];
	wsprintfA(local_118, "%s", filename);
	AL_ReleaseModule(kind);
	ModuleCtrl[kind] = FUN_00403000()->FUN_004035e0(std::string(local_118));
}
