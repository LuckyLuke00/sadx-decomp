#include "decls.h"

// GLOBAL: SADX 0x01df0830
static struct _OBJ_LANDENTRY objLandEntry[50];
extern struct obj object_z_c6son_s_adomf_s_adomf_e101r[];
extern struct obj object_z_c6son_s_adomg_s_adomg_e101r[];
extern struct obj object_z_c6son_s_adomh_s_adomh_e101r[];
extern struct obj object_z_c6son_s_adomi_s_adomi_e101r[];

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

// FUNCTION: SADX 0x00436f30
void SetClip_BossChaosE101R(int ClipLevel)
{
	if (ClipLevel < 2)
	{
		objLandTable2400.pLandEntry = &objLandEntry[4];
		objLandTable2400.ssCount -= 4;
	}
	else
	{
		UNKNOWN_MATERIAL_MACRO(object_z_c6son_s_adomf_s_adomf_e101r);
		UNKNOWN_MATERIAL_MACRO(object_z_c6son_s_adomg_s_adomg_e101r);
		UNKNOWN_MATERIAL_MACRO(object_z_c6son_s_adomh_s_adomh_e101r);
		UNKNOWN_MATERIAL_MACRO(object_z_c6son_s_adomi_s_adomi_e101r);
		objLandTable2400.ssCount -= 4;
	}
}
