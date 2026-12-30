#include "decls.h"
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
