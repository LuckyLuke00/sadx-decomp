#include "decls.h"

// GLOBAL: SADX 0x024ca3c8
static struct _OBJ_LANDENTRY objLandEntry[480];
extern struct obj object_zsea01_nc_hotelc_nc_hotelc[];
extern struct obj object_zsea01_nc_hotelc1_nc_hotelc1[];
extern struct obj object_zsea01_nc_hotelc2_nc_hotelc2[];
extern struct obj object_zsea01_nc_hotelc3_nc_hotelc3[];
extern struct obj object_zzsea3_nc_toudaihead_nc_toudaihead[];

// PLACEHOLDER: UNKNOWN_MATERIAL_MACRO: the function repeats this loop for five models, its original form is unknown.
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

// FUNCTION: SADX 0x00497240
void SetClip_0100(int ClipLevel)
{
	if (ClipLevel > 1)
	{
		UNKNOWN_MATERIAL_MACRO(object_zsea01_nc_hotelc_nc_hotelc);
		UNKNOWN_MATERIAL_MACRO(object_zsea01_nc_hotelc1_nc_hotelc1);
		UNKNOWN_MATERIAL_MACRO(object_zsea01_nc_hotelc2_nc_hotelc2);
		UNKNOWN_MATERIAL_MACRO(object_zsea01_nc_hotelc3_nc_hotelc3);
		UNKNOWN_MATERIAL_MACRO(object_zzsea3_nc_toudaihead_nc_toudaihead);
		objLandEntry[342].slAttribute &= 0x7fffffff;
	}
}
