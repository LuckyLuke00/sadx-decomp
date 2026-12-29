#include "decls.h"
extern struct u4s DAT_0098fcf0[];
extern struct _OBJ_EDITTABLE *gpvSetData[];
extern struct _OBJ_EDITTABLE *objEditTable[8];

// FUNCTION: SADX 0x0058b920
void Init_objEditTable(unsigned long u32StageNo)
{
	objEditTable[0] = gpvSetData[DAT_0098fcf0[u32StageNo].u4_ACT1];
	objEditTable[1] = gpvSetData[DAT_0098fcf0[u32StageNo].u4_ACT2];
	objEditTable[2] = gpvSetData[DAT_0098fcf0[u32StageNo].u4_ACT3];
	objEditTable[3] = gpvSetData[DAT_0098fcf0[u32StageNo].u4_ACT4];
	objEditTable[4] = gpvSetData[DAT_0098fcf0[u32StageNo].u4_ACT5];
	objEditTable[5] = gpvSetData[DAT_0098fcf0[u32StageNo].u4_ACT6];
}
