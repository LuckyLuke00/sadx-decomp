#include "decls.h"
#include "../../../../../advertise.h"
#include <map>
#include <string>
void FUN_00406150(void *param_1);

// STUB: SADX 0x00406150
void FUN_00406150(void *param_1)
{
}

// STUB: SADX 0x00406210
int __fastcall FUN_00406210(int param_1)
{
	return (int)0;
}

// FUNCTION: SADX 0x0092ca30
static std::map<std::string, void *>& GetMap()
{
	// GLOBAL: SADX 0x0629c330
	// $S1

	// GLOBAL: SADX 0x0629c0ec
	static std::map<std::string, void *> s_Map;

	return s_Map;
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x0092caf0
void *Magic::Base::App::Get(const char *param_1)
{
	return param_1 != NULL ? GetMap()[param_1] : NULL;
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x0092cb90
void Magic::Base::App::Set(const char *param_1, void *param_2)
{
	if (param_1 != NULL)
	{
		GetMap()[param_1] = param_2;
	}
}
