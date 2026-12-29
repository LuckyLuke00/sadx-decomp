#include "decls.h"
extern void *PrsBuffer;

// FUNCTION: SADX 0x007f2250
void MainBGM_Stop()
{
	EndAdvaBGM();
}

#pragma optimize("", off)
// STUB: SADX 0x007f2260
long Expand2(void *src, void *dest)
{
	return (long)0;
}
#pragma optimize("", on)

// FUNCTION: SADX 0x007f2340
void GG_Initialize()
{
	PrsBuffer = syMalloc(0x100200);
}

// FUNCTION: SADX 0x007f2360
void GG_Finalize()
{
	if (PrsBuffer)
	{
		syFree(PrsBuffer);
		PrsBuffer = 0;
	}
}

// FUNCTION: SADX 0x007f2380
void *LoadPrsMallocFile(const char *filename, long *GG_Size)
{
	void *var1;

	var1 = syMalloc(__GetFileSize(filename));
	LoadFile((char *)filename, var1);
	*GG_Size = Expand2(var1, PrsBuffer);
	syFree(var1);
	return PrsBuffer;
}
