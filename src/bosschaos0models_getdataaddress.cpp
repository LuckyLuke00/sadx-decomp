#include "decls.h"
#include "advertise.h"

extern struct obj *DAT_01b9c8d8[];
extern struct NJS_ACTION *DAT_01be2920[];
extern struct obj *DAT_01be2970[];
extern struct NJS_TEXLIST *DAT_01be2a10[];
extern struct _OBJ_LANDTABLE *DAT_01b8174c[];

// FUNCTION: SADX 0x00404580
BossChaos0Models::BossChaos0Models()
{
}

// FUNCTION: SADX 0x004045b0
BossChaos0Models::~BossChaos0Models()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x004045c0
void* BossChaos0Models::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "___BOSSCHAOS0LAND_OBJECTS")
	{
		return DAT_01b9c8d8;
	}
	if (param_1 == "___BOSSCHAOS0_ACTIONS")
	{
		return DAT_01be2920;
	}
	if (param_1 == "___BOSSCHAOS0_OBJECTS")
	{
		return DAT_01be2970;
	}
	if (param_1 == "___BOSSCHAOS0_TEXLISTS")
	{
		return DAT_01be2a10;
	}
	if (param_1 == "___LANDTABLEBOSSCHAOS0")
	{
		return DAT_01b8174c;
	}
	return NULL;
}
