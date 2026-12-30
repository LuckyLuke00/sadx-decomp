#include "decls.h"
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
extern "C" double atan2(double v, double u);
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
extern float DAT_05b429a8;
extern float DAT_05b429ac;
extern float DAT_05b429b0;
extern float DAT_05b429b4;
extern float DAT_05b429b8;
extern float DAT_05b429bc;
extern short DAT_05b429a4;
extern short DAT_05b429a6;
extern float DAT_05b429c0;
extern int DAT_05b429c4;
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

// STUB: SADX 0x004bafe0
void cameraModeInit()
{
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

// STUB: SADX 0x004bb340
void InitCameraParam()
{
}

// STUB: SADX 0x004bb4f0
void CameraManager()
{
}

// STUB: SADX 0x004bb690
long CameraManagerMi()
{
	return (long)0;
}

// STUB: SADX 0x004bb800
void CameraSetCameraMi(struct _OBJ_CAMERAENTRY *pCameraEntry)
{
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

// STUB: SADX 0x004bbd30
void FUN_004bbd30(short param_1, struct _OBJ_CAMERAENTRY *param_2)
{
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

// STUB: SADX 0x004bd4b0
void calcfreecamerapos()
{
}

// STUB: SADX 0x004bd5a0
void CameraViewSet(struct taskwk *pTaskWork)
{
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

// STUB: SADX 0x004bd880
long CameraCollisionPlane(struct _OBJ_CAMERAENTRY *pCameraEntry)
{
	return (long)0;
}

// STUB: SADX 0x004bdbb0
long CameraCollisionCube(struct _OBJ_CAMERAENTRY *pCameraEntry)
{
	return (long)0;
}

// STUB: SADX 0x004bddd0
void FUN_004bddd0()
{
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
	pTaskWork->ang.y = (long)(atan2(local_10, local_8g) * 65536.0 / 6.283184);
	local_cj = njSqrt(local_10 * local_10 + local_8g * local_8g);
	pTaskWork->ang.x = (long)(atan2(camcont_wp->tgtypos - camcont_wp->camypos, local_cj) * 65536.0 / 6.283184);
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

// STUB: SADX 0x004be650
void CameraSetEventCamera(short ssCameraMode, unsigned char ucAdjustType)
{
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
	DAT_05b429a8 = *(float *)((char *)param_1 + 0x30);
	DAT_05b429ac = *(float *)((char *)param_1 + 0x34);
	DAT_05b429b0 = *(float *)((char *)param_1 + 0x38);
	DAT_05b429b4 = *(float *)((char *)param_1 + 0x24);
	DAT_05b429b8 = *(float *)((char *)param_1 + 0x28);
	DAT_05b429bc = *(float *)((char *)param_1 + 0x2c);
	DAT_05b429a4 = *(short *)((char *)param_1 + 0x20);
	DAT_05b429a6 = *(short *)((char *)param_1 + 0x22);
	DAT_05b429c0 = *(float *)((char *)param_1 + 0x3c);
	DAT_05b429c4 = (int)pCameraSystemWork->G_ulTimer;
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

// STUB: SADX 0x004bf590
long addcolShpere(struct _OBJ_CAMERAENTRY *entry, struct NJS_POINT3 *pos)
{
	return (long)0;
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

// STUB: SADX 0x004bfa20
long addcolCube(struct _OBJ_CAMERAENTRY *entry, struct NJS_POINT3 *pos)
{
	return (long)0;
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

// STUB: SADX 0x004c0380
void setChaseRingBuffer()
{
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
