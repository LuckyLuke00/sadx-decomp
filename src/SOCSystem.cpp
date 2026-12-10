#include "decls.h"
#include "advertise.h"

SOCSystem::SOCSystem()
{
}

// FUNCTION: SADX 0x00403820
bool SOCSystem::FUN_00403820(FUN_00402dc0_0* param_1)
{
	if (param_1)
	{
		delete param_1;
		return true;
	}
	return false;
}

// STUB: SADX 0x00403840
void* SOCSystem::GetFuncAddress(void* param_1, char* param_2)
{
	return 0;
}
