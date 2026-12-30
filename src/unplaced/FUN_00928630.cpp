#include "decls.h"
#include <stdio.h>
#include <windows.h>
#include "../advertise.h"

// STUB: SADX 0x00928630
bool Magic::Base::File::Seek(long param_1, int param_2)
{
	return (int)0;
}

// STUB: SADX 0x00928680
int __fastcall FUN_00928680(int *param_1, int param_2, void *param_3, int param_4, int *param_5)
{
	return (int)0;
}

// STUB: SADX 0x009286c0
bool Magic::Base::File::Read(void *param_1, unsigned long param_2, unsigned long *param_3)
{
	return (int)0;
}

// STUB: SADX 0x00928700
int FUN_00928700(FILE **param_1)
{
	return (int)0;
}

// FUNCTION: SADX 0x00928720
int FUN_00928720(void *param_1)
{
	return (int)(DeleteFileA((LPCSTR)(*(void **)((char *)param_1 + 0x14) >= (void *)0x10 ? *(void **)param_1 : param_1)) != 0);
}

// FUNCTION: SADX 0x00928740
Magic::Base::File::~File()
{
	FileImpl *var1 = m_pFile;
	if (var1 != 0)
	{
		FILE *var2 = var1->m_pFile;
		if (var2 != 0)
		{
			fclose(var2);
			var1->m_pFile = 0;
		}
		operator delete(var1);
	}
}

#pragma optimize("", off)
// STUB: SADX 0x00928790
Magic::Base::File::File()
{
}
#pragma optimize("", on)

// STUB: SADX 0x00928810
bool Magic::Base::File::Open(const std::string& param_1, int param_2)
{
	return false;
}
