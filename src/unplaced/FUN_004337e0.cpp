#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x004337e0
bool FUN_004337e0(const std::string& param_1)
{
	std::string var1 = Magic::Base::Path::Normalize(param_1);
	return Magic::Base::File::Remove(var1);
}
