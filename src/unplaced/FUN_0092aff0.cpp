#include "decls.h"
#include "../advertise.h"

// STUB: SADX 0x0092b030
void __fastcall FUN_0092b030(int *param_1, int *param_2, int *param_3)
{
}

// STUB: SADX 0x0092b080
void __stdcall FUN_0092b080(void *param_1, int param_2)
{
}

// FUNCTION: SADX 0x0092b110
int Magic::Base::IniFile::ChkParam(const std::string& param_1, const std::string& param_2)
{
	if (param_1.empty())
	{
		return OP_PARM_ERROR;
	}
	if (param_2.empty())
	{
		return OP_PARM_ERROR;
	}
	return OP_OK;
}

// FUNCTION: SADX 0x0092b130
Magic::Base::IniFile::IniFile()
{
	blChanged = false;
}

// DIFF: code: operator+ and the map's operator[] take their arguments in other registers, since the first has another caller at 0x00929b20 that is not decompiled and the second kept the normal convention for a user that is not in the exe.
// FUNCTION: SADX 0x0092b1b0
int Magic::Base::IniFile::SetString(const std::string& section, const std::string& key, const std::string& Rntvalue)
{
	int var1;

	if (!blOpenSuccess)
	{
		var1 = OP_OPEN_FALSE;
	}
	else
	{
		var1 = ChkParam(section, key);
	}
	if (var1 == OP_OK)
	{
		std::string KeyStr = section + "&" + key;
		FileMap[KeyStr] = Rntvalue;
		blChanged = true;
		return OP_OK;
	}
	return var1;
}

// STUB: SADX 0x0092b2b0
int Magic::Base::IniFile::OpenFile(const std::string& param_1)
{
	return 0;
}

Magic::Base::IniFile::~IniFile()
{
}

// STUB: SADX 0x0092c090
int __fastcall FUN_0092c090(int param_1, int param_2)
{
	return (int)0;
}
