#include "decls.h"
extern void (*DAT_05ad9ad0[16])(void);

// FUNCTION: SADX 0x00430ca0
void stHWVSyncInit(void)
{
	int var1;

	for (var1 = 0; var1 < 16; var1++)
	{
		DAT_05ad9ad0[var1] = NULL;
	}
}

// FUNCTION: SADX 0x00430d00
void stHWVSyncServer(void)
{
	int var1;

	for (var1 = 0; var1 != 16; var1++)
	{
		if (DAT_05ad9ad0[var1] != NULL)
		{
			DAT_05ad9ad0[var1]();
		}
	}
}

// FUNCTION: SADX 0x00430d20
void FUN_00430d20(void (*param_1)(void))
{
	int var1;

	for (var1 = 0; var1 != 16; var1++)
	{
		if (DAT_05ad9ad0[var1] == param_1)
		{
			return;
		}
	}
	for (var1 = 0; var1 != 16; var1++)
	{
		if (DAT_05ad9ad0[var1] == NULL)
		{
			DAT_05ad9ad0[var1] = param_1;
			return;
		}
	}
}

// FUNCTION: SADX 0x00430d60
void stHWVSyncServerDelete(void (*param_1)(void))
{
	int var1;

	for (var1 = 0; var1 != 16; var1++)
	{
		if (DAT_05ad9ad0[var1] == param_1)
		{
			DAT_05ad9ad0[var1] = NULL;
		}
	}
}
