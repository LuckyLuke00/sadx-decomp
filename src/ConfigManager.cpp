#include "decls.h"
#include <windows.h>
#include "advertise.h"
#include "ConfigManager.h"

struct FUN_00412290_0 *FUN_00412260(int param_1);
char *FUN_00413e90(int param_1, int *param_2, int param_3, struct _GUID param_4, int param_5);
bool FUN_0040f160();
bool FUN_0040f9d0();
bool FUN_004101c0(struct FUN_0040e8f0_0 *param_1);

// GLOBAL: SADX 0x062993e0
static struct _GUID DAT_062993e0;

// GLOBAL: SADX 0x05a42f58
static struct _GUID DAT_05a42f58 = { 0x11111111, 0x1111, 0x1111, { 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11 } };

// GLOBAL: SADX 0x05a42f78
FUN_0040edc0_0 DAT_05a42f78[11] = {
	{ 5, 9, 0 },
	{ 1, 1, -1 },
	{ 1, 1, 1 },
	{ 1, 0, -1 },
	{ 1, 0, 1 },
	{ 5, 2, 0 },
	{ 5, 3, 0 },
	{ 5, 0, 0 },
	{ 5, 1, 0 },
	{ 5, 6, 0 },
	{ 5, 4, 0 }
};

// GLOBAL: SADX 0x05a43000
FUN_0040edc0_0 DAT_05a43000[11] = {
	{ 5, 4, 0 },
	{ 1, 1, -1 },
	{ 1, 1, 1 },
	{ 1, 0, -1 },
	{ 1, 0, 1 },
	{ 5, 0, 0 },
	{ 5, 1, 0 },
	{ 5, 2, 0 },
	{ 5, 3, 0 },
	{ 5, 9, 0 },
	{ 5, 8, 0 }
};

// GLOBAL: SADX 0x05a43088
FUN_0040edc0_0 DAT_05a43088[11] = {
	{ 5, 28, 0 },
	{ 5, 200, 0 },
	{ 5, 208, 0 },
	{ 5, 203, 0 },
	{ 5, 205, 0 },
	{ 5, 31, 0 },
	{ 5, 32, 0 },
	{ 5, 30, 0 },
	{ 5, 17, 0 },
	{ 5, 16, 0 },
	{ 5, 18, 0 }
};

// GLOBAL: SADX 0x05ab15b0
struct FUN_0040e8f0_0 DAT_05ab15b0;

// GLOBAL: SADX 0x05ab16d8
FUN_00412290_0 DAT_05ab16d8[44] = {
	{ 30, 30, 5, 0 },
	{ 30, 30, 6, 1 },
	{ 30, 30, 7, 2 },
	{ 30, 30, 8, 3 },
	{ 30, 30, 9, 11 },
	{ 30, 30, 10, 10 },
	{ 30, 30, 0, 4 },
	{ 30, 30, 1, 6 },
	{ 30, 30, 2, 7 },
	{ 30, 30, 3, 8 },
	{ 30, 30, 4, 9 },
	{ 16, 16, 5, 12 },
	{ 16, 16, 6, 13 },
	{ 16, 16, 7, 14 },
	{ 16, 16, 8, 15 },
	{ 16, 16, 9, 23 },
	{ 16, 16, 10, 22 },
	{ 16, 16, 0, 16 },
	{ 16, 16, 1, 18 },
	{ 16, 16, 2, 19 },
	{ 16, 16, 3, 20 },
	{ 16, 16, 4, 21 },
	{ 70, 70, 5, 24 },
	{ 70, 70, 6, 25 },
	{ 70, 70, 7, 26 },
	{ 70, 70, 8, 27 },
	{ 70, 70, 9, 35 },
	{ 70, 70, 10, 34 },
	{ 70, 70, 0, 28 },
	{ 70, 70, 1, 30 },
	{ 70, 70, 2, 31 },
	{ 70, 70, 3, 32 },
	{ 70, 70, 4, 33 },
	{ 23, 23, 5, 36 },
	{ 23, 23, 6, 37 },
	{ 23, 23, 7, 38 },
	{ 23, 23, 8, 39 },
	{ 23, 23, 9, 47 },
	{ 23, 23, 10, 46 },
	{ 23, 23, 0, 40 },
	{ 23, 23, 1, 42 },
	{ 23, 23, 2, 43 },
	{ 23, 23, 3, 44 },
	{ 23, 23, 4, 45 }
};

// DIFF: code: the original has one unsigned compare for the second parameter and a smaller frame; the source form is not known yet.
// FUNCTION: SADX 0x0040edc0
struct FUN_0040edc0_0 *FUN_0040edc0_2::FUN_0040edc0(struct _GUID param_1, int param_2, int param_3)
{
	for (unsigned int var1 = 0; var1 < field_0x0.size(); var1++)
	{
		if (field_0x0[var1].field_0x0 == param_1 && (param_2 == 0 || param_2 == 1) && param_3 >= 0 && param_3 < 11)
		{
			return &field_0x0[var1].field_0x10[param_2 * 11 + param_3];
		}
	}
	if (param_1 == DAT_062993e0)
	{
		return &DAT_05a43088[param_2 * 11 + param_3];
	}
	if (param_1 == DAT_05a42f58)
	{
		return &DAT_05a43000[param_2 * 11 + param_3];
	}
	return &DAT_05a42f78[param_2 * 11 + param_3];
}

// FUNCTION: SADX 0x0040efd0
ConfigManager *ConfigManager::FUN_0040efd0()
{
	// GLOBAL: SADX 0x0629c32c
	// $S1

	// GLOBAL: SADX 0x0629c208
	static ConfigManager DAT_0629c208;

	return &DAT_0629c208;
}

// DIFF: code: a callee is still a stub, so the compiler sets up the calls in another way.
// FUNCTION: SADX 0x0040f070
bool ConfigManager::FUN_0040f070()
{
	FUN_00410b80();
	return false;
}

// FUNCTION: SADX 0x0040f080
void ConfigManager::FUN_0040f080()
{
	for (int var1 = 0; var1 < 48; var1++)
	{
		FUN_00412290_0 *var2 = FUN_00412260(var1);

		if (var2 != NULL)
		{
			if (var2->field_0x10 != NULL)
			{
				delete var2->field_0x10;
				var2->field_0x10 = NULL;
			}
			if (var2->field_0x18 != NULL)
			{
				delete var2->field_0x18;
				var2->field_0x18 = NULL;
			}
			for (unsigned int var3 = 0; var3 < var2->field_0x20.size(); var3++)
			{
				if (var2->field_0x20[var3].field_0x0 != NULL)
				{
					delete var2->field_0x20[var3].field_0x0;
					var2->field_0x20[var3].field_0x0 = NULL;
				}
			}
		}
	}
}

#pragma optimize("", off)
// STUB: SADX 0x0040f160
bool FUN_0040f160()
{
	return false;
}
#pragma optimize("", on)

#pragma optimize("", off)
// STUB: SADX 0x0040f9d0
bool FUN_0040f9d0()
{
	return false;
}
#pragma optimize("", on)

#pragma optimize("", off)
// STUB: SADX 0x004101c0
bool FUN_004101c0(struct FUN_0040e8f0_0 *param_1)
{
	return false;
}
#pragma optimize("", on)

// DIFF: code: the callees are still stubs, so the compiler sets up the calls in another way.
// FUNCTION: SADX 0x00410b80
int ConfigManager::FUN_00410b80()
{
	bool var1 = FUN_0040f9d0();
	bool var2 = FUN_0040f160();
	bool var3 = FUN_004101c0(&DAT_05ab15b0);
	bool var4 = FUN_004101c0(&field_0x8);
	bool var5 = FUN_00410bf0();

	return var1 && var2 && var3 && var4 && var5;
}

#pragma optimize("", off)
// STUB: SADX 0x00410bf0
bool ConfigManager::FUN_00410bf0()
{
	return false;
}
#pragma optimize("", on)

// DIFF: code: the callee FUN_00413e90 is still a stub, which gets its arguments in other places.
// FUNCTION: SADX 0x004111b0
void ConfigManager::FUN_004111b0()
{
	for (int var1 = 0; var1 < 48; var1++)
	{
		FUN_00412290_0 *var2 = FUN_00412260(var1);

		if (var2 != NULL)
		{
			var2->field_0x10 = FUN_00413e90(var2->field_0x0, &var2->field_0x14, var2->field_0x4, DAT_062993e0, var2->field_0x8);
			var2->field_0x18 = FUN_00413e90(var2->field_0x0, &var2->field_0x1c, var2->field_0x4, DAT_05a42f58, var2->field_0x8);
			for (unsigned int var3 = 0; var3 < DAT_0629948c.field_0x0.size(); var3++)
			{
				if (DAT_0629948c.field_0x0[var3].field_0x0 != DAT_062993e0 && DAT_0629948c.field_0x0[var3].field_0x0 != DAT_05a42f58 && DAT_0629948c.FUN_0040edc0(DAT_0629948c.field_0x0[var3].field_0x0, 0, var2->field_0x8) != NULL)
				{
					var2->field_0x20[var3].field_0x0 = FUN_00413e90(var2->field_0x0, &var2->field_0x20[var3].field_0x14, var2->field_0x4, DAT_0629948c.field_0x0[var3].field_0x0, var2->field_0x8);
					var2->field_0x20[var3].field_0x4 = DAT_0629948c.field_0x0[var3].field_0x0;
				}
			}
		}
	}
}

// STUB: SADX 0x004115b0
void __stdcall FUN_004115b0(void *param_1)
{
}

// STUB: SADX 0x00411750
void __fastcall FUN_00411750(int *param_1)
{
}

// STUB: SADX 0x004117d0
void * __fastcall FUN_004117d0(unsigned int param_1)
{
	return (void *)0;
}

// STUB: SADX 0x00411830
void __fastcall FUN_00411830(int *param_1)
{
}

// STUB: SADX 0x00411ab0
void * __fastcall FUN_00411ab0(unsigned int param_1)
{
	return (void *)0;
}

// STUB: SADX 0x00411de0
void FUN_00411de0(char *param_1, char *param_2, char *param_3)
{
}

// STUB: SADX 0x00411e00
void FUN_00411e00(int param_1, char *param_2, const char *param_3)
{
}

// FUNCTION: SADX 0x00412260
struct FUN_00412290_0 *FUN_00412260(int param_1)
{
	for (int var1 = 0; var1 < 44; var1++)
	{
		if (DAT_05ab16d8[var1].field_0xc == param_1)
		{
			return &DAT_05ab16d8[var1];
		}
	}
	return NULL;
}
