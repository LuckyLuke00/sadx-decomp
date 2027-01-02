#include "decls.h"
#include "advertise.h"

extern struct obj *DAT_019df328[];
extern struct obj *DAT_01944560[];
extern struct obj *DAT_01849de0[];
extern struct obj *DAT_01a18e48[];
extern struct _OBJ_LANDTABLE *DAT_018db950[];
extern struct obj *DAT_018db6a8[];
extern struct NJS_MOTION *DAT_018db69c[];
extern struct NJS_MODEL *DAT_018db640[];
extern struct NJS_ACTION *DAT_018db5b0[];
extern struct NJS_TEXLIST *DAT_018db8a8[];

// FUNCTION: SADX 0x00404190
Adv02Models::Adv02Models()
{
}

// FOLD: the game's link folded this copy into the one of bosschaos0models_getdataaddress.cpp (0x004045b0).
Adv02Models::~Adv02Models()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x004041a0
void* Adv02Models::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "___ADV02MR00_OBJECTS")
	{
		return DAT_019df328;
	}
	if (param_1 == "___ADV02MR01_OBJECTS")
	{
		return DAT_01944560;
	}
	if (param_1 == "___ADV02MR02_OBJECTS")
	{
		return DAT_01849de0;
	}
	if (param_1 == "___ADV02MR03_OBJECTS")
	{
		return DAT_01a18e48;
	}
	if (param_1 == "___LANDTABLEMR")
	{
		return DAT_018db950;
	}
	if (param_1 == "___ADV02_OBJECTS")
	{
		return DAT_018db6a8;
	}
	if (param_1 == "___ADV02_MOTIONS")
	{
		return DAT_018db69c;
	}
	if (param_1 == "___ADV02_MODELS")
	{
		return DAT_018db640;
	}
	if (param_1 == "___ADV02_ACTIONS")
	{
		return DAT_018db5b0;
	}
	if (param_1 == "___ADV02_TEXLISTS")
	{
		return DAT_018db8a8;
	}
	return NULL;
}
