#include "decls.h"
#include "advertise.h"

extern struct obj *DAT_0131ec88[];
extern struct obj *DAT_01203860[];
extern struct obj *DAT_012a8090[];
extern struct obj *DAT_013a1160[];
extern struct obj *DAT_013d5048[];
extern struct obj *DAT_01284cf8[];
extern struct NJS_TEXLIST *DAT_0131f0c8[];
extern struct _OBJ_LANDTABLE *DAT_0131f0b0[];
extern struct NJS_MOTION *DAT_0127bb00[];
extern struct obj *DAT_0127ba98[];

// FUNCTION: SADX 0x004039a0
Adv00Models::Adv00Models()
{
}

// FOLD: the game's link folded this copy into the one of bosschaos0models_getdataaddress.cpp (0x004045b0).
Adv00Models::~Adv00Models()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x004039b0
void* Adv00Models::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "___ADV00SS00_OBJECTS")
	{
		return DAT_0131ec88;
	}
	if (param_1 == "___ADV00SS01_OBJECTS")
	{
		return DAT_01203860;
	}
	if (param_1 == "___ADV00SS02_OBJECTS")
	{
		return DAT_012a8090;
	}
	if (param_1 == "___ADV00SS03_OBJECTS")
	{
		return DAT_013a1160;
	}
	if (param_1 == "___ADV00SS04_OBJECTS")
	{
		return DAT_013d5048;
	}
	if (param_1 == "___ADV00SS05_OBJECTS")
	{
		return DAT_01284cf8;
	}
	if (param_1 == "___ADV00_TEXLISTS")
	{
		return DAT_0131f0c8;
	}
	if (param_1 == "___LANDTABLESS")
	{
		return DAT_0131f0b0;
	}
	if (param_1 == "___MODEL_SS_PEOPLE_MOTIONS")
	{
		return DAT_0127bb00;
	}
	if (param_1 == "___MODEL_SS_PEOPLE_OBJECTS")
	{
		return DAT_0127ba98;
	}
	return NULL;
}
