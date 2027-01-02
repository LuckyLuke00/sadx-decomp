#include "decls.h"

// GLOBAL: SADX 0x0234f958
static struct _OBJ_LANDENTRY objLandEntry[122];
extern struct obj object_zzlv2_grassbipes_a_grassbipes_a[];
extern struct obj object_zzlv2_grassbipes_b_grassbipes_b[];
extern struct obj object_zzlv2_round_grass_round_grass[];

// PLACEHOLDER: UNKNOWN_MATERIAL_MACRO: the function repeats this loop for three models, its original form is unknown.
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

// FUNCTION: SADX 0x00497160
void SetClip_1002(int ClipLevel)
{
	if (ClipLevel < 2)
	{
		objLandTable1002.pLandEntry = &objLandEntry[3];
		objLandTable1002.ssCount -= 3;
	}
	else
	{
		UNKNOWN_MATERIAL_MACRO(object_zzlv2_grassbipes_a_grassbipes_a);
		UNKNOWN_MATERIAL_MACRO(object_zzlv2_grassbipes_b_grassbipes_b);
		UNKNOWN_MATERIAL_MACRO(object_zzlv2_round_grass_round_grass);
		objLandTable1002.ssCount -= 3;
	}
}
