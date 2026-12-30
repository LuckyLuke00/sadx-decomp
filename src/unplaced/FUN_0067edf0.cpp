#include "decls.h"
#include "../advertise.h"


// FUNCTION: SADX 0x0067edf0
int SOCIniFile::OpenFile(const std::string& param_1)
{
	std::string local_30 = Magic::Base::Path::Normalize(param_1);
	return IniFile::OpenFile(local_30);
}
