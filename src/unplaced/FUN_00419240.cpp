#include "decls.h"

extern struct _OBJ_LANDTABLE DAT_01463174;
extern struct _OBJ_LANDENTRY DAT_01461f5c[];
extern struct obj DAT_014ad058;
extern struct _OBJ_LANDTABLE DAT_015144ec;
extern struct _OBJ_LANDENTRY DAT_015119a8[];
extern struct obj DAT_015804b4;
extern struct obj DAT_015807ec;
extern struct obj DAT_01580e2c;
extern struct obj DAT_01581164;
extern struct _OBJ_LANDTABLE DAT_0170fff4;
extern struct _OBJ_LANDENTRY DAT_0170f088[];
extern struct obj DAT_0176006c;
extern struct obj DAT_017603a4;
extern struct obj DAT_017609e4;
extern struct obj DAT_01760d1c;
extern struct obj DAT_01760fa8;
extern struct obj DAT_01761238;

static void FUN_00419270(struct obj *param_1);

// FUNCTION: SADX 0x00419240
void FUN_00419240(int param_1)
{
	if (param_1 < 2)
	{
		DAT_01463174.pLandEntry = DAT_01461f5c;
	}
	else
	{
		FUN_00419270(&DAT_014ad058);
	}
	DAT_01463174.ssCount -= 1;
}

// FUNCTION: SADX 0x00419270
static void FUN_00419270(struct obj *param_1)
{
	struct NJS_MODEL *var1 = param_1->model;
	struct NJS_MATERIAL *var2 = var1->mats;
	for (int var3 = 0; var3 < var1->nbMat; var3++)
	{
		var2->attrflags &= ~0x100000;
		var2++;
	}
}

// FUNCTION: SADX 0x004192a0
void FUN_004192a0(int param_1)
{
	if (param_1 < 2)
	{
		DAT_015144ec.pLandEntry = DAT_015119a8;
	}
	else
	{
		FUN_00419270(&DAT_015804b4);
		FUN_00419270(&DAT_015807ec);
		FUN_00419270(&DAT_01580e2c);
		FUN_00419270(&DAT_01581164);
	}
	DAT_015144ec.ssCount -= 4;
}

// FUNCTION: SADX 0x004192f0
void FUN_004192f0(int param_1)
{
	if (param_1 < 2)
	{
		DAT_0170fff4.pLandEntry = DAT_0170f088;
	}
	else
	{
		FUN_00419270(&DAT_0176006c);
		FUN_00419270(&DAT_017603a4);
		FUN_00419270(&DAT_017609e4);
		FUN_00419270(&DAT_01760d1c);
		FUN_00419270(&DAT_01760fa8);
		FUN_00419270(&DAT_01761238);
	}
	DAT_0170fff4.ssCount -= 6;
}
