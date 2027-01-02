#include "decls.h"
#include <math.h>
#include "___now/___draw.h"
extern long ashland_LR_flag;
struct _OBJ_CAMERAPARAM *pParam;
extern struct taskwk *pTaskWorkEditor;
void sonicCameraAvoidObstacle();
extern long sonic_rotate_timer;
extern long sonic_p2c_check;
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
extern struct pathinfo DAT_05ccdc40;
extern float fOffset;
extern long point_LR_flag;
void CameraPositionSmooth(struct NJS_POINT3 *last, struct NJS_POINT3 *pos);
long cameraLRSupport(void);
extern long LR_support_flag;
long CheckAdjustCollisionMode();
extern float DAT_05ccdb00;
extern long klamath_LR_flag;
extern float DAT_05ccdc38;
extern struct NJS_POINT3 surcam_vec[];
extern struct NJS_POINT3 surcam_BackKos_vec[];
unsigned long GetCameraTimer();
void adjustChange();
void FUN_005675c0(void);
void sonicCameraCalcTargetPosition(void);
void sonicCameraAdjustXangle();
void sonicCameraLR(void);
void sonicCameraCalcPosition();
void sonicCameraCalcCollision();
void sonicCameraFollow();
extern enum AVOID_CAMERA_MODE avoidMode;
extern int DAT_05ccdd20;
struct NJS_POINT3 *FollowRingData(long num);
extern signed char DAT_05ccdad2;
extern struct NJS_POINT3 inertia;
extern int DAT_05ccdb70;
extern int DAT_05ccdb74;
extern float DAT_05ccdb98;
extern int DAT_05ccdbd4;
void atpInitParam(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp);
void atpCalcCamera2PlayerAngle(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp);
void atpAdjustCameraPoint(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp);
void atpAdjustCameraPointWithDistance(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp);
void atpAdjustCameraTarget(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp);
void FUN_00569d70(struct taskwk *param_1, struct taskwk *param_2, struct _OBJ_ADJUSTPARAM *param_3);
extern int DAT_05ccdb10;
extern long quadratic_timer;

// FUNCTION: SADX 0x0055fce0
void CameraFollow(struct _OBJ_CAMERAPARAM *pParam)
{
	camcont_wp->tgtxpos = playertwp[0]->pos.x;
	camcont_wp->tgtypos = playertwp[0]->pos.y + GetPlayerWorkPointer(0)->p.eyes_height + camcont_wp->tgtdist * 3.0f / 50.0f;
	camcont_wp->tgtzpos = playertwp[0]->pos.z;
	camcont_wp->tgtdist = fOffset;
	camcont_wp->angx = -0x800;
	camcont_wp->angz = 0;
	if (playertwp[0]->counter.b[1] == 3 && playertwp[0]->mode == 0xd)
	{
		camcont_wp->angy = (SubAngle(camcont_wp->angy, 0xc000 - playertwp[0]->ang.y) >> 2) + camcont_wp->angy;
		return;
	}
	if ((perG[0].on & 0x200) != 0)
	{
		if ((perG[0].l << 8) - 0x8000 > 0x80)
		{
			fOffset += 2.0f;
		}
		else if ((perG[0].r << 8) - 0x8000 > 0x80)
		{
			fOffset -= 2.0f;
		}
		return;
	}
	if ((perG[0].l << 8) - 0x8000 > 0x80)
	{
		camcont_wp->ssFlag |= 1;
		camcont_wp->angy -= 0x200;
		return;
	}
	if ((perG[0].r << 8) - 0x8000 > 0x80)
	{
		camcont_wp->ssFlag |= 1;
		camcont_wp->angy += 0x200;
	}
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

// FUNCTION: SADX 0x00561c60
void CameraPoint(struct _OBJ_CAMERAPARAM *pParam)
{
	struct NJS_POINT3 local_2c;
	struct NJS_POINT3 local_20r;
	struct NJS_POINT3 local_14;

	if (pParam->ulTimer == 0)
	{
		point_LR_flag = 0;
	}
	if (point_LR_flag != 0)
	{
		CameraKnuckle(pParam);
		if ((perG[0].l << 8) - 0x8000 <= 0x80 && (perG[0].r << 8) - 0x8000 <= 0x80 && Player_stop_flag == 0)
		{
			point_LR_flag = 0;
			SetAdjustMode(0x1a);
		}
		return;
	}
	else if (((perG[0].l << 8) - 0x8000 > 0x80 || (perG[0].r << 8) - 0x8000 > 0x80) && CheckPadReadMode() != 0 && (ssStageNumber != 9 || ssActNumber != 3))
	{
		point_LR_flag = 1;
	}
	local_14 = camera_twp->pos;
	if (cameraLRSupport() == 0)
	{
		local_2c.x = pParam->xDirPos;
		local_2c.y = pParam->yDirPos;
		local_2c.z = pParam->zDirPos;
		camcont_wp->tgtxpos = playertwp[0]->pos.x;
		camcont_wp->tgtypos = playertwp[0]->pos.y + 7.5f;
		camcont_wp->tgtzpos = playertwp[0]->pos.z;
		local_20r.x = playertwp[0]->pos.x - local_2c.x;
		local_20r.y = playertwp[0]->pos.y - local_2c.y;
		local_20r.z = playertwp[0]->pos.z - local_2c.z;
		___njUnitVector(&local_20r);
		camcont_wp->camxpos = pParam->fDistance * local_20r.x + camcont_wp->tgtxpos;
		camcont_wp->camypos = pParam->fDistance * local_20r.y + camcont_wp->tgtypos;
		camcont_wp->camzpos = pParam->fDistance * local_20r.z + camcont_wp->tgtzpos;
	}
	CameraAdditionalCollision((struct NJS_POINT3 *)&camcont_wp->camxpos);
	CameraAdditionalPlane(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	CameraPositionSmooth(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	if (pParam->xCamAng == 0)
	{
		CameraCollisitonCheck(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	}
	gravDispose3(pParam);
}

// FUNCTION: SADX 0x00561ed0
void gravDispose3(struct _OBJ_CAMERAPARAM *pParam)
{
	struct NJS_POINT3 local_2cg = { 0.0f, 1.0f, 0.0f };
	float local_20;
	struct NJS_POINT3 local_1c;
	float local_30i;
	int local_ci;
	float local_8g;

	do
	{
		if ((ssStageNumber << 8 | ssActNumber) != 0x602)
		{
			camcont_wp->angz = 0;
			return;
		}
	} while (0);
	local_1c.x = camcont_wp->camxpos - camcont_wp->tgtxpos;
	local_1c.y = camcont_wp->camypos - camcont_wp->tgtypos;
	local_1c.z = camcont_wp->camzpos - camcont_wp->tgtzpos;
	___njUnitVector(&local_2cg);
	njPushMatrix(0);
	njUnitMatrix(0);
	UNKNOWN_ROTATE_Z_MACRO(0, -angGz);
	UNKNOWN_ROTATE_X_MACRO(0, -angGx);
	njCalcVector(0, &local_2cg, &local_2cg);
	njPopMatrix(1);
	local_ci = (int)(asin((double)njSqrt((float)(local_2cg.x * local_2cg.x + local_2cg.z * local_2cg.z))) * 65536.0 / 6.283184);
	local_1c.y = 0.0f;
	local_2cg.y = 0.0f;
	___njUnitVector(&local_1c);
	___njUnitVector(&local_2cg);
	local_8g = local_1c.z * local_2cg.x - local_1c.x * local_2cg.z;
	local_20 = local_1c.x * local_2cg.x + local_1c.z * local_2cg.z;
	local_30i = 1.0f - local_20 * local_20;
	local_ci = (local_ci & 0x8000) ? (local_ci | 0xffff0000) : (local_ci & 0xffff);
	if (local_8g >= 0.0)
	{
		camcont_wp->angz = (int)(local_ci * local_30i);
	}
	else
	{
		camcont_wp->angz = (int)(-local_30i * local_ci);
	}
	camcont_wp->angz &= 0xffff;
}

// FUNCTION: SADX 0x00562100
long cameraLRSupport(void)
{
	struct NJS_POINT3 local_20;
	float local_10;
	int local_ci;
	float local_8g;

	if (perG[0].x1 << 8 != 0 || perG[0].y1 << 8 != 0 || (per[0]->on & 0xf0) != 0 || Player_stop_flag == 0)
	{
		if (LR_support_flag == 1)
		{
			SetAdjustMode(8);
		}
		LR_support_flag = 0;
	}
	else if (((perG[0].l << 8) - 0x8000 > 0x80 || (perG[0].r << 8) - 0x8000 > 0x80) && GetAdjustMode() == 0)
	{
		LR_support_flag = 1;
	}
	if (LR_support_flag == 0)
	{
		return LR_support_flag;
	}
	local_20.x = camcont_wp->tgtxpos - camcont_wp->camxpos;
	local_20.z = camcont_wp->tgtzpos - camcont_wp->camzpos;
	local_8g = njSqrt(local_20.x * local_20.x + local_20.z * local_20.z);
	local_10 = camcont_wp->camypos - camcont_wp->tgtypos;
	local_ci = (int)(atan2((double)local_20.x, (double)local_20.z) * 65536.0 / 6.283184) + 0x8000;
	local_ci = (int)(((perG[0].l << 8) - 0x8000 - ((perG[0].r << 8) - 0x8000)) * 0.0056875f) + local_ci;
	camcont_wp->camxpos = njSin(local_ci) * local_8g + camcont_wp->tgtxpos;
	camcont_wp->camypos = camcont_wp->tgtypos + local_10;
	camcont_wp->camzpos = njCos(local_ci) * local_8g + camcont_wp->tgtzpos;
	return LR_support_flag;
}

// FUNCTION: SADX 0x005622f0
void CameraCollisitonCheck(struct NJS_POINT3 *src, struct NJS_POINT3 *dst)
{
	struct NJS_POINT3 local_30i;
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	int local_8g;

	local_8g = 0;
	if (CheckAdjustCollisionMode() != 0)
	{
		*src = *dst;
		return;
	}
	local_18.x = dst->x - src->x;
	local_18.y = dst->y - src->y;
	local_18.z = dst->z - src->z;
	local_30i.x = playertwp[0]->pos.x - src->x;
	local_30i.y = playertwp[0]->pos.y - src->y;
	local_30i.z = playertwp[0]->pos.z - src->z;
	local_24.x = playertwp[0]->pos.x - dst->x;
	local_24.y = playertwp[0]->pos.y - dst->y;
	local_24.z = playertwp[0]->pos.z - dst->z;
	if (njScalor(&local_30i) < njScalor(&local_24))
	{
		if (MSetPositionNW(src, &local_18, 0, 8.0f) != 0)
		{
			if ((perG[0].l << 8) - 0x8000 > 0x80 || (perG[0].r << 8) - 0x8000 > 0x80)
			{
				local_8g = 1;
			}
			else
			{
				dst->x = src->x + local_18.x;
				dst->y = src->y + local_18.y;
				dst->z = src->z + local_18.z;
			}
		}
	}
	else if (MSetPositionNW(src, &local_18, 0, 4.0f) != 0)
	{
		if ((perG[0].l << 8) - 0x8000 > 0x80 || (perG[0].r << 8) - 0x8000 > 0x80)
		{
			local_8g = 1;
		}
		else
		{
			dst->x = src->x + local_18.x;
			dst->y = src->y + local_18.y;
			dst->z = src->z + local_18.z;
		}
	}
	if (local_8g != 0)
	{
		dst->x = (dst->x - src->x) * 0.1f + src->x;
		dst->y = (dst->y - src->y) * 0.1f + src->y;
		dst->z = (dst->z - src->z) * 0.1f + src->z;
	}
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

// FUNCTION: SADX 0x00563480
void CameraKlamath(struct _OBJ_CAMERAPARAM *pParam)
{
	float local_30i;
	float local_2cg;
	float local_28;
	float local_24;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	if (pParam->ulTimer == 0)
	{
		if (pParam->xCamAng != 0)
		{
			DAT_05ccdb00 = pParam->xCamAng / 10.0f;
		}
		else
		{
			DAT_05ccdb00 = pParam->fDistance / 2.0f;
		}
		DAT_05ccdc38 = 0.0f;
		klamath_LR_flag = 0;
	}
	if (klamath_LR_flag != 0)
	{
		CameraKnuckle(pParam);
		if ((perG[0].l << 8) - 0x8000 <= 0x80 && (perG[0].r << 8) - 0x8000 <= 0x80 && Player_stop_flag == 0)
		{
			klamath_LR_flag = 0;
			SetAdjustMode(0x1a);
		}
		return;
	}
	else if (((perG[0].l << 8) - 0x8000 > 0x80 || (perG[0].r << 8) - 0x8000 > 0x80) && CheckPadReadMode() != 0)
	{
		klamath_LR_flag = 1;
	}
	local_14 = camera_twp->pos;
	local_2cg = pParam->xDirPos;
	local_28 = playertwp[0]->pos.y;
	local_24 = pParam->zDirPos;
	camcont_wp->tgtxpos = playertwp[0]->pos.x;
	camcont_wp->tgtypos = playertwp[0]->pos.y;
	camcont_wp->tgtzpos = playertwp[0]->pos.z;
	local_20.x = playertwp[0]->pos.x - local_2cg;
	local_20.y = 0.0f;
	local_20.z = playertwp[0]->pos.z - local_24;
	___njUnitVector(&local_20);
	camcont_wp->camxpos = pParam->fDistance * local_20.x + camcont_wp->tgtxpos;
	camcont_wp->camypos = DAT_05ccdb00 + camcont_wp->tgtypos;
	camcont_wp->camzpos = pParam->fDistance * local_20.z + camcont_wp->tgtzpos;
	if (((playertwp[0]->flag & 3) == 0 & pParam->yCamAng == 0) != 0)
	{
		DAT_05ccdc38 -= 0.2f;
	}
	else
	{
		DAT_05ccdc38 *= 0.9f;
	}
	camcont_wp->camypos -= DAT_05ccdc38;
	local_20.x = camcont_wp->camxpos - local_2cg;
	local_20.y = 0.0f;
	local_20.z = camcont_wp->camzpos - local_24;
	local_30i = ___njUnitVector(&local_20);
	camcont_wp->tgtypos = (local_30i - pParam->fDistance) * DAT_05ccdb00 / local_30i + camcont_wp->tgtypos;
	CameraAdditionalCollision((struct NJS_POINT3 *)&camcont_wp->camxpos);
	CameraAdditionalPlane(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	CameraPositionSmooth(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	CameraCollisitonCheck(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	gravDispose3(pParam);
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

// FUNCTION: SADX 0x00563980
void CameraEventPoint(struct _OBJ_CAMERAPARAM *pParam)
{
	float local_2cg;
	float local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	float local_14;
	float local_10;
	float local_ci;
	float local_8g;

	local_24 = pParam->xDirPos;
	local_10 = pParam->yDirPos;
	local_1c = pParam->zDirPos;
	local_20 = playertwp[0]->pos.x;
	local_14 = playertwp[0]->pos.y;
	local_18 = playertwp[0]->pos.z;
	local_ci = local_20 - local_24;
	local_8g = local_14 + 7.5f - local_10;
	local_28 = local_18 - local_1c;
	local_2cg = njSqrt(local_ci * local_ci + local_8g * local_8g + local_28 * local_28);
	local_ci = local_ci / local_2cg * 50.0f;
	local_8g = local_8g / local_2cg * 50.0f;
	local_28 = local_28 / local_2cg * 50.0f;
	camcont_wp->camxpos = local_20 + local_ci;
	camcont_wp->camypos = local_14 + local_8g + 7.5f;
	camcont_wp->camzpos = local_18 + local_28;
	camcont_wp->tgtxpos = local_24;
	camcont_wp->tgtypos = local_10;
	camcont_wp->tgtzpos = local_1c;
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

// FUNCTION: SADX 0x00563b70
void CameraLocalPath(struct _OBJ_CAMERAPARAM *pParam)
{
	struct NJS_POINT3 local_30i;
	struct NJS_POINT3 local_24;
	float hpos;
	long local_10;
	struct taskwk *local_ci;
	struct pathtag *local_8g;

	local_8g = (struct pathtag *)camera_twp->value.l;
	local_ci = playertwp[0];
	if (pParam->ulTimer == 0)
	{
		camera_twp->counter.w[1] = 0;
		camera_local_path_switch = 1;
	}
	camera_twp->counter.w[1] += 1;
	local_10 = SCPathPntnmbToOnpos(local_8g, camera_twp->counter.w[1], &hpos);
	switch (camera_twp->counter.b[0])
	{
	case 0:
		if (local_10 == 0)
		{
			FUN_00563b50();
			return;
		}
		break;
	case 3:
		if (pParam->ulTimer >= camera_twp->timer.l)
		{
			FUN_00563b50();
			return;
		}
	case 1:
		if (local_10 == 0)
		{
			camera_twp->counter.w[1] -= 1;
			local_10 = SCPathPntnmbToOnpos(local_8g, camera_twp->counter.w[1], &hpos);
		}
		break;
	case 4:
		if (pParam->ulTimer >= camera_twp->timer.l)
		{
			FUN_00563b50();
			return;
		}
	case 2:
		if (local_10 == 0)
		{
			camera_twp->counter.w[1] -= 1;
			local_10 = SCPathPntnmbToOnpos(local_8g, camera_twp->counter.w[1], &hpos);
		}
		break;
	default:
		FUN_00563b50();
		return;
	}
	if (local_10 != 0)
	{
		DAT_05ccdc40.onpathpos = hpos;
		GetStatusOnPath(local_8g, &DAT_05ccdc40);
		local_30i.x = DAT_05ccdc40.xpos;
		local_30i.y = DAT_05ccdc40.ypos;
		local_30i.z = DAT_05ccdc40.zpos;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		UNKNOWN_ROTATE_Y_MACRO(0, 0x8000 - playertwp[0]->ang.y);
		njCalcVector(0, &local_30i, &local_24);
		DAT_05ccdc40.xpos = local_24.x;
		DAT_05ccdc40.ypos = local_24.y;
		DAT_05ccdc40.zpos = local_24.z;
		njPopMatrix(1);
		camcont_wp->camxpos = playertwp[0]->pos.x + playermwp[0]->spd.x + DAT_05ccdc40.xpos;
		camcont_wp->camypos = playertwp[0]->pos.y + playermwp[0]->spd.y + DAT_05ccdc40.ypos;
		camcont_wp->camzpos = playertwp[0]->pos.z + playermwp[0]->spd.z + DAT_05ccdc40.zpos;
		local_24.z = 0.0f;
		local_24.x = local_24.z;
		local_24.y = GetPlayerWorkPointer(0)->p.eyes_height;
		PConvertVector_P2G(playertwp[0], &local_24);
		camcont_wp->tgtxpos = playertwp[0]->pos.x + playermwp[0]->spd.x + local_24.x;
		camcont_wp->tgtypos = playertwp[0]->pos.y + playermwp[0]->spd.y + local_24.y;
		camcont_wp->tgtzpos = playertwp[0]->pos.z + playermwp[0]->spd.z + local_24.z;
	}
}

// FUNCTION: SADX 0x00563e90
void CameraStay(struct _OBJ_CAMERAPARAM *pParam)
{
	float local_20;
	struct NJS_POINT3 vec;
	struct playerwk *local_ci;
	struct taskwk *local_8g;

	local_ci = GetPlayerWorkPointer(0);
	if ((local_ci->item & 0x4000) == 0 && (local_8g = SonicCheckLSSTargetEnemy(playertwp[0], local_ci)) != 0)
	{
		vec = local_8g->pos;
		vec.x -= camcont_wp->tgtxpos;
		vec.y -= camcont_wp->tgtypos;
		vec.z -= camcont_wp->tgtzpos;
		local_20 = njScalor(&vec);
		if (local_20 >= 0.4f)
		{
			if (local_20 >= 2.0f)
			{
				local_20 = 2.0f;
			}
			local_20 *= 0.25f;
			vec.x = vec.x * local_20 + camcont_wp->tgtxpos;
			vec.y = vec.y * local_20 + camcont_wp->tgtypos;
			vec.z = vec.z * local_20 + camcont_wp->tgtzpos;
		}
		else
		{
			vec = local_8g->pos;
		}
		camcont_wp->tgtxpos = vec.x;
		camcont_wp->tgtypos = vec.y;
		camcont_wp->tgtzpos = vec.z;
	}
	else
	{
		camcont_wp->tgtxpos = playertwp[0]->pos.x;
		camcont_wp->tgtypos = playertwp[0]->pos.y + GetPlayerWorkPointer(0)->p.eyes_height;
		camcont_wp->tgtzpos = playertwp[0]->pos.z;
	}
	CamcontSetCameraLOOKAT(camera_twp);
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

// FUNCTION: SADX 0x00564080
long PC1_PathMoveScan(int *nowframe, struct NJS_POINT3 *posonpath, struct NJS_POINT3 *postgt, struct NJS_POINT3 *vecnear, struct PATHCAMERA1WORK *pPathCamera1Work)
{
	struct NJS_POINT3 local_5c;
	int local_50g;
	struct NJS_POINT3 local_4cq;
	struct NJS_POINT3 local_40;
	long local_34m;
	struct NJS_LINE line;
	struct NJS_POINT3 local_18o;
	int local_8g;

	local_8g = pPathCamera1Work->pPathTag->points - 1;
	local_34m = *nowframe;
	if (local_34m >= local_8g)
	{
		local_34m = local_8g - 1;
	}
	local_50g = local_34m + 1;
	local_40.x = pPathCamera1Work->pPathTag->tblhead[local_34m].xpos + pPathCamera1Work->vecPathOfs.x;
	local_40.y = pPathCamera1Work->pPathTag->tblhead[local_34m].ypos + pPathCamera1Work->vecPathOfs.y;
	local_40.z = pPathCamera1Work->pPathTag->tblhead[local_34m].zpos + pPathCamera1Work->vecPathOfs.z;
	local_18o.x = pPathCamera1Work->pPathTag->tblhead[local_50g].xpos + pPathCamera1Work->vecPathOfs.x;
	local_18o.y = pPathCamera1Work->pPathTag->tblhead[local_50g].ypos + pPathCamera1Work->vecPathOfs.y;
	local_18o.z = pPathCamera1Work->pPathTag->tblhead[local_50g].zpos + pPathCamera1Work->vecPathOfs.z;
	line.px = local_40.x;
	line.py = local_40.y;
	line.pz = local_40.z;
	line.vx = local_40.x - local_18o.x;
	line.vy = local_40.y - local_18o.y;
	line.vz = local_40.z - local_18o.z;
	njDistanceP2L(postgt, &line, &local_5c);
	local_4cq.y = FUN_005642f0(&local_40, &local_18o);
	local_4cq.x = FUN_005642f0(&local_40, &local_5c);
	local_4cq.z = FUN_005642f0(&local_18o, &local_5c);
	if (vecnear != 0)
	{
		vecnear->x = local_40.x - local_18o.x;
		vecnear->y = local_40.y - local_18o.y;
		vecnear->z = local_40.z - local_18o.z;
	}
	*nowframe = local_34m;
	*posonpath = local_5c;
	if (local_4cq.x + local_4cq.z > local_4cq.y)
	{
		if (local_4cq.x > local_4cq.z)
		{
			*nowframe = local_34m + 1;
			if (*nowframe < local_8g)
			{
				*posonpath = local_18o;
				return 1;
			}
			else
			{
				return 0;
			}
		}
		else
		{
			*nowframe = local_34m > 0 ? local_34m - 1 : 0;
			if (*nowframe > 0)
			{
				*posonpath = local_40;
				return 1;
			}
			else
			{
				return 0;
			}
		}
	}
	return 0;
}

// FUNCTION: SADX 0x005642f0
float FUN_005642f0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2)
{
	float *local_18;
	float *local_14;
	float local_10;
	float local_ci;
	float local_8g;

	local_18 = &param_1->x;
	local_14 = &param_2->x;
	local_8g = *local_18 - *local_14;
	local_14++;
	local_18++;
	local_10 = *local_18 - *local_14;
	local_14++;
	local_18++;
	local_ci = *local_18 - *local_14;
	return (float)(local_8g * local_8g + local_10 * local_10 + local_ci * local_ci);
}

// FUNCTION: SADX 0x00564370
int PC1_SearchNearPath(struct NJS_POINT3 *postgt, struct PATHCAMERA1WORK *pPathCamera1Work)
{
	float local_30i;
	float *local_2cg;
	float *local_28;
	struct NJS_POINT3 local_24;
	float local_14;
	int local_10;
	long local_ci;
	int local_8g;

	local_8g = pPathCamera1Work->pPathTag->points;
	for (local_10 = 0; local_10 < local_8g; local_10++)
	{
		local_2cg = &pPathCamera1Work->pPathTag->tblhead[local_10].xpos;
		local_28 = &pPathCamera1Work->vecPathOfs.x;
		local_24.x = *local_2cg + *local_28;
		local_28++;
		local_2cg++;
		local_24.y = *local_2cg + *local_28;
		local_28++;
		local_2cg++;
		local_24.z = *local_2cg + *local_28;
		local_30i = FUN_005642f0(&local_24, postgt);
		if (local_10 == 0 || local_30i < local_14)
		{
			local_14 = local_30i;
			local_ci = local_10;
		}
	}
	return local_ci;
}

// FUNCTION: SADX 0x00564460
void PathCamera1(struct _OBJ_CAMERAPARAM *pParam)
{
	// GLOBAL: SADX 0x05ccdcc0
	static struct pathtag *DAT_05ccdcc0;
	// GLOBAL: SADX 0x05ccdcb4
	static struct NJS_POINT3 DAT_05ccdcb4;
	// GLOBAL: SADX 0x05ccdca8
	static struct NJS_POINT3 DAT_05ccdca8;
	// GLOBAL: SADX 0x05ccdc9c
	static struct NJS_POINT3 DAT_05ccdc9c;
	// GLOBAL: SADX 0x05ccdc98
	static int DAT_05ccdc98;
	// GLOBAL: SADX 0x05ccdc94
	static int DAT_05ccdc94;
	// GLOBAL: SADX 0x05ccdc90
	static int DAT_05ccdc90;
	struct NJS_POINT3 local_c8;
	struct NJS_POINT3 local_bcl;
	struct NJS_POINT3 local_b0g;
	struct NJS_POINT3 local_a4y;
	struct NJS_POINT3 local_98j;
	struct NJS_POINT3 local_8cg;
	struct NJS_POINT3 local_80w;
	struct NJS_POINT3 local_74;
	struct NJS_POINT3 local_68n;
	struct NJS_POINT3 local_5c;
	float local_50k;
	struct NJS_POINT3 local_4cq;
	int local_40;
	struct NJS_POINT3 local_3cm;
	struct NJS_POINT3 local_30g;
	struct Angle3 local_24g;
	struct PATHCAMERA1WORK *local_18;
	struct NJS_POINT3 local_14;

	local_18 = (struct PATHCAMERA1WORK *)camera_twp->counter.l;
	if (local_18->pPathTag != DAT_05ccdcc0 || pParam->ulTimer++ == 0 || (DAT_05ccdcb4.x == 0.0f && DAT_05ccdcb4.y == 0.0f && DAT_05ccdcb4.z == 0.0f))
	{
		pParam->ulTimer = 1;
		camcont_wp->camxpos = camera_twp->pos.x;
		camcont_wp->camypos = camera_twp->pos.y;
		camcont_wp->camzpos = camera_twp->pos.z;
		DAT_05ccdcc0 = local_18->pPathTag;
		local_40 = 1;
	}
	else
	{
		local_40 = 0;
	}
	local_50k = 1.0f;
	if (local_18->nChangeFrame > pParam->ulTimer)
	{
		local_50k = (float)pParam->ulTimer / (float)local_18->nChangeFrame;
	}
	camcont_wp->angx = camera_twp->ang.x;
	camcont_wp->angy = camera_twp->ang.y;
	camcont_wp->angz = camera_twp->ang.z;
	local_b0g.x = 0.0f;
	local_b0g.y = local_18->fSonicSize;
	local_b0g.z = 0.0f;
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	njTranslateV(0, &playertwp[0]->pos);
	if (playertwp[0]->ang.z != 0)
	{
		njRotateZ(0, (unsigned short)playertwp[0]->ang.z);
	}
	if (playertwp[0]->ang.x != 0)
	{
		njRotateX(0, (unsigned short)playertwp[0]->ang.x);
	}
	if (playertwp[0]->ang.y != 0)
	{
		njRotateY(0, (unsigned short)playertwp[0]->ang.y);
	}
	njCalcPoint(0, &local_b0g, &local_3cm);
	njPopMatrix(1);
	if (local_40 != 0)
	{
		DAT_05ccdca8 = local_3cm;
		camera_twp->smode = 0;
		DAT_05ccdc9c.x = 16.0f;
		DAT_05ccdc9c.y = 16.0f;
		DAT_05ccdc9c.z = 16.0f;
		DAT_05ccdc98 = PC1_SearchNearPath(&DAT_05ccdca8, local_18);
		DAT_05ccdc94 = DAT_05ccdc98;
		DAT_05ccdc90 = DAT_05ccdc94;
	}
	local_bcl.x = local_3cm.x - DAT_05ccdca8.x;
	local_bcl.y = local_3cm.y - DAT_05ccdca8.y;
	local_bcl.z = local_3cm.z - DAT_05ccdca8.z;
	DAT_05ccdca8.x = local_bcl.x * 0.98f + DAT_05ccdca8.x;
	DAT_05ccdca8.y = local_bcl.y * 0.98f + DAT_05ccdca8.y;
	DAT_05ccdca8.z = local_bcl.z * 0.98f + DAT_05ccdca8.z;
	PC1_PathMoveScan(&DAT_05ccdc98, &local_4cq, &DAT_05ccdca8, &local_c8, local_18);
	if ((local_18->modeflag & 8) != 0)
	{
		if (njSqrt((DAT_05ccdca8.x - local_4cq.x) * (DAT_05ccdca8.x - local_4cq.x) + (DAT_05ccdca8.y - local_4cq.y) * (DAT_05ccdca8.y - local_4cq.y) + (DAT_05ccdca8.z - local_4cq.z) * (DAT_05ccdca8.z - local_4cq.z)) > local_18->fPathCameraRangeOut)
		{
			camera_twp->smode |= 1;
		}
		else
		{
			camera_twp->smode &= ~1;
		}
	}
	___njUnitVector(&local_c8);
	if (local_40 != 0)
	{
		DAT_05ccdcb4 = local_c8;
	}
	else
	{
		DAT_05ccdcb4.x = (local_c8.x - DAT_05ccdcb4.x) * 0.3f + DAT_05ccdcb4.x;
		DAT_05ccdcb4.y = (local_c8.y - DAT_05ccdcb4.y) * 0.3f + DAT_05ccdcb4.y;
		DAT_05ccdcb4.z = (local_c8.z - DAT_05ccdcb4.z) * 0.3f + DAT_05ccdcb4.z;
		___njUnitVector(&DAT_05ccdcb4);
	}
	local_5c.x = DAT_05ccdcb4.x * local_18->fBackPathDist + DAT_05ccdca8.x;
	local_5c.y = DAT_05ccdcb4.y * local_18->fBackPathDist + DAT_05ccdca8.y;
	local_5c.z = DAT_05ccdcb4.z * local_18->fBackPathDist + DAT_05ccdca8.z;
	camera_twp->smode &= ~4;
	PC1_PathMoveScan(&DAT_05ccdc90, &local_68n, &local_5c, 0, local_18);
	if (FUN_00564040(DAT_05ccdc90, (int)&local_68n, (int)local_18) != 0)
	{
		camera_twp->smode |= 4;
	}
	local_a4y.x = DAT_05ccdca8.x - DAT_05ccdcb4.x * local_18->fForwardPathDist;
	local_a4y.y = DAT_05ccdca8.y - DAT_05ccdcb4.y * local_18->fForwardPathDist;
	local_a4y.z = DAT_05ccdca8.z - DAT_05ccdcb4.z * local_18->fForwardPathDist;
	PC1_PathMoveScan(&DAT_05ccdc94, &local_14, &local_a4y, 0, local_18);
	if (FUN_00564040(DAT_05ccdc94, (int)&local_14, (int)local_18) != 0)
	{
		camera_twp->smode |= 4;
	}
	local_30g.x = DAT_05ccdca8.x - local_4cq.x;
	local_30g.y = DAT_05ccdca8.y - local_4cq.y;
	local_30g.z = DAT_05ccdca8.z - local_4cq.z;
	local_98j.x = local_30g.x;
	local_98j.y = local_30g.y;
	local_98j.z = local_30g.z;
	local_8cg.x = local_30g.x;
	local_8cg.y = local_30g.y;
	local_8cg.z = local_30g.z;
	if ((local_18->modeflag & 1) != 0)
	{
		struct beamhitstr local_11c;
		float local_ccg;

		local_ccg = njScalor(&local_98j);
		local_11c.reach = local_ccg;
		local_11c.pos = local_68n;
		local_11c.vec = local_98j;
		camera_twp->smode &= ~2;
		if (CL_ColPolBeamHit(&local_11c) == 1 && local_11c.dist <= local_ccg)
		{
			if ((local_18->modeflag & 4) != 0)
			{
				float local_170;
				struct beamhitstr local_16cg;

				local_170 = njScalor(&local_30g);
				local_16cg.reach = local_170;
				local_16cg.pos = local_4cq;
				local_16cg.vec = local_30g;
				if (CL_ColPolBeamHit(&local_16cg) == 1 && local_16cg.dist <= local_170)
				{
					camera_twp->smode |= 2;
				}
				local_98j.x = local_11c.hitpos.x - local_11c.pos.x;
				local_98j.y = local_11c.hitpos.y - local_11c.pos.y;
				local_98j.z = local_11c.hitpos.z - local_11c.pos.z;
			}
			else
			{
				local_98j.x = local_11c.hitpos.x - local_11c.pos.x;
				local_98j.y = local_11c.hitpos.y - local_11c.pos.y;
				local_98j.z = local_11c.hitpos.z - local_11c.pos.z;
			}
		}
		local_ccg = njScalor(&local_98j) / local_ccg;
		local_8cg.x *= local_ccg;
		local_8cg.y *= local_ccg;
		local_8cg.z *= local_ccg;
	}
	if (local_18->fCameraSize != 0.0f)
	{
		float local_174;

		local_174 = njScalor(&local_98j);
		local_174 = (local_174 - local_18->fCameraSize) / local_174;
		if (local_174 < 0.0f)
		{
			local_174 = 0.0f;
		}
		local_98j.x *= local_174;
		local_98j.y *= local_174;
		local_98j.z *= local_174;
		local_8cg.x *= local_174;
		local_8cg.y *= local_174;
		local_8cg.z *= local_174;
	}
	local_74.x = local_98j.x * local_18->fBackPathMul + local_68n.x + local_18->vecCamOfs.x;
	local_74.y = local_98j.y * local_18->fBackPathMul + local_68n.y + local_18->vecCamOfs.y;
	local_74.z = local_98j.z * local_18->fBackPathMul + local_68n.z + local_18->vecCamOfs.z;
	local_80w.x = local_8cg.x * local_18->fForwardPathMul + local_14.x;
	local_80w.y = local_8cg.y * local_18->fForwardPathMul + local_14.y;
	local_80w.z = local_8cg.z * local_18->fForwardPathMul + local_14.z;
	if ((local_18->modeflag & 2) != 0)
	{
		float local_19c;
		float local_198v;
		float local_194;
		float local_190j;
		struct NJS_POINT3 local_18c;
		struct NJS_POINT3 local_180h;

		local_180h.x = local_74.x - camcont_wp->camxpos;
		local_180h.y = local_74.y - camcont_wp->camypos;
		local_180h.z = local_74.z - camcont_wp->camzpos;
		local_18c.x = local_180h.x - DAT_05ccdc9c.x;
		local_18c.y = local_180h.y - DAT_05ccdc9c.y;
		local_18c.z = local_180h.z - DAT_05ccdc9c.z;
		local_190j = njScalor(&local_18c);
		local_194 = njSqrt((local_74.x - DAT_05ccdca8.x) * (local_74.x - DAT_05ccdca8.x) + (local_74.y - DAT_05ccdca8.y) * (local_74.y - DAT_05ccdca8.y) + (local_74.z - DAT_05ccdca8.z) * (local_74.z - DAT_05ccdca8.z));
		if (local_180h.x * local_180h.x + local_180h.y * local_180h.y + local_180h.z * local_180h.z < DAT_05ccdc9c.x * DAT_05ccdc9c.x + DAT_05ccdc9c.y * DAT_05ccdc9c.y + DAT_05ccdc9c.z * DAT_05ccdc9c.z)
		{
			local_198v = local_190j;
		}
		if (local_190j > local_198v)
		{
			local_19c = local_198v / local_190j;
			local_18c.x *= local_19c;
			local_18c.y *= local_19c;
			local_18c.z *= local_19c;
		}
		DAT_05ccdc9c.x += local_18c.x;
		DAT_05ccdc9c.y += local_18c.y;
		DAT_05ccdc9c.z += local_18c.z;
		local_74.x = camcont_wp->camxpos + DAT_05ccdc9c.x;
		local_74.y = camcont_wp->camypos + DAT_05ccdc9c.y;
		local_74.z = camcont_wp->camzpos + DAT_05ccdc9c.z;
	}
	if ((local_18->modeflag & 0x10) != 0)
	{
		float local_1ac;
		struct NJS_POINT3 local_1a8;

		local_1a8.x = local_74.x - camcont_wp->camxpos;
		local_1a8.y = local_74.y - camcont_wp->camypos;
		local_1a8.z = local_74.z - camcont_wp->camzpos;
		local_1ac = local_18->fCameraAccMul;
		local_74.x = local_1a8.x * local_1ac + camcont_wp->camxpos;
		local_74.y = local_1a8.y * local_1ac + camcont_wp->camypos;
		local_74.z = local_1a8.z * local_1ac + camcont_wp->camzpos;
	}
	{
		float local_1b8;
		float local_1b4;
		float local_1b0g;

		local_1b0g = local_74.x - local_80w.x;
		local_1b8 = local_74.z - local_80w.z;
		local_24g.y = (int)(atan2((double)local_1b0g, (double)local_1b8) * 65536.0 / 6.283184) & 0xffff;
		local_1b4 = njSqrt(local_1b0g * local_1b0g + local_1b8 * local_1b8);
		local_24g.x = (int)(atan2((double)(local_80w.y - local_74.y), (double)local_1b4) * 65536.0 / 6.283184) & 0xffff;
		local_24g.z = camcont_wp->angz & 0xffff;
	}
	{
		long local_1d0l;
		long local_1ccy;
		long local_1c4;
		float local_1e0i;
		short *local_1dcu;
		float local_1d8;
		float local_1d4;
		float local_1c8;
		short *local_1c0;
		short *local_1bc;

		local_1c0 = (short *)&local_1d0l + 1;
		local_1bc = (short *)&local_1c4 + 1;
		local_1dcu = (short *)&local_1ccy + 1;
		local_1d0l = local_24g.x - camcont_wp->angx;
		local_1c4 = local_24g.y - camcont_wp->angy;
		local_1ccy = local_24g.z - camcont_wp->angz;
		local_1d8 = *local_1c0;
		local_1d4 = *local_1bc;
		local_1e0i = *local_1dcu;
		local_1c8 = local_18->angCamSpdMul;
		local_1d8 *= local_1c8;
		local_1d4 *= local_1c8;
		local_1e0i *= local_1c8;
		*local_1c0 = (short)local_1d8;
		*local_1bc = (short)local_1d4;
		*local_1dcu = (short)local_1e0i;
		local_24g.x = local_1d0l + camcont_wp->angx & 0xffff;
		local_24g.y = local_1c4 + camcont_wp->angy & 0xffff;
		local_24g.z = local_1ccy + camcont_wp->angz & 0xffff;
	}
	camcont_wp->camxpos = local_74.x;
	camcont_wp->camypos = local_74.y;
	camcont_wp->camzpos = local_74.z;
	camcont_wp->angx = local_24g.x;
	camcont_wp->angy = local_24g.y;
	camcont_wp->angz = local_24g.z;
	CamcontSetCameraCAMSTATUS(camera_twp);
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

// FUNCTION: SADX 0x00565770
void CameraSurvey(struct _OBJ_CAMERAPARAM *pParam)
{
	// GLOBAL: SADX 0x05ccdce8
	static struct Angle3 _player_ang;
	// GLOBAL: SADX 0x05ccdcf4
	static long _surcam_pos;
	// GLOBAL: SADX 0x05ccdcf8
	static struct Angle3 _survey_ang;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	local_14 = camera_twp->pos;
	if (pParam->ulTimer == 0)
	{
		_survey_ang.x = 0;
		_survey_ang.y = 0;
		_survey_ang.z = 0;
		_surcam_pos = 0;
		camcont_wp->camxpos = playertwp[0]->pos.x;
		camcont_wp->camypos = playertwp[0]->pos.y + GetPlayerWorkPointer(0)->p.eyes_height;
		camcont_wp->camzpos = playertwp[0]->pos.z;
		_player_ang.x = playertwp[0]->ang.x;
		_player_ang.y = 0x4000 - playertwp[0]->ang.y;
		_player_ang.z = playertwp[0]->ang.z;
		local_20 = surcam_vec[0];
		calcModerateVector(&_player_ang, &local_20);
		if (MSetPositionNW((struct NJS_POINT3 *)&camcont_wp->camxpos, &local_20, 0, 4.0f) != 0)
		{
			_surcam_pos = 1;
		}
	}
	camcont_wp->camxpos = playertwp[0]->pos.x;
	camcont_wp->camypos = playertwp[0]->pos.y + GetPlayerWorkPointer(0)->p.eyes_height;
	camcont_wp->camzpos = playertwp[0]->pos.z;
	_player_ang.x = playertwp[0]->ang.x;
	_player_ang.y = 0x4000 - playertwp[0]->ang.y;
	_player_ang.z = playertwp[0]->ang.z;
	local_20 = surcam_vec[_surcam_pos];
	calcModerateVector(&_player_ang, &local_20);
	camcont_wp->camxpos += local_20.x;
	camcont_wp->camypos += local_20.y;
	camcont_wp->camzpos += local_20.z;
	if (perG[0].y2 > 0)
	{
		_survey_ang.x += 0x16c;
	}
	else if (perG[0].y2 < 0)
	{
		_survey_ang.x -= 0x16c;
	}
	if (perG[0].x2 < 0)
	{
		_survey_ang.y += 0x16c;
	}
	else if (perG[0].x2 > 0)
	{
		_survey_ang.y -= 0x16c;
	}
	if (_survey_ang.x > 0x3f49)
	{
		_survey_ang.x = 0x3f49;
	}
	else if (_survey_ang.x < -0x3f49)
	{
		_survey_ang.x = -0x3f49;
	}
	camcont_wp->angx = _survey_ang.x;
	camcont_wp->angy = _survey_ang.y + _player_ang.y + 0x8000;
	camcont_wp->angz = _survey_ang.z;
	CameraCollisitonCheck(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	CamcontSetCameraCAMSTATUS(camera_twp);
}

// FUNCTION: SADX 0x00565a90
void CameraSurvey_BackKos(struct _OBJ_CAMERAPARAM *pParam)
{
	// GLOBAL: SADX 0x05ccdd14
	static struct Angle3 _player_ang;
	// GLOBAL: SADX 0x05ccdd04
	static struct Angle3 _survey_ang;
	// GLOBAL: SADX 0x05ccdd10
	static long _surcam_pos;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	local_14 = camera_twp->pos;
	camcont_wp->camxpos = playertwp[0]->pos.x;
	camcont_wp->camypos = playertwp[0]->pos.y + GetPlayerWorkPointer(0)->p.eyes_height;
	camcont_wp->camzpos = playertwp[0]->pos.z;
	_player_ang.x = playertwp[0]->ang.x;
	_player_ang.y = 0x4000 - playertwp[0]->ang.y;
	_player_ang.z = playertwp[0]->ang.z;
	if (pParam->ulTimer == 0)
	{
		_survey_ang.x = _survey_ang.y = _survey_ang.z = _surcam_pos = 0;
		local_20 = surcam_BackKos_vec[0];
		calcModerateVector(&_player_ang, &local_20);
		if (MSetPositionNW((struct NJS_POINT3 *)&camcont_wp->camxpos, &local_20, 0, 4.0f) != 0)
		{
			_surcam_pos = 1;
		}
	}
	else
	{
		local_20 = surcam_BackKos_vec[_surcam_pos];
		calcModerateVector(&_player_ang, &local_20);
		camcont_wp->camxpos += local_20.x;
		camcont_wp->camypos += local_20.y;
		camcont_wp->camzpos += local_20.z;
	}
	if (_survey_ang.x > 0x3f49)
	{
		_survey_ang.x = 0x3f49;
	}
	else if (_survey_ang.x < -0x3f49)
	{
		_survey_ang.x = -0x3f49;
	}
	camcont_wp->angx = _survey_ang.x;
	camcont_wp->angy = _survey_ang.y + _player_ang.y + 0x8000;
	camcont_wp->angz = _survey_ang.z;
	CameraCollisitonCheck(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	CamcontSetCameraCAMSTATUS(camera_twp);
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

// FUNCTION: SADX 0x00566940
void CameraKnuckle(struct _OBJ_CAMERAPARAM *pParam)
{
	struct NJS_POINT3 local_74p;
	struct NJS_POINT3 local_68q;
	struct NJS_POINT3 local_5cn;
	float local_50l;
	struct NJS_POINT3 local_4ch;
	short local_40w;
	struct Angle3 *local_3c;
	struct Angle3 _player_ang;
	struct NJS_POINT3 local_2c;
	struct NJS_POINT3 local_20r;
	struct NJS_POINT3 local_14;

	if (pParam->ulTimer == 0)
	{
		camcont_wp->tgtxpos = playertwp[0]->pos.x;
		camcont_wp->tgtypos = playertwp[0]->pos.y;
		camcont_wp->tgtzpos = playertwp[0]->pos.z;
	}
	local_14 = camera_twp->pos;
	local_20r = playertwp[0]->pos;
	local_20r.y += GetPlayerWorkPointer(0)->p.eyes_height;
	local_20r.x = playermwp[0]->spd.x * 8.0f + local_20r.x;
	local_20r.y = playermwp[0]->spd.y * 8.0f + local_20r.y;
	local_20r.z = playermwp[0]->spd.z * 8.0f + local_20r.z;
	camcont_wp->tgtxpos = (local_20r.x - camcont_wp->tgtxpos) * 0.1f + camcont_wp->tgtxpos;
	camcont_wp->tgtypos = (local_20r.y - camcont_wp->tgtypos) * 0.1f + camcont_wp->tgtypos;
	camcont_wp->tgtzpos = (local_20r.z - camcont_wp->tgtzpos) * 0.1f + camcont_wp->tgtzpos;
	if (GetCameraMode() >= 8 && GetCameraMode() <= 0xb)
	{
		if (GetCameraTimer() < 5)
		{
			local_2c.x = 0.0f;
			local_2c.y = 0.0f;
			local_2c.z = -47.5f;
			_player_ang.x = -0xe38;
			_player_ang.y = 0x4000 - playertwp[0]->ang.y;
			_player_ang.z = 0;
			calcModerateVector(&_player_ang, &local_2c);
			camcont_wp->camxpos = playertwp[0]->pos.x + local_2c.x;
			camcont_wp->camypos = playertwp[0]->pos.y - local_2c.y;
			camcont_wp->camzpos = playertwp[0]->pos.z + local_2c.z;
		}
		else if ((short)SubAngle(-0x4000 - playertwp[0]->ang.y, camera_twp->ang.y) > 0)
		{
			camcont_wp->camxpos -= njCos(camera_twp->ang.y) * 0.2f;
			camcont_wp->camzpos = njSin(camera_twp->ang.y) * 0.2f + camcont_wp->camzpos;
		}
		else
		{
			camcont_wp->camxpos = njCos(camera_twp->ang.y) * 0.2f + camcont_wp->camxpos;
			camcont_wp->camzpos -= njSin(camera_twp->ang.y) * 0.2f;
		}
	}
	local_3c = &camera_twp->ang;
	local_40w = SubAngle(-0xe38, local_3c->x);
	if (local_40w < 0)
	{
		local_40w *= -1;
	}
	if (local_40w > 0x71c)
	{
		local_3c->x = AdjustAngle(local_3c->x, -0xe38, 0xb6);
		camcont_wp->camypos = 1.0f * njSin(local_3c->x + 0xe38) + camcont_wp->camypos;
	}
	if (ssStageNumber != 9 || ssActNumber != 3)
	{
		if ((perG[0].r << 8) - 0x8000 > 0x80)
		{
			camcont_wp->camxpos = 2.0f * njCos(camera_twp->ang.y) + camcont_wp->camxpos;
			camcont_wp->camzpos -= 2.0f * njSin(camera_twp->ang.y);
			adjustChange();
		}
		if ((perG[0].l << 8) - 0x8000 > 0x80)
		{
			camcont_wp->camxpos -= 2.0f * njCos(camera_twp->ang.y);
			camcont_wp->camzpos = 2.0f * njSin(camera_twp->ang.y) + camcont_wp->camzpos;
			adjustChange();
		}
	}
	local_4ch.x = playertwp[0]->pos.x - camcont_wp->camxpos;
	local_4ch.y = playertwp[0]->pos.y - camcont_wp->camypos;
	local_4ch.z = playertwp[0]->pos.z - camcont_wp->camzpos;
	local_50l = njScalor(&local_4ch);
	___njUnitVector(&local_4ch);
	if (local_50l > 60.0f)
	{
		local_50l = (local_50l - 60.0f) * 0.9f + 60.0f;
		if (local_50l > 90.0f)
		{
			local_5cn = local_14;
			local_68q.x = playertwp[0]->pos.x - local_14.x;
			local_68q.y = playertwp[0]->pos.y - local_14.y;
			local_68q.z = playertwp[0]->pos.z - local_14.z;
			___njUnitVector(&local_68q);
			local_68q.x *= 10.0f;
			local_68q.y *= 20.0f;
			local_68q.z *= 10.0f;
			if (MSetPositionNW(&local_5cn, &local_68q, 0, 4.0f) != 0)
			{
				if (njScalor(&local_68q) < 3.0f)
				{
					local_50l = 20.0f;
				}
				else
				{
					local_50l = 90.0f;
				}
			}
			else
			{
				local_50l = 90.0f;
			}
		}
	}
	else if (local_50l < 35.0f)
	{
		local_50l *= 1.06f;
		if (local_50l < 20.0f)
		{
			local_50l = 20.0f;
		}
	}
	camcont_wp->camxpos = playertwp[0]->pos.x - local_4ch.x * local_50l;
	camcont_wp->camypos = playertwp[0]->pos.y - local_4ch.y * local_50l;
	camcont_wp->camzpos = playertwp[0]->pos.z - local_4ch.z * local_50l;
	if (camcont_wp->camypos > playertwp[0]->pos.y)
	{
		local_74p.x = camcont_wp->camxpos - playertwp[0]->pos.x;
		local_74p.z = camcont_wp->camzpos - playertwp[0]->pos.z;
		if (local_74p.x * local_74p.x + local_74p.z * local_74p.z < 900.0f)
		{
			local_74p.y = 0.0f;
			___njUnitVector(&local_74p);
			camcont_wp->camxpos = local_74p.x * 30.0f + playertwp[0]->pos.x;
			camcont_wp->camzpos = local_74p.z * 30.0f + playertwp[0]->pos.z;
		}
	}
	CameraAdditionalCollision((struct NJS_POINT3 *)&camcont_wp->camxpos);
	CameraAdditionalPlane(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	CameraCollisitonCheck(&local_14, (struct NJS_POINT3 *)&camcont_wp->camxpos);
	gravDispose3(pParam);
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

// FUNCTION: SADX 0x00567470
void cameraSonicMain(struct _OBJ_CAMERAPARAM *pParam)
{
	switch (DAT_05ccdb64)
	{
	case 0:
		sonic_rotate_timer = 0;
		camcont_wp->tgtxpos = playertwp[0]->pos.x;
		camcont_wp->tgtypos = playertwp[0]->pos.y;
		camcont_wp->tgtzpos = playertwp[0]->pos.z;
		DAT_05ccdb64 = 1;
	case 1:
		FUN_005675c0();
		sonicCameraCalcTargetPosition();
		sonicCameraAdjustXangle();
		sonicCameraLR();
		sonicCameraCalcPosition();
		sonicCameraAvoidObstacle();
		sonicCameraCalcCollision();
		if (Player_stop_flag == 1)
		{
			DAT_05ccdb64 = 2;
		}
		return;
	case 2:
		FUN_005675c0();
		sonicCameraCalcTargetPosition();
		sonicCameraAdjustXangle();
		sonicCameraLR();
		sonicCameraFollow();
		sonicCameraCalcPosition();
		sonicCameraAvoidObstacle();
		sonicCameraCalcCollision();
		if (sonic_rotate_timer != 0 || sonic_p2c_check == 0)
		{
			DAT_05ccdb64 = 3;
		}
		if (Player_stop_flag == 0)
		{
			DAT_05ccdb64 = 1;
		}
		return;
	case 3:
		FUN_005675c0();
		sonicCameraCalcTargetPosition();
		sonicCameraAdjustXangle();
		sonicCameraLR();
		sonicCameraCalcPosition();
		sonicCameraAvoidObstacle();
		sonicCameraCalcCollision();
		if (Player_stop_flag == 0)
		{
			DAT_05ccdb64 = 1;
		}
	}
}

// FUNCTION: SADX 0x005675c0
void FUN_005675c0(void)
{
	sonic_camera_save_pos = camera_twp->pos;
}

// FUNCTION: SADX 0x005675f0
void sonicCameraCalcTargetPosition(void)
{
	struct NJS_POINT3 _after8frame_pos;

	_after8frame_pos = playertwp[0]->pos;
	_after8frame_pos.y += GetPlayerWorkPointer(0)->p.eyes_height;
	_after8frame_pos.x = playermwp[0]->spd.x * 8.0f + _after8frame_pos.x;
	_after8frame_pos.y = playermwp[0]->spd.y * 8.0f + _after8frame_pos.y;
	_after8frame_pos.z = playermwp[0]->spd.z * 8.0f + _after8frame_pos.z;
	camcont_wp->tgtxpos = (_after8frame_pos.x - camcont_wp->tgtxpos) * 0.1f + camcont_wp->tgtxpos;
	camcont_wp->tgtypos = (_after8frame_pos.y - camcont_wp->tgtypos) * 0.1f + camcont_wp->tgtypos;
	camcont_wp->tgtzpos = (_after8frame_pos.z - camcont_wp->tgtzpos) * 0.1f + camcont_wp->tgtzpos;
}

// FUNCTION: SADX 0x005676f0
void sonicCameraAdjustXangle()
{
	short local_cg;
	struct Angle3 *local_8g;

	local_8g = &camera_twp->ang;
	local_cg = SubAngle(param_center_x_ang, local_8g->x);
	if (local_cg < 0)
	{
		local_cg *= -1;
	}
	if (local_cg > 0x71c)
	{
		local_8g->x = AdjustAngle(local_8g->x, param_center_x_ang, 0xb6);
		if (camcont_wp->camypos < playertwp[0]->pos.y)
		{
			camcont_wp->camypos = playertwp[0]->pos.y;
			return;
		}
		camcont_wp->camypos = 1.0f * njSin(local_8g->x - param_center_x_ang) + camcont_wp->camypos;
	}
}

// FUNCTION: SADX 0x005677c0
void sonicCameraLR(void)
{
	sonic_p2c_check = 1;
	if ((perG[0].r << 8) - 0x8000 > 0x80 || sonic_rotate_timer > 0)
	{
		camcont_wp->camxpos = 2.0f * njCos(camera_twp->ang.y) + camcont_wp->camxpos;
		camcont_wp->camzpos -= 2.0f * njSin(camera_twp->ang.y);
		if (sonic_rotate_timer != 0)
		{
			sonic_rotate_timer--;
			camcont_wp->camypos += 0.25f;
		}
		else
		{
			sonic_p2c_check = 0;
		}
	}
	if ((perG[0].l << 8) - 0x8000 > 0x80 || sonic_rotate_timer < 0)
	{
		camcont_wp->camxpos -= 2.0f * njCos(camera_twp->ang.y);
		camcont_wp->camzpos = 2.0f * njSin(camera_twp->ang.y) + camcont_wp->camzpos;
		if (sonic_rotate_timer != 0)
		{
			sonic_rotate_timer++;
			camcont_wp->camypos += 0.25f;
			return;
		}
		sonic_p2c_check = 0;
	}
}

// FUNCTION: SADX 0x00567930
void sonicCameraCalcPosition()
{
	struct NJS_POINT3 local_3c;
	struct NJS_POINT3 local_30g;
	struct NJS_POINT3 local_24g;
	float local_18;
	struct NJS_POINT3 local_14;

	local_14.x = playertwp[0]->pos.x - camcont_wp->camxpos;
	local_14.y = playertwp[0]->pos.y - camcont_wp->camypos;
	local_14.z = playertwp[0]->pos.z - camcont_wp->camzpos;
	local_18 = njScalor(&local_14);
	___njUnitVector(&local_14);
	if (local_18 > DAT_05ccdb68)
	{
		local_18 = (local_18 - DAT_05ccdb68) * 0.9f + DAT_05ccdb68;
		if (local_18 > DAT_05ccdc08)
		{
			local_24g = sonic_camera_save_pos;
			local_30g.x = playertwp[0]->pos.x - sonic_camera_save_pos.x;
			local_30g.y = playertwp[0]->pos.y - sonic_camera_save_pos.y;
			local_30g.z = playertwp[0]->pos.z - sonic_camera_save_pos.z;
			___njUnitVector(&local_30g);
			local_30g.x *= 10.0f;
			local_30g.y *= 20.0f;
			local_30g.z *= 10.0f;
			if (MSetPositionNW(&local_24g, &local_30g, 0, 4.0f) != 0)
			{
				local_18 = DAT_05ccdb14;
			}
			else
			{
				local_18 = DAT_05ccdc08;
			}
		}
	}
	else if (local_18 < param_disp_p_min)
	{
		local_18 *= 1.06f;
		if (local_18 < DAT_05ccdb14)
		{
			local_18 = DAT_05ccdb14;
		}
	}
	camcont_wp->camxpos = playertwp[0]->pos.x - local_14.x * local_18;
	camcont_wp->camypos = playertwp[0]->pos.y - local_14.y * local_18;
	camcont_wp->camzpos = playertwp[0]->pos.z - local_14.z * local_18;
	if (camcont_wp->camypos > playertwp[0]->pos.y)
	{
		local_3c.x = camcont_wp->camxpos - playertwp[0]->pos.x;
		local_3c.z = camcont_wp->camzpos - playertwp[0]->pos.z;
		if (local_3c.x * local_3c.x + local_3c.z * local_3c.z < 900.0f)
		{
			local_3c.y = 0.0f;
			___njUnitVector(&local_3c);
			camcont_wp->camxpos = local_3c.x * 30.0f + playertwp[0]->pos.x;
			camcont_wp->camzpos = local_3c.z * 30.0f + playertwp[0]->pos.z;
		}
	}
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
			if ((SubAngle((long)(atan2((double)_spdv0.z, (double)_spdv0.x) * 65536.0 / 6.283184), (long)(atan2((double)_spdv1.z, (double)_spdv1.x) * 65536.0 / 6.283184)) & 0xffff) > 0x8000)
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

// FUNCTION: SADX 0x00567d80
void sonicCameraFollow()
{
	long local_8;

	local_8 = DiffAngle(0, camera_twp->ang.y);
	if (param_steady_center == 0)
	{
		return;
	}
	if (local_8 > 0x38e)
	{
		if ((short)SubAngle(0, camera_twp->ang.y) > 0)
		{
			camcont_wp->camxpos -= njCos(camera_twp->ang.y) * 0.5f;
			camcont_wp->camzpos = njSin(camera_twp->ang.y) * 0.5f + camcont_wp->camzpos;
			return;
		}
		camcont_wp->camxpos = njCos(camera_twp->ang.y) * 0.5f + camcont_wp->camxpos;
		camcont_wp->camzpos -= njSin(camera_twp->ang.y) * 0.5f;
	}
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

// FUNCTION: SADX 0x00568700
void CameraAvoid(struct _OBJ_CAMERAPARAM *pParam)
{
	struct NJS_POINT3 local_34l;
	struct NJS_POINT3 *local_28;
	int local_24;
	float local_20;
	struct NJS_POINT3 *local_1c;
	float local_18;
	struct NJS_POINT3 local_14;

	if (pParam->ulTimer == 0)
	{
		avoidMode = (enum AVOID_CAMERA_MODE)0;
	}
	switch (avoidMode)
	{
	default:
		return;
	case 0:
		DAT_05ccdd20 = 0;
		avoidMode = (enum AVOID_CAMERA_MODE)1;
	case 1:
		local_20 = DAT_05ccdd20 * 0.011111111f;
		local_18 = 49.0f - local_20 * 49.0f;
		local_24 = (long)((float)floor(local_18) + 1.0f);
		local_1c = FollowRingData(local_24);
		local_28 = FollowRingData(local_24 + 1);
		local_14.x = (local_28->x - local_1c->x) * (local_18 - local_24) + local_1c->x;
		local_14.y = (local_28->y - local_1c->y) * (local_18 - local_24) + local_1c->y;
		local_14.z = (local_28->z - local_1c->z) * (local_18 - local_24) + local_1c->z;
		camcont_wp->camxpos = (local_14.x - camcont_wp->camxpos) * local_20 + camcont_wp->camxpos;
		camcont_wp->camypos = (local_14.y - camcont_wp->camypos) * local_20 + camcont_wp->camypos;
		camcont_wp->camzpos = (local_14.z - camcont_wp->camzpos) * local_20 + camcont_wp->camzpos;
		camcont_wp->tgtxpos = playertwp[0]->pos.x;
		camcont_wp->tgtypos = playertwp[0]->pos.y + GetPlayerWorkPointer(0)->p.eyes_height;
		camcont_wp->tgtzpos = playertwp[0]->pos.z;
		local_34l.x = camcont_wp->camxpos - playertwp[0]->pos.x;
		local_34l.y = camcont_wp->camypos - (playertwp[0]->pos.y + GetPlayerWorkPointer(0)->p.eyes_height);
		local_34l.z = camcont_wp->camzpos - playertwp[0]->pos.z;
		if (njScalor(&local_34l) < 20.0f)
		{
			avoidMode = (enum AVOID_CAMERA_MODE)2;
		}
		DAT_05ccdd20++;
		if (DAT_05ccdd20 >= 0x5a)
		{
			avoidMode = (enum AVOID_CAMERA_MODE)2;
		}
		return;
	case 2:
		switch (GetCameraMode())
		{
		case 0x46:
			FUN_004bf070(5);
			return;
		case 0x47:
			FUN_004bf070(6);
			return;
		case 0x48:
			FUN_004bf070(7);
			return;
		}
	}
	FUN_004bf070(4);
	SetAdjustMode(0x17);
}

// FUNCTION: SADX 0x005689b0
void AdjustNone(struct taskwk *pTaskWork, struct taskwk *pOldTaskWork, struct _OBJ_ADJUSTPARAM *pCameraAdjustWork)
{
	float local_14;
	float local_10;
	float local_ci;
	float local_8g;

	local_10 = pTaskWork->pos.x - pOldTaskWork->pos.x;
	local_14 = pTaskWork->pos.y - pOldTaskWork->pos.y;
	local_8g = pTaskWork->pos.z - pOldTaskWork->pos.z;
	local_ci = njSqrt(local_10 * local_10 + local_14 * local_14 + local_8g * local_8g);
}

// FUNCTION: SADX 0x00568a20
void AdjustNormal(struct taskwk *pTaskWork, struct taskwk *pOldTaskWork, struct _OBJ_ADJUSTPARAM *pCameraAdjustWork)
{
	int local_54;
	int local_50;
	int local_4cg;
	int local_48;
	long local_44;
	int local_40;
	int local_3cl;
	int local_38i;
	int local_34m;
	long local_30g;
	struct NJS_POINT3 local_2c;
	float local_20g;
	struct NJS_POINT3 local_1cp;
	float local_ci;
	float local_8g;

	local_1cp = pTaskWork->pos;
	local_ci = njSqrt((pTaskWork->pos.x - playertwp[0]->pos.x) * (pTaskWork->pos.x - playertwp[0]->pos.x) + (pTaskWork->pos.y - playertwp[0]->pos.y) * (pTaskWork->pos.y - playertwp[0]->pos.y) + (pTaskWork->pos.z - playertwp[0]->pos.z) * (pTaskWork->pos.z - playertwp[0]->pos.z));
	GetPlayerPosition(0, 2, &local_2c, 0);
	local_8g = njSqrt((pOldTaskWork->pos.x - local_2c.x) * (pOldTaskWork->pos.x - local_2c.x) + (pOldTaskWork->pos.y - local_2c.y) * (pOldTaskWork->pos.y - local_2c.y) + (pOldTaskWork->pos.z - local_2c.z) * (pOldTaskWork->pos.z - local_2c.z));
	local_20g = local_ci - local_8g;
	local_ci = local_20g * 0.3f + local_8g;
	if (local_ci < 20.0f)
	{
		local_ci = 20.0f;
	}
	if ((camcont_wp->ssFlag & 1) != 0)
	{
		camcont_wp->ssFlag &= ~1;
	}
	else
	{
		local_30g = pTaskWork->ang.y - pOldTaskWork->ang.y;
		local_30g = (local_30g & 0x8000) != 0 ? local_30g | 0xffff0000 : local_30g & 0xffff;
		if (local_30g > -0x40 && local_30g < 0x40)
		{
			camcont_wp->angy = pTaskWork->ang.y;
			pCameraAdjustWork->angSpeed[1] = 0;
			pCameraAdjustWork->ssAdjustFlag &= ~0x40;
		}
		else if (local_30g < 0)
		{
			local_34m = pCameraAdjustWork->angSpeed[1] - 0x40;
			local_38i = local_30g >> 2;
			if (local_38i > local_34m)
			{
				local_30g = local_38i;
			}
			else
			{
				local_30g = local_34m;
			}
			if ((unsigned int)local_30g <= -0x100)
			{
				local_30g = -0x100;
			}
			pCameraAdjustWork->angSpeed[1] = local_30g;
			camcont_wp->angy = pOldTaskWork->ang.y + local_30g;
		}
		else
		{
			local_3cl = pCameraAdjustWork->angSpeed[1] + 0x40;
			local_40 = local_30g >> 2;
			if (local_40 < local_3cl)
			{
				local_30g = local_40;
			}
			else
			{
				local_30g = local_3cl;
			}
			if (local_30g >= 0x100)
			{
				local_30g = 0x100;
			}
			pCameraAdjustWork->angSpeed[1] = local_30g;
			camcont_wp->angy = pOldTaskWork->ang.y + local_30g;
		}
	}
	local_44 = pTaskWork->ang.x - pOldTaskWork->ang.x;
	local_44 = (local_44 & 0x8000) != 0 ? local_44 | 0xffff0000 : local_44 & 0xffff;
	if (local_44 > -0x80 && local_44 < 0x80)
	{
		camcont_wp->angx = pTaskWork->ang.x;
		pCameraAdjustWork->angSpeed[0] = 0;
		pCameraAdjustWork->ssAdjustFlag &= ~0x20;
	}
	else if (local_44 < 0)
	{
		local_48 = pCameraAdjustWork->angSpeed[0] - 0x80;
		local_4cg = local_44 >> 2;
		if (local_4cg > local_48)
		{
			local_44 = local_4cg;
		}
		else
		{
			local_44 = local_48;
		}
		if ((unsigned int)local_44 <= -0x200)
		{
			local_44 = -0x200;
		}
		pCameraAdjustWork->angSpeed[0] = local_44;
		camcont_wp->angx = pOldTaskWork->ang.x + local_44;
	}
	else
	{
		local_50 = pCameraAdjustWork->angSpeed[0] + 0x80;
		local_54 = local_44 >> 2;
		if (local_54 < local_50)
		{
			local_44 = local_54;
		}
		else
		{
			local_44 = local_50;
		}
		if (local_44 >= 0x200)
		{
			local_44 = 0x200;
		}
		pCameraAdjustWork->angSpeed[0] = local_44;
		camcont_wp->angx = pOldTaskWork->ang.x + local_44;
	}
	camcont_wp->tgtxpos = playertwp[0]->pos.x;
	camcont_wp->tgtypos = playertwp[0]->pos.y + 15.0f;
	camcont_wp->tgtzpos = playertwp[0]->pos.z;
	camcont_wp->tgtdist = local_ci;
	camcont_wp->angz = 0;
	CamcontSetCameraTGTOFST(pTaskWork);
}

// FUNCTION: SADX 0x00568e40
void AdjustSlow(struct taskwk *pTaskWork, struct taskwk *pOldTaskWork, struct _OBJ_ADJUSTPARAM *pCameraAdjustWork)
{
	float local_48;
	float local_44;
	float local_40;
	float local_3cl;
	float local_38i;
	int local_34m;
	int local_30g;
	int local_2c;
	int local_28g;
	long local_24g;
	int local_20r;
	int local_1cm;
	int local_18;
	int local_14;
	long local_10;
	float local_ci;
	float local_8g;

	if ((camcont_wp->ssFlag & 1) != 0)
	{
		camcont_wp->ssFlag &= ~1;
	}
	else
	{
		local_10 = pTaskWork->ang.y - pOldTaskWork->ang.y;
		local_10 = (local_10 & 0x8000) != 0 ? local_10 | 0xffff0000 : local_10 & 0xffff;
		if (local_10 > -0x180 && local_10 < 0x180)
		{
			camcont_wp->angy = pTaskWork->ang.y;
			pCameraAdjustWork->angSpeed[1] = 0;
			pCameraAdjustWork->ssAdjustFlag &= ~0x40;
		}
		else if (local_10 < 0)
		{
			local_14 = pCameraAdjustWork->angSpeed[1] - 0x180;
			local_18 = local_10 >> 2;
			if (local_18 > local_14)
			{
				local_10 = local_18;
			}
			else
			{
				local_10 = local_14;
			}
			pCameraAdjustWork->angSpeed[1] = local_10;
			camcont_wp->angy = pOldTaskWork->ang.y + local_10;
		}
		else
		{
			local_1cm = pCameraAdjustWork->angSpeed[1] + 0x180;
			local_20r = local_10 >> 2;
			if (local_20r < local_1cm)
			{
				local_10 = local_20r;
			}
			else
			{
				local_10 = local_1cm;
			}
			pCameraAdjustWork->angSpeed[1] = local_10;
			camcont_wp->angy = pOldTaskWork->ang.y + local_10;
		}
	}
	local_24g = pTaskWork->ang.x - pOldTaskWork->ang.x;
	local_24g = (local_24g & 0x8000) != 0 ? local_24g | 0xffff0000 : local_24g & 0xffff;
	if (local_24g > -0x20 && local_24g < 0x20)
	{
		camcont_wp->angx = pTaskWork->ang.x;
		pCameraAdjustWork->angSpeed[0] = 0;
		pCameraAdjustWork->ssAdjustFlag &= ~0x20;
	}
	else if (local_24g < 0)
	{
		local_28g = pCameraAdjustWork->angSpeed[0] - 0x20;
		local_2c = local_24g >> 2;
		if (local_2c > local_28g)
		{
			local_24g = local_2c;
		}
		else
		{
			local_24g = local_28g;
		}
		if ((unsigned int)local_24g <= -0x200)
		{
			local_24g = -0x200;
		}
		pCameraAdjustWork->angSpeed[0] = local_24g;
		camcont_wp->angx = pOldTaskWork->ang.x + local_24g;
	}
	else
	{
		local_30g = pCameraAdjustWork->angSpeed[0] + 0x20;
		local_34m = local_24g >> 2;
		if (local_34m < local_30g)
		{
			local_24g = local_34m;
		}
		else
		{
			local_24g = local_30g;
		}
		if (local_24g >= 0x200)
		{
			local_24g = 0x200;
		}
		pCameraAdjustWork->angSpeed[0] = local_24g;
		camcont_wp->angx = pOldTaskWork->ang.x + local_24g;
	}
	local_40 = pTaskWork->pos.x - pOldTaskWork->pos.x;
	local_44 = pTaskWork->pos.y - pOldTaskWork->pos.y;
	local_38i = pTaskWork->pos.z - pOldTaskWork->pos.z;
	local_8g = njSqrt(local_40 * local_40 + local_44 * local_44 + local_38i * local_38i);
	local_3cl = pCameraAdjustWork->fSpeed;
	local_ci = local_8g - local_3cl;
	if (local_ci < 0.7f && local_ci > -0.7f)
	{
		camcont_wp->camxpos = pTaskWork->pos.x;
		camcont_wp->camypos = pTaskWork->pos.y;
		camcont_wp->camzpos = pTaskWork->pos.z;
		pCameraAdjustWork->fSpeed = 0.0f;
	}
	else
	{
		local_48 = local_ci * 0.25f;
		if (local_ci < 0.0f)
		{
			local_3cl -= 0.7f;
			if (local_48 > local_3cl)
			{
				local_3cl = local_48;
			}
			if (local_3cl < -80.0f)
			{
				local_3cl = -80.0f;
			}
		}
		else
		{
			local_3cl += 0.7f;
			if (local_48 < local_3cl)
			{
				local_3cl = local_48;
			}
			if (local_3cl > 80.0f)
			{
				local_3cl = 80.0f;
			}
		}
		pCameraAdjustWork->fSpeed = local_3cl;
		if (local_8g == 0.0f)
		{
			camcont_wp->camxpos = pOldTaskWork->pos.x;
			camcont_wp->camypos = pOldTaskWork->pos.y;
			camcont_wp->camzpos = pOldTaskWork->pos.z;
		}
		else
		{
			local_3cl /= local_8g;
			camcont_wp->camxpos = local_40 * local_3cl + pOldTaskWork->pos.x;
			camcont_wp->camypos = local_44 * local_3cl + pOldTaskWork->pos.y;
			camcont_wp->camzpos = local_38i * local_3cl + pOldTaskWork->pos.z;
		}
	}
	camcont_wp->angz = 0;
	CamcontSetCameraCAMSTATUS(pTaskWork);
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

// FUNCTION: SADX 0x00569420
void CameraCollisitonCheckAdj(struct NJS_POINT3 *src, struct NJS_POINT3 *dst)
{
	struct NJS_POINT3 local_30i;
	struct NJS_POINT3 local_24;
	struct NJS_POINT3 local_18;
	int local_8g;

	local_8g = 0;
	local_18.x = dst->x - src->x;
	local_18.y = dst->y - src->y;
	local_18.z = dst->z - src->z;
	local_30i.x = playertwp[0]->pos.x - src->x;
	local_30i.y = playertwp[0]->pos.y - src->y;
	local_30i.z = playertwp[0]->pos.z - src->z;
	local_24.x = playertwp[0]->pos.x - dst->x;
	local_24.y = playertwp[0]->pos.y - dst->y;
	local_24.z = playertwp[0]->pos.z - dst->z;
	if (njScalor(&local_30i) < njScalor(&local_24))
	{
		if (MSetPositionNW(src, &local_18, 0, 8.0f) != 0)
		{
			if ((perG[0].l << 8) - 0x8000 > 0x80 || (perG[0].r << 8) - 0x8000 > 0x80)
			{
				local_8g = 1;
			}
			else
			{
				dst->x = src->x + local_18.x;
				dst->y = src->y + local_18.y;
				dst->z = src->z + local_18.z;
			}
		}
	}
	else if (MSetPositionNW(src, &local_18, 0, 4.0f) != 0)
	{
		if ((perG[0].l << 8) - 0x8000 > 0x80 || (perG[0].r << 8) - 0x8000 > 0x80)
		{
			local_8g = 1;
		}
		else
		{
			dst->x = src->x + local_18.x;
			dst->y = src->y + local_18.y;
			dst->z = src->z + local_18.z;
		}
	}
	if (local_8g != 0)
	{
		dst->x = (dst->x - src->x) * 0.1f + src->x;
		dst->y = (dst->y - src->y) * 0.1f + src->y;
		dst->z = (dst->z - src->z) * 0.1f + src->z;
	}
}

// FUNCTION: SADX 0x00569670
void AdjustThreePoint(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
	atpCalcCamera2PlayerAngle(twp, ptwp, adjwp);
	if (adjwp->counter == 0)
	{
		atpInitParam(twp, ptwp, adjwp);
	}
	adjust_point = adjwp->counter / DAT_05ccdb98;
	if (adjust_point >= 1.0f)
	{
		adjust_point = 1.0f;
		if (GetCameraMode() != 0x4c)
		{
			SetAdjustMode(0);
		}
		else
		{
			SetAdjustMode(0xb);
		}
		if (DAT_05ccdad2 != 0)
		{
			inertia = CameraInertia;
			DAT_05ccdad2 = 0;
		}
		else
		{
			inertia.z = 0.0f;
			inertia.y = inertia.z;
			inertia.x = inertia.y;
			adjwp->counter = (long)DAT_05ccdb98;
		}
	}
	screen_in_ang.x = (long)((0x1c71 - DAT_05ccdb70) * adjust_point + (float)DAT_05ccdb70);
	screen_in_ang.y = (long)((0xe38 - DAT_05ccdb74) * adjust_point + (float)DAT_05ccdb74);
	if (GetAdjustMode() <= 0xf)
	{
		atpAdjustCameraPoint(twp, ptwp, adjwp);
	}
	else
	{
		atpAdjustCameraPointWithDistance(twp, ptwp, adjwp);
	}
	atpAdjustCameraTarget(twp, ptwp, adjwp);
	FUN_00569d70(twp, ptwp, adjwp);
	if (DAT_05ccdbd4 != 0)
	{
		CameraCollisitonCheckAdj(&ptwp->pos, &twp->pos);
	}
}

// FUNCTION: SADX 0x00569830
void atpInitParam(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
	struct FUN_00569830_0
	{
		long collision;
		float max_time;
		long inertia;
	};
	// GLOBAL: SADX 0x0098afb8
	static const struct FUN_00569830_0 _init_data[] = {
		{ 0, 60.0f, 0 },
		{ 1, 60.0f, 0 },
		{ 0, 180.0f, 3 },
		{ 1, 180.0f, 3 },
		{ 0, 600.0f, 10 },
		{ 1, 600.0f, 10 },
		{ 0, 1800.0f, 30 },
		{ 1, 1800.0f, 30 },
		{ 0, 3600.0f, 60 },
		{ 1, 3600.0f, 60 },
	};

	DAT_05ccdb70 = DiffAngle(ptwp->ang.x, angle_c2p.x);
	DAT_05ccdb74 = DiffAngle(ptwp->ang.y, angle_c2p.y);
	inertia.z = 0.0f;
	inertia.y = inertia.z;
	inertia.x = inertia.y;
	DAT_05ccdad2 = 1;
	DAT_05ccdbd4 = _init_data[GetAdjustMode() - 6].collision;
	DAT_05ccdb98 = _init_data[GetAdjustMode() - 6].max_time;
	DAT_05ccdb10 = _init_data[GetAdjustMode() - 6].inertia;
	quadratic_timer = 0;
}

// FUNCTION: SADX 0x005698e0
void atpCalcCamera2PlayerAngle(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
	float local_18;
	struct NJS_POINT3 local_14;

	local_14.x = ptwp->pos.x - playertwp[0]->pos.x;
	local_14.z = ptwp->pos.z - playertwp[0]->pos.z;
	angle_c2p.y = (long)(atan2((double)local_14.x, (double)local_14.z) * 65536.0 / 6.283184);
	local_18 = njSqrt(local_14.x * local_14.x + local_14.z * local_14.z);
	angle_c2p.x = (long)(atan2((double)(playertwp[0]->pos.y - ptwp->pos.y), (double)local_18) * 65536.0 / 6.283184);
}

// FUNCTION: SADX 0x005699b0
void atpAdjustCameraPoint(struct taskwk *twp, struct taskwk *ptwp, struct _OBJ_ADJUSTPARAM *adjwp)
{
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;

	local_14.x = (ptwp->pos.x - playertwp[0]->pos.x) * 0.2f * (1.0f - adjust_point);
	local_14.y = (ptwp->pos.y - playertwp[0]->pos.y) * 0.2f * (1.0f - adjust_point);
	local_14.z = (ptwp->pos.z - playertwp[0]->pos.z) * 0.2f * (1.0f - adjust_point);
	if (adjwp->counter < DAT_05ccdb10)
	{
		local_20.x = (twp->pos.x - ptwp->pos.x + local_14.x) * adjust_point;
		local_20.y = (twp->pos.y - ptwp->pos.y + local_14.y) * adjust_point;
		local_20.z = (twp->pos.z - ptwp->pos.z + local_14.z) * adjust_point;
		twp->pos.x = (adjwp->counter * local_20.x + (DAT_05ccdb10 - adjwp->counter) * inertia.x) / (float)DAT_05ccdb10 + ptwp->pos.x;
		twp->pos.y = (adjwp->counter * local_20.y + (DAT_05ccdb10 - adjwp->counter) * inertia.y) / (float)DAT_05ccdb10 + ptwp->pos.y;
		twp->pos.z = (adjwp->counter * local_20.z + (DAT_05ccdb10 - adjwp->counter) * inertia.z) / (float)DAT_05ccdb10 + ptwp->pos.z;
		return;
	}
	twp->pos.x = (twp->pos.x - ptwp->pos.x + local_14.x) * adjust_point + ptwp->pos.x;
	twp->pos.y = (twp->pos.y - ptwp->pos.y + local_14.y) * adjust_point + ptwp->pos.y;
	twp->pos.z = (twp->pos.z - ptwp->pos.z + local_14.z) * adjust_point + ptwp->pos.z;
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
