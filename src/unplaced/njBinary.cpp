#include "decls.h"

// FUNCTION: SADX 0x004314b0
Sint8 *njOpenBinary(const char *fname)
{
	GDFS var1;
	Sint32 var2;
	Sint8 *var3;

	var1 = gdFsOpen(fname, NULL);
	if (var1 == NULL)
	{
		return NULL;
	}
	if (gdFsGetFileSctSize(var1, &var2) != 1)
	{
		gdFsClose(var1);
		return NULL;
	}
	var3 = (Sint8 *)syMalloc(var2 * 2048 + 8);
	if (var3 == NULL)
	{
		gdFsClose(var1);
		return NULL;
	}
	if (gdFsRead(var1, var2, var3) != 0)
	{
		syFree(var3);
		gdFsClose(var1);
		return NULL;
	}
	gdFsClose(var1);
	return var3;
}

// FUNCTION: SADX 0x00431550
void njCloseBinary(Sint8 *wbuff)
{
	syFree(wbuff);
}
