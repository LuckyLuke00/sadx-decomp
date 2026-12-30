#include "decls.h"
#include "../advertise.h"
extern int DAT_00a5dd7c;

// FUNCTION: SADX 0x0091d600
int __fastcall FUN_0091d600(int param_1)
{
	int var1 = 0;
	if (*(int **)(param_1 + 0x84) != 0)
	{
		var1 = (*(int (__thiscall **)(int))(*(int *)*(int **)(param_1 + 0x84) + 4))((int)*(int **)(param_1 + 0x84));
	}
	if (*(int **)(param_1 + 0x88) != 0)
	{
		var1 += (*(int (__thiscall **)(int))(*(int *)*(int **)(param_1 + 0x88) + 4))((int)*(int **)(param_1 + 0x88));
	}
	if (*(int **)(param_1 + 0x8c) != 0)
	{
		return var1 + (*(int (__thiscall **)(int))(*(int *)*(int **)(param_1 + 0x8c) + 4))((int)*(int **)(param_1 + 0x8c));
	}
	return var1;
}

// FUNCTION: SADX 0x0091d660
char __fastcall FUN_0091d660(int param_1)
{
	if (*(int **)(param_1 + 0x84) != 0)
	{
		if (((char)(*(int (__thiscall **)(int))(*(int *)*(int **)(param_1 + 0x84) + 8))((int)*(int **)(param_1 + 0x84))) == 0)
		{
			return 0;
		}
	}
	if (*(int **)(param_1 + 0x88) != 0)
	{
		if (((char)(*(int (__thiscall **)(int))(*(int *)*(int **)(param_1 + 0x88) + 8))((int)*(int **)(param_1 + 0x88))) == 0)
		{
			return 0;
		}
	}
	if (*(int **)(param_1 + 0x8c) != 0)
	{
		if (((char)(*(int (__thiscall **)(int))(*(int *)*(int **)(param_1 + 0x8c) + 8))((int)*(int **)(param_1 + 0x8c))) == 0)
		{
			return 0;
		}
	}
	return 1;
}

// FUNCTION: SADX 0x0091d7e0
void __fastcall FUN_0091d7e0(int *param_1)
{
	*param_1 = (int)&DAT_00a5dd7c;
	((Magic::RenderCore::Resource*)param_1)->Magic::RenderCore::Resource::~Resource();
}
