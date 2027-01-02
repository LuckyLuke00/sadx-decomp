#include "decls.h"
#include "advertise.h"

extern struct _OBJ_LANDTABLE DAT_01c12038;
extern struct obj *DAT_01c12070[];
extern union NJS_COLOR *DAT_01c12060[];
extern struct NJS_TEXLIST DAT_01c1242c;

// FUNCTION: SADX 0x00404890
ChaoStgGarden02MR_Evening::ChaoStgGarden02MR_Evening()
{
}

// FOLD: the game's link folded this copy into the one of bosschaos0models_getdataaddress.cpp (0x004045b0).
ChaoStgGarden02MR_Evening::~ChaoStgGarden02MR_Evening()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x004048a0
void* ChaoStgGarden02MR_Evening::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "objLandTableGarden02_Evening")
	{
		return &DAT_01c12038;
	}
	if (param_1 == "stg_garden02_mr_objects")
	{
		return DAT_01c12070;
	}
	if (param_1 == "stg_garden02_mr_vertuvs")
	{
		return DAT_01c12060;
	}
	if (param_1 == "texlist_garden02mr_evening")
	{
		return &DAT_01c1242c;
	}
	return NULL;
}
