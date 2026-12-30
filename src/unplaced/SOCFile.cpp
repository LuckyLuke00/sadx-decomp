#include "decls.h"
#include "../advertise.h"
#include <string.h>
#include <ctype.h>

// GLOBAL: SADX 0x01c76fcc
static const char* DAT_01c76fcc[2] = {"e101r_GC.nb", "erobo_GC.nb"};

// FUNCTION: SADX 0x004339e0
static std::string FUN_004339e0(const std::string& param_1)
{
	int var1;

	for (var1 = param_1.size() - 1; var1 >= 0; var1--)
	{
		if (param_1[var1] == '\\' || param_1[var1] == '/')
		{
			break;
		}
	}
	var1++;
	return param_1.c_str() + var1;
}

// FUNCTION: SADX 0x00433a60
static std::string FUN_00433a60(const std::string& param_1)
{
	char local_408[0x400] = {0};
	int var1;

	strcpy(local_408, param_1.c_str());
	for (var1 = param_1.size() - 1; var1 >= 0; var1--)
	{
		if (local_408[var1] == '\\' || local_408[var1] == '/')
		{
			break;
		}
	}
	local_408[var1 + 1] = 0;
	return local_408;
}

// FUNCTION: SADX 0x00433b20
bool IsSeparateFile(const std::string& param_1)
{
	for (unsigned int var1 = 0; var1 < sizeof(DAT_01c76fcc) / sizeof(DAT_01c76fcc[0]); var1++)
	{
		if (_stricmp(DAT_01c76fcc[var1], FUN_004339e0(param_1).c_str()) == 0)
		{
			return true;
		}
	}
	return false;
}

// FUNCTION: SADX 0x00433c20
bool SOCFile::Open(const std::string& param_1, int param_2)
{
	std::string local_30;

	if (IsSeparateFile(param_1))
	{
		local_30 = FUN_00433a60(param_1) + "LittleEndian/" + FUN_004339e0(param_1);
	}
	else
	{
		local_30 = param_1;
	}
	std::string local_4c = Magic::Base::Path::Normalize(local_30);
	return File::Open(local_4c, param_2);
}

// FUNCTION: SADX 0x00433df0
std::string SOCFile::ToLower(const std::string& param_1)
{
	std::string local_8 = param_1;

	for (unsigned int var1 = 0; var1 < local_8.size(); var1++)
	{
		local_8[var1] = tolower(local_8[var1]);
	}
	return local_8;
}
