#include "decls.h"
#include <stdio.h>
#include <stdarg.h>
extern float DAT_05ad95e4;
extern void *DAT_05ad95e8;
extern void gjPrintInit(void *,unsigned long,unsigned long);
extern int DAT_05ad95ec;

// FUNCTION: SADX 0x00423e60
void njInitPrint(unsigned long *param_1, unsigned long param_2, unsigned long param_3)
{
	DAT_05ad95e4 = 8.0f;
	DAT_05ad95ec = 0xffbfbfbf;
	DAT_05ad95e8 = syMalloc(0x1000);
	gjPrintInit(DAT_05ad95e8, 0x80, 0x800);
}

// FUNCTION: SADX 0x00423ea0
void njExitPrint(void)
{
	gjPrintExit();
}

// FUNCTION: SADX 0x00423eb0
void njPrintSize(unsigned short param_1)
{
	DAT_05ad95e4 = (float)param_1;
}

// FUNCTION: SADX 0x00423ed0
void njPrintColor(Uint32 param_1)
{
	DAT_05ad95ec = param_1;
}

// FUNCTION: SADX 0x00423ee0
void njPrintC(Int param_1, const char *param_2)
{
	struct GJS_PRINTBUF var1;

	var1.field_0x0 = (short)(param_1 >> 16) * DAT_05ad95e4;
	var1.field_0x2 = (short)param_1 * DAT_05ad95e4;
	var1.field_0x4 = DAT_05ad95e4;
	var1.field_0x8 = DAT_05ad95ec;
	var1.field_0xc = (char *)param_2;
	gjPrint(&var1);
}

// FUNCTION: SADX 0x00423f70
void njPrintD(Int param_1, Int param_2, Int param_3)
{
	struct GJS_PRINTBUF var1;
	char var2[128];
	char var3[] = "%00d";

	if (param_3 > 9)
	{
		param_3 = 9;
	}
	var3[2] += param_3;
	sprintf(var2, var3, param_2);
	var1.field_0x0 = (short)(param_1 >> 16) * DAT_05ad95e4;
	var1.field_0x2 = (short)param_1 * DAT_05ad95e4;
	var1.field_0x4 = DAT_05ad95e4;
	var1.field_0x8 = DAT_05ad95ec;
	var1.field_0xc = var2;
	gjPrint(&var1);
}

// FUNCTION: SADX 0x00424080
void njPrintH(Int param_1, Uint32 param_2, Int param_3)
{
	char var1[128];
	char var2[] = "%00x";

	if (param_3 > 9)
	{
		param_3 = 9;
	}
	var2[2] += param_3;
	sprintf(var1, var2, param_2);
}

// FUNCTION: SADX 0x004240e0
void njPrintF(Int param_1, Float param_2, Int param_3)
{
	char var1[128];
	char var2[] = "%00f";

	if (param_3 > 9)
	{
		param_3 = 9;
	}
	var2[2] += param_3;
	sprintf(var1, var2, param_2);
}

// FUNCTION: SADX 0x00424150
void njPrint(Int param_1, const char *param_2, ...)
{
	struct GJS_PRINTBUF var1;
	char var2[1024];
	va_list var3;

	va_start(var3, param_2);
	vsprintf(var2, param_2, var3);
	var1.field_0x0 = (short)(param_1 >> 16) * DAT_05ad95e4;
	var1.field_0x2 = (short)param_1 * DAT_05ad95e4;
	var1.field_0x4 = DAT_05ad95e4;
	var1.field_0x8 = DAT_05ad95ec;
	var1.field_0xc = var2;
	gjPrint(&var1);
}
