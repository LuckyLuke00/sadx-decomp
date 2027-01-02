#include "decls.h"
#include "../../../advertise.h"

extern struct _OBJ_LANDTABLE DAT_01c407b0;
extern struct obj *DAT_01c407e8[];
extern union NJS_COLOR *DAT_01c407d8[];
extern struct NJS_TEXLIST DAT_01c40ba4;

// FUNCTION: SADX 0x004049e0
ChaoStgGarden02MR_Night::ChaoStgGarden02MR_Night()
{
}

// FOLD: the game's link folded this copy into the one of bosschaos0models_getdataaddress.cpp (0x004045b0).
ChaoStgGarden02MR_Night::~ChaoStgGarden02MR_Night()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x004049f0
void* ChaoStgGarden02MR_Night::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "objLandTableGarden02_Night")
	{
		return &DAT_01c407b0;
	}
	if (param_1 == "stg_garden02_mr_objects")
	{
		return DAT_01c407e8;
	}
	if (param_1 == "stg_garden02_mr_vertuvs")
	{
		return DAT_01c407d8;
	}
	if (param_1 == "texlist_garden02mr_night")
	{
		return &DAT_01c40ba4;
	}
	return NULL;
}
