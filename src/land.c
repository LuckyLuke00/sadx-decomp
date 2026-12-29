#include "decls.h"
extern long boolLandCollision;
extern unsigned char gu8FogEnbale;
extern unsigned char boolMobileLandObject[256];
extern void FUN_004fdaf0();
extern void FUN_004feb40();
extern void FUN_004fdae0(struct task *param_1);
extern void FUN_004feb30(struct task *param_1);
extern void LandLoad(long stage, long act);
void FUN_004fdaf0();
void FUN_004feb40();
void FUN_004fdae0(struct task *param_1);
void FUN_004feb30(struct task *param_1);
void LandLoad(long stage, long act);
float FUN_004fd8e0(float *param_1, float *param_2);
extern int loop_count;
extern long cameraready;
extern int ClipLevel;
extern short ssStageNumber;
extern short ssActNumber;
extern struct NJS_POINT3 vG;
extern long angGx;
extern long angGz;
extern struct obj objMobileLandObject[256];
extern struct _OBJ_LANDTABLE *objLandTable[][8];
extern short numLandCollList;
extern signed char ssLandStage;
extern signed char ssLandAct;
extern struct _OBJ_LANDTABLE *pObjLandTable;
extern struct taskwk *pLandTaskWork;
extern int DAT_05cb793c;
extern float DAT_05cba944;
extern short numMobileEntry;
extern short numDisplayEntry;
extern long ri_landcoll_nmb;
extern long ri_landentry_nmb;

// FUNCTION: SADX 0x004fcd50
void SetLandform(struct task *pTask)
{
	struct taskwk *local_8g;

	local_8g = pTask->twp;
	switch (local_8g->mode)
	{
		case 0:
			InitializeLandWork(pTask);
			pLandTaskWork = local_8g;
			FUN_004fed30();
			pTask->disp = ManageGroundDisplayer;
			pTask->dest = EndGround;
			SetMleriRangeRad(400.0f);
			gu8FogEnbale = 0;
		case 2:
			InitializeGround();
			local_8g->mode = 1;
		case 1:
			ManageGround(pTask);
			break;
		default:
			local_8g->mode = 0;
			break;
	}
}

// FUNCTION: SADX 0x004fcdf0
void InitializeLandWork(struct task *pTask)
{
	numLandCollList = 0;
	ssLandStage = 0;
	ssLandAct = 0;
	pObjLandTable = 0;
	pLandTaskWork = 0;
	DAT_05cb793c = 0;
	DAT_05cba944 = 0.0f;
	boolLandDisplay = 1;
	boolLandCollision = 1;
	numMobileEntry = 0;
	numDisplayEntry = 0;
	ri_landcoll_nmb = 0;
	ri_landentry_nmb = 0;
}

// STUB: SADX 0x004fce70
void LandLoad(long stage, long act)
{
}

// STUB: SADX 0x004fd020
void LandRelease(long stage, long act)
{
}

// FUNCTION: SADX 0x004fd1e0
void LandChangeStage(short ssGap)
{
	if (ChkGameMode() == 0)
		return;
	LandRelease((long)ssLandStage, (long)ssLandAct);
	if (pLandTaskWork != 0)
	{
		*(char *)pLandTaskWork = 2;
	}
	ssLandAct += ssGap;
}

// FUNCTION: SADX 0x004fd230
void LandClearLandTable(long stage, long act)
{
	objLandTable[stage][act] = 0;
}

// FUNCTION: SADX 0x004fd250
void LandChangeLandTable(struct _OBJ_LANDTABLE *pOLT)
{
	objLandTable[(int)ssLandStage][(int)ssLandAct] = pOLT;
	*(char *)pLandTaskWork = 2;
	ri_landcoll_nmb = 0;
	ri_landentry_nmb = 0;
}

// STUB: SADX 0x004fd290
void InitializeGround()
{
}

// FUNCTION: SADX 0x004fd360
void EndGround(struct task *pTask)
{
	LandRelease((long)ssLandStage, (long)ssLandAct);
	InitializeLandWork(pTask);
}

// FUNCTION: SADX 0x004fd390
void ManageGround(struct task *pTask)
{
	struct taskwk *local_8;
	local_8 = pTask->twp;
	ResetMaterial();
	SaveConstantAttr();
	if (boolLandDisplay == 1 && loop_count == 0)
	{
		if (cameraready != 0)
		{
			ListGroundForDrawing();
			npSetZCompareMode(3);
			npSetZCompare();
			DrawGround();
			if (ClipLevel < 1)
			{
				MotionGround();
			}
			if (ClipLevel < 2 || ((ssStageNumber << 8) | ssActNumber) == 0x2103)
			{
				DrawMotionGround();
			}
			npSetZCompareMode(1);
			npSetZCompare();
		}
		else
		{
			if (ClipLevel < 1)
			{
				MotionGround();
			}
		}
	}
	LoadConstantAttr();
	ResetMaterial();
}

// FUNCTION: SADX 0x004fd450
void ManageGroundDisplayer(struct task *pTask)
{
	struct taskwk *local_8;
	local_8 = pTask->twp;
	ResetMaterial();
	SaveConstantAttr();
	if (boolLandDisplay == 1 && loop_count == 0)
	{
		npSetZCompareMode(3);
		npSetZCompare();
		ListGroundForDrawing();
		DrawGround();
		if (ClipLevel < 2 || ((ssStageNumber << 8) | ssActNumber) == 0x2103)
		{
			DrawMotionGround();
		}
		npSetZCompareMode(1);
		npSetZCompare();
	}
	LoadConstantAttr();
	ResetMaterial();
}

// STUB: SADX 0x004fd4e0
void DrawGround()
{
}

// STUB: SADX 0x004fd700
void land_DrawObject(struct obj *obj, struct _OBJ_LANDENTRY *landEnt)
{
}

// FUNCTION: SADX 0x004fd8e0
float FUN_004fd8e0(float *param_1, float *param_2)
{
	float fVar1;
	float fVar2;
	float fVar3;
	float fVar4;
	fVar4 = *param_2 - *param_1;
	fVar2 = param_2[1] - param_1[1];
	fVar3 = param_2[2] - param_1[2];
	fVar1 = fVar4 * fVar4 + fVar2 * fVar2 + fVar3 * fVar3;
	return fVar1;
}

// STUB: SADX 0x004fd940
void DrawMotionGround()
{
}

// STUB: SADX 0x004fda40
void MotionGround()
{
}

// FUNCTION: SADX 0x004fdae0
void FUN_004fdae0(struct task *param_1)
{
	boolLandDisplay = 0;
}

// FUNCTION: SADX 0x004fdaf0
void FUN_004fdaf0()
{
	boolLandDisplay = 1;
}

// FUNCTION: SADX 0x004feb30
void FUN_004feb30(struct task *param_1)
{
	boolLandCollision = 0;
}

// FUNCTION: SADX 0x004feb40
void FUN_004feb40()
{
	boolLandCollision = 1;
}

// STUB: SADX 0x004feb50
void RegisterCollisionEntry(long slAttribute, struct task *pTask, struct obj *pObject)
{
}

// STUB: SADX 0x004fec40
void WithdrawCollisionEntry(struct task *pTask, struct obj *pObject)
{
}

// FUNCTION: SADX 0x004fed30
void FUN_004fed30()
{
	short sVar1;

	for (sVar1 = 0xff; sVar1 >= 0; sVar1--)
	{
		boolMobileLandObject[sVar1] = 0;
	}
}

// STUB: SADX 0x004fed70
struct obj *GetMobileLandObject()
{
	return (struct obj *)0;
}

// FUNCTION: SADX 0x004fee10
void ReleaseMobileLandObject(struct obj *pObjLandObject)
{
	short local_8;
	for (local_8 = 0xff; local_8 >= 0; local_8--)
	{
		if (pObjLandObject == &objMobileLandObject[local_8])
			break;
	}
	if (local_8 >= 0)
	{
		boolMobileLandObject[local_8] = 0;
	}
}

// FUNCTION: SADX 0x004fee60
void SetDefaultGravity()
{
	vG.x = 0.0f;
	vG.y = -1.0f;
	vG.z = 0.0f;
	angGx = 0;
	angGz = 0;
}

// STUB: SADX 0x004feea0
void SetUserGravityXZ(long angx, long angz)
{
}

// STUB: SADX 0x004fefb0
void MakeLandCollLandEntryALL()
{
}

// FUNCTION: SADX 0x004ff1c0
void SetMleriRangeRad(float range)
{
	mleriRangeRad = range;
}

// FUNCTION: SADX 0x004ff1d0
void ResetMleriRangeRad()
{
	mleriRangeRad = 400.0;
}
