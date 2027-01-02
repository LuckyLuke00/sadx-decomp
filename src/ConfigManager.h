#pragma once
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

struct FUN_0040e8f0_3
{
	int field_0x0;
	int field_0x4;
	char field_0x8[0x43c];
};

struct FUN_0040e8f0_0
{
	FUN_0040e8f0_0();
	std::vector<FUN_0040e8f0_3> field_0x0;
	FUN_0040e8f0_1 field_0x10;
	FUN_0040e8f0_2 field_0x104;
	int field_0x114;
};

extern struct FUN_0040e8f0_0 DAT_05ab15b0;

struct FUN_0040edc0_0;

// VTABLE: SADX 0x00a5d484
class ConfigManager
{
public:
	static ConfigManager *FUN_0040efd0();
	ConfigManager() : field_0x4(false), field_0x120(false)
	{
	}
	virtual ~ConfigManager()
	{
	}
	bool FUN_0040f070();
	void FUN_0040f080();
	int FUN_00410b80();
	bool FUN_00410bf0();
	void FUN_004111b0();
	// PLACEHOLDER: UNKNOWN_GET_DISPLAY_INLINE: the range-checked getter of the chosen display entry, which the exe holds only expanded in its caller.
	const FUN_0040e8f0_3 *UNKNOWN_GET_DISPLAY_INLINE() const
	{
		if (DAT_05ab15b0.field_0x114 >= 0 && DAT_05ab15b0.field_0x114 < (int)DAT_05ab15b0.field_0x0.size())
		{
			return &DAT_05ab15b0.field_0x0[DAT_05ab15b0.field_0x114];
		}
		return NULL;
	}
	bool field_0x4;
	FUN_0040e8f0_0 field_0x8;
	bool field_0x120;
};
