#include "decls.h"
#include "../../../../../advertise.h"
#include <string.h>

// FUNCTION: SADX 0x0092cc30
std::string Magic::Base::Path::NormalizeSlash(const std::string& param_1, char param_2)
{
	char local_1008[4096] = "";
	strcpy(local_1008, param_1.c_str());
	for (int var1 = 0; local_1008[var1] != '\0'; var1++)
	{
		if (local_1008[var1] == '/' || local_1008[var1] == '\\')
		{
			local_1008[var1] = param_2;
		}
	}
	int var2 = 0;
	char* var3 = local_1008;
	for (int var4 = 0; local_1008[var4] != '\0'; var4++)
	{
		if (local_1008[var4] == param_2)
		{
			var2++;
		}
		else
		{
			var2 = 0;
		}
		if (var2 < 2)
		{
			*var3++ = local_1008[var4];
		}
	}
	*var3 = '\0';
	return local_1008;
}

// FUNCTION: SADX 0x0092cd20
std::string Magic::Base::Path::Normalize(const std::string& param_1)
{
	param_1.find(':');
	return NormalizeSlash(param_1, '\\');
}
