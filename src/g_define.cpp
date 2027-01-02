#include "decls.h"
#include "advertise.h"
void FUN_00402d00();
extern int DAT_06299468;

extern class IModule *chrmodels;
extern struct NJS_MODEL **___AMY_MODELS;
extern struct obj **___AMY_OBJECTS;
extern struct NJS_ACTION **___AMY_ACTIONS;
extern struct NJS_MOTION **___AMY_MOTIONS;
extern struct obj **___E102_OBJECTS;
extern struct NJS_MATERIAL **___E102_MATERIALS;
extern struct NJS_ACTION **___E102_ACTIONS;
extern struct NJS_MOTION **___E102_MOTIONS;
extern struct NJS_MODEL **___KNUCKLES_MODELS;
extern struct obj **___KNUCKLES_OBJECTS;
extern struct NJS_MOTION **___KNUCKLES_MOTIONS;
extern struct NJS_ACTION **___KNUCKLES_ACTIONS;
extern struct NJS_MODEL **___BIG_MODELS;
extern struct obj **___BIG_OBJECTS;
extern struct NJS_ACTION **___BIG_ACTIONS;
extern struct NJS_MOTION **___BIG_MOTIONS;
extern struct NJS_POINT3 **___BIG_POINTS;
extern struct NJS_MODEL **___SONIC_MODELS;
extern struct obj **___SONIC_OBJECTS;
extern struct NJS_ACTION **___SONIC_ACTIONS;
extern struct NJS_MOTION **___SONIC_MOTIONS;
extern struct NJS_MODEL **___MILES_MODELS;
extern struct obj **___MILES_OBJECTS;
extern struct NJS_ACTION **___MILES_ACTIONS;
extern struct NJS_MOTION **___MILES_MOTIONS;
extern class IModule *adv00;
extern struct _OBJ_LANDTABLE **___LANDTABLESS;
extern struct obj **___ADV00SS00_OBJECTS;
extern struct obj **___ADV00SS01_OBJECTS;
extern struct obj **___ADV00SS02_OBJECTS;
extern struct obj **___ADV00SS03_OBJECTS;
extern struct obj **___ADV00SS04_OBJECTS;
extern struct obj **___ADV00SS05_OBJECTS;
extern struct obj **___MODEL_SS_PEOPLE_OBJECTS;
extern struct NJS_MOTION **___MODEL_SS_PEOPLE_MOTIONS;
extern struct NJS_TEXLIST **___ADV00_TEXLISTS;
extern class IModule *adv01ab;
extern struct _OBJ_LANDTABLE **___LANDTABLEEC;
extern struct obj **___ADV01EC00_OBJECTS;
extern struct obj **___ADV01EC01_OBJECTS;
extern struct obj **___ADV01EC02_OBJECTS;
extern struct obj **___ADV01EC03_OBJECTS;
extern struct obj **___ADV01EC04_OBJECTS;
extern struct obj **___ADV01EC05_OBJECTS;
extern struct obj **___ADV01_OBJECTS;
extern struct NJS_TEXLIST **___ADV01_TEXLISTS;
extern struct NJS_ACTION **___ADV01_ACTIONS;
extern struct NJS_MODEL **___ADV01_MODELS;
extern struct NJS_POINT3 **___ADV01_POINTS;
extern struct NJS_MOTION **___ADV01_MOTIONS;
extern struct NJS_CACTION **___ADV01_CACTIONS;
extern void (*SetClip_EC00)(int);
extern void (*SetClip_EC01)(int);
extern class IModule *adv01c;
extern struct _OBJ_LANDTABLE **___LANDTABLEEC30;
extern struct obj **___ADV01EC30_OBJECTS;
extern struct obj **___ADV01EC31_OBJECTS;
extern struct obj **___ADV01EC32_OBJECTS;
extern struct obj **___ADV01EC33_OBJECTS;
extern struct obj **___ADV01EC34_OBJECTS;
extern struct obj **___ADV01EC35_OBJECTS;
extern struct obj **___ADV01C_OBJECTS;
extern struct NJS_MOTION **___ADV01C_MOTIONS;
extern struct NJS_MODEL **___ADV01C_MODELS;
extern struct NJS_TEXLIST **___ADV01C_TEXLISTS;
extern struct NJS_ACTION **___ADV01C_ACTIONS;
extern struct NJS_CACTION **___ADV01C_CACTIONS;
extern void (*SetClip_EC31)(int);
extern class IModule *adv02;
extern struct _OBJ_LANDTABLE **___LANDTABLEMR;
extern struct obj **___ADV02MR00_OBJECTS;
extern struct obj **___ADV02MR01_OBJECTS;
extern struct obj **___ADV02MR02_OBJECTS;
extern struct obj **___ADV02MR03_OBJECTS;
extern struct obj **___ADV02_OBJECTS;
extern struct NJS_MOTION **___ADV02_MOTIONS;
extern struct NJS_MODEL **___ADV02_MODELS;
extern struct NJS_ACTION **___ADV02_ACTIONS;
extern struct NJS_TEXLIST **___ADV02_TEXLISTS;
extern class IModule *adv03;
extern struct _OBJ_LANDTABLE **___LANDTABLEPAST;
extern struct obj **___ADV03PAST00_OBJECTS;
extern struct obj **___ADV03PAST01_OBJECTS;
extern struct obj **___ADV03PAST02_OBJECTS;
extern struct obj **___ADV03_OBJECTS;
extern struct NJS_MOTION **___ADV03_MOTIONS;
extern struct NJS_ACTION **___ADV03_ACTIONS;
extern struct NJS_TEXLIST **___ADV03_TEXLISTS;
extern class IModule *bosschaos0;
extern struct _OBJ_LANDTABLE **___LANDTABLEBOSSCHAOS0;
extern struct obj **___BOSSCHAOS0LAND_OBJECTS;
extern struct obj **___BOSSCHAOS0_OBJECTS;
extern struct NJS_ACTION **___BOSSCHAOS0_ACTIONS;
extern struct NJS_TEXLIST **___BOSSCHAOS0_TEXLISTS;

// FUNCTION: SADX 0x00401040
void LoadChrmodels(void *param)
{
	IModule *var1 = chrmodels = FUN_00403000()->FUN_004035e0(std::string("chrmodels"));
	if (var1 != 0)
	{
		___AMY_MODELS = (struct NJS_MODEL **)FUN_00403000()->GetFuncAddress(chrmodels, "___AMY_MODELS");
		___AMY_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(chrmodels, "___AMY_OBJECTS");
		___AMY_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___AMY_ACTIONS");
		___AMY_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___AMY_MOTIONS");
		___E102_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(chrmodels, "___E102_OBJECTS");
		___E102_MATERIALS = (struct NJS_MATERIAL **)FUN_00403000()->GetFuncAddress(chrmodels, "___E102_MATERIALS");
		___E102_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___E102_ACTIONS");
		___E102_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___E102_MOTIONS");
		___KNUCKLES_MODELS = (struct NJS_MODEL **)FUN_00403000()->GetFuncAddress(chrmodels, "___KNUCKLES_MODELS");
		___KNUCKLES_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(chrmodels, "___KNUCKLES_OBJECTS");
		___KNUCKLES_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___KNUCKLES_MOTIONS");
		___KNUCKLES_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___KNUCKLES_ACTIONS");
		___BIG_MODELS = (struct NJS_MODEL **)FUN_00403000()->GetFuncAddress(chrmodels, "___BIG_MODELS");
		___BIG_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(chrmodels, "___BIG_OBJECTS");
		___BIG_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___BIG_ACTIONS");
		___BIG_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___BIG_MOTIONS");
		___BIG_POINTS = (struct NJS_POINT3 **)FUN_00403000()->GetFuncAddress(chrmodels, "___BIG_POINTS");
		___SONIC_MODELS = (struct NJS_MODEL **)FUN_00403000()->GetFuncAddress(chrmodels, "___SONIC_MODELS");
		___SONIC_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(chrmodels, "___SONIC_OBJECTS");
		___SONIC_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___SONIC_ACTIONS");
		___SONIC_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___SONIC_MOTIONS");
		___MILES_MODELS = (struct NJS_MODEL **)FUN_00403000()->GetFuncAddress(chrmodels, "___MILES_MODELS");
		___MILES_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(chrmodels, "___MILES_OBJECTS");
		___MILES_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___MILES_ACTIONS");
		___MILES_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(chrmodels, "___MILES_MOTIONS");
	}
}

// FUNCTION: SADX 0x00401770
void LoadAdv00models(void *param)
{
	IModule *var1 = adv00 = FUN_00403000()->FUN_004035e0(std::string("adv00models"));
	if (var1 != 0)
	{
		___LANDTABLESS = (struct _OBJ_LANDTABLE **)FUN_00403000()->GetFuncAddress(adv00, "___LANDTABLESS");
		___ADV00SS00_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv00, "___ADV00SS00_OBJECTS");
		___ADV00SS01_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv00, "___ADV00SS01_OBJECTS");
		___ADV00SS02_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv00, "___ADV00SS02_OBJECTS");
		___ADV00SS03_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv00, "___ADV00SS03_OBJECTS");
		___ADV00SS04_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv00, "___ADV00SS04_OBJECTS");
		___ADV00SS05_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv00, "___ADV00SS05_OBJECTS");
		___MODEL_SS_PEOPLE_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv00, "___MODEL_SS_PEOPLE_OBJECTS");
		___MODEL_SS_PEOPLE_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(adv00, "___MODEL_SS_PEOPLE_MOTIONS");
		___ADV00_TEXLISTS = (struct NJS_TEXLIST **)FUN_00403000()->GetFuncAddress(adv00, "___ADV00_TEXLISTS");
	}
}

// FUNCTION: SADX 0x00401ae0
void LoadAdv01models(void *param)
{
	IModule *var1 = adv01ab = FUN_00403000()->FUN_004035e0(std::string("adv01models"));
	if (var1 != 0)
	{
		___LANDTABLEEC = (struct _OBJ_LANDTABLE **)FUN_00403000()->GetFuncAddress(adv01ab, "___LANDTABLEEC");
		___ADV01EC00_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01EC00_OBJECTS");
		___ADV01EC01_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01EC01_OBJECTS");
		___ADV01EC02_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01EC02_OBJECTS");
		___ADV01EC03_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01EC03_OBJECTS");
		___ADV01EC04_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01EC04_OBJECTS");
		___ADV01EC05_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01EC05_OBJECTS");
		___ADV01_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01_OBJECTS");
		___ADV01_TEXLISTS = (struct NJS_TEXLIST **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01_TEXLISTS");
		___ADV01_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01_ACTIONS");
		___ADV01_MODELS = (struct NJS_MODEL **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01_MODELS");
		___ADV01_POINTS = (struct NJS_POINT3 **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01_POINTS");
		___ADV01_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01_MOTIONS");
		___ADV01_CACTIONS = (struct NJS_CACTION **)FUN_00403000()->GetFuncAddress(adv01ab, "___ADV01_CACTIONS");
		SetClip_EC00 = (void (*)(int))FUN_00403000()->GetFuncAddress(adv01ab, "SetClip_EC00");
		SetClip_EC01 = (void (*)(int))FUN_00403000()->GetFuncAddress(adv01ab, "SetClip_EC01");
	}
}

// FUNCTION: SADX 0x00401fd0
void LoadAdv01Cmodels(void *param)
{
	IModule *var1 = adv01c = FUN_00403000()->FUN_004035e0(std::string("adv01Cmodels"));
	if (var1 != 0)
	{
		___LANDTABLEEC30 = (struct _OBJ_LANDTABLE **)FUN_00403000()->GetFuncAddress(adv01c, "___LANDTABLEEC");
		___ADV01EC30_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01EC30_OBJECTS");
		___ADV01EC31_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01EC31_OBJECTS");
		___ADV01EC32_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01EC32_OBJECTS");
		___ADV01EC33_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01EC33_OBJECTS");
		___ADV01EC34_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01EC34_OBJECTS");
		___ADV01EC35_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01EC35_OBJECTS");
		___ADV01C_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01C_OBJECTS");
		___ADV01C_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01C_MOTIONS");
		___ADV01C_MODELS = (struct NJS_MODEL **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01C_MODELS");
		___ADV01C_TEXLISTS = (struct NJS_TEXLIST **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01C_TEXLISTS");
		___ADV01C_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01C_ACTIONS");
		___ADV01C_CACTIONS = (struct NJS_CACTION **)FUN_00403000()->GetFuncAddress(adv01c, "___ADV01C_CACTIONS");
		SetClip_EC31 = (void (*)(int))FUN_00403000()->GetFuncAddress(adv01c, "SetClip_EC31");
	}
}

// FUNCTION: SADX 0x00402440
void LoadAdv02models(void *param)
{
	IModule *var1 = adv02 = FUN_00403000()->FUN_004035e0(std::string("adv02models"));
	if (var1 != 0)
	{
		___LANDTABLEMR = (struct _OBJ_LANDTABLE **)FUN_00403000()->GetFuncAddress(adv02, "___LANDTABLEMR");
		___ADV02MR00_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv02, "___ADV02MR00_OBJECTS");
		___ADV02MR01_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv02, "___ADV02MR01_OBJECTS");
		___ADV02MR02_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv02, "___ADV02MR02_OBJECTS");
		___ADV02MR03_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv02, "___ADV02MR03_OBJECTS");
		___ADV02_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv02, "___ADV02_OBJECTS");
		___ADV02_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(adv02, "___ADV02_MOTIONS");
		___ADV02_MODELS = (struct NJS_MODEL **)FUN_00403000()->GetFuncAddress(adv02, "___ADV02_MODELS");
		___ADV02_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(adv02, "___ADV02_ACTIONS");
		___ADV02_TEXLISTS = (struct NJS_TEXLIST **)FUN_00403000()->GetFuncAddress(adv02, "___ADV02_TEXLISTS");
	}
}

// FUNCTION: SADX 0x004027b0
void LoadAdv03models(void *param)
{
	IModule *var1 = adv03 = FUN_00403000()->FUN_004035e0(std::string("adv03models"));
	if (var1 != 0)
	{
		___LANDTABLEPAST = (struct _OBJ_LANDTABLE **)FUN_00403000()->GetFuncAddress(adv03, "___LANDTABLEPAST");
		___ADV03PAST00_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv03, "___ADV03PAST00_OBJECTS");
		___ADV03PAST01_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv03, "___ADV03PAST01_OBJECTS");
		___ADV03PAST02_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv03, "___ADV03PAST02_OBJECTS");
		___ADV03_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(adv03, "___ADV03_OBJECTS");
		___ADV03_MOTIONS = (struct NJS_MOTION **)FUN_00403000()->GetFuncAddress(adv03, "___ADV03_MOTIONS");
		___ADV03_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(adv03, "___ADV03_ACTIONS");
		___ADV03_TEXLISTS = (struct NJS_TEXLIST **)FUN_00403000()->GetFuncAddress(adv03, "___ADV03_TEXLISTS");
	}
}

// FUNCTION: SADX 0x00402aa0
void LoadBosschaos0models(void *param)
{
	IModule *var1 = bosschaos0 = FUN_00403000()->FUN_004035e0(std::string("bosschaos0models"));
	if (var1 != 0)
	{
		___LANDTABLEBOSSCHAOS0 = (struct _OBJ_LANDTABLE **)FUN_00403000()->GetFuncAddress(bosschaos0, "___LANDTABLEBOSSCHAOS0");
		___BOSSCHAOS0LAND_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(bosschaos0, "___BOSSCHAOS0LAND_OBJECTS");
		___BOSSCHAOS0_OBJECTS = (struct obj **)FUN_00403000()->GetFuncAddress(bosschaos0, "___BOSSCHAOS0_OBJECTS");
		___BOSSCHAOS0_ACTIONS = (struct NJS_ACTION **)FUN_00403000()->GetFuncAddress(bosschaos0, "___BOSSCHAOS0_ACTIONS");
		___BOSSCHAOS0_TEXLISTS = (struct NJS_TEXLIST **)FUN_00403000()->GetFuncAddress(bosschaos0, "___BOSSCHAOS0_TEXLISTS");
	}
}

// FUNCTION: SADX 0x00402cd0
void LoadModules(void *param)
{
	LoadChrmodels(param);
	LoadAdv00models(param);
	LoadAdv01models(param);
	LoadAdv01Cmodels(param);
	LoadAdv02models(param);
	LoadAdv03models(param);
	LoadBosschaos0models(param);
}

// FUNCTION: SADX 0x00402db0
int FUN_00402db0()
{
	FUN_00402d00();
	return (int)&DAT_06299468;
}
