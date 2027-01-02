#include "decls.h"
#include <math.h>
#include "___now/___draw.h"
extern struct taskwk *gpCharTwp;
extern short ssStage;
extern short numCameraMode;
extern short numCameraAdjust;
extern short DAT_02631ab8;
extern short DAT_02631aba;
extern struct _OBJ_CAMERAMODE *DAT_02631abc;
extern int DAT_02631ac0;
long CameraCollisionShpere(struct _OBJ_CAMERAENTRY *pCameraEntry);
long CameraCollisionCube(struct _OBJ_CAMERAENTRY *pCameraEntry);
void CameraSetCamera(signed char scCameraMode, short ssCameraEntry);
void CameraCancelCamera();
void ___njSetPerspective(long a);
void CameraSetCollisionCamera(short ssCameraMode, unsigned char ucAdjustType);
long CameraCollisionPlane(struct _OBJ_CAMERAENTRY *pCameraEntry);
extern struct taskwk oldTaskWork;
extern long debug_disp_camera_timer;
extern long cameraready;
extern long boolCameraCollision;
extern struct taskwk *pOldTaskWork;
void late_execCancel();
long CameraManagerMi();
void CameraCameraMode(struct taskwk *pTaskWork);
void CameraViewSet(struct taskwk *pTaskWork);
void ResetMaterial();
struct playerwk *GetPlayerWorkPointer(unsigned char pno);
extern "C" void *memset(void *param_1, int param_2, unsigned int param_3);
struct NJS_POINT3;
void FUN_004bf070(int param_1);
void InitCameraParam();
void CameraManager();
void FUN_004bddd0();
void CameraSetNormalCamera(short ssCameraMode, unsigned char ucAdjustType);
void CameraReleaseEventCamera();
long GetAdjustMode();
void FUN_004bf0b0(struct _CameraSystemWork *param_1, struct _CameraSystemWork *param_2);
void FUN_004bf1b0();
void FUN_004bf1e0();
void FUN_004bf260();
void FUN_004bf290();
void cameraDisplay(struct task *tp);
void FUN_004c0320();
void setChaseRingBuffer();
extern struct NJS_POINT3 ___PlayerStatus_last_pos;
extern long Player_stop_flag;
extern short ssStageNumber;
extern short ssActNumber;
extern struct FCWRK fcwrk;
long FUN_004bf650(float *param_1, float *param_2);
long addcolShpere(struct _OBJ_CAMERAENTRY *entry, struct NJS_POINT3 *pos);
extern int DAT_05b4259c;
extern struct NJS_CACTION *DAT_05b425cc;
extern float fActionFrame;
void FUN_005b5aa0(...);
extern long cubeColi;
extern int DAT_05b42990;
void CameraReleaseCollisionCamera();
extern struct _OBJ_ADJUSTPARAM *pObjAdjustParam;
extern struct _OBJ_CAMERAPARAM DAT_05b429a4;
extern struct _camcontwk *camcont_wp;
extern struct stCAMERABACKUPMI cameralevelbackupMi;
extern long CameraCurrentRingBuf;
extern struct NJS_POINT3 CameraChaseBuffer[];
extern struct NJS_POINT3 CameraInertia;
extern struct NJS_POINT3 ___CameraInertia_last_pos;
extern struct taskwk *playertwp[8];
extern struct _OBJ_CAMERAMODE *pObjCameraMode;
extern struct _OBJ_CAMERAADJUST *pObjCameraAdjust;
extern int free_camera_mode;
void SetAdjustMode(long AdjustType);
extern struct _CameraSystemWork *pCameraSystemWork;
extern short ssAct;
extern unsigned long *pNumCameraEntry;
extern struct _OBJ_CAMERAENTRY *pObjCameraEntry;
extern unsigned long eventReleaseTimer;
extern struct _OBJ_CAMERAENTRYTABLE *objCameraEntryTable[8];
extern struct taskwk *camera_twp;
extern long perspective_value;
extern unsigned char DAT_05ccc9cf[];
extern int DAT_05b42a78;
extern long default_camera_adjust;
extern unsigned long cameraTimer;
extern long view_angle;

extern long start_camera_mode;

// PLACEHOLDER: UNKNOWN_CAMERA_COLLISION_MACRO: likely a macro, since the code is a do-while (0) block of this switch, and CameraManagerEvent writes its other switch without one.
#define UNKNOWN_CAMERA_COLLISION_MACRO(param_1, param_2) \
	do \
	{ \
		switch (*(char *)((char *)(param_2) + 3)) \
		{ \
		case 0: \
			(param_1) = CameraCollisionShpere(param_2); \
			break; \
		case 2: \
			(param_1) = CameraCollisionCube(param_2); \
			break; \
		default: \
			(param_1) = 0; \
			break; \
		} \
	} while (0)

// PLACEHOLDER: UNKNOWN_CAMERA_CONDITION: the original tests a value that is always 1 here, so its name is unknown.
#define UNKNOWN_CAMERA_CONDITION 1
long addcolCube(struct _OBJ_CAMERAENTRY *entry, struct NJS_POINT3 *pos);
long addcolPlane(struct _OBJ_CAMERAENTRY *entry, struct NJS_POINT3 *src, struct NJS_POINT3 *pos);
extern struct NJS_LINE DAT_025d52f0;

// FUNCTION: SADX 0x004bade0
void SetStartCameraMode(signed char mode)
{
	start_camera_mode = mode;
}

// FUNCTION: SADX 0x004badf0
void SetDefaultNormalCameraMode(signed char mode, signed char adjust)
{
	DAT_05b42a78 = mode;
	default_camera_adjust = adjust;
}

// FUNCTION: SADX 0x004bae10
long GetViewAngle()
{
	return view_angle;
}

// FUNCTION: SADX 0x004bae20
void SetViewAngle(long new_view_angle)
{
	switch (pCameraSystemWork->G_scCameraMode)
	{
	case 0x1c:
	case 0x1d:
	case 0x1e:
		if (GetAdjustMode())
		{
			view_angle = AdjustAngle(view_angle, 0x31c7, 0x12);
		}
		else
		{
			view_angle = 0x31c7;
		}
		break;
	default:
		view_angle = new_view_angle;
		break;
	}
	___njSetPerspective(view_angle);
	perspective_value = view_angle;
}

// FUNCTION: SADX 0x004baea0
void SetCameraTask()
{
	struct task *local_8;
	local_8 = CreateElementalTask(2, 0, Camera);
	ssStage = (short)(ssStageNumber << 8 | ssActNumber);
	ssAct = (short)(ssStage & 0xff);
	ssStage = (short)(ssStage >> 8);
	numCameraMode = DAT_02631ab8;
	pObjCameraMode = DAT_02631abc;
	numCameraAdjust = DAT_02631aba;
	pObjCameraAdjust = (struct _OBJ_CAMERAADJUST *)DAT_02631ac0;
	pNumCameraEntry = (unsigned long *)objCameraEntryTable[ssAct];
	pObjCameraEntry = (struct _OBJ_CAMERAENTRY *)((char *)objCameraEntryTable[ssAct] + 0x40);
	cameraModeInit();
	local_8->dest = CameraEnd;
	local_8->disp = CameraPause;
	DAT_05b4259c = 0;
	start_camera_mode = 0xffffffff;
	DAT_05b42a78 = 0xffffffff;
	FUN_004bafb0();
	InitFreeCamera();
	cameralevelbackupMi.inMicamera = 0;
	cameraready = 0;
}

// FUNCTION: SADX 0x004bafb0
void FUN_004bafb0(void)
{
	view_angle = 0x31c7;
	___njSetPerspective(view_angle);
	perspective_value = view_angle;
}

// FUNCTION: SADX 0x004bafe0
void cameraModeInit()
{
	pCameraSystemWork->G_scCameraLevel = 0;
	pCameraSystemWork->G_ssCameraEntry = 0;
	pCameraSystemWork->G_scCameraMode = pObjCameraEntry->scMode;
	pCameraSystemWork->G_pfnCamera = pObjCameraMode[pCameraSystemWork->G_scCameraMode].fnCamera;
	pCameraSystemWork->G_scCameraAdjust = 0;
	pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust->fnAdjust;
	pObjAdjustParam->counter = 0;
	pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
	pCameraSystemWork->G_boolSwitched = 1;
	pCameraSystemWork->G_scCameraAttribute = 2;
	cameralevelbackupMi.inMicamera = 0;
}

// FUNCTION: SADX 0x004bb090
void CameraEnd(struct task *pTask)
{
	camera_twp = 0;
}

// FUNCTION: SADX 0x004bb0a0
void CameraPause(struct task *pTask)
{
	struct taskwk *local_8;
	local_8 = pTask->twp;
	CameraViewSet(local_8);
}

// FUNCTION: SADX 0x004bb0c0
void AddCameraStage(short ssStep)
{
	if (ChkGameMode() == 0)
	{
		return;
	}
	ssAct += ssStep;
	pNumCameraEntry = (unsigned long *)objCameraEntryTable[ssAct];
	pObjCameraEntry = (struct _OBJ_CAMERAENTRY *)((char *)objCameraEntryTable[ssAct] + 0x40);
	cameraModeInit();
	cameraTimer = 0;
	eventReleaseTimer = 0;
}

// FUNCTION: SADX 0x004bb130
void Camera(struct task *pTask)
{
	struct taskwk *local_8g = pTask->twp;
	int local_cg;
	ResetMaterial();
	switch (local_8g->mode)
	{
	case 0:
		memset(&oldTaskWork, 0, sizeof(oldTaskWork));
		camera_twp = local_8g;
		local_8g->mode = 1;
		boolCameraCollision = 1;
		late_execCancel();
		cameraready = 0;
		break;
	case 1:
		if (start_camera_mode != -1)
		{
			CameraSetNormalCamera((short)start_camera_mode, 0);
		}
		InitCameraParam();
		FUN_004bf1b0();
		FUN_004bf260();
		CameraCameraMode(local_8g);
		CameraViewSet(local_8g);
		local_8g->mode = 2;
		pTask->disp = cameraDisplay;
		FUN_004c0320();
		late_execCancel();
		cameraready = 0;
		break;
	case 2:
		debug_disp_camera_timer = debug_disp_camera_timer + 1;
		if (DAT_05b4259c == 2)
		{
			DAT_05b4259c = 0;
			CameraReleaseEventCamera();
		}
		FUN_004bf1e0();
		FUN_004bf290();
		if (CameraManagerMi() == 0)
		{
			CameraManager();
		}
		if (pCameraSystemWork->G_boolSwitched == 0)
		{
			pCameraSystemWork->G_ulTimer = pCameraSystemWork->G_ulTimer + 1;
		}
		else
		{
			pCameraSystemWork->G_ulTimer = 0;
			pCameraSystemWork->G_boolSwitched = 0;
			if (GetAdjustMode() == 0 && DAT_05b42990 != 0)
			{
				local_cg = (int)GetPlayerWorkPointer(0);
				*(short *)((char *)local_cg + 0xa) = 0x1e;
			}
		}
		DAT_05b42990 = 0;
		CameraCameraMode(local_8g);
		CameraViewSet(local_8g);
		cameraDisplay(pTask);
		FUN_004bf0b0((struct _CameraSystemWork *)local_8g, (struct _CameraSystemWork *)pOldTaskWork);
		setChaseRingBuffer();
		FUN_004bddd0();
		if (DAT_05b4259c == 1)
		{
			DAT_05b4259c = 2;
		}
		cameraready = 1;
		break;
	}
	cameraTimer = cameraTimer + 1;
	eventReleaseTimer = eventReleaseTimer + 1;
}

// FUNCTION: SADX 0x004bb340
void InitCameraParam()
{
	struct NJS_POINT3 _vec;

	camcont_wp->tgtxpos = playertwp[0]->pos.x;
	camcont_wp->tgtypos = playertwp[0]->pos.y + 7.5f;
	camcont_wp->tgtzpos = playertwp[0]->pos.z;
	camcont_wp->angx = 0;
	camcont_wp->angy = 0;
	camcont_wp->angz = 0;
	camcont_wp->tgtdist = DAT_025d4f40 * 50.0f;
	_vec.x = 0.0f;
	_vec.y = 20.0f;
	_vec.z = 0.0f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (playertwp[0]->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)playertwp[0]->ang.z);
	}
	if (playertwp[0]->ang.x != 0)
	{
		njRotateX(0, (unsigned short)playertwp[0]->ang.x);
	}
	UNKNOWN_ROTATE_Y_MACRO(0, 0x4000 - playertwp[0]->ang.y);
	njCalcVector(0, &_vec, &_vec);
	njPopMatrix(1);
	camcont_wp->camxpos = camcont_wp->tgtxpos + _vec.x + 3.0f;
	camcont_wp->camypos = camcont_wp->tgtypos + _vec.y;
	camcont_wp->camzpos = camcont_wp->tgtzpos + _vec.z + 3.0f;
	CamcontSetCameraLOOKAT(camera_twp);
	cameraTimer = 0;
	eventReleaseTimer = 0;
}

// FUNCTION: SADX 0x004bb4f0
void CameraManager()
{
	unsigned short local_14;
	signed char local_dg;
	struct _OBJ_CAMERAENTRY *local_ci;
	short local_8g;

	if (boolCameraCollision == 0)
	{
		return;
	}
	somethingElseManager();
	if (pCameraSystemWork->G_scCameraMode == 0x40 || pCameraSystemWork->G_scCameraMode == 0x4c)
	{
		return;
	}
	local_14 = ssStageNumber << 8 | ssActNumber;
	if (objCameraEntryTable[(local_14 & 0xff)] == 0)
	{
		return;
	}
LAB_004bb55a:
	local_ci = pObjCameraEntry + (*pNumCameraEntry - 1);
	local_dg = pCameraSystemWork->G_scCameraLevel;
	for (local_8g = *pNumCameraEntry - 1; local_8g > 0; local_8g--)
	{
		if (pObjCameraMode[local_ci->scMode].scCameraLevel >= pCameraSystemWork->G_scCameraLevel)
		{
			switch (pCameraSystemWork->G_scCameraLevel)
			{
			case 0:
				if (pObjCameraMode[local_ci->scMode].scCameraLevel != 4)
				{
					FUN_004bbd30((unsigned short)local_8g, local_ci);
				}
				break;
			case 1:
			case 3:
				if (pObjCameraMode[local_ci->scMode].scCameraLevel != 4)
				{
					CameraManagerRegional((unsigned short)local_8g, local_ci);
				}
				break;
			case 2:
				CameraManagerEvent((unsigned short)local_8g, local_ci);
			}
			if (pCameraSystemWork->G_scCameraLevel < local_dg)
			{
				goto LAB_004bb55a;
			}
		}
		local_ci--;
	}
}

// FUNCTION: SADX 0x004bb690
long CameraManagerMi()
{
	long local_10;
	struct _OBJ_CAMERAENTRY *local_ci;
	short local_8g;

	if (pCameraSystemWork->G_scCameraLevel == 5)
	{
		return 0;
	}
	if (pCameraSystemWork->G_scCameraMode == 0x40 || pCameraSystemWork->G_scCameraMode == 0x4c)
	{
		return 0;
	}
	if (GetPlayerNumber() == 0 && playertwp[0]->mode == 0x2c)
	{
		return 0;
	}
	if (pMiNumCameraEntry == 0)
	{
		return 0;
	}
	if (*pMiNumCameraEntry == 0)
	{
		return 0;
	}
	local_10 = 0;
	if (playertwp[0] != 0)
	{
		for (local_8g = *pMiNumCameraEntry - 1; local_8g >= 0; local_8g--)
		{
			local_ci = pMiObjCameraEntry + local_8g;
			if (local_ci->scPriority < 1)
			{
				continue;
			}
			if ((DAT_05ccc9cf[local_ci->scPriority] & 1) == 0)
			{
				continue;
			}
			switch (local_ci->scColType)
			{
			case 0:
				local_10 = CameraCollisionShpere(local_ci);
				break;
			case 1:
				local_10 = CameraCollisionPlane(local_ci);
				break;
			case 2:
				local_10 = CameraCollisionCube(local_ci);
			}
			if (local_10 != 0)
			{
				CameraSetCameraMi(local_ci);
				break;
			}
		}
	}
	if (local_10 == 0)
	{
		FUN_004bb9a0();
	}
	return local_10;
}

// FUNCTION: SADX 0x004bb800
void CameraSetCameraMi(struct _OBJ_CAMERAENTRY *pCameraEntry)
{
	if (cameralevelbackupMi.inMicamera == 0)
	{
		cameralevelbackupMi.G_scCameraLevel = pCameraSystemWork->G_scCameraLevel;
		cameralevelbackupMi.G_ssCameraEntry = pCameraSystemWork->G_ssCameraEntry;
		cameralevelbackupMi.G_scCameraAttribute = pCameraSystemWork->G_scCameraAttribute;
		cameralevelbackupMi.G_scCameraMode = pCameraSystemWork->G_scCameraMode;
		cameralevelbackupMi.G_pfnCamera = pCameraSystemWork->G_pfnCamera;
		if (pCameraSystemWork->G_ssCameraEntry != -1)
		{
			cameralevelbackupMi.ucAdjType = pCameraEntry->ucAdjType;
		}
		else
		{
			cameralevelbackupMi.ucAdjType = 0x15;
		}
		cameralevelbackupMi.fnAdjust = pObjCameraAdjust[cameralevelbackupMi.ucAdjType].fnAdjust;
	}
	else if (cameralevelbackupMi.pCameraEntry == pCameraEntry)
	{
		return;
	}
	cameralevelbackupMi.pCameraEntry = pCameraEntry;
	pCameraSystemWork->G_scCameraLevel = pCameraEntry->scColType;
	pCameraSystemWork->G_ssCameraEntry = -2;
	pCameraSystemWork->G_pCameraEntry = pCameraEntry;
	pCameraSystemWork->G_scCameraMode = pCameraEntry->scMode;
	pCameraSystemWork->G_pfnCamera = pObjCameraMode[pCameraSystemWork->G_scCameraMode].fnCamera;
	pCameraSystemWork->G_scCameraAdjust = pCameraEntry->ucAdjType;
	pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].fnAdjust;
	if (pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].slAttribute != 0)
	{
		pCameraSystemWork->G_scCameraAttribute = 1;
	}
	else
	{
		pCameraSystemWork->G_scCameraAttribute = 0;
	}
	pObjAdjustParam->counter = 0;
	pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
	pCameraSystemWork->G_boolSwitched = 1;
	cameralevelbackupMi.inMicamera = 1;
}

// FUNCTION: SADX 0x004bb9a0
void FUN_004bb9a0()
{
	if (cameralevelbackupMi.inMicamera == 0)
	{
		return;
	}
	pCameraSystemWork->G_ssCameraEntry = cameralevelbackupMi.G_ssCameraEntry;
	pCameraSystemWork->G_scCameraAttribute = cameralevelbackupMi.G_scCameraAttribute;
	pCameraSystemWork->G_scCameraMode = cameralevelbackupMi.G_scCameraMode;
	pCameraSystemWork->G_pfnCamera = cameralevelbackupMi.G_pfnCamera;
	pCameraSystemWork->G_scCameraLevel = cameralevelbackupMi.G_scCameraLevel;
	pCameraSystemWork->G_scCameraAdjust = cameralevelbackupMi.ucAdjType;
	pCameraSystemWork->G_pfnAdjust = cameralevelbackupMi.fnAdjust;
	pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
	pCameraSystemWork->G_boolSwitched = 1;
	pCameraSystemWork->G_ulTimer = 0;
	pObjAdjustParam->counter = 0;
	cameralevelbackupMi.inMicamera = 0;
}

// FUNCTION: SADX 0x004bba70
void somethingElseManager()
{
	if ((free_camera_mode & 2) != 0)
	{
		if (pCameraSystemWork->G_scCameraMode == 0x40 || pCameraSystemWork->G_scCameraMode == 0x4c)
		{
			CameraReleaseCollisionCamera();
			SetAdjustMode(5);
		}
	}
	else if (current_event != -1)
	{
		if (pCameraSystemWork->G_scCameraMode == 0x40 || pCameraSystemWork->G_scCameraMode == 0x4c)
		{
			CameraReleaseCollisionCamera();
			SetAdjustMode(5);
		}
	}
	else
	{
		eventReleaseTimer++;
		if (perG[0].x2 == 0 && perG[0].y2 == 0)
		{
			if (UNKNOWN_CAMERA_CONDITION)
			{
				if (pCameraSystemWork->G_scCameraMode == 0x40 || pCameraSystemWork->G_scCameraMode == 0x4c)
				{
					if ((perG[0].on & 0x606) != 0 || (perG[0].x1 << 8) != 0 || (perG[0].y1 << 8) != 0 || Player_stop_flag == 0)
					{
						CameraReleaseCollisionCamera();
						SetAdjustMode(5);
						if (gpCharTwp != 0 && ssStageNumber == 3 && ssActNumber == 0 && GetPlayerNumber() == 0 && gpCharTwp->mode == 0x2d)
						{
							FUN_004bf070(0x31);
						}
					}
				}
			}
			else if ((ssStageNumber != 9 || (ssActNumber != 2 && ssActNumber != 3)) && pCameraSystemWork->G_scCameraMode != 0x4c)
			{
				CameraSetCollisionCamera(0x4c, 0xb);
			}
		}
		else if (pCameraSystemWork->G_scCameraMode != 0x40 && pCameraSystemWork->G_scCameraLevel != 2 && Player_stop_flag != 0)
		{
			switch (pCameraSystemWork->G_scCameraMode)
			{
			case 0x17:
			case 0x18:
			case 0x19:
			case 0x1c:
			case 0x1d:
			case 0x1e:
				break;
			default:
				if ((unsigned int)eventReleaseTimer > 0x1e && pCameraSystemWork->G_scCameraLevel != 4)
				{
					CameraSetCollisionCamera(0x40, 5);
				}
				break;
			}
		}
		else if (pCameraSystemWork->G_scCameraMode == 0x40)
		{
			if ((perG[0].on & 0x606) != 0 || (perG[0].x1 << 8) != 0 || (perG[0].y1 << 8) != 0 || Player_stop_flag == 0)
			{
				CameraReleaseCollisionCamera();
				SetAdjustMode(5);
			}
		}
	}
}

// FUNCTION: SADX 0x004bbcf0
void CanselCAMSURVEY()
{
	if (pCameraSystemWork->G_scCameraMode == 0x40 || pCameraSystemWork->G_scCameraMode == 0x4c)
	{
		CameraReleaseCollisionCamera();
		SetAdjustMode(5);
	}
}

// FUNCTION: SADX 0x004bbd30
void FUN_004bbd30(short param_1, struct _OBJ_CAMERAENTRY *param_2)
{
	long local_8;

	local_8 = 0;
	if (pCameraSystemWork->G_ssCameraEntry != param_1 && playertwp[0] != 0)
	{
		switch (param_2->scColType)
		{
		case 0:
			local_8 = CameraCollisionShpere(param_2);
			break;
		case 1:
			local_8 = CameraCollisionPlane(param_2);
			break;
		case 2:
			local_8 = CameraCollisionCube(param_2);
		}
		if (local_8 != 0)
		{
			CameraSetCamera((unsigned char)param_2->scMode, (unsigned short)param_1);
		}
	}
}

// FUNCTION: SADX 0x004bbdd0
void CameraManagerRegional(short ssCameraEntry, struct _OBJ_CAMERAENTRY *pCameraEntry)
{
	long local_8;

	if (pCameraSystemWork->G_ssCameraEntry == ssCameraEntry)
	{
		if (playertwp[0] != 0)
		{
			UNKNOWN_CAMERA_COLLISION_MACRO(local_8, pCameraEntry);
			if (local_8 == 0)
			{
				CameraCancelCamera();
			}
		}
	}
	else if (pObjCameraMode[pCameraEntry->scMode].scCameraLevel > pCameraSystemWork->G_scCameraLevel)
	{
		UNKNOWN_CAMERA_COLLISION_MACRO(local_8, pCameraEntry);
		if (local_8 != 0)
		{
			CameraSetCamera(pCameraEntry->scMode, ssCameraEntry);
		}
	}
	else if (pObjCameraMode[pCameraEntry->scMode].scCameraLevel == pCameraSystemWork->G_scCameraLevel && playertwp[0] != 0 && pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].scPriority < pCameraEntry->scPriority)
	{
		UNKNOWN_CAMERA_COLLISION_MACRO(local_8, pCameraEntry);
		if (local_8 != 0)
		{
			CameraCancelCamera();
			CameraSetCamera(pCameraEntry->scMode, ssCameraEntry);
		}
	}
}

// FUNCTION: SADX 0x004bbf90
void CameraManagerEvent(short ssCameraEntry, struct _OBJ_CAMERAENTRY *pCameraEntry)
{
	long local_8j;
	int local_cg;

	local_8j = 0;
	if (pObjCameraMode[pCameraEntry->scMode].scCameraLevel == 4)
	{
		switch (*(char *)((char *)pCameraEntry + 3))
		{
		case 1:
			local_8j = CameraCollisionPlane(pCameraEntry);
			break;
		}
		if (local_8j != 0)
		{
			local_cg = 2;
			while (pCameraSystemWork->G_ssRestoreLevel[local_cg] != 0)
			{
				local_cg = pCameraSystemWork->G_ssRestoreLevel[local_cg];
			}
			if (pObjCameraEntry[ssCameraEntry].scMode != 0x3d)
			{
				pCameraSystemWork->G_scRestoreCameraMode[local_cg] = pObjCameraEntry[ssCameraEntry].scMode;
			}
			pCameraSystemWork->G_scRestoreCameraAdjust[local_cg] = pObjCameraEntry[ssCameraEntry].ucAdjType;
			if (pObjCameraEntry[ssCameraEntry].scMode != 0x3d)
			{
				pCameraSystemWork->G_pfnRestoreCamera[local_cg] = pObjCameraMode[pCameraEntry->scMode].fnCamera;
			}
			pCameraSystemWork->G_pfnRestoreAdjust[local_cg] = pObjCameraAdjust[pObjCameraEntry[ssCameraEntry].ucAdjType].fnAdjust;
		}
	}
	else if (playertwp[0] != 0 && pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].scPriority < pCameraEntry->scPriority)
	{
		UNKNOWN_CAMERA_COLLISION_MACRO(local_8j, pCameraEntry);
		if (local_8j != 0)
		{
			CameraReleaseEventCamera();
			CameraSetCamera(pCameraEntry->scMode, ssCameraEntry);
		}
	}
}

// FUNCTION: SADX 0x004bc160
void InitFreeCamera()
{
	free_camera_mode |= 0x8000000c;
	fcwrk.timer = 0x3c;
}

// FUNCTION: SADX 0x004bc180
void ResetFreeCamera()
{
	free_camera_mode = free_camera_mode | 0x80000008;
	fcwrk.timer = 0x3c;
}

// FUNCTION: SADX 0x004bc1a0
void SetFreeCameraMode(long sw)
{
	if (sw != 0)
	{
		if ((free_camera_mode & 4) == 0)
		{
			free_camera_mode |= 4;
			free_camera_mode |= 0x80000000;
		}
	}
	else
	{
		free_camera_mode &= 0xfffffffb;
		free_camera_mode |= 0x80000000;
	}
}

// FUNCTION: SADX 0x004bc200
void SetFreeCamera(long sw)
{
	if (sw != 0)
	{
		if ((free_camera_mode & 1) == 0)
		{
			free_camera_mode = free_camera_mode | 1;
			free_camera_mode = free_camera_mode | 0x80000000;
		}
	}
	else
	{
		free_camera_mode = free_camera_mode & 0xfffffffe;
		free_camera_mode = free_camera_mode | 0x80000000;
	}
}

// FUNCTION: SADX 0x004bc260
long GetFreeCamera()
{
	return (free_camera_mode & 1) != 0;
}

// FUNCTION: SADX 0x004bc280
void CameraCameraMode(struct taskwk *pTaskWork)
{
	if (pCameraSystemWork->G_pfnCamera != 0)
	{
		oldTaskWork = *pTaskWork;
		camcont_wp->camxpos = pTaskWork->pos.x;
		camcont_wp->camypos = pTaskWork->pos.y;
		camcont_wp->camzpos = pTaskWork->pos.z;
		free_camera_mode &= ~2;
		if ((free_camera_mode & 1) != 0 && freecameramode(pTaskWork) != 0)
		{
			free_camera_mode |= 2;
		}
		if ((free_camera_mode & 2) == 0)
		{
			free_camera_mode |= 0x80000000;
			if ((pCameraSystemWork->G_scCameraAttribute & 2) != 0)
			{
				DAT_05b429a4 = externCameraParam;
				DAT_05b429a4.ulTimer = pCameraSystemWork->G_ulTimer;
				pCameraSystemWork->G_pfnCamera(&DAT_05b429a4);
			}
			else
			{
				FUN_004bef20(pCameraSystemWork->G_ssCameraEntry == -2 ? (struct _CameraSystemWork *)pCameraSystemWork->G_pCameraEntry : (struct _CameraSystemWork *)(pObjCameraEntry + pCameraSystemWork->G_ssCameraEntry));
				pCameraSystemWork->G_pfnCamera(&DAT_05b429a4);
			}
		}
		switch (pCameraSystemWork->G_scCameraDirect)
		{
		case 3:
			CamcontSetCameraCAMSTATUS(pTaskWork);
			break;
		case 2:
			CamcontSetCameraLOOKAT(pTaskWork);
			break;
		case 1:
			CamcontSetCameraTGTOFST(pTaskWork);
		}
		if ((free_camera_mode & 2) != 0)
		{
			pObjCameraAdjust[0x1b].fnAdjust(pTaskWork, pOldTaskWork, pObjAdjustParam);
			return;
		}
		if ((pCameraSystemWork->G_ulTimer != 0 || (pCameraSystemWork->G_scCameraAttribute & 1) == 0) && cameraTimer > 0x3c)
		{
			pCameraSystemWork->G_pfnAdjust(pTaskWork, pOldTaskWork, pObjAdjustParam);
			pObjAdjustParam->counter++;
		}
	}
}

// FUNCTION: SADX 0x004bc490
int freecameramode(struct taskwk *pTaskWork)
{
	struct NJS_POINT3 local_38g;
	long local_2cg;
	float local_28;
	int local_24;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	if (fcwrk.timer != 0)
	{
		fcwrk.timer--;
	}
	else
	{
		free_camera_mode &= ~8;
	}
	if ((free_camera_mode & 1) == 0)
	{
		return 0;
	}
	if ((free_camera_mode & 4) == 0)
	{
		return 0;
	}
	if ((playertwp[0]->flag & 0x2000) != 0)
	{
		return 0;
	}
	if (pCameraSystemWork->G_scCameraMode == 0x4b)
	{
		return 0;
	}
	if (pCameraSystemWork->G_scCameraMode == -1)
	{
		return 0;
	}
	if (checkfreecameraarea(0) != 0)
	{
		return 0;
	}
	if ((free_camera_mode & 8) != 0)
	{
		return 0;
	}
	if ((free_camera_mode & ~0x7fffffff) != 0)
	{
		setdistdata();
		local_38g.x = pTaskWork->pos.x - playertwp[0]->pos.x;
		local_38g.y = pTaskWork->pos.y - playertwp[0]->pos.y - 10.5f;
		local_38g.z = pTaskWork->pos.z - playertwp[0]->pos.z;
		local_28 = (float)fabs(njScalor(&local_38g));
		___njUnitVector(&local_38g);
		fcwrk._ang.y = (long)(atan2((double)local_38g.x, (double)local_38g.z) * 65536.0 / 6.283184);
		fcwrk._ang.x = -((int)(asin((double)local_38g.y) * 65536.0 / 6.283184));
		fcwrk._ang.z = 0;
		if (local_28 >= fcwrk.dist1 && local_28 <= fcwrk.dist2)
		{
			fcwrk.dist0 = local_28;
			fcwrk.dist = fcwrk.dist0;
		}
		else
		{
			fcwrk.dist0 = fcwrk.dist1;
			fcwrk.dist = fcwrk.dist0;
		}
		calcfreecamerapos();
		fcwrk.campos = fcwrk.pos;
		fcwrk.counter = 0;
		fcwrk.pang.x = 0;
		fcwrk.pang.y = 0;
		fcwrk.pang.z = 0;
		free_camera_mode |= 0x40000000;
	}
	if ((free_camera_mode & 0x40000000) != 0)
	{
		if ((free_camera_mode & ~0x7fffffff) == 0)
		{
			setdistdata();
			fcwrk.counter = 0;
			fcwrk.dist0 = fcwrk.dist1;
			fcwrk.dist = fcwrk.dist0;
			calcfreecamerapos();
			fcwrk.campos = fcwrk.pos;
		}
		local_24 = 0x3c;
		do
		{
			fcwrk.dist0 = fcwrk.dist;
			fcwrk.dist *= 1.2;
			if (fcwrk.dist >= fcwrk.dist2)
			{
				fcwrk.dist = fcwrk.dist2;
				break;
			}
			calcfreecamerapos();
			fcwrk.cammovepos = fcwrk.campos;
			fcwrk.camspd.x = fcwrk.cammovepos.x - fcwrk.campos.x;
			fcwrk.camspd.y = fcwrk.cammovepos.y - fcwrk.campos.y;
			fcwrk.camspd.z = fcwrk.cammovepos.z - fcwrk.campos.z;
			local_14 = fcwrk.campos;
			local_20 = fcwrk.camspd;
			MSetPositionWIgnoreAttribute(&local_14, &local_20, 0, 0x400002, 10.0f);
			fcwrk.campos.x = local_14.x + local_20.x;
			fcwrk.campos.y = local_14.y + local_20.y;
			fcwrk.campos.z = local_14.z + local_20.z;
			if (--local_24 == 0)
			{
				break;
			}
		} while (fcwrk.dist0 != fcwrk.dist);
		free_camera_mode &= 0x3fffffff;
	}
	if (fcwrk.pang.y > 0)
	{
		if ((fcwrk.pang.y -= 0x20) < 0)
		{
			fcwrk.pang.y = 0;
		}
	}
	else if (fcwrk.pang.y < 0)
	{
		fcwrk.pang.y += 0x20;
		if (fcwrk.pang.y > 0)
		{
			fcwrk.pang.y = 0;
		}
	}
	if (perG[0].x2 > 0)
	{
		if (fcwrk.pang.y < 0x100)
		{
			fcwrk.pang.y += 0x40;
		}
	}
	else if (perG[0].x2 < 0)
	{
		if (fcwrk.pang.y > -0x100)
		{
			fcwrk.pang.y -= 0x40;
		}
	}
	else if ((perG[0].r << 8) - 0x8000 > 0x80)
	{
		if (fcwrk.pang.y < 0x100)
		{
			fcwrk.pang.y += 0x40;
		}
	}
	else if ((perG[0].l << 8) - 0x8000 > 0x80 && fcwrk.pang.y > -0x100)
	{
		fcwrk.pang.y -= 0x40;
	}
	fcwrk._ang.y += fcwrk.pang.y;
	if (fcwrk.pang.x > 0)
	{
		if ((fcwrk.pang.x -= 0x20) < 0)
		{
			fcwrk.pang.x = 0;
		}
	}
	else if (fcwrk.pang.x < 0)
	{
		fcwrk.pang.x += 0x20;
		if (fcwrk.pang.x > 0)
		{
			fcwrk.pang.x = 0;
		}
	}
	if (perG[0].y2 > 0 && fcwrk.pang.x < 0x100)
	{
		fcwrk.pang.x += 0x40;
	}
	if (perG[0].y2 < 0 && fcwrk.pang.x > -0x100)
	{
		fcwrk.pang.x -= 0x40;
	}
	fcwrk._ang.x += fcwrk.pang.x;
	if (fcwrk._ang.x < -0x3000)
	{
		fcwrk._ang.x = -0x2fff;
	}
	if (fcwrk._ang.x > -0x200)
	{
		fcwrk._ang.x = -0x201;
	}
	fcwrk.dist = fcwrk.dist0;
	local_2cg = 0;
	local_24 = 0;
	calcfreecamerapos();
	fcwrk.cammovepos = fcwrk.pos;
	fcwrk.camspd.x = fcwrk.cammovepos.x - fcwrk.campos.x;
	fcwrk.camspd.y = fcwrk.cammovepos.y - fcwrk.campos.y;
	fcwrk.camspd.z = fcwrk.cammovepos.z - fcwrk.campos.z;
	local_14 = fcwrk.campos;
	local_20 = fcwrk.camspd;
	local_2cg = MSetPositionWIgnoreAttribute(&local_14, &local_20, 0, 0x400002, 10.0f);
	if (local_2cg != 0)
	{
		local_24++;
	}
	if (local_2cg != 0)
	{
		local_14 = fcwrk.campos;
		local_20 = fcwrk.camspd;
		local_2cg = MSetPositionWIgnoreAttribute(&local_14, &local_20, 0, 0x400002, 8.0f);
		if (local_2cg != 0)
		{
			local_24++;
		}
	}
	fcwrk.pos.x = local_14.x + local_20.x;
	fcwrk.pos.y = local_14.y + local_20.y;
	fcwrk.pos.z = local_14.z + local_20.z;
	fcwrk.campos = fcwrk.pos;
	local_38g.x = playermwp[0]->spd.x;
	local_38g.y = playermwp[0]->spd.y;
	local_38g.z = playermwp[0]->spd.z;
	if (fabs(local_38g.x) < 1.0f)
	{
		local_38g.x = 0.0f;
	}
	else
	{
		local_38g.x *= 1.1;
	}
	if (GetPlayerCharacterName(0) == 6 && playertwp[0]->mode == 0x1f && fabs(local_38g.y) >= 2.0f && fabs(local_38g.y) <= 4.0f)
	{
		local_38g.y = 0.0f;
	}
	if (fabs(local_38g.y) < 1.0f)
	{
		local_38g.y = 0.0f;
	}
	else
	{
		local_38g.y *= 1.1;
	}
	if (fabs(local_38g.z) < 1.0f)
	{
		local_38g.z = 0.0f;
	}
	else
	{
		local_38g.z *= 1.1;
	}
	local_38g.x = fcwrk.campos.x - playertwp[0]->pos.x - local_38g.x;
	local_38g.y = fcwrk.campos.y - playertwp[0]->pos.y - local_38g.y - 10.5f;
	local_38g.z = fcwrk.campos.z - playertwp[0]->pos.z - local_38g.z;
	___njUnitVector(&local_38g);
	fcwrk._ang.y = (long)(atan2((double)local_38g.x, (double)local_38g.z) * 65536.0 / 6.283184);
	fcwrk._ang.x = -((int)(asin((double)local_38g.y) * 65536.0 / 6.283184));
	local_38g.x = fcwrk.campos.x - playertwp[0]->pos.x;
	local_38g.y = fcwrk.campos.y - playertwp[0]->pos.y - 10.5f;
	local_38g.z = fcwrk.campos.z - playertwp[0]->pos.z;
	fcwrk.dist = (float)fabs(njScalor(&local_38g));
	if (fcwrk.dist > fcwrk.dist2)
	{
		fcwrk.counter++;
	}
	else
	{
		fcwrk.counter = 0;
	}
	if (fcwrk.counter > 0x14)
	{
		free_camera_mode |= 0x40000000;
	}
	switch (local_24)
	{
	case 0:
		fcwrk.dist *= 1.2;
		if (fcwrk.dist >= fcwrk.dist2)
		{
			fcwrk.dist = fcwrk.dist2;
		}
		break;
	default:
		if (fcwrk.dist <= fcwrk.dist1)
		{
			fcwrk.dist = fcwrk.dist1;
		}
	}
	fcwrk.dist0 = fcwrk.dist;
	camcont_wp->camxpos = fcwrk.campos.x;
	camcont_wp->camypos = fcwrk.campos.y;
	camcont_wp->camzpos = fcwrk.campos.z;
	return 1;
}

struct FUN_004bcfb0_0
{
	struct NJS_POINT3 field_0x0;
	struct NJS_POINT3 field_0xc;
};

// FUNCTION: SADX 0x004bcfb0
long checkfreecameraarea(int sw)
{
	// GLOBAL: SADX 0x025d52d8
	static struct FUN_004bcfb0_0 DAT_025d52d8[1] = {{{-879.92505f, 1094.8132f, -2744.2886f}, {-1056.0548f, 1237.469f, -2942.0908f}}};
	// GLOBAL: SADX 0x025d52c0
	static struct FUN_004bcfb0_0 DAT_025d52c0[1] = {{{5375.526f, -8807.623f, 951.6305f}, {5259.136f, -6145.732f, 747.8932f}}};
	// GLOBAL: SADX 0x025d5290
	static struct FUN_004bcfb0_0 DAT_025d5290[2] = {{{-180.16243f, 146.90646f, -969.8981f}, {-144.99043f, -1.930317f, -1026.2922f}}, {{654.98413f, -11.645189f, -515.7044f}, {1136.0242f, 274.50162f, 38.031963f}}};
	// GLOBAL: SADX 0x025d5248
	static struct FUN_004bcfb0_0 DAT_025d5248[3] = {{{-893.1886f, 91.78495f, -880.01044f}, {-1076.8323f, 225.33005f, -847.2369f}}, {{-893.0353f, 96.0244f, -1308.5825f}, {-1057.2048f, 207.00208f, -1267.125f}}, {{115.49887f, 21.823364f, 269.51468f}, {-30.790846f, 115.32376f, 166.74812f}}};
	// GLOBAL: SADX 0x025d5230
	static struct FUN_004bcfb0_0 DAT_025d5230[1] = {{{3.447945f, 935.31946f, 1892.6493f}, {-156.7438f, 585.7714f, 2133.603f}}};
	// GLOBAL: SADX 0x025d5200
	static struct FUN_004bcfb0_0 DAT_025d5200[2] = {{{436.99115f, -410.25433f, 3444.7217f}, {217.80536f, -300.66666f, 3502.0144f}}, {{346.00586f, -500.00665f, 3933.8242f}, {633.70764f, -198.09251f, 3840.3987f}}};
	// GLOBAL: SADX 0x025d51a0
	static struct FUN_004bcfb0_0 DAT_025d51a0[4] = {{{266.5845f, 70.67868f, -1472.7853f}, {15.024959f, 271.27502f, -958.8872f}}, {{-348.38266f, 112.685165f, -97.555214f}, {-11.879943f, 218.74582f, 35.908775f}}, {{380.85202f, 440.2066f, 2113.5493f}, {1438.5388f, -1337.3307f, 1330.9087f}}, {{6921.437f, -2418.7678f, 909.7478f}, {6636.1416f, -2690.9097f, 1252.9111f}}};
	// GLOBAL: SADX 0x025d5140
	static struct FUN_004bcfb0_0 DAT_025d5140[4] = {{{2127.152f, 325.2282f, -778.6377f}, {2420.037f, 561.5112f, -392.61435f}}, {{816.019f, 675.6508f, -19.499983f}, {1923.8389f, 81.03412f, 601.68695f}}, {{1302.7347f, 154.90295f, -1486.9338f}, {1219.5359f, 236.2978f, -1427.6816f}}, {{1972.1464f, 5227.94f, -2252.115f}, {2179.019f, 5409.671f, -2427.9548f}}};
	// GLOBAL: SADX 0x025d5128
	static struct FUN_004bcfb0_0 DAT_025d5128[1] = {{{1063.2115f, -862.5512f, -1161.9437f}, {1231.2247f, -1020.4596f, -986.1529f}}};
	// GLOBAL: SADX 0x025d5110
	static struct FUN_004bcfb0_0 DAT_025d5110[1] = {{{195.17386f, 293.40662f, -420.29495f}, {247.38457f, 268.24854f, -335.6748f}}};
	// GLOBAL: SADX 0x025d5080
	static struct FUN_004bcfb0_0 DAT_025d5080[6] = {{{460.06378f, -100.0f, 1036.3483f}, {757.3086f, 300.0f, 663.7454f}}, {{107.39672f, -5.672203f, 821.8368f}, {17.416956f, 51.886726f, 706.5288f}}, {{422.4095f, -3.215744f, 591.0996f}, {491.2862f, 55.770344f, 709.14136f}}, {{488.78162f, -2.608637f, 315.17584f}, {102.511635f, 121.67744f, 133.52518f}}, {{646.5411f, 348.95502f, 327.42862f}, {-67.73854f, 116.89624f, 573.5485f}}, {{85.00839f, -18.308342f, 430.386f}, {449.2116f, 100.03677f, 639.50977f}}};
	// GLOBAL: SADX 0x025d5038
	static struct FUN_004bcfb0_0 DAT_025d5038[3] = {{{-586.4636f, -100.0f, 1471.726f}, {-303.07782f, 300.0f, 1618.7773f}}, {{-12.936095f, 123.88276f, 1331.5386f}, {136.48009f, 61.655205f, 1531.6177f}}, {{-597.6105f, 64.53591f, 1078.3835f}, {-502.76053f, 163.1042f, 1135.8904f}}};
	// GLOBAL: SADX 0x025d5020
	static struct FUN_004bcfb0_0 DAT_025d5020[1] = {{{470.05646f, -40.858887f, 607.2967f}, {548.27515f, -10.586212f, 668.09564f}}};
	// GLOBAL: SADX 0x025d4fc0
	static struct FUN_004bcfb0_0 DAT_025d4fc0[4] = {{{1029.4772f, -100.0f, 1062.4766f}, {86.44293f, 300.0f, 567.4447f}}, {{508.99884f, -7.48843f, 1149.7589f}, {643.62024f, 111.704575f, 964.61414f}}, {{367.18817f, 41.58783f, 1418.899f}, {707.67773f, 108.8026f, 1808.6587f}}, {{723.966f, 99.10821f, 1228.7695f}, {641.3529f, 11.716782f, 1393.389f}}};
	// GLOBAL: SADX 0x025d4f8c
	static struct FUN_004bcfb0_0 DAT_025d4f8c[2] = {{{-284.79462f, -100.0f, 1654.1855f}, {-205.0072f, 300.0f, 1744.0913f}}, {{-430.75296f, -100.0f, 1642.7891f}, {-220.40051f, 300.0f, 1470.931f}}};
	// GLOBAL: SADX 0x025d4f74
	static struct FUN_004bcfb0_0 DAT_025d4f74[1] = {{{-97.3188f, -72.289406f, 101.652626f}, {122.245766f, -12.753349f, -99.51169f}}};
	// GLOBAL: SADX 0x025d4f5c
	static struct FUN_004bcfb0_0 DAT_025d4f5c[1] = {{{1424.4255f, 195.65663f, 788.08466f}, {1479.3789f, 244.08142f, 780.5586f}}};
	int local_3c;
	struct NJS_POINT3 local_38o;
	struct NJS_POINT3 local_2cl;
	struct FUN_004bcfb0_0 *local_20;
	struct NJS_POINT3 local_1c;
	int local_ci;
	int local_8g;

	local_8g = 0;
	local_3c = 0;
	if (sw == 0)
	{
		switch (ssStageNumber << 8 | ssActNumber)
		{
		case 0x101:
			local_20 = DAT_025d52d8;
			local_8g = 1;
			break;
		case 0x202:
			local_20 = DAT_025d52c0;
			local_8g = 1;
			break;
		case 0x301:
			local_20 = DAT_025d5290;
			local_8g = 2;
			break;
		case 0x402:
			local_20 = DAT_025d5248;
			local_8g = 3;
			break;
		case 0x501:
			local_20 = DAT_025d5230;
			local_8g = 1;
			break;
		case 0x600:
			local_20 = DAT_025d5200;
			local_8g = 2;
			break;
		case 0x701:
			local_20 = DAT_025d51a0;
			local_8g = 4;
			break;
		case 0xa00:
			local_20 = DAT_025d5140;
			local_8g = 4;
			break;
		case 0xa01:
			local_20 = DAT_025d5128;
			local_8g = 1;
			break;
		case 0xc01:
			local_20 = DAT_025d5110;
			local_8g = 1;
			break;
		case 0x1a00:
			local_20 = DAT_025d5080;
			local_8g = 6;
			break;
		case 0x1a01:
			local_20 = DAT_025d5038;
			local_8g = 3;
			break;
		case 0x1a02:
			local_20 = DAT_025d5020;
			local_8g = 1;
			break;
		case 0x1a03:
			local_20 = DAT_025d4fc0;
			local_8g = 4;
			break;
		case 0x1a04:
			local_20 = DAT_025d4f8c;
			local_8g = 2;
			break;
		case 0x1d05:
			local_20 = DAT_025d4f74;
			local_8g = 1;
			break;
		case 0x2100:
			local_20 = DAT_025d4f5c;
			local_8g = 1;
			break;
		}
	}
	for (local_ci = 0; local_ci < local_8g; local_ci++)
	{
		local_2cl = local_20[local_ci].field_0x0;
		local_38o = local_20[local_ci].field_0xc;
		if (local_2cl.x > local_38o.x)
		{
			local_2cl.x = local_20[local_ci].field_0xc.x;
			local_38o.x = local_20[local_ci].field_0x0.x;
		}
		if (local_2cl.y > local_38o.y)
		{
			local_2cl.y = local_20[local_ci].field_0xc.y;
			local_38o.y = local_20[local_ci].field_0x0.y;
		}
		if (local_2cl.z > local_38o.z)
		{
			local_2cl.z = local_20[local_ci].field_0xc.z;
			local_38o.z = local_20[local_ci].field_0x0.z;
		}
		local_38o.x -= local_2cl.x;
		local_38o.y -= local_2cl.y;
		local_38o.z -= local_2cl.z;
		local_1c.x = playertwp[0]->pos.x - local_2cl.x;
		local_1c.y = playertwp[0]->pos.y - local_2cl.y;
		local_1c.z = playertwp[0]->pos.z - local_2cl.z;
		if (local_1c.x >= 0.0f && local_1c.y >= 0.0f && local_1c.z >= 0.0f && local_1c.x <= local_38o.x && local_1c.y <= local_38o.y && local_1c.z <= local_38o.z)
		{
			local_3c = 1;
			break;
		}
	}
	return local_3c;
}

// FUNCTION: SADX 0x004bd3d0
void setdistdata()
{
	int local_ci;
	int local_10;
	int local_8g;
	local_8g = ((short)ssStageNumber << 8) | (short)ssActNumber;
	local_ci = (unsigned char)(local_8g >> 8);
	local_10 = (unsigned char)local_8g;
	switch (local_ci)
	{
	case 0xc:
		if (GetPlayerCharacterName(0) == 5)
		{
			fcwrk.dist1 = 15.0;
			fcwrk.dist2 = 30.0;
		}
		else
		{
			fcwrk.dist1 = 15.0;
			fcwrk.dist2 = 50.0;
		}
		break;
	case 0x21:
		if (local_10 == 2)
		{
			fcwrk.dist1 = 16.0;
			fcwrk.dist2 = 50.0;
		}
		else
		{
			fcwrk.dist1 = 16.0;
			fcwrk.dist2 = 70.0;
		}
		break;
	default:
		fcwrk.dist1 = 16.0;
		fcwrk.dist2 = 70.0;
		break;
	}
}

// FUNCTION: SADX 0x004bd4b0
void calcfreecamerapos()
{
	struct NJS_POINT3 pos;
	struct Angle3 local_14;

	local_14.x = fcwrk._ang.x;
	local_14.y = fcwrk._ang.y;
	local_14.z = 0;
	pos.x = 0.0f;
	pos.y = 0.0f;
	pos.z = fcwrk.dist;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	if (local_14.y != 0)
	{
		njRotateY(0, (unsigned short)local_14.y);
	}
	if (local_14.x != 0)
	{
		njRotateX(0, (unsigned short)local_14.x);
	}
	if (local_14.z != 0)
	{
		njRotateZ(0, (unsigned short)local_14.z);
	}
	njCalcPoint(0, &pos, &pos);
	njPopMatrix(1);
	fcwrk.pos.x = playertwp[0]->pos.x + pos.x;
	fcwrk.pos.y = playertwp[0]->pos.y + pos.y + 10.5f;
	fcwrk.pos.z = playertwp[0]->pos.z + pos.z;
}

// FUNCTION: SADX 0x004bd5a0
void CameraViewSet(struct taskwk *pTaskWork)
{
	struct NJS_POINT3 local_94j;
	struct NJS_POINT3 local_88;
	struct NJS_POINT3 local_7cu;
	struct NJS_CMOTION_DATA data;
	int local_60;
	struct NJS_CAMERA View2;
	struct NJS_POINT3 local_18o;
	long local_8g;

	if (DAT_05b4259c != 0)
	{
		data.pos = &local_7cu.x;
		data.vect = &local_18o.x;
		data.roll = (long *)&local_60;
		data.ang = &local_8g;
		njGetCameraMotion(DAT_05b425cc->camera, DAT_05b425cc->motion, &data, fActionFrame);
		___njSetPerspective(local_8g);
		View2 = View;
		View2.px = local_7cu.x;
		View2.py = local_7cu.y;
		View2.pz = local_7cu.z;
		View2.vx = local_18o.x;
		View2.vy = local_18o.y;
		View2.vz = local_18o.z;
		View2.roll = local_60;
		njSetCamera(&View2);
		switch ((ssStageNumber << 8 | ssActNumber) >> 8)
		{
		case 0x20:
			camera_twp->ang.y = 0;
		}
	}
	else
	{
		local_88.x = 0.0f;
		local_88.y = 0.0f;
		local_88.z = -1.0f;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		if ((unsigned short)pTaskWork->ang.y != 0)
		{
			njRotateY(0, (unsigned short)pTaskWork->ang.y);
		}
		if ((unsigned short)pTaskWork->ang.x != 0)
		{
			njRotateX(0, (unsigned short)pTaskWork->ang.x);
		}
		if ((unsigned short)-pTaskWork->ang.z != 0)
		{
			njRotateZ(0, (unsigned short)-pTaskWork->ang.z);
		}
		njCalcVector(0, &local_88, &local_94j);
		njPopMatrix(1);
		View.roll = -pTaskWork->ang.z;
		View.px = pTaskWork->pos.x + pCameraSystemWork->G_vecCameraOffset.x;
		View.py = pTaskWork->pos.y + pCameraSystemWork->G_vecCameraOffset.y;
		View.pz = pTaskWork->pos.z + pCameraSystemWork->G_vecCameraOffset.z;
		View.vx = local_94j.x;
		View.vy = local_94j.y;
		View.vz = local_94j.z;
		njSetCamera(&View);
		pCameraSystemWork->G_vecCameraOffset.x = 0.0f;
		pCameraSystemWork->G_vecCameraOffset.y = 0.0f;
		pCameraSystemWork->G_vecCameraOffset.z = 0.0f;
	}
	FUN_005b5aa0();
}

// FUNCTION: SADX 0x004bd800
long CameraCollisionShpere(struct _OBJ_CAMERAENTRY *pCameraEntry)
{
	float fVar4;
	float fVar1;
	float fVar2;
	float fVar3;
	fVar1 = playertwp[0]->pos.x - *(float *)((char *)pCameraEntry + 8);
	fVar4 = playertwp[0]->pos.y - *(float *)((char *)pCameraEntry + 0xc) + 4.0;
	fVar2 = playertwp[0]->pos.z - *(float *)((char *)pCameraEntry + 0x10);
	fVar3 = fVar1 * fVar1 + fVar4 * fVar4 + fVar2 * fVar2;
	if (fVar3 < *(float *)((char *)pCameraEntry + 0x1c))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x004bd880
long CameraCollisionPlane(struct _OBJ_CAMERAENTRY *pCameraEntry)
{
	float local_b8;
	float local_b4;
	float local_b0;
	float local_ac;
	float local_a8i;
	struct NJS_POINT3 local_a4z;
	struct NJS_POINT3 local_98m;
	NJS_MATRIX local_8cj;
	struct NJS_POINT3 local_4c;
	struct NJS_POINT3 local_40u;
	float local_34k;
	struct NJS_POINT3 local_30m;
	struct NJS_LINE lnTrack;
	float local_8g;

	local_34k = pCameraEntry->xColPos;
	local_4c.z = pCameraEntry->yColPos;
	local_8g = pCameraEntry->zColPos;
	local_4c.x = pCameraEntry->xColScl;
	local_4c.y = pCameraEntry->yColScl;
	local_ac = local_34k - playertwp[0]->pos.x;
	local_a8i = local_4c.z - playertwp[0]->pos.y + 4.0f;
	local_b0 = local_8g - playertwp[0]->pos.z;
	local_b8 = local_ac * local_ac + local_a8i * local_a8i + local_b0 * local_b0;
	local_b4 = local_4c.x * local_4c.x + local_4c.y * local_4c.y;
	if (local_b8 > local_b4)
	{
		return 0;
	}
	GetPlayerPosition(0, 1, &local_40u, 0);
	GetPlayerPosition(0, 2, &local_a4z, 0);
	local_40u.y += 4.0f;
	local_a4z.y += 4.0f;
	njUnitMatrix(&local_8cj);
	FUN_0067d830((float *)&local_8cj, local_34k, local_4c.z, local_8g);
	if (pCameraEntry->xColAng != 0)
	{
		njRotateX(&local_8cj, pCameraEntry->xColAng);
	}
	if (pCameraEntry->yColAng != 0)
	{
		njRotateY(&local_8cj, pCameraEntry->yColAng);
	}
	njInvertMatrix(&local_8cj);
	njCalcPoint(&local_8cj, &local_a4z, &local_30m);
	local_a4z = local_30m;
	njCalcPoint(&local_8cj, &local_40u, &local_30m);
	local_40u = local_30m;
	if (local_a4z.z < 0.0f && local_40u.z < 0.0f)
	{
		return 0;
	}
	else if (local_a4z.z > 0.0f && local_40u.z > 0.0f)
	{
		return 0;
	}
	lnTrack.px = local_a4z.x;
	lnTrack.py = local_a4z.y;
	lnTrack.pz = local_a4z.z;
	lnTrack.vx = local_40u.x - local_a4z.x;
	lnTrack.vy = local_40u.y - local_a4z.y;
	lnTrack.vz = local_40u.z - local_a4z.z;
	njDistanceL2PL(&lnTrack, &plCollision, &local_98m);
	if (local_98m.x > local_4c.x)
	{
		return 0;
	}
	else if (-local_4c.x > local_98m.x)
	{
		return 0;
	}
	else if (local_98m.y > local_4c.y)
	{
		return 0;
	}
	else if (-local_4c.y > local_98m.y)
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x004bdbb0
long CameraCollisionCube(struct _OBJ_CAMERAENTRY *pCameraEntry)
{
	float local_90h;
	float local_8cl;
	float local_88;
	float local_84;
	float local_80;
	NJS_MATRIX local_7cn;
	float local_38n;
	float local_34m;
	float local_30g;
	float local_2c;
	struct NJS_POINT3 local_28g;
	float local_1cm;
	struct NJS_POINT3 local_18;
	float local_8g;

	local_1cm = pCameraEntry->xColPos;
	local_2c = pCameraEntry->yColPos;
	local_8g = pCameraEntry->zColPos;
	local_34m = pCameraEntry->xColScl;
	local_30g = pCameraEntry->yColScl;
	local_38n = pCameraEntry->zColScl;
	local_84 = local_1cm - playertwp[0]->pos.x;
	local_80 = local_2c - playertwp[0]->pos.y + 4.0f;
	local_88 = local_8g - playertwp[0]->pos.z;
	local_90h = local_84 * local_84 + local_80 * local_80 + local_88 * local_88;
	local_8cl = local_34m * local_34m + local_30g * local_30g + local_38n * local_38n;
	if (local_90h > local_8cl)
	{
		return 0;
	}
	GetPlayerPosition(0, 1, &local_28g, 0);
	local_28g.y += 4.0f;
	njUnitMatrix(&local_7cn);
	FUN_0067d830((float *)&local_7cn, local_1cm, local_2c, local_8g);
	if (pCameraEntry->xColAng != 0)
	{
		njRotateX(&local_7cn, pCameraEntry->xColAng);
	}
	if (pCameraEntry->yColAng != 0)
	{
		njRotateY(&local_7cn, pCameraEntry->yColAng);
	}
	njInvertMatrix(&local_7cn);
	njCalcPoint(&local_7cn, &local_28g, &local_18);
	if (local_18.x > local_34m)
	{
		return 0;
	}
	else if (-local_34m > local_18.x)
	{
		return 0;
	}
	else if (local_18.y > local_30g)
	{
		return 0;
	}
	else if (-local_30g > local_18.y)
	{
		return 0;
	}
	else if (local_18.z > local_38n)
	{
		return 0;
	}
	else if (-local_38n > local_18.z)
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x004bddd0
void FUN_004bddd0()
{
	if (pCameraSystemWork->G_scCameraLevel == 0 && (perG[0].press & camera_button) != 0)
	{
		while (1)
		{
			pCameraSystemWork->G_scCameraMode++;
			if (pCameraSystemWork->G_scCameraMode >= numCameraMode)
			{
				pCameraSystemWork->G_scCameraMode = 0;
			}
			if (pObjCameraMode[pCameraSystemWork->G_scCameraMode].boolManual != 1 || pCameraSystemWork->G_scCameraLevel != 0)
			{
				continue;
			}
			CameraSetNormalCamera((unsigned short)pCameraSystemWork->G_scCameraMode, 0);
			return;
		}
	}
}

// FUNCTION: SADX 0x004bde80
void CamcontSetCameraCAMSTATUS(struct taskwk *pTaskWork)
{
	pTaskWork->pos.x = camcont_wp->camxpos;
	pTaskWork->pos.y = camcont_wp->camypos;
	pTaskWork->pos.z = camcont_wp->camzpos;
	pTaskWork->ang.x = camcont_wp->angx;
	pTaskWork->ang.y = camcont_wp->angy;
	pTaskWork->ang.z = camcont_wp->angz;
}

// FUNCTION: SADX 0x004bdee0
void CamcontSetCameraLOOKAT(struct taskwk *pTaskWork)
{
	float local_10;
	float local_8g;
	float local_cj;

	pTaskWork->pos.x = camcont_wp->camxpos;
	pTaskWork->pos.y = camcont_wp->camypos;
	pTaskWork->pos.z = camcont_wp->camzpos;
	local_10 = camcont_wp->camxpos - camcont_wp->tgtxpos;
	local_8g = camcont_wp->camzpos - camcont_wp->tgtzpos;
	pTaskWork->ang.y = (long)(atan2((double)local_10, (double)local_8g) * 65536.0 / 6.283184);
	local_cj = njSqrt(local_10 * local_10 + local_8g * local_8g);
	pTaskWork->ang.x = (long)(atan2((double)(camcont_wp->tgtypos - camcont_wp->camypos), (double)local_cj) * 65536.0 / 6.283184);
	pTaskWork->ang.z = camcont_wp->angz;
}

// FUNCTION: SADX 0x004bdfe0
void CamcontSetCameraTGTOFST(struct taskwk *pTaskWork)
{
	float fVar1;
	fVar1 = njCos(camcont_wp->angx) * camcont_wp->tgtdist;
	pTaskWork->pos.y = camcont_wp->tgtypos - njSin(camcont_wp->angx) * camcont_wp->tgtdist;
	pTaskWork->pos.x = njSin(camcont_wp->angy) * fVar1 + camcont_wp->tgtxpos;
	pTaskWork->pos.z = njCos(camcont_wp->angy) * fVar1 + camcont_wp->tgtzpos;
	pTaskWork->ang.x = camcont_wp->angx;
	pTaskWork->ang.y = camcont_wp->angy;
	pTaskWork->ang.z = camcont_wp->angz;
}

// FUNCTION: SADX 0x004be0b0
void AddCameraOffset(struct NJS_POINT3 *vecOffset)
{
	pCameraSystemWork->G_vecCameraOffset.x += vecOffset->x;
	pCameraSystemWork->G_vecCameraOffset.y += vecOffset->y;
	pCameraSystemWork->G_vecCameraOffset.z += vecOffset->z;
}

// FUNCTION: SADX 0x004be110
void CameraSetCamera(signed char scCameraMode, short ssCameraEntry)
{
	int local_10;
	int local_cj;
	char local_5i;
	local_5i = pObjCameraMode[scCameraMode].scCameraLevel;
	local_10 = pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].scPriority;
	local_cj = pObjCameraEntry[ssCameraEntry].scPriority;
	pCameraSystemWork->G_ssRestoreLevel[local_5i] = pCameraSystemWork->G_scCameraLevel;
	pCameraSystemWork->G_ssRestoreEntry[local_5i] = pCameraSystemWork->G_ssCameraEntry;
	pCameraSystemWork->G_scRestoreAttribute[local_5i] = pCameraSystemWork->G_scCameraAttribute;
	pCameraSystemWork->G_scRestoreCameraMode[local_5i] = pCameraSystemWork->G_scCameraMode;
	pCameraSystemWork->G_pfnRestoreCamera[local_5i] = pCameraSystemWork->G_pfnCamera;
	if (pCameraSystemWork->G_ssCameraEntry != -1)
	{
		pCameraSystemWork->G_scRestoreCameraAdjust[local_5i] = pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].ucAdjType;
	}
	else
	{
		pCameraSystemWork->G_scRestoreCameraAdjust[local_5i] = 0x15;
	}
	pCameraSystemWork->G_pfnRestoreAdjust[local_5i] = pObjCameraAdjust[pCameraSystemWork->G_scRestoreCameraAdjust[local_5i]].fnAdjust;
	pCameraSystemWork->G_scCameraLevel = local_5i;
	pCameraSystemWork->G_ssCameraEntry = ssCameraEntry;
	pCameraSystemWork->G_scCameraMode = scCameraMode;
	pCameraSystemWork->G_pfnCamera = pObjCameraMode[scCameraMode].fnCamera;
	if (local_10 < local_cj)
	{
		DAT_05b42990 = 1;
	}
	if (0xa <= local_10 && local_cj >= 0xa)
	{
		pCameraSystemWork->G_scCameraAdjust = 0;
	}
	else
	{
		pCameraSystemWork->G_scCameraAdjust = pObjCameraEntry[ssCameraEntry].ucAdjType;
	}
	pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].fnAdjust;
	pObjAdjustParam->counter = 0;
	if (pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].slAttribute != 0)
	{
		pCameraSystemWork->G_scCameraAttribute = pCameraSystemWork->G_scCameraAttribute | 1;
	}
	else
	{
		pCameraSystemWork->G_scCameraAttribute = 0;
	}
	pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
	pCameraSystemWork->G_boolSwitched = 1;
}

// FUNCTION: SADX 0x004be350
void CameraCancelCamera()
{
	int local_10;
	int local_cj;
	char local_5i;
	local_5i = pCameraSystemWork->G_scCameraLevel;
	local_10 = pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].scPriority;
	local_cj = pObjCameraEntry[pCameraSystemWork->G_ssRestoreEntry[local_5i]].scPriority;
	pCameraSystemWork->G_ssCameraEntry = pCameraSystemWork->G_ssRestoreEntry[local_5i];
	pCameraSystemWork->G_scCameraAttribute = pCameraSystemWork->G_scRestoreAttribute[local_5i];
	pCameraSystemWork->G_scCameraMode = pCameraSystemWork->G_scRestoreCameraMode[local_5i];
	pCameraSystemWork->G_pfnCamera = pCameraSystemWork->G_pfnRestoreCamera[local_5i];
	pCameraSystemWork->G_scCameraLevel = (char)pCameraSystemWork->G_ssRestoreLevel[local_5i];
	if (0xa <= local_10 && local_cj >= 0xa)
	{
		pCameraSystemWork->G_scCameraAdjust = 0;
	}
	else
	{
		pCameraSystemWork->G_scCameraAdjust = pCameraSystemWork->G_scRestoreCameraAdjust[local_5i];
	}
	if (local_10 < local_cj)
	{
		DAT_05b42990 = 1;
	}
	if (0xa <= local_10 && local_cj >= 0xa)
	{
		pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust->fnAdjust;
	}
	else
	{
		pCameraSystemWork->G_pfnAdjust = pCameraSystemWork->G_pfnRestoreAdjust[local_5i];
	}
	pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
	pCameraSystemWork->G_boolSwitched = 1;
	pCameraSystemWork->G_ulTimer = 0;
	pObjAdjustParam->counter = 0;
}

// FUNCTION: SADX 0x004be4d0
void CameraSetNormalCamera(short ssCameraMode, unsigned char ucAdjustType)
{
	if (pCameraSystemWork->G_scCameraLevel == 0)
	{
		pCameraSystemWork->G_ssRestoreLevel[0] = pCameraSystemWork->G_scCameraLevel;
		pCameraSystemWork->G_ssRestoreEntry[0] = pCameraSystemWork->G_ssCameraEntry;
		pCameraSystemWork->G_scRestoreAttribute[0] = pCameraSystemWork->G_scCameraAttribute;
		pCameraSystemWork->G_scRestoreCameraMode[0] = pCameraSystemWork->G_scCameraMode;
		pCameraSystemWork->G_pfnRestoreCamera[0] = pCameraSystemWork->G_pfnCamera;
		if (pCameraSystemWork->G_ssCameraEntry != -1)
		{
			pCameraSystemWork->G_scRestoreCameraAdjust[0] = pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].ucAdjType;
		}
		else
		{
			pCameraSystemWork->G_scRestoreCameraAdjust[0] = 0x15;
		}
		pCameraSystemWork->G_pfnRestoreAdjust[0] = pObjCameraAdjust[pCameraSystemWork->G_scRestoreCameraAdjust[0]].fnAdjust;
		pCameraSystemWork->G_ssCameraEntry = -1;
		pCameraSystemWork->G_scCameraLevel = 0;
		pCameraSystemWork->G_scCameraMode = ssCameraMode;
		pCameraSystemWork->G_pfnCamera = pObjCameraMode[ssCameraMode].fnCamera;
		pCameraSystemWork->G_scCameraAdjust = ucAdjustType;
		pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust[ucAdjustType].fnAdjust;
		pObjAdjustParam->counter = 0;
		if (pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].slAttribute != 0)
		{
			pCameraSystemWork->G_scCameraAttribute = pCameraSystemWork->G_scCameraAttribute | 1;
		}
		pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
		pCameraSystemWork->G_boolSwitched = 1;
	}
}

// FUNCTION: SADX 0x004be650
void CameraSetEventCamera(short ssCameraMode, unsigned char ucAdjustType)
{
	CanselCAMSURVEY();
	if (pCameraSystemWork->G_scCameraLevel <= 2)
	{
		if (pCameraSystemWork->G_scCameraLevel != 2)
		{
			pCameraSystemWork->G_ssRestoreLevel[2] = pCameraSystemWork->G_scCameraLevel;
			pCameraSystemWork->G_ssRestoreEntry[2] = pCameraSystemWork->G_ssCameraEntry;
			pCameraSystemWork->G_scRestoreAttribute[2] = pCameraSystemWork->G_scCameraAttribute;
			pCameraSystemWork->G_scRestoreCameraMode[2] = pCameraSystemWork->G_scCameraMode;
			pCameraSystemWork->G_pfnRestoreCamera[2] = pCameraSystemWork->G_pfnCamera;
			if (pCameraSystemWork->G_ssCameraEntry != -1)
			{
				pCameraSystemWork->G_scRestoreCameraAdjust[2] = pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].ucAdjType;
			}
			else
			{
				pCameraSystemWork->G_scRestoreCameraAdjust[2] = 0x15;
			}
			pCameraSystemWork->G_pfnRestoreAdjust[2] = pObjCameraAdjust[pCameraSystemWork->G_scRestoreCameraAdjust[2]].fnAdjust;
			pCameraSystemWork->G_scCameraLevel = 2;
		}
		pCameraSystemWork->G_ssCameraEntry = -1;
		pCameraSystemWork->G_scCameraMode = (signed char)ssCameraMode;
		pCameraSystemWork->G_pfnCamera = pObjCameraMode[ssCameraMode].fnCamera;
		pCameraSystemWork->G_scCameraAdjust = ucAdjustType;
		pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust[ucAdjustType].fnAdjust;
		pObjAdjustParam->counter = 0;
		pCameraSystemWork->G_scCameraAttribute = 2;
		if (pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].slAttribute != 0)
		{
			pCameraSystemWork->G_scCameraAttribute |= 1;
		}
		pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
		pCameraSystemWork->G_boolSwitched = 1;
	}
}

// FUNCTION: SADX 0x004be800
void CameraSetEventCameraFunc(void (*fnCamera)(struct _OBJ_CAMERAPARAM *), unsigned char ucAdjustType, signed char scCameraDirect)
{
	CanselCAMSURVEY();
	if (pCameraSystemWork->G_scCameraLevel <= 2)
	{
		if (pCameraSystemWork->G_scCameraLevel != 2)
		{
			pCameraSystemWork->G_ssRestoreLevel[2] = pCameraSystemWork->G_scCameraLevel;
			pCameraSystemWork->G_ssRestoreEntry[2] = pCameraSystemWork->G_ssCameraEntry;
			pCameraSystemWork->G_scRestoreAttribute[2] = pCameraSystemWork->G_scCameraAttribute;
			pCameraSystemWork->G_scRestoreCameraMode[2] = pCameraSystemWork->G_scCameraMode;
			pCameraSystemWork->G_pfnRestoreCamera[2] = pCameraSystemWork->G_pfnCamera;
			if (pCameraSystemWork->G_ssCameraEntry != -1)
			{
				pCameraSystemWork->G_scRestoreCameraAdjust[2] = pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].ucAdjType;
			}
			else
			{
				pCameraSystemWork->G_scRestoreCameraAdjust[2] = 0x15;
			}
			pCameraSystemWork->G_pfnRestoreAdjust[2] = pObjCameraAdjust[pCameraSystemWork->G_scRestoreCameraAdjust[2]].fnAdjust;
			pCameraSystemWork->G_scCameraLevel = 2;
		}
		pCameraSystemWork->G_ssCameraEntry = -1;
		pCameraSystemWork->G_scCameraMode = 0xff;
		pCameraSystemWork->G_pfnCamera = fnCamera;
		pCameraSystemWork->G_scCameraAdjust = ucAdjustType;
		pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].fnAdjust;
		pObjAdjustParam->counter = 0;
		pCameraSystemWork->G_scCameraAttribute = 2;
		if (pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].slAttribute != 0)
		{
			pCameraSystemWork->G_scCameraAttribute = pCameraSystemWork->G_scCameraAttribute | 1;
		}
		pCameraSystemWork->G_scCameraDirect = scCameraDirect;
		pCameraSystemWork->G_boolSwitched = 1;
	}
}

// FUNCTION: SADX 0x004be9a0
void CameraReleaseEventCamera()
{
	if (pCameraSystemWork->G_scCameraLevel == 2)
	{
		pCameraSystemWork->G_ssCameraEntry = pCameraSystemWork->G_ssRestoreEntry[2];
		pCameraSystemWork->G_scCameraAttribute = pCameraSystemWork->G_scRestoreAttribute[2];
		pCameraSystemWork->G_scCameraMode = pCameraSystemWork->G_scRestoreCameraMode[2];
		pCameraSystemWork->G_pfnCamera = pCameraSystemWork->G_pfnRestoreCamera[2];
		pCameraSystemWork->G_scCameraAdjust = pCameraSystemWork->G_scRestoreCameraAdjust[2];
		pCameraSystemWork->G_pfnAdjust = pCameraSystemWork->G_pfnRestoreAdjust[2];
		pCameraSystemWork->G_scCameraLevel = (char)pCameraSystemWork->G_ssRestoreLevel[2];
		pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
		pCameraSystemWork->G_boolSwitched = 1;
		pCameraSystemWork->G_ulTimer = 0;
		pObjAdjustParam->counter = 0;
		if (pCameraSystemWork->G_scCameraLevel == 0 && DAT_05b42a78 != -1)
		{
			CameraSetNormalCamera((short)DAT_05b42a78, default_camera_adjust);
		}
	}
	eventReleaseTimer = 0;
}

// FUNCTION: SADX 0x004beac0
void CameraSetCollisionCameraFunc(void (*fnCamera)(struct _OBJ_CAMERAPARAM *), unsigned char ucAdjustType, signed char scCameraDirect)
{
	if (pCameraSystemWork->G_scCameraLevel <= 4)
	{
		if (pCameraSystemWork->G_scCameraLevel != 4)
		{
			pCameraSystemWork->G_ssRestoreLevel[4] = pCameraSystemWork->G_scCameraLevel;
			pCameraSystemWork->G_ssRestoreEntry[4] = pCameraSystemWork->G_ssCameraEntry;
			pCameraSystemWork->G_scRestoreAttribute[4] = pCameraSystemWork->G_scCameraAttribute;
			pCameraSystemWork->G_scRestoreCameraMode[4] = pCameraSystemWork->G_scCameraMode;
			pCameraSystemWork->G_pfnRestoreCamera[4] = pCameraSystemWork->G_pfnCamera;
			if (pCameraSystemWork->G_ssCameraEntry != -1)
			{
				pCameraSystemWork->G_scRestoreCameraAdjust[4] = pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].ucAdjType;
			}
			else
			{
				pCameraSystemWork->G_scRestoreCameraAdjust[4] = 0x15;
			}
			pCameraSystemWork->G_pfnRestoreAdjust[4] = pObjCameraAdjust[pCameraSystemWork->G_scRestoreCameraAdjust[4]].fnAdjust;
			pCameraSystemWork->G_scCameraLevel = 4;
		}
		pCameraSystemWork->G_ssCameraEntry = -1;
		pCameraSystemWork->G_scCameraMode = 0xff;
		pCameraSystemWork->G_pfnCamera = fnCamera;
		pCameraSystemWork->G_scCameraAdjust = ucAdjustType;
		pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].fnAdjust;
		pObjAdjustParam->counter = 0;
		pCameraSystemWork->G_scCameraAttribute = 2;
		if (pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].slAttribute != 0)
		{
			pCameraSystemWork->G_scCameraAttribute = pCameraSystemWork->G_scCameraAttribute | 1;
		}
		pCameraSystemWork->G_scCameraDirect = scCameraDirect;
		pCameraSystemWork->G_boolSwitched = 1;
	}
}

// FUNCTION: SADX 0x004bec60
void CameraSetCollisionCamera(short ssCameraMode, unsigned char ucAdjustType)
{
	if (pCameraSystemWork->G_scCameraLevel <= 4)
	{
		if (pCameraSystemWork->G_scCameraLevel != 4)
		{
			pCameraSystemWork->G_ssRestoreLevel[4] = pCameraSystemWork->G_scCameraLevel;
			pCameraSystemWork->G_ssRestoreEntry[4] = pCameraSystemWork->G_ssCameraEntry;
			pCameraSystemWork->G_scRestoreAttribute[4] = pCameraSystemWork->G_scCameraAttribute;
			pCameraSystemWork->G_scRestoreCameraMode[4] = pCameraSystemWork->G_scCameraMode;
			pCameraSystemWork->G_pfnRestoreCamera[4] = pCameraSystemWork->G_pfnCamera;
			if (pCameraSystemWork->G_ssCameraEntry != -1)
			{
				pCameraSystemWork->G_scRestoreCameraAdjust[4] = pObjCameraEntry[pCameraSystemWork->G_ssCameraEntry].ucAdjType;
			}
			else
			{
				pCameraSystemWork->G_scRestoreCameraAdjust[4] = 0x15;
			}
			pCameraSystemWork->G_pfnRestoreAdjust[4] = pObjCameraAdjust[pCameraSystemWork->G_scRestoreCameraAdjust[4]].fnAdjust;
			pCameraSystemWork->G_scCameraLevel = 4;
		}
		pCameraSystemWork->G_ssCameraEntry = -1;
		pCameraSystemWork->G_scCameraMode = ssCameraMode;
		pCameraSystemWork->G_pfnCamera = pObjCameraMode[ssCameraMode].fnCamera;
		pCameraSystemWork->G_scCameraAdjust = ucAdjustType;
		pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust[ucAdjustType].fnAdjust;
		pObjAdjustParam->counter = 0;
		pCameraSystemWork->G_scCameraAttribute = 2;
		if (pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].slAttribute != 0)
		{
			pCameraSystemWork->G_scCameraAttribute = pCameraSystemWork->G_scCameraAttribute | 1;
		}
		pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
		pCameraSystemWork->G_boolSwitched = 1;
	}
}

// FUNCTION: SADX 0x004bee10
void CameraReleaseCollisionCamera()
{
	if (pCameraSystemWork->G_scCameraLevel == 4)
	{
		pCameraSystemWork->G_ssCameraEntry = pCameraSystemWork->G_ssRestoreEntry[4];
		pCameraSystemWork->G_scCameraAttribute = pCameraSystemWork->G_scRestoreAttribute[4];
		pCameraSystemWork->G_scCameraMode = pCameraSystemWork->G_scRestoreCameraMode[4];
		pCameraSystemWork->G_pfnCamera = pCameraSystemWork->G_pfnRestoreCamera[4];
		pCameraSystemWork->G_scCameraAdjust = pCameraSystemWork->G_scRestoreCameraAdjust[4];
		pCameraSystemWork->G_pfnAdjust = pCameraSystemWork->G_pfnRestoreAdjust[4];
		pCameraSystemWork->G_scCameraLevel = (char)pCameraSystemWork->G_ssRestoreLevel[4];
		pCameraSystemWork->G_scCameraDirect = pObjCameraMode[pCameraSystemWork->G_scCameraMode].scCameraDirectMode;
		pCameraSystemWork->G_boolSwitched = 1;
		pCameraSystemWork->G_ulTimer = 0;
		pObjAdjustParam->counter = 0;
		if (pCameraSystemWork->G_scCameraLevel == 0 && DAT_05b42a78 != -1)
		{
			CameraSetNormalCamera((short)DAT_05b42a78, (unsigned char)default_camera_adjust);
		}
	}
}

// FUNCTION: SADX 0x004bef20
void FUN_004bef20(struct _CameraSystemWork *param_1)
{
	DAT_05b429a4.xCamPos = *(float *)((char *)param_1 + 0x30);
	DAT_05b429a4.yCamPos = *(float *)((char *)param_1 + 0x34);
	DAT_05b429a4.zCamPos = *(float *)((char *)param_1 + 0x38);
	DAT_05b429a4.xDirPos = *(float *)((char *)param_1 + 0x24);
	DAT_05b429a4.yDirPos = *(float *)((char *)param_1 + 0x28);
	DAT_05b429a4.zDirPos = *(float *)((char *)param_1 + 0x2c);
	DAT_05b429a4.xCamAng = *(short *)((char *)param_1 + 0x20);
	DAT_05b429a4.yCamAng = *(short *)((char *)param_1 + 0x22);
	DAT_05b429a4.fDistance = *(float *)((char *)param_1 + 0x3c);
	DAT_05b429a4.ulTimer = (int)pCameraSystemWork->G_ulTimer;
}

// FUNCTION: SADX 0x004befb0
long IsEventCamera()
{
	if (pCameraSystemWork->G_scCameraLevel == 2)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x004befd0
long IsCompulsionCamera()
{
	if (pCameraSystemWork->G_scCameraLevel == 3)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x004beff0
unsigned long GetCameraTimer()
{
	return cameraTimer;
}

// FUNCTION: SADX 0x004bf000
void ResetCameraTimer()
{
	cameraTimer = 0;
}

// FUNCTION: SADX 0x004bf010
void SetAdjustMode(long AdjustType)
{
	pCameraSystemWork->G_scCameraAdjust = (char)AdjustType;
	pCameraSystemWork->G_pfnAdjust = pObjCameraAdjust[pCameraSystemWork->G_scCameraAdjust].fnAdjust;
	pObjAdjustParam->counter = 0;
}

// FUNCTION: SADX 0x004bf050
long GetAdjustMode()
{
	return pCameraSystemWork->G_scCameraAdjust;
}

// FUNCTION: SADX 0x004bf060
long GetCameraMode()
{
	return pCameraSystemWork->G_scCameraMode;
}

// FUNCTION: SADX 0x004bf070
void FUN_004bf070(int param_1)
{
	pCameraSystemWork->G_ssCameraEntry = 0xffff;
	pCameraSystemWork->G_scCameraMode = (char)param_1;
	pCameraSystemWork->G_pfnCamera = pObjCameraMode[param_1].fnCamera;
}

// FUNCTION: SADX 0x004bf0b0
void FUN_004bf0b0(struct _CameraSystemWork *param_1, struct _CameraSystemWork *param_2)
{
	float local_10m;
	float local_14;
	float local_8g;
	float local_cj;

	local_10m = *(float *)((char *)param_1 + 0x20) - *(float *)((char *)param_2 + 0x20);
	local_14 = *(float *)((char *)param_1 + 0x24) - *(float *)((char *)param_2 + 0x24);
	local_8g = *(float *)((char *)param_1 + 0x28) - *(float *)((char *)param_2 + 0x28);
	local_cj = local_10m * local_10m + local_14 * local_14 + local_8g * local_8g;
	if (0.010000000707805157 > local_cj)
	{
		if (DiffAngle(*(int *)((char *)param_1 + 0x14), *(int *)((char *)param_2 + 0x14)) < 0x5b)
		{
			if (DiffAngle(*(int *)((char *)param_1 + 0x18), *(int *)((char *)param_2 + 0x18)) < 0x5b)
			{
				if (DiffAngle(*(int *)((char *)param_1 + 0x1c), *(int *)((char *)param_2 + 0x1c)) < 0x5b)
				{
					switch (pCameraSystemWork->G_scCameraAdjust)
					{
						case 1:
							SetAdjustMode(3);
							break;
						case 0:
						case 2:
						case 3:
						case 4:
							SetAdjustMode(0);
							break;
					}
				}
			}
		}
	}
}

// FUNCTION: SADX 0x004bf1b0
void FUN_004bf1b0(void)
{
	___PlayerStatus_last_pos = playertwp[0]->pos;
}

// FUNCTION: SADX 0x004bf1e0
void FUN_004bf1e0(void)
{
	njSubVector(&___PlayerStatus_last_pos, &playertwp[0]->pos);
	if (0.10000000149011612 > njScalor(&___PlayerStatus_last_pos) && (playertwp[0]->flag & 1))
	{
		Player_stop_flag = 1;
	}
	else
	{
		Player_stop_flag = 0;
	}
	___PlayerStatus_last_pos = playertwp[0]->pos;
}

// FUNCTION: SADX 0x004bf260
void FUN_004bf260(void)
{
	___CameraInertia_last_pos = camera_twp->pos;
}

// FUNCTION: SADX 0x004bf290
void FUN_004bf290()
{
	CameraInertia.x = camera_twp->pos.x - ___CameraInertia_last_pos.x;
	CameraInertia.y = camera_twp->pos.y - ___CameraInertia_last_pos.y;
	CameraInertia.z = camera_twp->pos.z - ___CameraInertia_last_pos.z;
	___CameraInertia_last_pos = camera_twp->pos;
}

// FUNCTION: SADX 0x004bf300
long CheckAdjustCollisionMode()
{
	switch (GetAdjustMode())
	{
		case 5:
		case 7:
		case 9:
		case 0xb:
		case 0xd:
		case 0xf:
		case 0x11:
		case 0x13:
		case 0x15:
		case 0x17:
		case 0x19:
		case 0x1a:
			return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004bf360
void FUN_004bf360(char param_1)
{
	pCameraSystemWork->G_scCameraDirect = param_1;
}

// FUNCTION: SADX 0x004bf370
long CameraCameraAction(struct NJS_CACTION *caction, float frame)
{
	switch (DAT_05b4259c)
	{
		case 0:
			CameraSetEventCameraFunc((void (__cdecl *)(_OBJ_CAMERAPARAM *))FUN_005b5aa0, 0, 0);
		case 2:
			DAT_05b4259c = 1;
			DAT_05b425cc = caction;
			fActionFrame = frame;
			return 0;
		default:
			return 1;
	}
}

// FUNCTION: SADX 0x004bf3d0
long CameraAdditionalCollision(struct NJS_POINT3 *pos)
{
	unsigned short local_14;
	int local_10;
	short local_ci;
	struct _OBJ_CAMERAENTRY *local_8g;

	local_10 = 0;
	local_14 = ssStageNumber << 8 | ssActNumber;
	if (objCameraEntryTable[(local_14 & 0xff)] == 0)
	{
		return 0;
	}
	local_8g = pObjCameraEntry + (*pNumCameraEntry - 1);
	for (local_ci = *pNumCameraEntry - 1; local_ci > 0; local_ci--)
	{
		if (pObjCameraMode[local_8g->scMode].scCameraLevel == 4)
		{
			switch (local_8g->scColType)
			{
			case 0:
				local_10 = addcolShpere(local_8g, pos) + local_10;
				break;
			case 2:
				local_10 = addcolCube(local_8g, pos) + local_10;
			}
		}
		local_8g--;
	}
	return local_10;
}

// FUNCTION: SADX 0x004bf4c0
long CameraAdditionalPlane(struct NJS_POINT3 *src, struct NJS_POINT3 *pos)
{
	unsigned short local_14;
	int local_10;
	short local_ci;
	struct _OBJ_CAMERAENTRY *local_8g;

	local_10 = 0;
	local_14 = ssStageNumber << 8 | ssActNumber;
	if (objCameraEntryTable[(local_14 & 0xff)] == 0)
	{
		return 0;
	}
	local_8g = pObjCameraEntry + (*pNumCameraEntry - 1);
	for (local_ci = *pNumCameraEntry - 1; local_ci > 0; local_ci--)
	{
		if (pObjCameraMode[local_8g->scMode].scCameraLevel == 4)
		{
			switch (local_8g->scColType)
			{
			case 1:
				local_10 = addcolPlane(local_8g, src, pos) + local_10;
			}
		}
		local_8g--;
	}
	return local_10;
}

// FUNCTION: SADX 0x004bf590
long addcolShpere(struct _OBJ_CAMERAENTRY *entry, struct NJS_POINT3 *pos)
{
	struct NJS_POINT3 _vec;

	if (FUN_004bf650((float *)entry, &pos->x) == 1)
	{
		_vec.x = pos->x - entry->xColPos;
		_vec.y = pos->y - entry->yColPos;
		_vec.z = pos->z - entry->zColPos;
		___njUnitVector(&_vec);
		pos->x = _vec.x * entry->xColScl + entry->xColPos;
		pos->y = _vec.y * entry->xColScl + entry->yColPos;
		pos->z = _vec.z * entry->xColScl + entry->zColPos;
		return 1;
	}
	return 0;
}

// FUNCTION: SADX 0x004bf650
long FUN_004bf650(float *param_1, float *param_2)
{
	float fVar4;
	float fVar1;
	float fVar2;
	float fVar3;
	fVar1 = *param_2 - *(float *)((char *)param_1 + 8);
	fVar4 = param_2[1] - *(float *)((char *)param_1 + 0xc);
	fVar2 = param_2[2] - *(float *)((char *)param_1 + 0x10);
	fVar3 = fVar1 * fVar1 + fVar4 * fVar4 + fVar2 * fVar2;
	if (fVar3 < *(float *)((char *)param_1 + 0x1c))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

// FUNCTION: SADX 0x004bf6c0
long addcolPlane(struct _OBJ_CAMERAENTRY *entry, struct NJS_POINT3 *src, struct NJS_POINT3 *pos)
{
	struct NJS_LINE _line;
	NJS_MATRIX local_a4m;
	struct NJS_POINT3 local_64j;
	struct NJS_POINT3 local_58;
	struct NJS_POINT3 local_4cg;
	struct NJS_POINT3 local_40m;
	struct NJS_POINT3 local_34l;
	struct NJS_POINT3 local_28;
	float local_1c;
	struct NJS_POINT3 local_18;
	float local_8g;

	local_18.x = entry->xColPos - pos->x;
	local_18.y = entry->yColPos - pos->y;
	local_18.z = entry->zColPos - pos->z;
	local_8g = local_18.x * local_18.x + local_18.y * local_18.y + local_18.z * local_18.z;
	local_1c = entry->xColScl * entry->xColScl + entry->yColScl * entry->yColScl;
	if (local_8g > local_1c)
	{
		return 0;
	}
	local_34l.x = src->x - entry->xDirPos;
	local_34l.y = src->y - entry->yDirPos;
	local_34l.z = src->z - entry->zDirPos;
	local_28.x = pos->x - entry->xDirPos;
	local_28.y = pos->y - entry->yDirPos;
	local_28.z = pos->z - entry->zDirPos;
	if (njScalor(&local_34l) > njScalor(&local_28))
	{
		return 0;
	}
	local_58 = *src;
	local_64j = *pos;
	njUnitMatrix(&local_a4m);
	FUN_0067d830((float *)&local_a4m, entry->xColPos, entry->yColPos, entry->zColPos);
	if (entry->xColAng != 0)
	{
		njRotateX(&local_a4m, entry->xColAng);
	}
	if (entry->yColAng != 0)
	{
		njRotateY(&local_a4m, entry->yColAng);
	}
	njInvertMatrix(&local_a4m);
	njCalcPoint(&local_a4m, &local_58, &local_40m);
	local_58 = local_40m;
	njCalcPoint(&local_a4m, &local_64j, &local_40m);
	local_64j = local_40m;
	if (local_58.z < 0.0f && local_64j.z < 0.0f)
	{
		return 0;
	}
	else if (local_58.z > 0.0f && local_64j.z > 0.0f)
	{
		return 0;
	}
	_line.px = local_58.x;
	_line.py = local_58.y;
	_line.pz = local_58.z;
	_line.vx = local_64j.x - local_58.x;
	_line.vy = local_64j.y - local_58.y;
	_line.vz = local_64j.z - local_58.z;
	njDistanceL2PL(&_line, &DAT_025d52f0, &local_4cg);
	if (local_4cg.x > entry->xColScl)
	{
		return 0;
	}
	else if (-entry->xColScl > local_4cg.x)
	{
		return 0;
	}
	else if (local_4cg.y > entry->yColScl)
	{
		return 0;
	}
	else if (-entry->yColScl > local_4cg.y)
	{
		return 0;
	}
	*pos = *src;
	SetAdjustMode(0);
	return 0;
}

// FUNCTION: SADX 0x004bfa20
long addcolCube(struct _OBJ_CAMERAENTRY *entry, struct NJS_POINT3 *pos)
{
	struct NJS_POINT3 local_68k;
	NJS_MATRIX local_5c;
	struct NJS_POINT3 local_18;
	int local_8g;

	njUnitMatrix(&local_5c);
	FUN_0067d830((float *)&local_5c, entry->xColPos, entry->yColPos, entry->zColPos);
	if (entry->xColAng != 0)
	{
		njRotateX(&local_5c, entry->xColAng);
	}
	if (entry->yColAng != 0)
	{
		njRotateY(&local_5c, entry->yColAng);
	}
	njInvertMatrix(&local_5c);
	njCalcPoint(&local_5c, pos, &local_18);
	local_68k.x = fabs(local_18.x);
	if (local_68k.x > entry->xColScl)
	{
		return 0;
	}
	else
	{
		local_68k.y = fabs(local_18.y);
		if (local_68k.y > entry->yColScl)
		{
			return 0;
		}
		else
		{
			local_68k.z = fabs(local_18.z);
			if (local_68k.z > entry->zColScl)
			{
				return 0;
			}
		}
	}
	local_68k.x = entry->xColScl - local_68k.x;
	local_68k.y = entry->yColScl - local_68k.y;
	local_68k.z = entry->zColScl - local_68k.z;
	local_8g = 0;
	if (local_68k.y < local_68k.x)
	{
		local_8g = 1;
		if (local_68k.z < local_68k.y)
		{
			local_8g = 2;
		}
	}
	else if (local_68k.z < local_68k.x)
	{
		local_8g = 2;
	}
	switch (local_8g)
	{
	case 0:
		if (local_18.x > 0.0f)
		{
			local_18.x = entry->xColScl;
		}
		else
		{
			local_18.x = -entry->xColScl;
		}
		break;
	case 1:
		if (local_18.y > 0.0f)
		{
			local_18.y = entry->yColScl;
		}
		else
		{
			local_18.y = -entry->yColScl;
		}
		break;
	case 2:
		if (local_18.z > 0.0f)
		{
			local_18.z = entry->zColScl;
			break;
		}
		local_18.z = -entry->zColScl;
	}
	njInvertMatrix(&local_5c);
	njCalcPoint(&local_5c, &local_18, pos);
	return 1;
}

// FUNCTION: SADX 0x004bfcb0
void CameraPositionSmooth(struct NJS_POINT3 *last, struct NJS_POINT3 *pos)
{
	if (cubeColi != 0)
	{
		pos->x = (pos->x - last->x) * (float)(0x1e - cubeColi) * 0.03333333507180214 + last->x;
		pos->y = (pos->y - last->y) * (float)(0x1e - cubeColi) * 0.03333333507180214 + last->y;
		pos->z = (pos->z - last->z) * (float)(0x1e - cubeColi) * 0.03333333507180214 + last->z;
		cubeColi = cubeColi - 1;
	}
}

// FUNCTION: SADX 0x004bfd60
long MSetPositionNW(struct NJS_POINT3 *p, struct NJS_POINT3 *v, struct Angle3 *a, float r)
{
	return MSetPositionIgnoreAttribute(p, v, a, 0x400002, r);
}

// FUNCTION: SADX 0x004bfd90
void cameraDisplay(struct task *tp)
{
	CameraFilter();
}

// FUNCTION: SADX 0x004bfda0
void CameraFilter()
{
	struct NJS_LINE local_114;
	struct NJS_POINT3 local_fcl;
	struct NJS_POINT3 local_f0k;
	long local_e4;
	struct obj *local_e0;
	struct taskwk *local_dcu;
	struct NJS_POINT3 local_d8;
	struct NJS_POINT3 local_ccq;
	struct NJS_LINE local_c0p;
	struct NJS_LINE local_a8j;
	struct _OBJ_LANDCOLL *local_90l;
	struct NJS_POINT2 hvpos;
	struct zxsdwstr sdw;
	unsigned short local_30;
	struct NJS_LINE local_2cj;
	struct NJS_POINT3 local_14m;

	local_dcu = camera_twp;
	local_e4 = flagCameraNoUnderWater;
	if (ChkPause() == 0)
	{
		flagCameraNoUnderWater = 0;
	}
	if (local_e4 == 1)
	{
		return;
	}
	local_ccq.x = 0.0f;
	local_ccq.y = 0.0f;
	local_ccq.z = -1.5f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	njTranslateV(0, &local_dcu->pos);
	if (local_dcu->ang.y != 0)
	{
		njRotateY(0, (unsigned short)local_dcu->ang.y);
	}
	if (local_dcu->ang.x != 0)
	{
		njRotateX(0, (unsigned short)local_dcu->ang.x);
	}
	njCalcPoint(0, &local_ccq, &local_ccq);
	local_a8j.px = local_ccq.x;
	local_a8j.py = local_ccq.y;
	local_a8j.pz = local_ccq.z;
	local_a8j.vx = 0.0f;
	local_a8j.vy = 0.0f;
	local_a8j.vz = -1.0f;
	njCalcVector(0, (struct NJS_POINT3 *)&local_a8j.vx, (struct NJS_POINT3 *)&local_a8j.vx);
	njPopMatrix(1);
	sdw.pos = local_ccq;
	local_90l = LandCollList;
	ListGroundForCollision(local_ccq.x, local_ccq.y, local_ccq.z, 200.0f);
	local_d8.y = 1000000.0f;
	local_14m.y = -1000000.0f;
	for (local_30 = 0; local_30 < numLandCollList; local_30++)
	{
		local_e0 = local_90l[local_30].pObject;
		if (local_90l[local_30].pTask != 0)
		{
			local_f0k.x = local_e0->pos[0] - local_ccq.x;
			local_f0k.y = 0.0f;
			local_f0k.z = local_e0->pos[2] - local_ccq.z;
			local_fcl.x = njScalor(&local_f0k);
			local_fcl.z = local_e0->scl[0];
			if (local_fcl.z < local_e0->scl[1])
			{
				local_fcl.z = local_e0->scl[1];
			}
			if (local_fcl.z < local_e0->scl[2])
			{
				local_fcl.z = local_e0->scl[2];
			}
			local_fcl.y = local_fcl.z * local_e0->model->r;
			if (local_fcl.x > local_fcl.y)
			{
				continue;
			}
		}
		if ((local_90l[local_30].slAttribute & 0x400002) != 0 && GetZxShadowOnFDPolygon(&sdw, local_90l[local_30].pObject) != 0)
		{
			if (sdw.upper.findflag == 1 && sdw.pos.y < sdw.upper.onpos && sdw.upper.onpos < local_d8.y)
			{
				local_d8.y = sdw.upper.onpos;
			}
			else if (sdw.lower.findflag == 1 && sdw.pos.y > sdw.lower.onpos && sdw.lower.onpos < local_14m.y)
			{
				local_14m.y = sdw.lower.onpos;
			}
		}
	}
	if (local_d8.y == 1000000.0f && local_14m.y == -1000000.0f)
	{
		return;
	}
	local_2cj.px = local_ccq.x;
	local_2cj.py = local_d8.y;
	local_2cj.pz = local_ccq.z;
	local_2cj.vx = 0.0f;
	local_2cj.vy = 1.0f;
	local_2cj.vz = 0.0f;
	local_c0p.px = local_ccq.x;
	local_c0p.py = local_d8.y;
	local_c0p.pz = local_ccq.z;
	local_c0p.vx = 0.0f;
	local_c0p.vy = 1.0f;
	local_c0p.vz = 0.0f;
	if (njDistancePL2PL(&local_a8j, &local_2cj, &local_114) == 0.0f)
	{
		local_d8.x = local_114.px;
		local_d8.y = local_114.py;
		local_d8.z = local_114.pz;
	}
	else
	{
		local_d8.y = -1000000.0f;
	}
	if (njDistancePL2PL(&local_a8j, &local_c0p, &local_114) == 0.0f)
	{
		local_14m.x = local_114.px;
		local_14m.y = local_114.py;
		local_14m.z = local_114.pz;
	}
	else
	{
		local_d8.y = -1000000.0f;
	}
	njPushMatrix(0);
	njProjectScreen(0, &local_d8, &hvpos);
	njPopMatrix(1);
	if (hvpos.y < 0.0f || hvpos.y > 480.0f)
	{
		njPushMatrix(0);
		njProjectScreen(0, &local_14m, &hvpos);
		njPopMatrix(1);
	}
	if (local_d8.y != -1000000.0f && ssStageNumber == 3 && local_dcu->pos.z > -500.0f && local_dcu->pos.y < 200.0f)
	{
		UNKNOWN_NO_CODE();
	}
}

// FUNCTION: SADX 0x004c0320
void FUN_004c0320()
{
	int local_8;
	for (local_8 = 0; local_8 < 0x32; local_8++)
	{
		CameraChaseBuffer[local_8] = playertwp[0]->pos;
	}
	CameraCurrentRingBuf = 0;
}

// FUNCTION: SADX 0x004c0380
void setChaseRingBuffer()
{
	struct NJS_POINT3 _tmp;
	int local_8g;

	if (CameraCurrentRingBuf == 0)
	{
		local_8g = 0x31;
	}
	else
	{
		local_8g = CameraCurrentRingBuf - 1;
	}
	_tmp.x = playertwp[0]->pos.x - CameraChaseBuffer[local_8g].x;
	_tmp.y = playertwp[0]->pos.y - CameraChaseBuffer[local_8g].y + GetPlayerWorkPointer(0)->p.eyes_height;
	_tmp.z = playertwp[0]->pos.z - CameraChaseBuffer[local_8g].z;
	if (njScalor(&_tmp) > 1.0f)
	{
		CameraChaseBuffer[CameraCurrentRingBuf].x = playertwp[0]->pos.x;
		CameraChaseBuffer[CameraCurrentRingBuf].y = playertwp[0]->pos.y + GetPlayerWorkPointer(0)->p.eyes_height;
		CameraChaseBuffer[CameraCurrentRingBuf].z = playertwp[0]->pos.z;
		CameraCurrentRingBuf++;
		if (CameraCurrentRingBuf >= 0x32)
		{
			CameraCurrentRingBuf = 0;
		}
	}
}

// FUNCTION: SADX 0x004c04b0
struct NJS_POINT3 *FollowRingData(long num)
{
	int local_8;
	local_8 = CameraCurrentRingBuf - num;
	if (local_8 < 0)
	{
		local_8 += 0x32;
	}
	return &CameraChaseBuffer[local_8];
}
