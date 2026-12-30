#include "decls.h"
#include "../advertise.h"

// FUNCTION: SADX 0x00419350
void FUN_00419350(const std::string& param_1, Magic::Base::FileTree_t* param_2)
{
	std::string local_30 = Magic::Base::Path::Normalize(param_1);
	Magic::Base::Directory::GetFileTree(local_30, param_2);
}

// FUNCTION: SADX 0x004193d0
std::string FUN_004193d0()
{
	return Magic::Base::Directory::GetCurrentModuleDirectory();
}

// FUNCTION: SADX 0x004193f0
void FUN_004193f0(const std::string& param_1)
{
	std::string local_30 = Magic::Base::Path::Normalize(param_1);
	Magic::Base::Directory::SetCurrentWorkingDirectory(local_30);
}

// FUNCTION: SADX 0x00419470
int FUN_00419470(const std::string& param_1)
{
	std::string local_30 = Magic::Base::Path::Normalize(param_1);
	return Magic::Base::Directory::GetSpecifiedFileAttributes(local_30);
}

// FUNCTION: SADX 0x004194f0
bool FUN_004194f0(const std::string& param_1)
{
	std::string local_30 = Magic::Base::Path::Normalize(param_1);
	return Magic::Base::Directory::Create(local_30);
}
