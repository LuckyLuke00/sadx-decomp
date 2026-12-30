#include "decls.h"
#include "../advertise.h"

std::string FUN_0092cd20(const std::string& param_1);

// FUNCTION: SADX 0x0067edf0
int SOCIniFile::OpenFile(const std::string& param_1)
{
	std::string local_30 = FUN_0092cd20(param_1);
	return IniFile::OpenFile(local_30);
}
