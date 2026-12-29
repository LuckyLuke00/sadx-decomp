#include "decls.h"
extern struct _OBJ_CAMERAENTRYTABLE *gpvCamData[];
extern struct _OBJ_CAMERAENTRYTABLE *objCameraEntryTable[8];
extern struct u4s DAT_009921c0[];

// FUNCTION: SADX 0x005a4b20
void Init_objCameraEntryTable(unsigned long u32StageNo)
{
	objCameraEntryTable[0] = gpvCamData[DAT_009921c0[u32StageNo].u4_ACT1];
	objCameraEntryTable[1] = gpvCamData[DAT_009921c0[u32StageNo].u4_ACT2];
	objCameraEntryTable[2] = gpvCamData[DAT_009921c0[u32StageNo].u4_ACT3];
	objCameraEntryTable[3] = gpvCamData[DAT_009921c0[u32StageNo].u4_ACT4];
	objCameraEntryTable[4] = gpvCamData[DAT_009921c0[u32StageNo].u4_ACT5];
	objCameraEntryTable[5] = gpvCamData[DAT_009921c0[u32StageNo].u4_ACT6];
	objCameraEntryTable[6] = gpvCamData[DAT_009921c0[u32StageNo].u4_ACT7];
}
