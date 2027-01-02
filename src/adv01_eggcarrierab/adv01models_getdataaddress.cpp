#include "decls.h"
#include "../advertise.h"

void FUN_004192a0(int param_1);
void FUN_004192f0(int param_1);
extern struct obj *DAT_01586620[];
extern struct obj *DAT_01764e00[];
extern struct obj *DAT_016eaed8[];
extern struct obj *DAT_0170ed70[];
extern struct obj *DAT_016b65c0[];
extern struct obj *DAT_0162f460[];
extern struct NJS_ACTION *DAT_015f3190[];
extern struct NJS_CACTION *DAT_015f31fc[];
extern struct NJS_MODEL *DAT_015f3150[];
extern struct NJS_MOTION *DAT_015f31f4[];
extern struct obj *DAT_015f3020[];
extern struct NJS_POINT3 *DAT_015f314c[];
extern struct NJS_TEXLIST *DAT_015f3200[];
extern struct _OBJ_LANDTABLE *DAT_01764fc0[];

// FUNCTION: SADX 0x00403ed0
Adv01models::Adv01models()
{
}

// FOLD: the game's link folded this copy into the one of bosschaos0models_getdataaddress.cpp (0x004045b0).
Adv01models::~Adv01models()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x00403ee0
void* Adv01models::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "SetClip_EC00")
	{
		return FUN_004192a0;
	}
	if (param_1 == "SetClip_EC01")
	{
		return FUN_004192f0;
	}
	if (param_1 == "___ADV01EC00_OBJECTS")
	{
		return DAT_01586620;
	}
	if (param_1 == "___ADV01EC01_OBJECTS")
	{
		return DAT_01764e00;
	}
	if (param_1 == "___ADV01EC02_OBJECTS")
	{
		return DAT_016eaed8;
	}
	if (param_1 == "___ADV01EC03_OBJECTS")
	{
		return DAT_0170ed70;
	}
	if (param_1 == "___ADV01EC04_OBJECTS")
	{
		return DAT_016b65c0;
	}
	if (param_1 == "___ADV01EC05_OBJECTS")
	{
		return DAT_0162f460;
	}
	if (param_1 == "___ADV01_ACTIONS")
	{
		return DAT_015f3190;
	}
	if (param_1 == "___ADV01_CACTIONS")
	{
		return DAT_015f31fc;
	}
	if (param_1 == "___ADV01_MODELS")
	{
		return DAT_015f3150;
	}
	if (param_1 == "___ADV01_MOTIONS")
	{
		return DAT_015f31f4;
	}
	if (param_1 == "___ADV01_OBJECTS")
	{
		return DAT_015f3020;
	}
	if (param_1 == "___ADV01_POINTS")
	{
		return DAT_015f314c;
	}
	if (param_1 == "___ADV01_TEXLISTS")
	{
		return DAT_015f3200;
	}
	if (param_1 == "___LANDTABLEEC")
	{
		return DAT_01764fc0;
	}
	return NULL;
}
