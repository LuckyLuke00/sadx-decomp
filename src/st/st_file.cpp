#include "decls.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "../advertise.h"

struct FUN_004353b0_0
{
	SOCFile *field_0x0;
	unsigned int field_0x4;
	int field_0x8;
	int field_0xc;
	int field_0x10;
	SOCFile *field_0x14;
	int field_0x18;
	int field_0x1c;
	unsigned int field_0x20;
	int field_0x24;
	char *field_0x28;
};

char * stGetQueryMediaDir(void);
int FUN_00430db0();
int FUN_00419470(const std::string& param_1);
void FUN_00929f20(int param_1);
void stHWVSyncServerDelete(void (*param_1)(void));

// GLOBAL: SADX 0x01c776a4
const char *DAT_01c776a4 = ":.\\";

// GLOBAL: SADX 0x05ada4a8
char DAT_05ada4a8[260];

// GLOBAL: SADX 0x05ada5ac
struct FUN_004353b0_0 *DAT_05ada5ac;

// GLOBAL: SADX 0x05ada5b0
unsigned int DAT_05ada5b0;

// FUNCTION: SADX 0x004353b0
void stInitFile(unsigned int param_1)
{
	struct FUN_004353b0_0 *var1;
	unsigned int var2;

	DAT_05ada5b0 = param_1;
	var1 = DAT_05ada5ac = (struct FUN_004353b0_0 *)_SOCMalloc(DAT_05ada5b0 * sizeof(struct FUN_004353b0_0), "..\\src\\st\\st_file.cpp", 95);
	for (var2 = 0; var2 != DAT_05ada5b0; var2++, var1++)
	{
		var1->field_0x0 = NULL;
		var1->field_0x18 = 0;
		var1->field_0xc = 0;
		var1->field_0x10 = 0;
		var1->field_0x14 = NULL;
		var1->field_0x4 = 0;
		var1->field_0x8 = 0;
		var1->field_0x1c = 0;
	}
	strcpy(DAT_05ada4a8, stGetQueryMediaDir());
}

// FUNCTION: SADX 0x00435430
int stGetFileSize(int *param_1)
{
	struct FUN_004353b0_0 *var1 = (struct FUN_004353b0_0 *)param_1;

	if (var1 != NULL && var1->field_0x0 != NULL)
	{
		return var1->field_0x1c;
	}
	return 0;
}

// FUNCTION: SADX 0x00435450
void stReadFileReq(int param_1, int param_2, int param_3, int param_4)
{
	struct FUN_004353b0_0 *var1 = (struct FUN_004353b0_0 *)param_1;

	if (var1 != NULL && param_2 != 0 && param_4 != 0)
	{
		SOCFile *var2 = var1->field_0x0;

		if (var2 != NULL)
		{
			var1->field_0x18 = 1;
			var1->field_0xc = param_3;
			var1->field_0x10 = 0;
			var1->field_0x14 = var2;
			var1->field_0x4 = 0;
			var1->field_0x8 = 0;
			if (FUN_00430db0())
			{
				unsigned long var3 = 0;

				var2->Read((void *)param_2, param_4, &var3);
				var1->field_0x18 = 0;
			}
			else
			{
				var1->field_0x20 = param_4;
				var1->field_0x24 = 0;
				var1->field_0x28 = (char *)param_2;
				var1->field_0x18 = 0;
			}
		}
	}
}

// FUNCTION: SADX 0x004354d0
void stFileServer(void)
{
	struct FUN_004353b0_0 *var1 = DAT_05ada5ac;
	unsigned int var10;

	for (var10 = 0; var10 != DAT_05ada5b0; var10++, var1++)
	{
		if (var1->field_0x18 == 1)
		{
			unsigned int var2 = var1->field_0x20 - var1->field_0x4;
			int var3 = var1->field_0xc + var1->field_0x4;
			char *var4 = var1->field_0x28 + var1->field_0x4;
			unsigned int var5 = var2 >= 0x3000 ? 0x3000 : var2;
			unsigned long var6;

			var1->field_0x0->Seek(var3, 0);
			var6 = 0;
			var1->field_0x0->Read(var4, var5, &var6);
			var1->field_0x4 += var5;
			if (var1->field_0x4 == var1->field_0x20)
			{
				SOCFile *var7 = var1->field_0x14;
				struct FUN_004353b0_0 *var8 = DAT_05ada5ac;
				unsigned int var9;

				for (var9 = 0; var9 != DAT_05ada5b0; var9++, var8++)
				{
					if (var8->field_0x0 == var7)
					{
						var8->field_0x18 = 0;
					}
				}
			}
		}
	}
}

// PLACEHOLDER: UNKNOWN_FILE_STATUS_INLINE: the original waits in a small function of its own that the compiler expands here.
static __inline int UNKNOWN_FILE_STATUS_INLINE(struct FUN_004353b0_0 *param_1)
{
	if (param_1 == NULL)
	{
		return 0;
	}
	if (FUN_00430db0())
	{
		FUN_00929f20(0);
	}
	return param_1->field_0x18;
}

// FUNCTION: SADX 0x00435590
void stReadFile(int param_1, int param_2, int param_3, int param_4)
{
	if (FUN_00430db0())
	{
		struct FUN_004353b0_0 *var1 = (struct FUN_004353b0_0 *)param_1;

		stReadFileReq(param_1, param_2, param_3, param_4);
		while (UNKNOWN_FILE_STATUS_INLINE(var1) == 1)
		{
			FUN_00929f20(-1);
		}
	}
}

// FUNCTION: SADX 0x004355f0
void stCloseFile(int param_1)
{
	struct FUN_004353b0_0 *var1 = (struct FUN_004353b0_0 *)param_1;

	if (var1->field_0x0 != NULL)
	{
		if (var1->field_0x18 == 1 && FUN_00430db0())
		{
			delete var1->field_0x0;
			var1->field_0x0 = NULL;
		}
		var1->field_0x18 = 0;
		delete var1->field_0x0;
		var1->field_0x0 = NULL;
	}
}

// FUNCTION: SADX 0x00435650
void stFinishFile(void)
{
	struct FUN_004353b0_0 *var1;
	unsigned int var2;

	stHWVSyncServerDelete(stFileServer);
	var1 = DAT_05ada5ac;
	for (var2 = 0; var2 != DAT_05ada5b0; var2++, var1++)
	{
		stCloseFile((int)var1);
	}
	_SOCFree(DAT_05ada5ac, "..\\src\\st\\st_file.cpp", 174);
	DAT_05ada5ac = NULL;
	DAT_05ada5b0 = 0;
}

// FUNCTION: SADX 0x00435700
extern "C" int stOpenFile(const char *param_1)
{
	char local_10c[260];
	struct FUN_004353b0_0 *var1 = DAT_05ada5ac;
	unsigned int var3;
	bool var2;

	FUN_00430db0();
	for (var3 = 0; var3 != DAT_05ada5b0; var3++, var1++)
	{
		if (var1->field_0x0 == NULL)
		{
			if (param_1 != NULL)
			{
				if (param_1[1] != DAT_01c776a4[0])
				{
					sprintf(local_10c, "%s%s", DAT_05ada4a8, param_1);
				}
				else
				{
					strcpy(local_10c, param_1);
				}
			}
			var1->field_0x0 = new SOCFile;
			var2 = var1->field_0x0->Open(local_10c, 1);
			if (var2 != true)
			{
				wsprintfA(local_10c, "SYSTEM_PS3\\%s", param_1);
				var2 = var1->field_0x0->Open(local_10c, 1);
				if (var2 != true)
				{
					delete var1->field_0x0;
					var1->field_0x0 = NULL;
					return 0;
				}
			}
			var1->field_0x18 = 0;
			var1->field_0x1c = var1->field_0x0->GetSize();
			return (int)var1;
		}
	}
	return 0;
}

// DIFF: code: the address one byte before DAT_05ada4a8 lies in a variable of another file, which our link puts elsewhere.
// FUNCTION: SADX 0x00435910
extern "C" void FUN_00435910(const char *param_1)
{
	char local_10c[260];

	if (param_1 != NULL && param_1[0] != DAT_01c776a4[3])
	{
		int var1;

		if (param_1[1] == DAT_01c776a4[0])
		{
			strcpy(local_10c, param_1);
		}
		else if (param_1[0] == DAT_01c776a4[2])
		{
			sprintf(local_10c, "%s%s", DAT_05ada4a8, param_1 + 1);
		}
		else if (param_1[0] == DAT_01c776a4[1] && param_1[1] == DAT_01c776a4[1])
		{
			char *var2;

			strcpy(local_10c, DAT_05ada4a8);
			local_10c[strlen(local_10c) - 1] = DAT_01c776a4[3];
			var2 = strrchr(local_10c, DAT_01c776a4[2]);
			if (var2 != NULL)
			{
				*var2 = DAT_01c776a4[3];
			}
		}
		else
		{
			sprintf(local_10c, "%s%s", DAT_05ada4a8, param_1);
		}
		var1 = FUN_00419470(local_10c);
		if (var1 != -1 && (var1 & 2))
		{
			int var3;

			strcpy(DAT_05ada4a8, local_10c);
			var3 = strlen(DAT_05ada4a8);
			if (DAT_05ada4a8[var3 - 1] != DAT_01c776a4[2])
			{
				DAT_05ada4a8[var3] = DAT_01c776a4[2];
				DAT_05ada4a8[var3 + 1] = DAT_01c776a4[3];
			}
		}
	}
}
