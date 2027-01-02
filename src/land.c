#include "decls.h"
#include "unplaced/FUN_004fd8e0.h"
#include "advertise.h"
extern long boolLandCollision;
extern unsigned char gu8FogEnbale;
extern unsigned char boolMobileLandObject[256];
extern void FUN_004fdaf0();
extern void FUN_004feb40();
extern void FUN_004feb30();
extern void LandLoad(long stage, long act);
void FUN_004fdaf0();
void FUN_004feb40();
void FUN_004fdae0();
void FUN_004feb30();
void LandLoad(long stage, long act);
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
extern char DAT_00989450;
extern char DAT_00989474;
extern struct _OBJ_LANDCOLL DAT_05cba948[128];
extern float DAT_05cbef6c;
extern int DAT_05cbef70;
extern float DAT_05cbef74;
extern int DAT_05cbef78;
static __inline void land_DrawObject(struct obj *obj, struct _OBJ_LANDENTRY *landEnt);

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

// FUNCTION: SADX 0x004fce70
void LandLoad(long stage, long act)
{
	struct _OBJ_MOTLANDENTRY *local_1c;
	struct _OBJ_MOTLANDENTRY *local_18;
	struct _OBJ_LANDENTRY *local_14;
	struct _OBJ_LANDTABLE *local_10;
	int local_ci;
	int local_8g;

	local_10 = objLandTable[stage][act];
	if (local_10 != 0)
	{
		local_ci = local_10->ssCount;
		local_14 = local_10->pLandEntry;
		for (local_8g = 0; local_8g < local_ci; local_8g++)
		{
			if ((local_14->slAttribute & ~0x7bffffff) == 0x80000000)
			{
				njDirectUpdateObject(local_14->pObject);
			}
			local_14++;
		}
		if (ClipLevel < 2)
		{
			local_18 = local_10->pMotLandEntry;
			for (local_8g = 0; local_8g < local_10->ssMotCount; local_8g++)
			{
				njDirectUpdateObject(local_18->pObject);
			}
			local_18++;
		}
		if ((local_10->ssAttribute & 2) != 0)
		{
			if ((local_10->ssLoadFlag & 3) == 0)
			{
				NeonuLoadTexture(local_10->pTexList);
			}
			local_10->ssLoadFlag += 1;
			return;
		}
		if ((local_10->ssAttribute & 8) != 0)
		{
			if (local_10->pPvmFileName != 0)
			{
				if ((local_10->ssLoadFlag & 3) == 0)
				{
					texLoadTexturePvmFile(local_10->pPvmFileName, local_10->pTexList);
				}
				local_10->ssLoadFlag += 1;
			}
			return;
		}
		if ((local_10->ssAttribute & 1) != 0)
		{
			local_1c = local_10->pMotLandEntry;
			local_ci = local_10->ssMotCount;
			for (local_8g = local_ci; local_8g > 0; local_8g--)
			{
				if (local_1c->pTexList != 0)
				{
					NeonuLoadTexture(local_1c->pTexList);
				}
				local_1c++;
			}
		}
	}
}

// FUNCTION: SADX 0x004fd020
void LandRelease(long stage, long act)
{
	struct _OBJ_MOTLANDENTRY *local_1c;
	struct _OBJ_MOTLANDENTRY *local_18;
	struct _OBJ_LANDENTRY *local_14;
	struct _OBJ_LANDTABLE *local_10;
	int local_ci;
	int local_8g;

	local_10 = objLandTable[stage][act];
	if (local_10 != 0)
	{
		local_ci = local_10->ssCount;
		local_14 = local_10->pLandEntry;
		for (local_8g = 0; local_8g < local_ci; local_8g++)
		{
			if ((local_14->slAttribute & ~0x7bffffff) == 0x80000000)
			{
				njDirectReleaseObject(local_14->pObject);
			}
			local_14++;
		}
		if (ClipLevel < 2)
		{
			local_18 = local_10->pMotLandEntry;
			for (local_8g = 0; local_8g < local_10->ssMotCount; local_8g++)
			{
				njDirectReleaseObject(local_18->pObject);
			}
			local_18++;
		}
		if ((local_10->ssAttribute & 2) != 0)
		{
			if ((local_10->ssLoadFlag & 3) == 0)
			{
				UNKNOWN_NO_CODE();
			}
			else
			{
				local_10->ssLoadFlag -= 1;
				if ((local_10->ssLoadFlag & 3) == 0)
				{
					late_ReleaseTexture(local_10->pTexList);
				}
			}
		}
		else if ((local_10->ssAttribute & 8) != 0)
		{
			if (local_10->pPvmFileName != 0)
			{
				if ((local_10->ssLoadFlag & 3) == 0)
				{
					UNKNOWN_NO_CODE();
				}
				else
				{
					local_10->ssLoadFlag -= 1;
					if ((local_10->ssLoadFlag & 3) == 0)
					{
						late_ReleaseTexture(local_10->pTexList);
					}
				}
			}
		}
		else if ((local_10->ssAttribute & 1) != 0)
		{
			local_1c = local_10->pMotLandEntry;
			for (local_8g = local_ci; local_8g > 0; local_8g--)
			{
				if (local_1c->pTexList != 0)
				{
					late_ReleaseTexture(local_1c->pTexList);
				}
			}
			local_1c++;
		}
	}
	late_execCancel();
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

// FUNCTION: SADX 0x004fd290
void InitializeGround()
{
	unsigned short local_8;

	if (pLandTaskWork != 0 && pLandTaskWork->mode == 0)
	{
		local_8 = ssStageNumber << 8 | ssActNumber;
		ssLandStage = (local_8 & 0xff00) >> 8;
		ssLandAct = local_8 & 0xff;
	}
	FUN_004fdaf0();
	FUN_004feb40();
	pObjLandTable = objLandTable[ssLandStage][ssLandAct];
	if (pObjLandTable == 0)
	{
		FUN_004fdae0();
		FUN_004feb30();
		return;
	}
	gbLoadTexByThread = 1;
	LandLoad(ssLandStage, ssLandAct);
	g_pSOCRender->SetDrawLoadingCount(6);
	gbLoadTexByThread = 0;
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

// FUNCTION: SADX 0x004fd4e0
void DrawGround()
{
	float m[16];
	struct _OBJ_LANDENTRY *local_28;
	float *local_24;
	short local_20;
	struct obj *local_1c;
	float f32Clip[2][2];

	f32Clip[0][0] = gClipMap.f32Near;
	f32Clip[0][1] = gClipMap.f32Far;
	f32Clip[1][0] = gClipSky.f32Near;
	f32Clip[1][1] = gClipSky.f32Far;
	njGetMatrix((NJS_MATRIX *)m);
	dsOpenDraw_S();
	if ((pObjLandTable->ssAttribute & 0xa) != 0)
	{
		___njSetTexture(pObjLandTable->pTexList);
		for (local_20 = 0; local_20 < numDisplayEntry; local_20++)
		{
			local_28 = pDisplayEntry[local_20];
			local_1c = local_28->pObject;
			local_24 = f32Clip[((local_28->slAttribute & 0x20) != 0)];
			___njClipZ(*local_24, local_24[1]);
			njTranslateEx((struct NJS_POINT3 *)local_1c->pos);
			njRotateXYZ(0, local_1c->ang[0], local_1c->ang[1], local_1c->ang[2]);
			land_DrawObject(local_1c, local_28);
			njSetMatrix(0, (NJS_MATRIX *)m);
		}
	}
	else
	{
		local_20 = numDisplayEntry;
		while (--local_20 >= 0)
		{
			local_28 = pDisplayEntry[local_20];
			local_1c = local_28->pObject;
			local_24 = f32Clip[((local_28->slAttribute & 0x20) != 0)];
			___njClipZ(*local_24, local_24[1]);
			njTranslateEx((struct NJS_POINT3 *)local_1c->pos);
			njRotateXYZ(0, local_1c->ang[0], local_1c->ang[1], local_1c->ang[2]);
			land_DrawObject(local_1c, local_28);
			njSetMatrix(0, (NJS_MATRIX *)m);
		}
	}
	FUN_005b5aa0();
	___njClipZ(gClipMap.f32Near, gClipMap.f32Far);
}

// FUNCTION: SADX 0x004fd700
static __inline void land_DrawObject(struct obj *obj, struct _OBJ_LANDENTRY *landEnt)
{
	float local_14;
	float local_10;
	struct NJS_MODEL *local_ci;
	long local_8g;

	local_ci = obj->model;
	if (dsCheckViewV(&local_ci->center, local_ci->r) == 0)
	{
		return;
	}
	local_8g = landEnt->slAttribute;
	if ((local_8g & 0x3440402) != 0)
	{
		if ((local_8g & 0x40000) != 0)
		{
			late_z_ofs___ = -37952.0f;
		}
		else if ((local_8g & 2) != 0 && (local_8g & 0x400) == 0)
		{
			late_z_ofs___ = -17952.0f;
		}
		if ((local_8g & 0x400) != 0)
		{
			local_8g |= 0x1000000;
		}
		if ((local_8g & 0x2000000) != 0)
		{
			local_14 = FUN_004fd8e0(obj->pos, &camera_twp->pos.x);
			local_10 = 14400.0f;
			if (local_14 < local_10)
			{
				late_DrawModelClipMesh(local_ci, (local_8g & 0x1000000) == 0, 1.0f);
			}
			else
			{
				late_DrawModelClip(local_ci, ((local_8g & 0x1000000) != 0 ? 3 : 0) + 1, 1.0f);
			}
		}
		else if ((local_8g & 2) != 0)
		{
			if ((gFogEmu.u8Emulation & 2) >> 1 != 0 && (gFogEmu.u8Emulation & 1) != 0 && (ssStageNumber << 8 | ssActNumber) == 0x701)
			{
				late_DrawModelClip(local_ci, ((local_8g & 0x1000000) != 0 ? 3 : 0) + 1, 1.0f);
			}
			else
			{
				late_DrawModelClip(local_ci, 0, 1.0f);
			}
		}
		else
		{
			late_DrawModelClip(local_ci, ((local_8g & 0x1000000) != 0 ? 3 : 0) + 1, 1.0f);
		}
		late_z_ofs___ = 0.0f;
		return;
	}
	dsDrawModel_S(local_ci);
}

// FUNCTION: SADX 0x004fd940
void DrawMotionGround()
{
	float local_14;
	float *local_10;
	int local_ci;
	int local_8g;

	if (loop_count != 0)
	{
		return;
	}
	local_8g = pObjLandTable->ssAttribute;
	if ((local_8g & 1) == 0)
	{
		return;
	}
	local_10 = &pObjLandTable->pMotLandEntry->fFrame;
	local_ci = pObjLandTable->ssMotCount;
	if (*(int *)((char *)local_10 + 0x14) != 0)
	{
		___njSetTexture((struct NJS_TEXLIST *)*(int *)((char *)local_10 + 0x14));
	}
	else
	{
		___njSetTexture(pObjLandTable->pTexList);
	}
	if (ClipLevel < 1)
	{
		for (; local_ci > 0; local_ci--)
		{
			local_14 = *local_10;
			late_ActionClipEx((struct NJS_ACTION *)*(int *)((char *)local_10 + 0x10), local_14, 0, 1.0f);
			local_10 += 6;
		}
	}
	else
	{
		for (; local_ci > 0; local_ci--)
		{
			local_14 = *local_10;
			late_DrawObjectClipEx((struct obj *)*(int *)*(int *)((char *)local_10 + 0x10), 0, 1.0f);
			local_10 += 6;
		}
	}
}

// FUNCTION: SADX 0x004fda40
void MotionGround()
{
	float local_18;
	float *local_14;
	float local_10;
	int local_ci;
	int local_8g;

	local_8g = pObjLandTable->ssAttribute;
	if ((local_8g & 1) == 0)
	{
		return;
	}
	local_14 = &pObjLandTable->pMotLandEntry->fFrame;
	for (local_ci = pObjLandTable->ssMotCount; local_ci > 0; local_ci--)
	{
		local_18 = *local_14;
		local_10 = local_14[1];
		local_18 += local_10;
		if (local_14[2] - local_10 - 1.0f <= local_18)
		{
			local_18 = 0.0f;
		}
		*local_14 = local_18;
		local_14 += 6;
	}
}

// FUNCTION: SADX 0x004fdae0
void FUN_004fdae0()
{
	boolLandDisplay = 0;
}

// FUNCTION: SADX 0x004fdaf0
void FUN_004fdaf0()
{
	boolLandDisplay = 1;
}

// FUNCTION: SADX 0x004fdb00
void ListGroundForDrawing()
{
	float local_48m;
	struct NJS_POINT3 cam;
	float local_34g;
	float local_30h;
	float local_2cm;
	float local_28k;
	float local_24k;
	float local_20g;
	float local_1cp;
	short local_18o;
	struct _OBJ_LANDENTRY *local_14s;
	float local_10l;
	short local_ci;
	int local_8g;

	local_ci = 0;
	local_14s = pObjLandTable->pLandEntry;
	if (canselEvent != 0)
	{
		DAT_05cbef78 = 0;
	}
	if (DAT_05cbef74 != _nj_far_clip_)
	{
		DAT_05cbef78 = 0;
		DAT_05cbef70 = 0;
	}
	clipline = 200.0f;
	switch (ssStageNumber)
	{
	case 2:
	case 3:
	case 4:
	case 6:
	case 0xc:
	case 0x13:
	case 0x19:
	case 0x1a:
	case 0x1b:
	case 0x1c:
	case 0x1d:
	case 0x1e:
	case 0x1f:
	case 0x20:
	case 0x21:
	case 0x22:
	case 0x23:
		DAT_05cbef78 = 0;
		break;
	case 5:
		if (ssActNumber == 0)
		{
			clipline = 800.0f;
		}
		else
		{
			DAT_05cbef78 = 0;
		}
		break;
	case 9:
		if (GetPlayerCharacterName(0) == 3)
		{
			DAT_05cbef78 = 0;
			break;
		}
		switch (ssActNumber)
		{
		case 0:
		case 2:
		case 3:
			DAT_05cbef78 = 0;
		}
		break;
	case 7:
		if ((gFogEmu.u8Emulation & 2) >> 1 != 0)
		{
			DAT_05cbef78 = 0;
			break;
		}
	case 0x11:
		if (GetPlayerCharacterName(0) == 3)
		{
			DAT_05cbef78 = 0;
		}
		else if (ssActNumber == 2)
		{
			DAT_05cbef78 = 0;
		}
		break;
		break;
	case 1:
		if (ssActNumber == 0)
		{
			clipline = 800.0f;
			break;
		}
		DAT_05cbef78 = 0;
		break;
	case 8:
		if (ssActNumber == 3 || ssActNumber == 2)
		{
			DAT_05cbef78 = 0;
		}
		break;
	case 0xa:
		if (GetPlayerCharacterName(0) == 0)
		{
			if (ssActNumber == 0)
			{
				DAT_05cbef78 = 0;
			}
			else if (ssActNumber == 2)
			{
				clipline = 400.0f;
			}
		}
		else
		{
			DAT_05cbef78 = 0;
		}
		break;
	case 0x14:
	case 0x15:
		DAT_05cbef78 = 0;
		break;
	case 0x12:
		if (GetPlayerCharacterName(0) == 7)
		{
			DAT_05cbef78 = 0;
		}
	}
	if (DAT_05cbef78 != 0)
	{
		local_10l = DAT_05cbef6c;
	}
	else
	{
		DAT_05cbef6c = _nj_far_clip_;
		local_10l = DAT_05cbef6c;
	}
	cam.y = 0.0f;
	cam.x = cam.y;
	cam.z = local_10l * -0.5f;
	local_10l *= 0.5f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (camera_twp->ang.y != 0)
	{
		njRotateY(0, (unsigned short)camera_twp->ang.y);
	}
	if (camera_twp->ang.x != 0)
	{
		njRotateX(0, (unsigned short)camera_twp->ang.x);
	}
	njCalcPoint(0, &cam, &cam);
	njPopMatrix(1);
	local_24k = camera_twp->pos.x + cam.x;
	local_2cm = camera_twp->pos.y + cam.y;
	local_34g = camera_twp->pos.z + cam.z;
	local_ci = 0;
	for (local_18o = pObjLandTable->ssCount - 1; local_18o >= 0; local_18o--)
	{
		if (local_14s->blockbit != 0 && (local_14s->blockbit & MaskBlock) == 0)
		{
			local_14s++;
			continue;
		}
		if ((local_14s->slAttribute & ~0x7fffffff) != 0)
		{
			if ((local_14s->slAttribute & 0x20) == 0)
			{
				local_28k = local_10l + local_14s->xWidth;
				local_28k *= local_28k;
				local_20g = local_24k - local_14s->xCenter;
				local_1cp = (local_2cm) - (local_14s->yCenter);
				local_30h = (local_34g) - (local_14s->zCenter);
				local_48m = local_20g * local_20g + local_1cp * local_1cp + local_30h * local_30h;
				if (local_48m > local_28k)
				{
					local_14s++;
					continue;
				}
			}
			pDisplayEntry[local_ci] = local_14s;
			local_ci++;
			if (local_ci >= 0x400)
			{
				break;
			}
		}
		local_14s++;
	}
	numDisplayEntry = local_ci;
	local_8g = 2;
	if (vsync_syoriOchi > local_8g)
	{
		DAT_05cbef6c *= 0.9f;
		if (DAT_05cbef6c < clipline)
		{
			DAT_05cbef6c = clipline;
		}
		DAT_05cbef78 = 1;
		DAT_05cbef70 = 0;
	}
	else if (vsync_syoriOchi < local_8g)
	{
		DAT_05cbef70++;
		if (DAT_05cbef70 > 0x3c)
		{
			DAT_05cbef6c *= 1.05f;
			if (DAT_05cbef6c >= _nj_far_clip_)
			{
				DAT_05cbef78 = 0;
			}
		}
	}
	DAT_05cbef74 = _nj_far_clip_;
}

// FUNCTION: SADX 0x004fe050
void ListGroundForCollision(float xPosition, float yPosition, float zPosition, float fRadius)
{
	float local_54;
	float local_50;
	float *local_4cg;
	struct NJS_POINT3 local_48w;
	short local_3c;
	int local_38o;
	struct NJS_POINT3 local_34q;
	struct obj *local_28;
	struct _OBJ_LANDCOLL *local_24;
	struct NJS_POINT3 local_20;
	float local_10;
	float local_ci;
	int local_8g;

	local_8g = (long)LandCollList;
	numLandCollList = 0;
	local_10 = 0.0f;
	local_ci = 0.0f;
	local_34q.y = 0.0f;
	local_34q.x = 0.0f;
	njPushMatrix(0);
	for (local_24 = &DAT_05cba948[ri_landcoll_nmb - 1]; local_24 >= DAT_05cba948; local_24--)
	{
		local_28 = local_24->pObject;
		if ((local_24->slAttribute & 0x10000000) == 0)
		{
			local_10 = xPosition - (local_28->pos[0] + local_28->model->center.x);
			local_ci = yPosition - (local_28->pos[1] + local_28->model->center.y);
			local_34q.y = zPosition - (local_28->pos[2] + local_28->model->center.z);
		}
		else
		{
			njUnitMatrix(0);
			if (local_28->ang[2] != 0)
			{
				njRotateZ(0, (unsigned short)local_28->ang[2]);
			}
			if (local_28->ang[0] != 0)
			{
				njRotateX(0, (unsigned short)local_28->ang[0]);
			}
			if (local_28->ang[1] != 0)
			{
				njRotateY(0, (unsigned short)local_28->ang[1]);
			}
			njCalcPoint(0, &local_28->model->center, &local_20);
			local_10 = xPosition - (local_28->pos[0] + local_20.x);
			local_ci = yPosition - (local_28->pos[1] + local_20.y);
			local_34q.y = zPosition - (local_28->pos[2] + local_20.z);
		}
		local_34q.x = local_10 * local_10 + local_ci * local_ci + local_34q.y * local_34q.y;
		local_34q.z = local_28->model->r + fRadius + 30.0f;
		local_34q.z *= local_34q.z;
		if (local_34q.x < local_34q.z)
		{
			*(int *)((char *)local_8g + 4) = (int)local_28;
			*(int *)((char *)local_8g + 8) = (int)local_24->pTask;
			*(int *)local_8g = local_24->slAttribute;
			local_8g += 0xc;
			numLandCollList++;
			if (numLandCollList >= 0x400)
			{
				njPopMatrix(1);
				return;
			}
		}
	}
	njPopMatrix(1);
	if (boolLandCollision == 1 && pObjLandTable != 0)
	{
		local_38o = (long)ri_landentry_buf;
		for (local_3c = (short)ri_landentry_nmb; local_3c > 0; local_3c--)
		{
			if ((*(int *)((char *)local_38o + 0x20) & 0x400003) == 0)
			{
				local_38o += 0x24;
				continue;
			}
			local_4cg = (float *)local_38o;
			local_54 = *local_4cg;
			local_4cg++;
			local_48w.z = *local_4cg;
			local_4cg++;
			local_50 = *local_4cg;
			local_4cg++;
			local_54 -= xPosition;
			local_48w.z -= yPosition;
			local_50 -= zPosition;
			local_54 *= local_54;
			local_48w.z *= local_48w.z;
			local_50 *= local_50;
			local_48w.y = njSqrt(local_54 + local_48w.z + local_50) - fRadius;
			local_48w.x = *(float *)((char *)local_38o + 0xc);
			if (local_48w.y < local_48w.x)
			{
				*(int *)local_8g = *(int *)((char *)local_38o + 0x20);
				*(int *)((char *)local_8g + 8) = 0;
				*(int *)((char *)local_8g + 4) = *(int *)((char *)local_38o + 0x18);
				local_8g += 0xc;
				numLandCollList++;
				if (numLandCollList >= 0x400)
				{
					return;
				}
			}
			local_38o += 0x24;
		}
	}
}

// FUNCTION: SADX 0x004fe3d0
void MakeLandCollLandEntryRangeIn()
{
	float local_bct;
	float local_b8i;
	float *local_b4z;
	struct NJS_POINT3 local_b0k;
	struct NJS_POINT3 *local_a4m;
	long local_a0j;
	float local_9ci;
	short local_98i;
	int local_94n;
	struct _OBJ_LANDENTRY *local_90k;
	struct NJS_POINT3 local_8cl;
	float *local_80;
	float local_7cz;
	float *local_78;
	float *local_74;
	struct NJS_POINT3 local_70;
	float *local_64g;
	float *local_60w;
	float local_5cp;
	float local_58u;
	float local_54q;
	float local_50t;
	struct NJS_POINT3 *local_4c;
	long local_48q;
	float local_44s;
	struct _OBJ_LANDCOLL *local_40u;
	struct obj *local_3ch;
	struct _OBJ_LANDCOLL *local_38x;
	struct task *local_34g;
	struct taskwk **local_30h;
	struct NJS_POINT3 *local_2cm;
	int local_28k;
	struct NJS_POINT3 local_24k[2];
	int local_8g;

	local_8g = (long)LandCollList;
	if (camera_twp == 0)
	{
		return;
	}
	local_2cm = local_24k;
	local_30h = playertwp;
	*local_2cm = camera_twp->pos;
	local_28k = 1;
	if (*local_30h != 0)
	{
		*local_2cm = (*local_30h)->pos;
		local_30h++;
		if (*local_30h != 0)
		{
			local_2cm++;
			*local_2cm = (*local_30h)->pos;
			local_28k++;
		}
	}
	else
	{
		local_30h++;
		if (*local_30h != 0)
		{
			*local_2cm = (*local_30h)->pos;
		}
	}
	numLandCollList = 0;
	ri_landcoll_nmb = 0;
	local_40u = DAT_05cba948;
	njPushMatrix(0);
	for (local_38x = &MobileEntry[numMobileEntry - 1]; local_38x >= MobileEntry; local_38x--)
	{
		local_3ch = local_38x->pObject;
		local_34g = local_38x->pTask;
		if ((local_34g->twp->flag & 0x100) != 0)
		{
			if ((local_38x->slAttribute & 0x10000000) == 0)
			{
				local_64g = local_3ch->pos;
				local_60w = &local_3ch->model->center.x;
				local_5cp = *local_64g + *local_60w;
				local_60w++;
				local_64g++;
				local_58u = *local_64g + *local_60w;
				local_60w++;
				local_64g++;
				local_50t = *local_64g + *local_60w;
				local_60w++;
				local_64g++;
			}
			else
			{
				njUnitMatrix(0);
				if (local_3ch->ang[2] != 0)
				{
					njRotateZ(0, (unsigned short)local_3ch->ang[2]);
				}
				if (local_3ch->ang[0] != 0)
				{
					njRotateX(0, (unsigned short)local_3ch->ang[0]);
				}
				if (local_3ch->ang[1] != 0)
				{
					njRotateY(0, (unsigned short)local_3ch->ang[1]);
				}
				njCalcPoint(0, &local_3ch->model->center, &local_70);
				local_78 = local_3ch->pos;
				local_74 = &local_70.x;
				local_5cp = *local_78 + *local_74;
				local_74++;
				local_78++;
				local_58u = *local_78 + *local_74;
				local_74++;
				local_78++;
				local_50t = *local_78 + *local_74;
				local_74++;
				local_78++;
			}
			local_54q = mleriRangeRad;
			local_48q = local_28k;
			for (local_4c = local_24k; local_48q > 0; local_48q--, local_4c++)
			{
				local_80 = &local_4c->x;
				local_8cl.z = *local_80 - local_5cp;
				local_80++;
				local_7cz = *local_80 - local_58u;
				local_80++;
				local_8cl.y = *local_80 - local_50t;
				local_80++;
				local_8cl.x = local_8cl.z * local_8cl.z + local_7cz * local_7cz + local_8cl.y * local_8cl.y;
				local_44s = local_3ch->model->r + local_54q;
				local_44s *= local_44s;
				if (local_8cl.x < local_44s)
				{
					*local_40u = *local_38x;
					local_40u++;
					ri_landcoll_nmb++;
					*(int *)((char *)local_8g + 4) = (int)local_3ch;
					*(int *)((char *)local_8g + 8) = (int)local_38x->pTask;
					*(int *)local_8g = local_38x->slAttribute;
					local_8g += 0xc;
					numLandCollList++;
					if (ri_landcoll_nmb >= 0x80)
					{
						___OutputDebugString(&DAT_00989450);
						goto LAB_004fe7ce;
					}
					if (numLandCollList >= 0x400)
					{
						njPopMatrix(1);
						return;
					}
					break;
				}
				local_54q = 40.0f;
			}
		}
	}
LAB_004fe7ce:
	njPopMatrix(1);
	ri_landentry_nmb = 0;
	local_90k = ri_landentry_buf;
	if (boolLandCollision == 1 && pObjLandTable != 0)
	{
		local_94n = (long)pObjLandTable->pLandEntry;
		for (local_98i = pObjLandTable->ssCount; local_98i > 0; local_98i--)
		{
			if ((*(int *)((char *)local_94n + 0x20) & 0x400003) == 0)
			{
				local_94n += 0x24;
				continue;
			}
			local_9ci = mleriRangeRad;
			local_a0j = local_28k;
			for (local_a4m = local_24k; local_a0j > 0; local_a0j--, local_a4m++)
			{
				local_b4z = (float *)local_94n;
				local_bct = *local_b4z;
				local_b4z++;
				local_b0k.z = *local_b4z;
				local_b4z++;
				local_b8i = *local_b4z;
				local_b4z++;
				local_b4z = &local_a4m->x;
				local_bct -= *local_b4z;
				local_b4z++;
				local_b0k.z -= *local_b4z;
				local_b4z++;
				local_b8i -= *local_b4z;
				local_b4z++;
				local_bct *= local_bct;
				local_b0k.z *= local_b0k.z;
				local_b8i *= local_b8i;
				local_b0k.y = njSqrt(local_bct + local_b0k.z + local_b8i) - local_9ci;
				local_b0k.x = *(float *)((char *)local_94n + 0xc);
				if (local_b0k.y < local_b0k.x)
				{
					*local_90k = *(struct _OBJ_LANDENTRY *)(local_94n);
					local_90k++;
					ri_landentry_nmb++;
					*(int *)local_8g = *(int *)((char *)local_94n + 0x20);
					*(int *)((char *)local_8g + 8) = 0;
					*(int *)((char *)local_8g + 4) = *(int *)((char *)local_94n + 0x18);
					local_8g += 0xc;
					numLandCollList++;
					if (ri_landentry_nmb >= 0x80)
					{
						return;
					}
					if (numLandCollList >= 0x400)
					{
						return;
					}
					break;
				}
				local_9ci = 40.0f;
			}
			local_94n += 0x24;
		}
	}
}

// FUNCTION: SADX 0x004feb30
void FUN_004feb30()
{
	boolLandCollision = 0;
}

// FUNCTION: SADX 0x004feb40
void FUN_004feb40()
{
	boolLandCollision = 1;
}

// FUNCTION: SADX 0x004feb50
void RegisterCollisionEntry(long slAttribute, struct task *pTask, struct obj *pObject)
{
	float local_10;
	float local_ci;
	float local_8g;

	if (numMobileEntry < 0x100)
	{
		local_ci = pObject->model->center.x;
		local_8g = pObject->model->center.y;
		local_10 = pObject->model->center.z;
		if ((float)(local_ci * local_ci + local_8g * local_8g + local_10 * local_10) >= 225.0f && ((pObject->ang[0] | pObject->ang[1] | pObject->ang[2]) & 0xfff0) != 0)
		{
			slAttribute |= 0x10000000;
		}
		MobileEntry[numMobileEntry].slAttribute = slAttribute;
		MobileEntry[numMobileEntry].pObject = pObject;
		MobileEntry[numMobileEntry].pTask = pTask;
		numMobileEntry++;
		pTask->twp->flag |= 0x100;
	}
}

// FUNCTION: SADX 0x004fec40
void WithdrawCollisionEntry(struct task *pTask, struct obj *pObject)
{
	short local_cg;
	short local_8g;

	for (local_cg = numMobileEntry - 1; local_cg >= 0; local_cg--)
	{
		if (pTask == MobileEntry[local_cg].pTask)
		{
			break;
		}
	}
	if (local_cg >= 0)
	{
		numMobileEntry--;
		for (local_8g = local_cg; local_8g < numMobileEntry; local_8g++)
		{
			MobileEntry[local_8g].pObject = MobileEntry[local_8g + 1].pObject;
			MobileEntry[local_8g].pTask = MobileEntry[local_8g + 1].pTask;
			MobileEntry[local_8g].slAttribute = MobileEntry[local_8g + 1].slAttribute;
		}
		RemoveObjInfo(pObject);
	}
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

// FUNCTION: SADX 0x004fed70
struct obj *GetMobileLandObject()
{
	short local_8;

	local_8 = 0;
	for (local_8 = 0xff; local_8 >= 0; local_8--)
	{
		if (boolMobileLandObject[local_8] == 0)
		{
			break;
		}
	}
	if (local_8 >= 0)
	{
		boolMobileLandObject[local_8] = 1;
		objMobileLandObject[local_8].model = 0;
		objMobileLandObject[local_8].child = 0;
		objMobileLandObject[local_8].sibling = 0;
		return &objMobileLandObject[local_8];
	}
	return 0;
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

// FUNCTION: SADX 0x004fefb0
void MakeLandCollLandEntryALL()
{
	short local_24;
	int local_20;
	struct _OBJ_LANDENTRY *local_1c;
	struct _OBJ_LANDCOLL *local_18;
	struct obj *local_14;
	struct _OBJ_LANDCOLL *local_10;
	struct task *local_ci;
	int local_8g;

	local_8g = (long)LandCollList;
	numLandCollList = 0;
	ri_landcoll_nmb = 0;
	local_18 = DAT_05cba948;
	for (local_10 = &MobileEntry[numMobileEntry - 1]; local_10 >= MobileEntry; local_10--)
	{
		local_14 = local_10->pObject;
		local_ci = local_10->pTask;
		*local_18 = *local_10;
		local_18++;
		ri_landcoll_nmb++;
		*(int *)((char *)local_8g + 4) = (int)local_14;
		*(int *)((char *)local_8g + 8) = (int)local_10->pTask;
		*(int *)local_8g = local_10->slAttribute;
		local_8g += 0xc;
		numLandCollList++;
		if (ri_landcoll_nmb >= 0x80)
		{
			___OutputDebugString(&DAT_00989474);
			break;
		}
		if (numLandCollList >= 0x400)
		{
			break;
		}
	}
	ri_landentry_nmb = 0;
	local_1c = ri_landentry_buf;
	if (boolLandCollision == 1 && pObjLandTable != 0)
	{
		local_20 = (long)pObjLandTable->pLandEntry;
		for (local_24 = pObjLandTable->ssCount; local_24 > 0; local_24--)
		{
			if ((*(int *)((char *)local_20 + 0x20) & 0x400003) == 0)
			{
				local_20 += 0x24;
				continue;
			}
			*local_1c = *(struct _OBJ_LANDENTRY *)(local_20);
			local_1c++;
			ri_landentry_nmb++;
			*(int *)local_8g = *(int *)((char *)local_20 + 0x20);
			*(int *)((char *)local_8g + 8) = 0;
			*(int *)((char *)local_8g + 4) = *(int *)((char *)local_20 + 0x18);
			local_8g += 0xc;
			numLandCollList++;
			if (ri_landentry_nmb >= 0x80)
			{
				return;
			}
			if (numLandCollList >= 0x400)
			{
				return;
			}
			local_20 += 0x24;
		}
	}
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
