#include "decls.h"
extern long ashland_LR_flag;
struct _OBJ_CAMERAPARAM *pParam;
extern struct taskwk *pTaskWorkEditor;
void sonicCameraAvoidObstacle();
extern long sonic_rotate_timer;
extern long sonic_p2c_check;
extern "C" double atan2(double v, double u);
extern struct PDS_PERIPHERAL *per[8];
extern signed char ccsi_mode;
extern int DAT_05ccdb08;
extern float DAT_05ccdb30;
extern float DAT_05ccdb40;
extern long ccsi_roll_angle;
extern int DAT_05ccdbcc;
extern struct NJS_POINT3 ccsi_camera_tgtpos;
extern float DAT_05ccdc0c;

// GLOBAL: SADX 0x02603650
static struct Angle3 chaoscam_angacc_lim_def;

// GLOBAL: SADX 0x0260365c
static struct Angle3 chaoscam_angspd_lim_def;

extern float adjust_point;
extern struct NJS_POINT3 CamPathCam2Core_Pos;
extern struct Angle3 CamPathCam2Core_Angle;
struct _OBJ_CAMERAPARAM;
struct pathinfo {
};
struct NJS_POINT3;
struct pathtag;
void CameraReleaseEventCamera(void);
void CameraSetEventCameraFunc(void (*fnCamera)(struct _OBJ_CAMERAPARAM *), unsigned char ucAdjustType, signed char scCameraDirect);
long DiffAngle(long ang0, long ang1);
long AdjustAngle(long ang0, long ang1, long dang);
extern struct Angle3 screen_in_ang;
extern struct Angle3 angle_c2p;
extern struct taskwk *playertwp[8];
extern struct strCamCartData camCartData[1];
float FUN_005642f0(float *param_1, float *param_2);
void CCSI_CalcTargetPos(float dist, struct NJS_POINT3 *ans);
extern struct NJS_POINT3 chaoscam_camspd_lim_def;
extern struct Angle3 chaoscam_angacc_lim;
extern struct Angle3 chaoscam_angspd_lim;
extern struct NJS_POINT3 chaoscam_camspd_lim;
extern struct taskwk *DAT_05ccdbdc;
extern struct NJS_POINT3 *pCamTgtLinePos;
extern struct NJS_POINT3 sonic_camera_save_pos;
extern int DAT_05ccdb64;
extern float DAT_05ccdb68;
extern float param_disp_p_min;
extern float DAT_05ccdc08;
extern float DAT_05ccdb14;
extern long param_center_x_ang;
extern long param_steady_center;
void cameraDebugMake(struct _OBJ_CAMERAPARAM *pParam, struct NJS_POINT3 *_pos, struct NJS_POINT3 *_tgt);
extern float air_pos;
extern float DAT_05ccdad4;
extern float DAT_05ccdad8;
extern float DAT_05ccdadc;
extern struct NJS_POINT3 cart_save_tgt;
extern float _nj_unit_matrix_[16];
extern signed char camera_local_path_switch;
extern struct NJS_POINT3 chaoscam_tgtpos_ofs;
extern struct taskwk *chaostwp;
extern struct _camcontwk *camcont_wp;
extern struct taskwk *camera_twp;

// STUB: SADX 0x0055fce0
void CameraFollow(struct _OBJ_CAMERAPARAM *pParam)
{
}

// FUNCTION: SADX 0x0055feb0
void CameraAdvertise(struct _OBJ_CAMERAPARAM *pParam)
{
	camcont_wp->tgtxpos = 0.0f;
	camcont_wp->tgtypos = 0.0f;
	camcont_wp->tgtzpos = 0.0f;
	camcont_wp->tgtdist = 50.0f;
	camcont_wp->angx = 0;
	camcont_wp->angz = 0;
	camcont_wp->angy = 0;
}

// FUNCTION: SADX 0x0055ff10
void CameraModeEditor(struct _OBJ_CAMERAPARAM *pParam)
{
	short local_ci;
	short local_10m;
	short local_14;
	short local_8g;
	camcont_wp->tgtxpos = pTaskWorkEditor->pos.x;
	camcont_wp->tgtypos = pTaskWorkEditor->pos.y;
	camcont_wp->tgtzpos = pTaskWorkEditor->pos.z;
	camcont_wp->angz = 0;
	if ((per[3]->on & 8) != 0)
	{
		local_ci = (short)(per[3]->x1 << 8);
		local_10m = (short)(per[3]->y1 << 8);
		if (local_ci > -5000 && local_ci < 0x1388)
		{
			local_ci = 0;
		}
		if (local_10m > -5000 && local_10m < 0x1388)
		{
			local_10m = 0;
		}
		local_14 = (short)(((unsigned short)per[3]->r << 8) - 0x8000);
		local_8g = (short)(((unsigned short)per[3]->l << 8) - 0x8000);
		camcont_wp->angy += (int)local_ci / 64;
		camcont_wp->angx += (int)local_10m / 64;
		if ((per[3]->on & 0x20000) != 0)
		{
			camcont_wp->tgtdist += 2.0;
		}
		else
		{
			if ((per[3]->on & 0x10000) != 0)
			{
				camcont_wp->tgtdist -= 2.0;
			}
		}
	}
	if (camcont_wp->tgtdist < 5.0)
	{
		camcont_wp->tgtdist = 5.0f;
	}
	CamcontSetCameraTGTOFST(camera_twp);
}

// FUNCTION: SADX 0x005600c0
void CameraModeEditorLOOKAT(struct _OBJ_CAMERAPARAM *pParam)
{
	camcont_wp->tgtxpos = *(float *)((char *)pParam + 0x10);
	camcont_wp->tgtypos = *(float *)((char *)pParam + 0x14);
	camcont_wp->tgtzpos = *(float *)((char *)pParam + 0x18);
	camcont_wp->camxpos = *(float *)((char *)pParam + 0x04);
	camcont_wp->camypos = *(float *)((char *)pParam + 0x08);
	camcont_wp->camzpos = *(float *)((char *)pParam + 0x0c);
	camcont_wp->angz = 0;
	CamcontSetCameraLOOKAT(camera_twp);
}

// FUNCTION: SADX 0x00560140
void CameraGuriGuri(struct _OBJ_CAMERAPARAM *pParam)
{
	short local_ci;
	short local_10m;
	unsigned short local_14;
	unsigned short local_8g;
	camcont_wp->tgtxpos = playertwp[0]->pos.x;
	camcont_wp->tgtypos = playertwp[0]->pos.y;
	camcont_wp->tgtzpos = playertwp[0]->pos.z;
	camcont_wp->angz = 0;
	if ((perG[1].press & 2) != 0)
	{
		camcont_wp->tgtdist = 50.0;
		camcont_wp->angx = -2048;
	}
	local_ci = (short)(perG[0].x1 << 8);
	local_10m = (short)(perG[0].y1 << 8);
	if (local_ci > -5000 && local_ci < 0x1388)
	{
		local_ci = 0;
	}
	if (local_10m > -5000 && local_10m < 0x1388)
	{
		local_10m = 0;
	}
	local_14 = (unsigned short)(((unsigned short)perG[0].r << 8) - 0x8000);
	local_8g = (unsigned short)(((unsigned short)perG[0].l << 8) - 0x8000);
	camcont_wp->tgtdist += (float)(int)local_14 / 10000.0;
	camcont_wp->tgtdist -= (float)(int)local_8g / 10000.0;
	camcont_wp->angy += (int)local_ci / 64;
	camcont_wp->angx += (int)local_10m / 64;
	if ((perG[0].on & 1) != 0)
	{
		camcont_wp->tgtdist += 2.0;
	}
	else
	{
		if ((perG[0].on & 0x100) != 0)
		{
			camcont_wp->tgtdist -= 2.0;
		}
	}
	if (camcont_wp->tgtdist < 5.0)
	{
		camcont_wp->tgtdist = 5.0f;
	}
}

// STUB: SADX 0x00560a30
void CameraTornadeInside(struct _OBJ_CAMERAPARAM *pParam)
{
}

// STUB: SADX 0x00560f10
void CameraBuilding(struct _OBJ_CAMERAPARAM *pParam)
{
}

// STUB: SADX 0x00561680
void CameraSnowSlide(struct _OBJ_CAMERAPARAM *pParam)
{
}

// STUB: SADX 0x005618c0
void CameraSnowboardSpecial1(struct _OBJ_CAMERAPARAM *pParam)
{
}

// STUB: SADX 0x00561a90
void CameraSnowboardSpecial2(struct _OBJ_CAMERAPARAM *pParam)
{
}

// STUB: SADX 0x00562100
long cameraLRSupport(void)
{
	return (long)0;
}

// STUB: SADX 0x00562930
void calcCamTargetPos(int flag)
{
}

// STUB: SADX 0x00562cc0
void CameraChaos(struct _OBJ_CAMERAPARAM *pParam)
{
}

// FUNCTION: SADX 0x00562ec0
void CameraChaosPole(struct _OBJ_CAMERAPARAM *pParam)
{
	camcont_wp->tgtxpos = chaostwp->pos.x;
	camcont_wp->tgtypos = chaostwp->pos.y;
	camcont_wp->tgtzpos = chaostwp->pos.z;
	calcAddAngle(0);
	calcCamTargetPos(0);
	calcCameraPos(0);
}

// FUNCTION: SADX 0x00562f20
void CameraChaosWall(struct _OBJ_CAMERAPARAM *pParam)
{
	CameraChaos7_0Normal(pParam);
}

// FUNCTION: SADX 0x00562f40
void CameraChaosStd(struct _OBJ_CAMERAPARAM *pParam)
{
	camcont_wp->tgtxpos = chaostwp->pos.x + chaoscam_tgtpos_ofs.x;
	camcont_wp->tgtypos = chaostwp->pos.y + chaoscam_tgtpos_ofs.y;
	camcont_wp->tgtzpos = chaostwp->pos.z + chaoscam_tgtpos_ofs.z;
	calcAddAngle(0);
	calcCamTargetPos(1);
	calcCameraPos(0);
}

// STUB: SADX 0x00562fb0
void SetCameraChaosStdParam(struct NJS_POINT3 *tgtpos_ofs, struct NJS_POINT3 *campos_ofs)
{
}

// FUNCTION: SADX 0x00563020
void SetCameraChaosStdSpeed(struct Angle3 *angacc, struct Angle3 *angspd, struct NJS_POINT3 *camspd)
{
	if (angacc == 0)
	{
		angacc = &chaoscam_angacc_lim_def;
	}
	if (angspd == 0)
	{
		angspd = &chaoscam_angspd_lim_def;
	}
	if (camspd == 0)
	{
		camspd = &chaoscam_camspd_lim_def;
	}
	chaoscam_angacc_lim = *angacc;
	chaoscam_angspd_lim = *angspd;
	chaoscam_camspd_lim = *camspd;
}

// FUNCTION: SADX 0x005630a0
void CCSI_CalcTargetPos(float dist, struct NJS_POINT3 *ans)
{
	struct NJS_POINT3 vs;
	vs.x = 0.0f;
	vs.y = 0.0f;
	vs.z = dist;
	njPushMatrix(&_nj_unit_matrix_);
	if (camcont_wp->angy != 0)
	{
		njRotateY(0, *(unsigned short *)((char *)camcont_wp + 0x28));
	}
	njCalcPoint(0, &vs, ans);
	njPopMatrix(1);
	njAddVector(ans, (struct NJS_POINT3 *)((char *)camcont_wp + 0x18));
}

// FUNCTION: SADX 0x00563130
void CameraChaosStageInit(struct _OBJ_CAMERAPARAM *pParam)
{
	switch (ccsi_mode)
	{
		case 0:
			DAT_05ccdb30 += DAT_05ccdc0c;
			if (DAT_05ccdb30 <= DAT_05ccdb40)
			{
				ccsi_mode = 1;
			}
			break;
		case 1:
			DAT_05ccdb08 += DAT_05ccdbcc;
			ccsi_roll_angle += DAT_05ccdbcc;
			if (ccsi_roll_angle >= 0x4000)
			{
				ccsi_mode = 2;
				ccsi_flag = 1;
				PadReadOn();
			}
			break;
		case 2:
			return;
	}
	camcont_wp->angy = DAT_05ccdb08;
	camcont_wp->tgtxpos = ccsi_camera_tgtpos.x;
	camcont_wp->tgtypos = ccsi_camera_tgtpos.y;
	camcont_wp->tgtzpos = ccsi_camera_tgtpos.z;
	CCSI_CalcTargetPos(DAT_05ccdb30, (struct NJS_POINT3 *)((char *)camcont_wp + 0xc));
}

// STUB: SADX 0x00563230
void SetParamCameraChaosStageInit(struct taskwk *ttwp, float height, float dist, int time)
{
}

// STUB: SADX 0x00563380
void CameraLine(struct _OBJ_CAMERAPARAM *pParam)
{
}

// FUNCTION: SADX 0x005637a0
void CameraAshland(struct _OBJ_CAMERAPARAM *pParam)
{
	struct taskwk *local_8;
	local_8 = playertwp[0];
	if (pParam->ulTimer == 0)
	{
		ashland_LR_flag = 0;
	}
	if (GetCameraMode() >= 0x14 && GetCameraMode() <= 0x16)
	{
		if (ashland_LR_flag != 0)
		{
			CameraKnuckle(pParam);
			if ((perG[0].l << 8) - 0x8000 <= 0x80 && (perG[0].r << 8) - 0x8000 <= 0x80 && Player_stop_flag == 0)
			{
				ashland_LR_flag = 0;
				SetAdjustMode(0x1a);
			}
			return;
		}
		else
		{
			if (((perG[0].l << 8) - 0x8000 > 0x80 || (perG[0].r << 8) - 0x8000 > 0x80) && CheckPadReadMode() != 0)
			{
				ashland_LR_flag = 1;
			}
		}
	}
	camcont_wp->camxpos = pParam->xCamPos;
	camcont_wp->camypos = pParam->yCamPos;
	camcont_wp->camzpos = pParam->zCamPos;
	camcont_wp->tgtxpos = local_8->pos.x;
	camcont_wp->tgtypos = local_8->pos.y + 7.0;
	camcont_wp->tgtzpos = local_8->pos.z;
	gravDispose3(pParam);
}

// FUNCTION: SADX 0x00563900
void CameraEventCamera(struct _OBJ_CAMERAPARAM *pParam)
{
	CalcEventCamera();
	camcont_wp->camxpos = camera_twp->pos.x;
	camcont_wp->camypos = camera_twp->pos.y;
	camcont_wp->camzpos = camera_twp->pos.z;
	camcont_wp->angx = camera_twp->ang.x;
	camcont_wp->angy = camera_twp->ang.y;
	camcont_wp->angz = camera_twp->ang.z;
}

// STUB: SADX 0x00563980
void CameraEventPoint(struct _OBJ_CAMERAPARAM *pParam)
{
}

// FUNCTION: SADX 0x00563aa0
void CameraEventPointToPoint(struct _OBJ_CAMERAPARAM *pParam)
{
	camcont_wp->camxpos = *(float *)((char *)pParam + 4);
	camcont_wp->camypos = *(float *)((char *)pParam + 8);
	camcont_wp->camzpos = *(float *)((char *)pParam + 0xc);
	camcont_wp->tgtxpos = *(float *)((char *)pParam + 0x10);
	camcont_wp->tgtypos = *(float *)((char *)pParam + 0x14);
	camcont_wp->tgtzpos = *(float *)((char *)pParam + 0x18);
}

// FUNCTION: SADX 0x00563b00
void SetLocalPathCamera(struct pathtag *ptp, long mode, long timer)
{
	CameraSetEventCameraFunc(CameraLocalPath, 0, 2);
	camera_twp->value.ptr = ptp;
	camera_twp->counter.b[0] = (char)mode;
	camera_twp->timer.l = timer;
	camera_twp->counter.w[1] = 0;
}

// FUNCTION: SADX 0x00563b50
void FUN_00563b50(void)
{
	if (camera_local_path_switch == 1)
	{
		CameraReleaseEventCamera();
		camera_local_path_switch = 0;
	}
}

// STUB: SADX 0x00563b70
void CameraLocalPath(struct _OBJ_CAMERAPARAM *pParam)
{
}

// STUB: SADX 0x00563e90
void CameraStay(struct _OBJ_CAMERAPARAM *pParam)
{
}

// FUNCTION: SADX 0x00564040
int FUN_00564040(int param_1, int param_2, int param_3)
{
	int iVar4;

	iVar4 = *(unsigned short *)((char *)(*(int *)(param_3 + 4) + 2)) - 1;
	if (param_1 >= iVar4 - 2)
	{
		return 1;
	}
	if (param_1 == 0)
	{
		return 1;
	}
	return 0;
}

// STUB: SADX 0x005642f0
float FUN_005642f0(float *param_1, float *param_2)
{
	return (float)0;
}

// STUB: SADX 0x00564370
int PC1_SearchNearPath(struct NJS_POINT3 *postgt, struct PATHCAMERA1WORK *pPathCamera1Work)
{
	return (int)0;
}

// FUNCTION: SADX 0x005652e0
void PathCamera2Core(struct _OBJ_CAMERAPARAM *pParam)
{
	struct Angle3 local_14;
	struct NJS_POINT3 local_20;
	camcont_wp->camxpos = camera_twp->pos.x;
	camcont_wp->camypos = camera_twp->pos.y;
	camcont_wp->camzpos = camera_twp->pos.z;
	camcont_wp->angx = camera_twp->ang.x;
	camcont_wp->angy = camera_twp->ang.y;
	camcont_wp->angz = camera_twp->ang.z;
	local_20.x = camcont_wp->camxpos;
	local_20.y = camcont_wp->camypos;
	local_20.z = camcont_wp->camzpos;
	local_14.x = camcont_wp->angx;
	local_14.y = camcont_wp->angy;
	local_14.z = camcont_wp->angz;
	camcont_wp->camxpos = CamPathCam2Core_Pos.x;
	camcont_wp->camypos = CamPathCam2Core_Pos.y;
	camcont_wp->camzpos = CamPathCam2Core_Pos.z;
	camcont_wp->angx = CamPathCam2Core_Angle.x;
	camcont_wp->angy = CamPathCam2Core_Angle.y;
	camcont_wp->angz = CamPathCam2Core_Angle.z;
	CamPathCam2Core_AliveFlag = 1;
	CamcontSetCameraCAMSTATUS(camera_twp);
}

// FUNCTION: SADX 0x005656f0
void calcModerateVector(struct Angle3 *ang, struct NJS_POINT3 *vec)
{
	njPushMatrix(&_nj_unit_matrix_);
	if (ang->z != 0)
	{
		njRotateZ(0, (unsigned short)ang->z);
	}
	if (ang->x != 0)
	{
		njRotateX(0, (unsigned short)ang->x);
	}
	if (ang->y != 0)
	{
		njRotateY(0, (unsigned short)ang->y);
	}
	njCalcVector(0, vec, vec);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00566070
void FUN_00566070(float param_1)
{
	camcont_wp->camxpos = CamAnyParam.camAnyParamPos.x;
	camcont_wp->camypos = CamAnyParam.camAnyParamPos.y + param_1 + air_pos;
	camcont_wp->camzpos = CamAnyParam.camAnyParamPos.z;
	camcont_wp->tgtxpos = CamAnyParam.camAnyParamPos.x;
	camcont_wp->tgtypos = CamAnyParam.camAnyParamPos.y;
	camcont_wp->tgtzpos = CamAnyParam.camAnyParamPos.z;
}

// FUNCTION: SADX 0x005660e0
void calcCartCamPos()
{
	struct NJS_POINT3 _vec;
	if (camcont_wp->cammode == 0 && GetPlayerNumber() == 7)
	{
		_vec.x = 0.0f;
		_vec.y = 20.0f;
		_vec.z = 15.0f;
	}
	else
	{
		_vec = camCartData[camcont_wp->cammode].transCam;
	}
	calcModerateVector(&CamAnyParam.camAnyParamAng, &_vec);
	camcont_wp->camxpos += _vec.x;
	camcont_wp->camypos += _vec.y;
	camcont_wp->camzpos += _vec.z;
}

// FUNCTION: SADX 0x005661a0
void calcCartCamTgt()
{
	struct NJS_POINT3 _vec;
	_vec = camCartData[camcont_wp->cammode].transTgt;
	calcModerateVector(&CamAnyParam.camAnyParamAng, &_vec);
	camcont_wp->tgtxpos += _vec.x;
	camcont_wp->tgtypos += _vec.y;
	camcont_wp->tgtzpos += _vec.z;
}

// FUNCTION: SADX 0x00566230
void FUN_00566230(void)
{
	camcont_wp->camxpos = camcont_wp->camxpos;
	camcont_wp->camypos = camcont_wp->camypos;
	camcont_wp->camzpos = camcont_wp->camzpos;
	camcont_wp->tgtxpos = (camcont_wp->tgtxpos - cart_save_tgt.x) * 0.2f + cart_save_tgt.x;
	camcont_wp->tgtypos = (camcont_wp->tgtypos - cart_save_tgt.y) * 0.2f + cart_save_tgt.y;
	camcont_wp->tgtzpos = (camcont_wp->tgtzpos - cart_save_tgt.z) * 0.2f + cart_save_tgt.z;
}

// FUNCTION: SADX 0x005662e0
void FUN_005662e0(void)
{
	camcont_wp->camxpos = (camcont_wp->camxpos - DAT_05ccdad4) * 0.20000000298023224 + DAT_05ccdad4;
	camcont_wp->camypos = (camcont_wp->camypos - DAT_05ccdad8) * 0.20000000298023224 + DAT_05ccdad8;
	camcont_wp->camzpos = (camcont_wp->camzpos - DAT_05ccdadc) * 0.20000000298023224 + DAT_05ccdadc;
	camcont_wp->tgtxpos = (camcont_wp->tgtxpos - cart_save_tgt.x) * 0.20000000298023224 + cart_save_tgt.x;
	camcont_wp->tgtypos = (camcont_wp->tgtypos - cart_save_tgt.y) * 0.20000000298023224 + cart_save_tgt.y;
	camcont_wp->tgtzpos = (camcont_wp->tgtzpos - cart_save_tgt.z) * 0.20000000298023224 + cart_save_tgt.z;
}

// FUNCTION: SADX 0x005663c0
void calcCartCamAdjForFollow()
{
	DAT_05ccdad4 = camcont_wp->camxpos;
	DAT_05ccdad8 = camcont_wp->camypos;
	DAT_05ccdadc = camcont_wp->camzpos;
	cart_save_tgt.x = camcont_wp->tgtxpos;
	cart_save_tgt.y = camcont_wp->tgtypos;
	cart_save_tgt.z = camcont_wp->tgtzpos;
}

// FUNCTION: SADX 0x00566420
void FUN_00566420(void)
{
	if (CamAnyParam.camAnyParamTgt.x != 0.0f)
	{
		air_pos = air_pos + 0.5f;
	}
	else
	{
		air_pos = 0.0f;
	}
}

// FUNCTION: SADX 0x00566760
void FUN_00566760(struct _OBJ_CAMERAPARAM *param_1)
{
	struct NJS_POINT3 *local_cg;
	struct NJS_POINT3 *local_8g;
	local_cg = (struct NJS_POINT3 *)CamAnyParam.camAnyTmpSint32[0];
	local_8g = (struct NJS_POINT3 *)CamAnyParam.camAnyTmpSint32[1];
	cameraDebugMake(param_1, local_cg, local_8g);
}

// FUNCTION: SADX 0x00566790
void cameraDebugMake(struct _OBJ_CAMERAPARAM *pParam, struct NJS_POINT3 *_pos, struct NJS_POINT3 *_tgt)
{
	short local_ci;
	short local_10m;
	short local_14;
	short local_8g;
	camcont_wp->tgtxpos = _tgt->x;
	camcont_wp->tgtypos = _tgt->y;
	camcont_wp->tgtzpos = _tgt->z;
	camcont_wp->angz = 0;
	if ((perG[1].on & 8) != 0)
	{
		local_ci = (short)(per[1]->x1 << 8);
		local_10m = (short)(per[1]->y1 << 8);
		if (local_ci > -5000 && local_ci < 0x1388)
		{
			local_ci = 0;
		}
		if (local_10m > -5000 && local_10m < 0x1388)
		{
			local_10m = 0;
		}
		local_14 = (short)(((unsigned short)per[1]->r << 8) - 0x8000);
		local_8g = (short)(((unsigned short)per[1]->l << 8) - 0x8000);
		camcont_wp->angy += (int)local_ci / 64;
		camcont_wp->angx += (int)local_10m / 64;
		if ((perG[1].on & 0x20000) != 0)
		{
			camcont_wp->tgtdist += 2.0;
		}
		else
		{
			if ((perG[1].on & 0x10000) != 0)
			{
				camcont_wp->tgtdist -= 2.0;
			}
		}
	}
	if (camcont_wp->tgtdist < 5.0)
	{
		camcont_wp->tgtdist = 5.0f;
	}
	CamcontSetCameraTGTOFST(camera_twp);
	*_pos = camera_twp->pos;
}

// FUNCTION: SADX 0x00567060
void adjustChange()
{
	switch (GetAdjustMode())
	{
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 8:
		case 9:
		case 10:
		case 0xb:
		case 0xc:
		case 0xd:
		case 0xe:
		case 0xf:
		case 0x12:
		case 0x13:
		case 0x14:
		case 0x15:
		case 0x16:
		case 0x17:
		case 0x18:
		case 0x19:
		case 0x1a:
			SetAdjustMode(0x11);
			break;
	}
}

// STUB: SADX 0x005670c0
void CameraFishing(struct _OBJ_CAMERAPARAM *pParam)
{
}

// STUB: SADX 0x00567230
void CameraTwoHares(struct _OBJ_CAMERAPARAM *pParam)
{
}

// FUNCTION: SADX 0x00567390
void FUN_00567390(struct _OBJ_CAMERAPARAM *param_1)
{
	if (*(int *)((char *)param_1 + 0x20) == 0)
	{
		DAT_05ccdb64 = 0;
	}
	DAT_05ccdb68 = *(float *)((char *)param_1 + 0x10);
	param_disp_p_min = *(float *)((char *)param_1 + 0x14);
	DAT_05ccdc08 = *(float *)((char *)param_1 + 0x18);
	DAT_05ccdb14 = *(float *)((char *)param_1 + 0x1c);
	param_center_x_ang = *(unsigned short *)param_1;
	param_steady_center = *(unsigned short *)((char *)param_1 + 2);
	cameraSonicMain(param_1);
}

// FUNCTION: SADX 0x00567400
void FUN_00567400(struct _OBJ_CAMERAPARAM *param_1)
{
	if (*(int *)((char *)param_1 + 0x20) == 0)
	{
		DAT_05ccdb64 = 0;
	}
	DAT_05ccdb68 = 60.0f;
	param_disp_p_min = 35.0f;
	DAT_05ccdc08 = 90.0f;
	DAT_05ccdb14 = 20.0f;
	param_center_x_ang = 0xfffff1c8;
	param_steady_center = 0;
	cameraSonicMain(param_1);
}

// STUB: SADX 0x00567470
void cameraSonicMain(struct _OBJ_CAMERAPARAM *pParam)
{
}

// FUNCTION: SADX 0x005675c0
void FUN_005675c0(void)
{
	sonic_camera_save_pos = camera_twp->pos;
}

// STUB: SADX 0x005675f0
void sonicCameraCalcTargetPosition(void)
{
}

// STUB: SADX 0x005676f0
void sonicCameraAdjustXangle()
{
}

// STUB: SADX 0x005677c0
void sonicCameraLR(void)
{
}

// FUNCTION: SADX 0x00567bd0
void sonicCameraAvoidObstacle()
{
	struct NJS_POINT3 _spdv0;
	struct NJS_POINT3 _spdv1;
	struct NJS_POINT3 _escape_pos;

	if (sonic_rotate_timer == 0 && sonic_p2c_check != 0)
	{
		_escape_pos.x = camcont_wp->camxpos;
		_escape_pos.y = camcont_wp->camypos;
		_escape_pos.z = camcont_wp->camzpos;
		_spdv0.x = playertwp[0]->pos.x - camcont_wp->camxpos;
		_spdv0.y = playertwp[0]->pos.y + *(float *)((char *)GetPlayerWorkPointer(0) + 0x118) - camcont_wp->camypos;
		_spdv0.z = playertwp[0]->pos.z - camcont_wp->camzpos;
		_spdv1 = _spdv0;
		if (MSetPositionNW(&_escape_pos, &_spdv1, 0, 4.0f) != 0)
		{
			if ((SubAngle((long)(atan2(_spdv0.z, _spdv0.x) * 65536.0 / 6.283184), (long)(atan2(_spdv1.z, _spdv1.x) * 65536.0 / 6.283184)) & 0xffff) > 0x8000)
			{
				sonic_rotate_timer = -0x1e;
			}
			else
			{
				sonic_rotate_timer = 0x1e;
			}
		}
	}
}

// FUNCTION: SADX 0x00567d30
void sonicCameraCalcCollision()
{
	CameraAdditionalCollision((struct NJS_POINT3 *)((char *)camcont_wp + 0xc));
	CameraAdditionalPlane(&sonic_camera_save_pos, (struct NJS_POINT3 *)((char *)camcont_wp + 0xc));
	CameraCollisitonCheck(&sonic_camera_save_pos, (struct NJS_POINT3 *)((char *)camcont_wp + 0xc));
}

// STUB: SADX 0x00567d80
void sonicCameraFollow()
{
}

// FUNCTION: SADX 0x00567e80
void CameraFixed(struct _OBJ_CAMERAPARAM *pParam)
{
	camcont_wp->tgtxpos = *(float *)((char *)pParam + 0x10);
	camcont_wp->tgtypos = *(float *)((char *)pParam + 0x14);
	camcont_wp->tgtzpos = *(float *)((char *)pParam + 0x18);
	camcont_wp->camxpos = *(float *)((char *)pParam + 4);
	camcont_wp->camypos = *(float *)((char *)pParam + 8);
	camcont_wp->camzpos = *(float *)((char *)pParam + 0xc);
	camcont_wp->angz = 0;
	gravDispose3(pParam);
}

// FUNCTION: SADX 0x00568080
void CameraLeave(struct _OBJ_CAMERAPARAM *pParam)
{
	camcont_wp->tgtxpos = playertwp[0]->pos.x;
	camcont_wp->tgtypos = playertwp[0]->pos.y;
	camcont_wp->tgtzpos = playertwp[0]->pos.z;
}

// FUNCTION: SADX 0x005680c0
void CameraRuinWaka1(struct _OBJ_CAMERAPARAM *pParam)
{
	camcont_wp->camxpos = camera_twp->scl.x;
	camcont_wp->camypos = camera_twp->scl.y;
	camcont_wp->camzpos = camera_twp->scl.z;
	camcont_wp->tgtxpos = camera_twp->counter.f;
	camcont_wp->tgtypos = camera_twp->timer.f;
	camcont_wp->tgtzpos = camera_twp->value.f;
	camcont_wp->angz = 0;
}

// FUNCTION: SADX 0x00568420
void CameraE103Set(struct taskwk *pTaskWk, struct NJS_POINT3 *pLinePos)
{
	DAT_05ccdbdc = pTaskWk;
	pCamTgtLinePos = pLinePos;
}

// STUB: SADX 0x005689b0
void AdjustNone(struct taskwk *pTaskWork, struct taskwk *pOldTaskWork, struct _OBJ_ADJUSTPARAM *pCameraAdjustWork)
{
}

// FUNCTION: SADX 0x005692b0
void AdjustTime(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
	float local_8 = (float)(long)*(int *)((char *)adjwp + 0x14) / 120.0;
	if (local_8 >= 1.0)
	{
		local_8 = 1.0;
		SetAdjustMode(0);
	}
	twp->pos.x = (twp->pos.x - ptwp->pos.x) * local_8 + ptwp->pos.x;
	twp->pos.y = (twp->pos.y - ptwp->pos.y) * local_8 + ptwp->pos.y;
	twp->pos.z = (twp->pos.z - ptwp->pos.z) * local_8 + ptwp->pos.z;
	twp->ang.x = AdjustAngle(ptwp->ang.x, twp->ang.x, (long)((float)DiffAngle(twp->ang.x, ptwp->ang.x) * local_8));
	twp->ang.y = AdjustAngle(ptwp->ang.y, twp->ang.y, (long)((float)DiffAngle(twp->ang.y, ptwp->ang.y) * local_8));
	twp->ang.z = AdjustAngle(ptwp->ang.z, twp->ang.z, (long)((float)DiffAngle(twp->ang.z, ptwp->ang.z) * local_8));
	CameraCollisitonCheckAdj(&ptwp->pos, &twp->pos);
}

// STUB: SADX 0x00569670
void AdjustThreePoint(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
}

// STUB: SADX 0x00569830
void atpInitParam(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
}

// STUB: SADX 0x005698e0
void atpCalcCamera2PlayerAngle(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
}

// STUB: SADX 0x005699b0
void atpAdjustCameraPoint(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
}

// FUNCTION: SADX 0x00569ba0
void atpAdjustCameraPointWithDistance(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
	struct NJS_POINT3 local_14m;
	struct NJS_POINT3 local_2c;
	struct NJS_POINT3 local_20g;

	GetPlayerPosition(0, 1, &local_14m, 0);
	local_2c.x = ptwp->pos.x - local_14m.x;
	local_2c.y = ptwp->pos.y - local_14m.y;
	local_2c.z = ptwp->pos.z - local_14m.z;
	local_20g.x = twp->pos.x - playertwp[0]->pos.x;
	local_20g.y = twp->pos.y - playertwp[0]->pos.y;
	local_20g.z = twp->pos.z - playertwp[0]->pos.z;
	twp->pos.x = (local_20g.x - local_2c.x) * adjust_point + local_2c.x + playertwp[0]->pos.x;
	twp->pos.y = (local_20g.y - local_2c.y) * adjust_point + local_2c.y + playertwp[0]->pos.y;
	twp->pos.z = (local_20g.z - local_2c.z) * adjust_point + local_2c.z + playertwp[0]->pos.z;
}

// FUNCTION: SADX 0x00569c90
void atpAdjustCameraTarget(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
	twp->ang.x = AdjustAngle(ptwp->ang.x, twp->ang.x, (long)((float)DiffAngle(twp->ang.x, ptwp->ang.x) * adjust_point));
	twp->ang.y = AdjustAngle(ptwp->ang.y, twp->ang.y, (long)((float)DiffAngle(twp->ang.y, ptwp->ang.y) * adjust_point));
	twp->ang.z = AdjustAngle(ptwp->ang.z, twp->ang.z, (long)((float)DiffAngle(twp->ang.z, ptwp->ang.z) * adjust_point));
}

// FUNCTION: SADX 0x00569d70
void FUN_00569d70(struct taskwk *param_1, struct taskwk *param_2, struct _OBJ_ADJUSTPARAM *param_3)
{
	if (DiffAngle(param_1->ang.x, angle_c2p.x) > screen_in_ang.x)
	{
		param_1->ang.x = AdjustAngle(angle_c2p.x, param_1->ang.x, screen_in_ang.x);
	}
	if (DiffAngle(param_1->ang.y, angle_c2p.y) > screen_in_ang.y)
	{
		param_1->ang.y = AdjustAngle(angle_c2p.y, param_1->ang.y, screen_in_ang.y);
	}
}
