#include "decls.h"
#include <stdio.h>
#include "../advertise.h"

// FUNCTION: SADX 0x009285c0
unsigned long Magic::Base::File::GetSize() const
{
	FileImpl *var1;
	long var2;
	long var3;

	var1 = m_pFile;
	if (var1->m_pFile == NULL)
		return -1;

	var2 = ftell(var1->m_pFile);
	fseek(var1->m_pFile, 0, 2);
	var3 = ftell(var1->m_pFile);
	fseek(var1->m_pFile, var2, 0);
	return var3;
}
