#include "decls.h"

// GLOBAL: SADX 0x01d8e320
static struct _OBJ_LANDENTRY objLandEntry[70];
extern struct obj object_z_c6kncl_s_adomf_s_adomf[];
extern struct obj object_z_c6kncl_s_adomg_s_adomg[];
extern struct obj object_z_c6kncl_s_adomh_s_adomh[];
extern struct obj object_z_c6kncl_s_adomi_s_adomi[];

// PLACEHOLDER: UNKNOWN_MATERIAL_MACRO: the function repeats this loop for four models, its original form is unknown.
#define UNKNOWN_MATERIAL_MACRO(object) \
	{ \
		struct NJS_MODEL *var1 = (object)->model; \
		struct NJS_MATERIAL *var2 = var1->mats; \
		int var3; \
		for (var3 = 0; var3 < var1->nbMat; var3++) \
		{ \
			var2->attrflags &= ~0x100000; \
			var2++; \
		} \
	}

// FUNCTION: SADX 0x00436e50
void SetClip_BossChaos6B(int ClipLevel)
{
	if (ClipLevel < 2)
	{
		objLandTable1801.pLandEntry = &objLandEntry[4];
		objLandTable1801.ssCount -= 4;
	}
	else
	{
		UNKNOWN_MATERIAL_MACRO(object_z_c6kncl_s_adomf_s_adomf);
		UNKNOWN_MATERIAL_MACRO(object_z_c6kncl_s_adomg_s_adomg);
		UNKNOWN_MATERIAL_MACRO(object_z_c6kncl_s_adomh_s_adomh);
		UNKNOWN_MATERIAL_MACRO(object_z_c6kncl_s_adomi_s_adomi);
		objLandTable1801.ssCount -= 4;
	}
}
