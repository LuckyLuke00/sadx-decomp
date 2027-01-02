#include "decls.h"
#include "advertise.h"

extern struct obj *DAT_01ab2f68[];
extern struct obj *DAT_01b39ad8[];
extern struct obj *DAT_01af27f0[];
extern struct _OBJ_LANDTABLE *DAT_01a43ebc[];
extern struct obj *DAT_01a43db0[];
extern struct NJS_MOTION *DAT_01a43e84[];
extern struct NJS_ACTION *DAT_01a43e50[];
extern struct NJS_TEXLIST *DAT_01a43e94[];

// FUNCTION: SADX 0x004043a0
Adv03Models::Adv03Models()
{
}

// FOLD: the game's link folded this copy into the one of bosschaos0models_getdataaddress.cpp (0x004045b0).
Adv03Models::~Adv03Models()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x004043b0
void* Adv03Models::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "___ADV03PAST00_OBJECTS")
	{
		return DAT_01ab2f68;
	}
	if (param_1 == "___ADV03PAST01_OBJECTS")
	{
		return DAT_01b39ad8;
	}
	if (param_1 == "___ADV03PAST02_OBJECTS")
	{
		return DAT_01af27f0;
	}
	if (param_1 == "___LANDTABLEPAST")
	{
		return DAT_01a43ebc;
	}
	if (param_1 == "___ADV03_OBJECTS")
	{
		return DAT_01a43db0;
	}
	if (param_1 == "___ADV03_MOTIONS")
	{
		return DAT_01a43e84;
	}
	if (param_1 == "___ADV03_ACTIONS")
	{
		return DAT_01a43e50;
	}
	if (param_1 == "___ADV03_TEXLISTS")
	{
		return DAT_01a43e94;
	}
	return NULL;
}
