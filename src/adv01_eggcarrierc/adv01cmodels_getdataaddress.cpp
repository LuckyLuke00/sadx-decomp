#include "decls.h"
#include "../advertise.h"

void FUN_00419240(int param_1);
extern struct NJS_ACTION *DAT_0142c848[];
extern struct NJS_CACTION *DAT_0142c7bc[];
extern struct NJS_MODEL *DAT_0142c7c0[];
extern struct NJS_MOTION *DAT_0142c7a0[];
extern struct obj *DAT_0142c6d8[];
extern struct NJS_TEXLIST *DAT_0142c8a8[];
extern struct obj *DAT_01461d60[];
extern struct obj *DAT_014b0420[];
extern struct obj *DAT_01441780[];
extern struct obj *DAT_014d7a58[];
extern struct obj *DAT_0150e060[];
extern struct obj *DAT_014e2a28[];
extern struct _OBJ_LANDTABLE *DAT_0150e180[];

// FUNCTION: SADX 0x00403c50
Adv01Cmodels::Adv01Cmodels()
{
}

// FOLD: the game's link folded this copy into the one of bosschaos0models_getdataaddress.cpp (0x004045b0).
Adv01Cmodels::~Adv01Cmodels()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x00403c60
void* Adv01Cmodels::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "SetClip_EC31")
	{
		return FUN_00419240;
	}
	if (param_1 == "___ADV01C_ACTIONS")
	{
		return DAT_0142c848;
	}
	if (param_1 == "___ADV01C_CACTIONS")
	{
		return DAT_0142c7bc;
	}
	if (param_1 == "___ADV01C_MODELS")
	{
		return DAT_0142c7c0;
	}
	if (param_1 == "___ADV01C_MOTIONS")
	{
		return DAT_0142c7a0;
	}
	if (param_1 == "___ADV01C_OBJECTS")
	{
		return DAT_0142c6d8;
	}
	if (param_1 == "___ADV01C_TEXLISTS")
	{
		return DAT_0142c8a8;
	}
	if (param_1 == "___ADV01EC30_OBJECTS")
	{
		return DAT_01461d60;
	}
	if (param_1 == "___ADV01EC31_OBJECTS")
	{
		return DAT_014b0420;
	}
	if (param_1 == "___ADV01EC32_OBJECTS")
	{
		return DAT_01441780;
	}
	if (param_1 == "___ADV01EC33_OBJECTS")
	{
		return DAT_014d7a58;
	}
	if (param_1 == "___ADV01EC34_OBJECTS")
	{
		return DAT_0150e060;
	}
	if (param_1 == "___ADV01EC35_OBJECTS")
	{
		return DAT_014e2a28;
	}
	if (param_1 == "___LANDTABLEEC")
	{
		return DAT_0150e180;
	}
	return NULL;
}
