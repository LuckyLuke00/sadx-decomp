#include "decls.h"
#include "advertise.h"
#include <string.h>

// FOLD: the game's link folded this copy into the one of FUN_0040e8f0.cpp (0x0040ec70).
SOCSystem::SOCSystem()
{
}

// FUNCTION: SADX 0x004035e0
IModule* SOCSystem::FUN_004035e0(const std::string& param_1)
{
	if (_stricmp(param_1.c_str(), "chrmodels") == 0)
	{
		return new Chrmodels;
	}
	if (_stricmp(param_1.c_str(), "adv00models") == 0)
	{
		return new Adv00Models;
	}
	if (_stricmp(param_1.c_str(), "adv01models") == 0)
	{
		return new Adv01models;
	}
	if (_stricmp(param_1.c_str(), "adv01Cmodels") == 0)
	{
		return new Adv01Cmodels;
	}
	if (_stricmp(param_1.c_str(), "adv02models") == 0)
	{
		return new Adv02Models;
	}
	if (_stricmp(param_1.c_str(), "adv03models") == 0)
	{
		return new Adv03Models;
	}
	if (_stricmp(param_1.c_str(), "bosschaos0models") == 0)
	{
		return new BossChaos0Models;
	}
	if (_stricmp(param_1.c_str(), "ChaoStgGarden02MR_Daytime") == 0)
	{
		return new ChaoStgGarden02MR_Daytime;
	}
	if (_stricmp(param_1.c_str(), "ChaoStgGarden02MR_Evening") == 0)
	{
		return new ChaoStgGarden02MR_Evening;
	}
	if (_stricmp(param_1.c_str(), "ChaoStgGarden02MR_Night") == 0)
	{
		return new ChaoStgGarden02MR_Night;
	}
	return 0;
}

// FUNCTION: SADX 0x00403820
bool SOCSystem::FreeIModule(IModule* param_1)
{
	if (param_1)
	{
		delete param_1;
		return true;
	}
	return false;
}

// FUNCTION: SADX 0x00403840
void* SOCSystem::GetFuncAddress(IModule* param_1, char* param_2)
{
	if (param_1)
	{
		return param_1->GetFuncAddress(std::string(param_2));
	}
	return 0;
}
