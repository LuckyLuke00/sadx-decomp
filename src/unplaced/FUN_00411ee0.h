#pragma once
#include <string.h>

struct FUN_00411ee0_0
{
	FUN_00411ee0_0() : field_0x20c(0x409)
	{
		memset(field_0x2, 0, sizeof(field_0x2));
		field_0x0 = FUN_00411ee0();
	}
	~FUN_00411ee0_0()
	{
	}
	bool FUN_00411ee0();
	bool field_0x0;
	wchar_t field_0x2[260];
	unsigned int field_0x20c;
};

// PLACEHOLDER: UNKNOWN_GET_INSTANCE_INLINE: the getter of the one settings object; 0x4054a0 holds its expanded body and 0x411ee0 writes the object at its fixed address, so both files see one variable.
inline FUN_00411ee0_0 *UNKNOWN_GET_INSTANCE_INLINE()
{
	// GLOBAL: SADX 0x0629c0e8
	// `local static guard'{2}

	// GLOBAL: SADX 0x0629bed8
	static FUN_00411ee0_0 DAT_0629bed8;

	return &DAT_0629bed8;
}
