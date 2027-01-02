#include "decls.h"
#include "advertise.h"

extern struct NJS_ACTION *DAT_00a678a0[];
extern struct NJS_MODEL *DAT_00a677e8[];
extern struct NJS_MOTION *DAT_00a677fc[];
extern struct obj *DAT_00a67800[];
extern struct NJS_ACTION *DAT_00a67a10[];
extern struct NJS_MODEL *DAT_00a679f8[];
extern struct NJS_MOTION *DAT_00a67a08[];
extern struct obj *DAT_00a67b78[];
extern struct NJS_POINT3 *DAT_00a679e0[];
extern struct NJS_ACTION *DAT_00a67388[];
extern struct NJS_MATERIAL *DAT_00a67370[];
extern struct NJS_MOTION *DAT_00a672f0[];
extern struct obj *DAT_00a67300[];
extern struct NJS_ACTION *DAT_00a67188[];
extern struct NJS_MODEL *DAT_00a67000[];
extern struct NJS_MOTION *DAT_00a6705c[];
extern struct obj *DAT_00a67060[];
extern struct NJS_ACTION *DAT_00a674c0[];
extern struct NJS_MODEL *DAT_00a6768c[];
extern struct NJS_MOTION *DAT_00a67688[];
extern struct obj *DAT_00a676c8[];
extern struct NJS_ACTION *DAT_00a67db8[];
extern struct NJS_MODEL *DAT_00a67d6c[];
extern struct NJS_MOTION *DAT_00a67d94[];
extern struct obj *DAT_00a67c30[];

// FUNCTION: SADX 0x00404b30
Chrmodels::Chrmodels()
{
}

// FOLD: the game's link folded this copy into the one of bosschaos0models_getdataaddress.cpp (0x004045b0).
Chrmodels::~Chrmodels()
{
}

// DIFF: code: the compiler expands a call here that the original keeps, because our program holds less link-time code so far.
// FUNCTION: SADX 0x00404b40
void* Chrmodels::GetFuncAddress(const std::string& param_1)
{
	if (param_1 == "___AMY_ACTIONS")
	{
		return DAT_00a678a0;
	}
	if (param_1 == "___AMY_MODELS")
	{
		return DAT_00a677e8;
	}
	if (param_1 == "___AMY_MOTIONS")
	{
		return DAT_00a677fc;
	}
	if (param_1 == "___AMY_OBJECTS")
	{
		return DAT_00a67800;
	}
	if (param_1 == "___BIG_ACTIONS")
	{
		return DAT_00a67a10;
	}
	if (param_1 == "___BIG_MODELS")
	{
		return DAT_00a679f8;
	}
	if (param_1 == "___BIG_MOTIONS")
	{
		return DAT_00a67a08;
	}
	if (param_1 == "___BIG_OBJECTS")
	{
		return DAT_00a67b78;
	}
	if (param_1 == "___BIG_POINTS")
	{
		return DAT_00a679e0;
	}
	if (param_1 == "___E102_ACTIONS")
	{
		return DAT_00a67388;
	}
	if (param_1 == "___E102_MATERIALS")
	{
		return DAT_00a67370;
	}
	if (param_1 == "___E102_MOTIONS")
	{
		return DAT_00a672f0;
	}
	if (param_1 == "___E102_OBJECTS")
	{
		return DAT_00a67300;
	}
	if (param_1 == "___KNUCKLES_ACTIONS")
	{
		return DAT_00a67188;
	}
	if (param_1 == "___KNUCKLES_MODELS")
	{
		return DAT_00a67000;
	}
	if (param_1 == "___KNUCKLES_MOTIONS")
	{
		return DAT_00a6705c;
	}
	if (param_1 == "___KNUCKLES_OBJECTS")
	{
		return DAT_00a67060;
	}
	if (param_1 == "___MILES_ACTIONS")
	{
		return DAT_00a674c0;
	}
	if (param_1 == "___MILES_MODELS")
	{
		return DAT_00a6768c;
	}
	if (param_1 == "___MILES_MOTIONS")
	{
		return DAT_00a67688;
	}
	if (param_1 == "___MILES_OBJECTS")
	{
		return DAT_00a676c8;
	}
	if (param_1 == "___SONIC_ACTIONS")
	{
		return DAT_00a67db8;
	}
	if (param_1 == "___SONIC_MODELS")
	{
		return DAT_00a67d6c;
	}
	if (param_1 == "___SONIC_MOTIONS")
	{
		return DAT_00a67d94;
	}
	if (param_1 == "___SONIC_OBJECTS")
	{
		return DAT_00a67c30;
	}
	return NULL;
}
