#include "decls.h"
#include <windows.h>
extern int DAT_05ad95b8;
extern int DAT_05ad95bc;
extern int DAT_05ad95c0;
extern int DAT_05ad95c8;
extern __int64 DAT_05ad95cc;
extern int DAT_05ad95d4;
extern int DAT_05ad95c4;
extern int DAT_05ad95d8;

// FUNCTION: SADX 0x00423060
void syTmrInit(void)
{
	DAT_05ad95d8 = 0;
	DAT_05ad95b8 = 0;
	DAT_05ad95bc = 0;
	DAT_05ad95c4 = 0;
	DAT_05ad95c8 = 0;
	QueryPerformanceFrequency((LARGE_INTEGER *)&DAT_05ad95cc);
	DAT_05ad95c0 = 0;
	DAT_05ad95d4 = 0;
}

// FUNCTION: SADX 0x004230a0
Uint32 syTmrGetCount(void)
{
	__int64 var1;

	QueryPerformanceCounter((LARGE_INTEGER *)&var1);
	var1 = var1 * 1000000 / DAT_05ad95cc;
	return (Uint32)var1;
}

// FUNCTION: SADX 0x004230e0
Uint32 syTmrDiffCount(Uint32 count1, Uint32 count2)
{
	if (count1 > count2)
	{
		return 0xffffffff - count1 + count2 + 1;
	}
	return count2 - count1;
}

// FUNCTION: SADX 0x004230f0
int FUN_004230f0(int param_1)
{
	return param_1;
}

// FUNCTION: SADX 0x00423100
void syTmrGenStart(void)
{
	DAT_05ad95d8 = 1;
	QueryPerformanceCounter((LARGE_INTEGER *)&DAT_05ad95b8);
}

// FUNCTION: SADX 0x00423120
void syTmrGenStop(void)
{
	DAT_05ad95d8 = 0;
	QueryPerformanceCounter((LARGE_INTEGER *)&DAT_05ad95c4);
}
