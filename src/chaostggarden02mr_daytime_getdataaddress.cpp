#include "decls.h"
#include "advertise.h"

extern struct _OBJ_LANDTABLE DAT_01be38c0;
extern struct obj *DAT_01c10ff8[];
extern union NJS_COLOR *DAT_01c10fe8[];
extern struct NJS_TEXLIST DAT_01be3b04;

// FUNCTION: SADX 0x00404740
ChaoStgGarden02MR_Daytime::ChaoStgGarden02MR_Daytime()
{
}

// FOLD: the game's link folded this copy into the one of bosschaos0models_getdataaddress.cpp (0x004045b0).
ChaoStgGarden02MR_Daytime::~ChaoStgGarden02MR_Daytime()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x00404750
void* ChaoStgGarden02MR_Daytime::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "objLandTableGarden02_Daytime")
	{
		return &DAT_01be38c0;
	}
	if (param_1 == "stg_garden02_mr_objects")
	{
		return DAT_01c10ff8;
	}
	if (param_1 == "stg_garden02_mr_vertuvs")
	{
		return DAT_01c10fe8;
	}
	if (param_1 == "texlist_garden02mr_daytime")
	{
		return &DAT_01be3b04;
	}
	return NULL;
}
