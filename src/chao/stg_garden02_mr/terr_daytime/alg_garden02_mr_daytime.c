#include "decls.h"
#include "../../../advertise.h"
extern class IModule *ModuleCtrl[4];

// FUNCTION: SADX 0x0047a1d0
void _alg_garden02_mr_daytime_epilog()
{
	___OutputDebugString("ChaoStgGarden02MR_Daytime _epilog\n");
}

// FUNCTION: SADX 0x0047a1e0
void _alg_garden02_mr_daytime_prolog()
{
	___OutputDebugString("ChaoStgGarden02MR_Daytime _prolog\n");
	stg_garden02_mr_objects = (struct obj **)FUN_00403000()->GetFuncAddress(ModuleCtrl[2], "stg_garden02_mr_objects");
	texlist_garden02mr_all = (struct NJS_TEXLIST *)FUN_00403000()->GetFuncAddress(ModuleCtrl[2], "texlist_garden02mr_daytime");
	objLandTableGarden02_All = (struct _OBJ_LANDTABLE *)FUN_00403000()->GetFuncAddress(ModuleCtrl[2], "objLandTableGarden02_Daytime");
	union NJS_COLOR **var1 = (union NJS_COLOR **)FUN_00403000()->GetFuncAddress(ModuleCtrl[2], "stg_garden02_mr_vertuvs");
	ALG_G02_WaterfallCreate(var1[0], 24);
	ALG_G02_WaterfallCreate(var1[1], 24);
	ALG_G02_WaterfallCreate(var1[2], 24);
}
