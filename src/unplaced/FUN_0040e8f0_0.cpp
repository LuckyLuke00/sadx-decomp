#include "decls.h"
#include <string.h>
#include <vector>

struct FUN_0040e8f0_1
{
	FUN_0040e8f0_1()
	{
		memset(this, 0, sizeof(*this));
		field_0xe8 = 80;
		field_0xec = 80;
		field_0xf0 = 80;
	}
	char field_0x0[0xe8];
	int field_0xe8;
	int field_0xec;
	int field_0xf0;
};

struct FUN_0040e8f0_2
{
	FUN_0040e8f0_2()
	{
		memset(this, 0, sizeof(*this));
		field_0x4 = 0;
	}
	int field_0x0;
	int field_0x4;
	int field_0x8;
	int field_0xc;
};

struct FUN_0040e8f0_0
{
	FUN_0040e8f0_0();
	std::vector<int> field_0x0;
	FUN_0040e8f0_1 field_0x10;
	FUN_0040e8f0_2 field_0x104;
	int field_0x114;
};

// FUNCTION: SADX 0x0040e8f0
FUN_0040e8f0_0::FUN_0040e8f0_0() : field_0x114(-1)
{
}
