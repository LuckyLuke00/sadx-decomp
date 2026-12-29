#include "decls.h"
extern int DAT_00a5a974;
void FUN_00907d40();

class TGameGearTask
{
protected:
	static struct NJS_TEXLIST GGTexList;

public:
	static struct NJS_TEXLIST *FUN_009094c0();
};

// GLOBAL: SADX 0x060ee5a0
struct NJS_TEXLIST TGameGearTask::GGTexList;

// FUNCTION: SADX 0x009094c0
struct NJS_TEXLIST *TGameGearTask::FUN_009094c0()
{
	return &GGTexList;
}

// FUNCTION: SADX 0x009096d0
void __fastcall FUN_009096d0(int *param_1)
{
	*param_1 = (int)&DAT_00a5a974;
	FUN_00907d40();
}

#pragma optimize("", off)
// STUB: SADX 0x009097a0
void __fastcall FUN_009097a0(int param_1)
{
}
#pragma optimize("", on)

#pragma optimize("", off)
// STUB: SADX 0x00909810
void __fastcall FUN_00909810(int param_1)
{
}
#pragma optimize("", on)

// FUNCTION: SADX 0x00909e30
void __fastcall FUN_00909e30(int param_1)
{
	if (*(int *)(param_1 + 0x24) != 0)
	{
		FUN_009097a0(*(int *)(param_1 + 0x24));
		return;
	}
}

// FUNCTION: SADX 0x00909e50
void __fastcall FUN_00909e50(int param_1)
{
	if (*(int *)(param_1 + 0x24) != 0)
	{
		FUN_00909810(*(int *)(param_1 + 0x24));
		return;
	}
}
