#include "decls.h"
#include "advertise.h"
void LoadChrmodels();
void LoadAdv00models();
void LoadAdv01models();
void LoadAdv01Cmodels();
void LoadAdv03models();
void LoadAdv02models();
void FUN_00402d00();
extern int DAT_06299468;

extern class IModule *bosschaos0;
extern struct _OBJ_LANDTABLE **___LANDTABLEBOSSCHAOS0;
extern struct obj **___BOSSCHAOS0LAND_OBJECTS;
extern struct obj **___BOSSCHAOS0_OBJECTS;
extern struct NJS_ACTION **___BOSSCHAOS0_ACTIONS;
extern struct NJS_TEXLIST **___BOSSCHAOS0_TEXLISTS;

// FUNCTION: SADX 0x00402aa0
void LoadBosschaos0models(void *param)
{
	IModule *var1 = bosschaos0 = (IModule *)UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCSystem>::s_Instance)->FUN_004035e0(std::string("bosschaos0models"));
	if (var1 != 0)
	{
		___LANDTABLEBOSSCHAOS0 = (struct _OBJ_LANDTABLE **)UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCSystem>::s_Instance)->GetFuncAddress(bosschaos0, "___LANDTABLEBOSSCHAOS0");
		___BOSSCHAOS0LAND_OBJECTS = (struct obj **)UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCSystem>::s_Instance)->GetFuncAddress(bosschaos0, "___BOSSCHAOS0LAND_OBJECTS");
		___BOSSCHAOS0_OBJECTS = (struct obj **)UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCSystem>::s_Instance)->GetFuncAddress(bosschaos0, "___BOSSCHAOS0_OBJECTS");
		___BOSSCHAOS0_ACTIONS = (struct NJS_ACTION **)UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCSystem>::s_Instance)->GetFuncAddress(bosschaos0, "___BOSSCHAOS0_ACTIONS");
		___BOSSCHAOS0_TEXLISTS = (struct NJS_TEXLIST **)UNKNOWN_SINGLETON_SUBJECT_MACRO(Magic::Base::Singleton<SOCSystem>::s_Instance)->GetFuncAddress(bosschaos0, "___BOSSCHAOS0_TEXLISTS");
	}
}

// FUNCTION: SADX 0x00402cd0
void LoadModules(void *param)
{
	LoadChrmodels();
	LoadAdv00models();
	LoadAdv01models();
	LoadAdv01Cmodels();
	LoadAdv02models();
	LoadAdv03models();
	LoadBosschaos0models(param);
}

// FUNCTION: SADX 0x00402db0
int FUN_00402db0()
{
	FUN_00402d00();
	return (int)&DAT_06299468;
}
