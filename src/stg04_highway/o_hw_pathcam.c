#include "decls.h"

struct FUN_00826b20_1 {
	int field_0x0;
	int field_0x4;
	int field_0x8;
	struct NJS_POINT3 field_0xc;
	struct NJS_POINT3 *field_0x18;
	int field_0x1c;
	int field_0x20;
};

// GLOBAL: SADX 0x060cf10c
static int Paths;

extern long CamPathCam2Core_AliveFlag;
extern "C" double atan2(double v, double u);
void PathCamera2Core(struct _OBJ_CAMERAPARAM *pParam);
long CalcSpline(struct SPLINE_DATA *spline_data);
static void ObjectCamPathCam_End(struct task *tp);
extern struct PATHCAMERAWORK pathparam_curve1;
extern struct PATHCAMERAWORK pathparam_tube1;
extern struct PATHCAMERAWORK pathparam_spiral1;
extern struct PATHCAMERAWORK pathparam_hw14;
extern struct PATHCAMERAWORK pathparam_hw15;

static int FUN_008883c0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3, struct NJS_POINT3 *param_4);

// PLACEHOLDER: UNKNOWN_PATH_WORK_MACRO: the original reads its work pointer from the scale of the task work here.
#define UNKNOWN_PATH_WORK_MACRO(twp) (*(struct FUN_00826b20_1 **)&(twp)->scl)

// PLACEHOLDER: UNKNOWN_PATH_STEP_MACRO: the original builds five numbers of this file from one; two other stages have 14 and 15.
#define UNKNOWN_PATH_STEP_MACRO 5

// FOLD: the game's link folded this copy into the one of o_ruin_pathcam.c (0x00859780).
static void CalcPathPosRange(struct pathtag *pttp, int gaptop, int gapbottom, struct NJS_POINT3 *vecrange, struct NJS_POINT3 *posmin, struct NJS_POINT3 *posmax)
{
	struct pathtbl *var1 = &pttp->tblhead[gaptop];
	float var2 = var1->xpos;
	float var3 = var2;
	float var4 = var1->ypos;
	float var5 = var4;
	float var6 = var1->zpos;
	float var7 = var6;
	int i;

	for (i = gaptop; i < pttp->points - gapbottom; i++, var1++)
	{
		if (var1->xpos > var3)
		{
			var3 = var1->xpos;
		}
		if (var1->ypos > var5)
		{
			var5 = var1->ypos;
		}
		if (var1->zpos > var7)
		{
			var7 = var1->zpos;
		}
		if (var1->xpos < var2)
		{
			var2 = var1->xpos;
		}
		if (var1->ypos < var4)
		{
			var4 = var1->ypos;
		}
		if (var1->zpos < var6)
		{
			var6 = var1->zpos;
		}
	}
	var3 += vecrange->x;
	var5 += vecrange->y;
	var7 += vecrange->z;
	var2 -= vecrange->x;
	var4 -= vecrange->y;
	var6 -= vecrange->z;
	posmin->x = var2;
	posmin->y = var4;
	posmin->z = var6;
	posmax->x = var3;
	posmax->y = var5;
	posmax->z = var7;
}

// FOLD: the game's link folded this copy into the one of o_beach_pathcam.c (0x008003a0).
static int ScanNearPathLXZ(struct NJS_POINT3 *postgt, struct NJS_POINT3 *pospath, int pathnum, float *pdismin, struct NJS_POINT3 *posnearpath, struct NJS_POINT3 *vecnearpath)
{
	float var1 = postgt->x;
	float var2 = postgt->z;
	float var4;
	float var5;
	float var7;
	float var8;
	float var9;
	float var11;
	float var15;
	float *var17;
	int var18;
	int var19;
	int i;

	var4 = var1 - pospath[0].x;
	var5 = var2 - pospath[0].z;
	var7 = var4 * var4 + var5 * var5;
	var8 = var1 - pospath[1].x;
	var9 = var2 - pospath[1].z;
	var11 = var8 * var8 + var9 * var9;
	if (var7 < var11)
	{
		var18 = 0;
		var15 = var7;
		var19 = 1;
	}
	else
	{
		var18 = 1;
		var15 = var11;
		var19 = 0;
	}
	var17 = &pospath[2].x;
	for (i = 2; i < pathnum; i++)
	{
		float var12 = var1 - *var17;
		float var13;
		float var16;

		var17 += 2;
		var13 = var2 - *var17;
		var17++;
		var16 = var12 * var12 + var13 * var13;
		if (var16 <= var15)
		{
			var19 = var18;
			var15 = var16;
			var18 = i;
		}
	}
	if (pdismin != NULL)
	{
		*pdismin = njSqrt(var15);
	}
	if (posnearpath != NULL)
	{
		struct NJS_LINE line;
		{
			float *var23 = &pospath[var18].x;

			line.px = *var23++;
			line.py = *var23++;
			line.pz = *var23;
		}
		{
			float *var23 = &pospath[var19].x;
			float *var24 = &pospath[var18].x;

			line.vx = *var23++ - *var24++;
			line.vy = *var23++ - *var24++;
			line.vz = *var23 - *var24;
		}
		njDistanceP2L(postgt, &line, posnearpath);
		if (vecnearpath != NULL)
		{
			*vecnearpath = *(struct NJS_POINT3 *)&line.vx;
		}
	}
	return var18;
}

// FOLD: the game's link folded this copy into the one of o_beach_pathcam.c (0x00800690).
static int ScanNearPath2LXZ(int frame, int pathpitch, struct NJS_POINT3 *postgt, struct NJS_POINT3 *pospath, int pathnum, float *pdismin, struct NJS_POINT3 *posnearpath, struct NJS_POINT3 *vecnearpath)
{
	float var1 = postgt->x;
	float var2 = postgt->z;
	float var4;
	float var5;
	float var7;
	float var8;
	float var9;
	float var11;
	float var15;
	float *var17;
	int var18;
	int var19;
	int var20 = frame - pathpitch;
	int var21 = frame + pathpitch;
	int i;

	if (var20 < 0)
	{
		var20 = 0;
	}
	if (var21 >= pathnum)
	{
		var21 = pathnum - 1;
	}
	pathnum = var21 - var20 + 1;
	var4 = var1 - pospath[var20].x;
	var5 = var2 - pospath[var20].z;
	var7 = var4 * var4 + var5 * var5;
	var8 = var1 - pospath[var20 + 1].x;
	var9 = var2 - pospath[var20 + 1].z;
	var11 = var8 * var8 + var9 * var9;
	if (var7 < var11)
	{
		var18 = var20;
		var15 = var7;
		var19 = var20 + 1;
	}
	else
	{
		var18 = var20 + 1;
		var15 = var11;
		var19 = var20;
	}
	var17 = &pospath[var20 + 2].x;
	for (i = 2; i < pathnum; i++)
	{
		float var12 = var1 - *var17;
		float var13;
		float var16;

		var17 += 2;
		var13 = var2 - *var17;
		var17++;
		var16 = var12 * var12 + var13 * var13;
		if (var16 <= var15)
		{
			var19 = var18;
			var15 = var16;
			var18 = i + var20;
		}
	}
	if (pdismin != NULL)
	{
		*pdismin = njSqrt(var15);
	}
	if (posnearpath != NULL)
	{
		struct NJS_LINE line;
		{
			float *var23 = &pospath[var18].x;

			line.px = *var23++;
			line.py = *var23++;
			line.pz = *var23;
		}
		{
			float *var23 = &pospath[var19].x;
			float *var24 = &pospath[var18].x;

			line.vx = *var23++ - *var24++;
			line.vy = *var23++ - *var24++;
			line.vz = *var23 - *var24;
		}
		njDistanceP2L(postgt, &line, posnearpath);
		if (vecnearpath != NULL)
		{
			*vecnearpath = *(struct NJS_POINT3 *)&line.vx;
		}
	}
	return var18;
}

// FUNCTION: SADX 0x00826790
static int ScanNearPathL(struct NJS_POINT3 *postgt, struct NJS_POINT3 *pospath, int pathnum, float *pdismin, struct NJS_POINT3 *posnearpath, struct NJS_POINT3 *vecnearpath)
{
	float var1 = postgt->x;
	float var2 = postgt->y;
	float var3 = postgt->z;
	float var4;
	float var5;
	float var6;
	float var7;
	float var8;
	float var9;
	float var10;
	float var11;
	float var15;
	float *var17;
	int var18;
	int var19;
	int var25;

	var4 = var1 - pospath[0].x;
	var5 = var2 - pospath[0].y;
	var6 = var3 - pospath[0].z;
	var7 = var4 * var4 + var5 * var5 + var6 * var6;
	var8 = var1 - pospath[1].x;
	var9 = var2 - pospath[1].y;
	var10 = var3 - pospath[1].z;
	var11 = var8 * var8 + var9 * var9 + var10 * var10;
	if (var7 < var11)
	{
		var18 = 0;
		var15 = var7;
		var19 = 1;
	}
	else
	{
		var18 = 1;
		var15 = var11;
		var19 = 0;
	}
	var17 = &pospath[2].x;
	for (var25 = 2; var25 < pathnum; var25++)
	{
		float var12 = var1 - *var17++;
		float var13 = var2 - *var17++;
		float var14 = var3 - *var17++;
		float var16 = var12 * var12 + var13 * var13 + var14 * var14;

		if (var16 <= var15)
		{
			var19 = var18;
			var15 = var16;
			var18 = var25;
		}
	}
	if (pdismin != NULL)
	{
		*pdismin = njSqrt(var15);
	}
	if (posnearpath != NULL)
	{
		struct NJS_LINE line;
		{
			float *var23 = &pospath[var18].x;

			line.px = *var23++;
			line.py = *var23++;
			line.pz = *var23;
		}
		{
			float *var23 = &pospath[var19].x;
			float *var24 = &pospath[var18].x;

			line.vx = *var23++ - *var24++;
			line.vy = *var23++ - *var24++;
			line.vz = *var23 - *var24;
		}
		njDistanceP2L(postgt, &line, posnearpath);
		if (vecnearpath != NULL)
		{
			*vecnearpath = *(struct NJS_POINT3 *)&line.vx;
		}
	}
	return var18;
}

// FUNCTION: SADX 0x00826b20
static void ObjectCamPathCam_End(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct NJS_POINT3 *var2 = UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18;

	if (var2 != NULL)
	{
		Paths--;
		Free(var2 - (UNKNOWN_PATH_STEP_MACRO + 1));
		UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18 = NULL;
		UNKNOWN_PATH_WORK_MACRO(var1)->field_0x1c = 0;
	}
	Free(UNKNOWN_PATH_WORK_MACRO(var1));
}

// FOLD: the game's link folded this copy into the one of o_casino_pathcam.c (0x00888490).
static int ScanNearPath2L(int frame, int pathpitch, struct NJS_POINT3 *postgt, struct NJS_POINT3 *pospath, int pathnum, float *pdismin, struct NJS_POINT3 *posnearpath, struct NJS_POINT3 *vecnearpath)
{
	float var1 = postgt->x;
	float var2 = postgt->y;
	float var3 = postgt->z;
	float var4;
	float var5;
	float var6;
	float var7;
	float var8;
	float var9;
	float var10;
	float var11;
	float var15;
	float *var17;
	int var18;
	int var19;
	int var20 = frame - pathpitch;
	int var21 = frame + pathpitch;
	int i;

	if (var20 < 0)
	{
		var20 = 0;
	}
	if (var21 >= pathnum)
	{
		var21 = pathnum - 1;
	}
	pathnum = var21 - var20 + 1;
	var17 = &pospath[var20].x;
	var4 = var1 - *var17++;
	var5 = var2 - *var17++;
	var6 = var3 - *var17;
	var7 = var4 * var4 + var5 * var5 + var6 * var6;
	var17 = &pospath[var20 + 1].x;
	var8 = var1 - *var17++;
	var9 = var2 - *var17++;
	var10 = var3 - *var17;
	var11 = var8 * var8 + var9 * var9 + var10 * var10;
	if (var7 < var11)
	{
		var18 = var20;
		var15 = var7;
		var19 = var20 + 1;
	}
	else
	{
		var18 = var20 + 1;
		var15 = var11;
		var19 = var20;
	}
	var17 = &pospath[var20 + 2].x;
	for (i = 2; i < pathnum; i++)
	{
		float var12 = var1 - *var17++;
		float var13 = var2 - *var17++;
		float var14 = var3 - *var17++;
		float var16 = var12 * var12 + var13 * var13 + var14 * var14;

		if (var16 <= var15)
		{
			var19 = var18;
			var15 = var16;
			var18 = i + var20;
		}
	}
	if (pdismin != NULL)
	{
		*pdismin = njSqrt(var15);
	}
	if (posnearpath != NULL)
	{
		struct NJS_LINE line;
		{
			float *var23 = &pospath[var18].x;

			line.px = *var23++;
			line.py = *var23++;
			line.pz = *var23;
		}
		{
			float *var23 = &pospath[var19].x;
			float *var24 = &pospath[var18].x;

			line.vx = *var23++ - *var24++;
			line.vy = *var23++ - *var24++;
			line.vz = *var23 - *var24;
		}
		njDistanceP2L(postgt, &line, posnearpath);
		if (vecnearpath != NULL)
		{
			*vecnearpath = *(struct NJS_POINT3 *)&line.vx;
		}
	}
	return var18;
}

// FUNCTION: SADX 0x00826b70
static int Camera_PathLinearScan(struct NJS_POINT3 *postgt, struct NJS_POINT3 *posr, struct NJS_POINT3 *vecr, float *pdist, struct taskwk *twp)
{
	float var2;
	int var1 = ScanNearPathL(postgt, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x18, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c, &var2, posr, vecr);

	if (pdist != NULL)
	{
		*pdist = njSqrt((posr->x - postgt->x) * (posr->x - postgt->x) + (posr->y - postgt->y) * (posr->y - postgt->y) + (posr->z - postgt->z) * (posr->z - postgt->z));
	}
	return var1;
}

// FOLD: the game's link folded this copy into the one of o_beach_pathcam.c (0x00800a20).
static int Camera_PathLinearScanXZ(struct NJS_POINT3 *postgt, struct NJS_POINT3 *posr, struct NJS_POINT3 *vecr, float *pdist, struct taskwk *twp)
{
	float dismin;
	int var1 = ScanNearPathLXZ(postgt, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x18, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c, &dismin, posr, vecr);

	if (pdist != NULL)
	{
		*pdist = njSqrt((posr->x - postgt->x) * (posr->x - postgt->x) + (posr->y - postgt->y) * (posr->y - postgt->y) + (posr->z - postgt->z) * (posr->z - postgt->z));
	}
	return var1;
}

// FOLD: the game's link folded this copy into the one of o_finalegg_pathcam.c (0x008a14c0).
static void FUN_008a14c0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3, float param_4)
{
	float *var7 = &param_2->x;
	float *var8 = &param_3->x;
	float *var9 = &param_1->x;
	float var1 = *var7++;
	float var2 = *var7++;
	float var3 = *var7;
	float var4 = *var8++;
	float var5 = *var8++;
	float var6 = *var8;

	var1 -= var4;
	*var9++ = var1 * param_4 + var4;
	var2 -= var5;
	*var9++ = var2 * param_4 + var5;
	var3 -= var6;
	*var9 = var3 * param_4 + var6;
}

// FUNCTION: SADX 0x00826be0
static long CameraInit(struct taskwk *twp, struct taskwk *ptwp, struct taskwk *ctwp)
{
	float dist;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_14;
	int var2;

	if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 0x10)
	{
		var2 = Camera_PathLinearScanXZ(&ptwp->pos, &local_14, &local_20, &dist, twp);
	}
	else
	{
		var2 = Camera_PathLinearScan(&ptwp->pos, &local_14, &local_20, &dist, twp);
	}
	UNKNOWN_PATH_WORK_MACRO(twp)->field_0x0 = UNKNOWN_PATH_WORK_MACRO(twp)->field_0x4 = UNKNOWN_PATH_WORK_MACRO(twp)->field_0x8 = var2;
	UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x = local_20.x;
	UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.y = local_20.y;
	UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z = local_20.z;
	if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 2)
	{
		int var4 = UNKNOWN_PATH_WORK_MACRO(twp)->field_0x0;

		if (var4 >= UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c - 2 || var4 <= 0)
		{
			return 0;
		}
	}
	if (dist < ((struct PATHCAMERAWORK *)twp->counter.ptr)->fPathCameraRangeIn)
	{
		CameraSetEventCameraFunc(PathCamera2Core, ((struct PATHCAMERAWORK *)twp->counter.ptr)->ucAdjustType, 0);
		CamPathCam2Core_AliveFlag = 0;
		CamPathCam2Core_Pos = camera_twp->pos;
		CamPathCam2Core_Angle = camera_twp->ang;
			if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 4)
		{
			short var3 = -camera_twp->ang.y - (int)(-(atan2(UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x, UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z) * 65536.0) / 6.283184);

			if (var3 > 0x4000 || var3 < -0x4000)
			{
				UNKNOWN_PATH_WORK_MACRO(twp)->field_0x20 |= 2;
			}
			else
			{
				UNKNOWN_PATH_WORK_MACRO(twp)->field_0x20 &= ~2;
			}
		}
		else if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 8)
		{
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0x20 |= 2;
		}
		if (UNKNOWN_PATH_WORK_MACRO(twp)->field_0x20 & 2)
		{
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x;
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.y = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.y;
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z;
		}
		return 1;
	}
	return 0;
}

// DIFF: code: the stack order of the local structs differs, and the first of the four scaled sums loads its two pointers the other way round.
// FUNCTION: SADX 0x00826d90
static long CameraExec(struct taskwk *twp, struct taskwk *ptwp, struct taskwk *ctwp)
{
	struct NJS_POINT3 local_50;
	struct NJS_POINT3 local_14;
	struct NJS_POINT3 local_74;
	float var25;
	float var26;
	struct NJS_POINT3 local_5c;
	struct NJS_POINT3 local_8c;
	struct NJS_POINT3 local_20;
	struct NJS_POINT3 local_44;
	struct NJS_POINT3 local_68;
	struct NJS_POINT3 local_38;
	struct NJS_POINT3 var21;
	int var2 = 0;

	{
		struct NJS_POINT3 local_98;
		struct NJS_POINT3 local_80;

		local_98.x = 0.0f;
		local_98.y = ((struct PATHCAMERAWORK *)twp->counter.ptr)->fSonicSize + 0.01f;
		local_98.z = 0.0f;
		local_80.x = 0.0f;
		local_80.z = 1.0f;
		local_80.y = 0.0f;
		njPushMatrix(&_nj_unit_matrix_);
		njTranslateV(NULL, &ptwp->pos);
		if (ptwp->ang.z != 0)
		{
			njRotateZ(NULL, (unsigned short)ptwp->ang.z);
		}
		if (ptwp->ang.x != 0)
		{
			njRotateX(NULL, (unsigned short)ptwp->ang.x);
		}
		UNKNOWN_ROTATE_Y_MACRO(NULL, 0x8000 - ptwp->ang.y);
		njCalcPoint(NULL, &local_98, &local_8c);
		njCalcVector(NULL, &local_98, &local_20);
		njCalcVector(NULL, &local_80, &local_14);
		njPopMatrix(1);
	}
	if (CamPathCam2Core_AliveFlag == 0)
	{
		float local_bc;
		struct NJS_POINT3 local_98;
		int var3;

		if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 0x10)
		{
			var3 = Camera_PathLinearScanXZ(&local_8c, &local_98, &UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc, &local_bc, twp);
		}
		else
		{
			var3 = Camera_PathLinearScan(&local_8c, &local_98, &UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc, &local_bc, twp);
		}
		UNKNOWN_PATH_WORK_MACRO(twp)->field_0x0 = UNKNOWN_PATH_WORK_MACRO(twp)->field_0x4 = UNKNOWN_PATH_WORK_MACRO(twp)->field_0x8 = var3;
		if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 4)
		{
			short var4 = -camera_twp->ang.y - (int)(-(atan2(UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x, UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z) * 65536.0) / 6.283184);

			if (var4 > 0x4000 || var4 < -0x4000)
			{
				UNKNOWN_PATH_WORK_MACRO(twp)->field_0x20 |= 2;
			}
			else
			{
				UNKNOWN_PATH_WORK_MACRO(twp)->field_0x20 &= ~2;
			}
		}
		else if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 8)
		{
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0x20 |= 2;
		}
		if (UNKNOWN_PATH_WORK_MACRO(twp)->field_0x20 & 2)
		{
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x;
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.y = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.y;
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z;
		}
	}
	{
		struct NJS_POINT3 local_98;

		if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 0x10)
		{
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0x0 = ScanNearPath2LXZ(UNKNOWN_PATH_WORK_MACRO(twp)->field_0x0, UNKNOWN_PATH_STEP_MACRO * 20, &local_8c, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x18, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c, NULL, &local_68, &local_98);
		}
		else
		{
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0x0 = ScanNearPath2L(UNKNOWN_PATH_WORK_MACRO(twp)->field_0x0, UNKNOWN_PATH_STEP_MACRO * 20, &local_8c, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x18, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c, NULL, &local_68, &local_98);
		}
		if (UNKNOWN_PATH_WORK_MACRO(twp)->field_0x20 & 2)
		{
			___njUnitVector(&local_98);
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x;
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.y = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.y;
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z;
			FUN_008a14c0(&UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc, &UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc, &local_98, 0.1f);
			___njUnitVector(&UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc);
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x;
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.y = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.y;
			UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z = -UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.z;
		}
		else
		{
			___njUnitVector(&local_98);
			FUN_008a14c0(&UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc, &UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc, &local_98, 0.1f);
			___njUnitVector(&UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc);
		}
	}
	if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 2)
	{
		int var22 = UNKNOWN_PATH_WORK_MACRO(twp)->field_0x0;

		if (var22 >= UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c - 2 || var22 <= 0)
		{
			var2 = 1;
		}
	}
	if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 0x10)
	{
		float var5 = local_8c.x - local_68.x;
		float var6 = local_8c.y - local_68.y;
		float var7 = local_8c.z - local_68.z;

		if (((struct PATHCAMERAWORK *)twp->counter.ptr)->fPathCameraRangeOut < njSqrt(var5 * var5 + var6 * var6 + var7 * var7))
		{
			var2 = 1;
		}
	}
	else
	{
		if (((struct PATHCAMERAWORK *)twp->counter.ptr)->fPathCameraRangeOut < njSqrt((local_8c.x - local_68.x) * (local_8c.x - local_68.x) + (local_8c.y - local_68.y) * (local_8c.y - local_68.y) + (local_8c.z - local_68.z) * (local_8c.z - local_68.z)))
		{
			var2 = 1;
		}
	}
	{
		float *var27 = &UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x;
		float var28 = ((struct PATHCAMERAWORK *)twp->counter.ptr)->fBackPathDist;
		float var29;
		float var30;
		float var31;

		var29 = *var27++;
		var30 = *var27++ * var28 + local_8c.y;
		var31 = *var27 * var28 + local_8c.z;
		local_44.x = var29 * var28 + local_8c.x;
		local_44.y = var30;
		local_44.z = var31;
	}
	if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 0x10)
	{
		UNKNOWN_PATH_WORK_MACRO(twp)->field_0x4 = ScanNearPath2LXZ(UNKNOWN_PATH_WORK_MACRO(twp)->field_0x4, UNKNOWN_PATH_STEP_MACRO * 20, &local_44, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x18, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c, NULL, &local_5c, NULL);
	}
	else
	{
		UNKNOWN_PATH_WORK_MACRO(twp)->field_0x4 = ScanNearPath2L(UNKNOWN_PATH_WORK_MACRO(twp)->field_0x4, UNKNOWN_PATH_STEP_MACRO * 20, &local_44, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x18, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c, NULL, &local_5c, NULL);
	}
	{
		float *var27 = &UNKNOWN_PATH_WORK_MACRO(twp)->field_0xc.x;
		float var28 = -((struct PATHCAMERAWORK *)twp->counter.ptr)->fForwardPathDist;
		float var29;
		float var30;
		float var31;

		var29 = *var27++;
		var30 = *var27++ * var28 + local_8c.y;
		var31 = *var27 * var28 + local_8c.z;
		local_50.x = var29 * var28 + local_8c.x;
		local_50.y = var30;
		local_50.z = var31;
	}
	if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 0x10)
	{
		UNKNOWN_PATH_WORK_MACRO(twp)->field_0x8 = ScanNearPath2LXZ(UNKNOWN_PATH_WORK_MACRO(twp)->field_0x8, UNKNOWN_PATH_STEP_MACRO * 20, &local_50, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x18, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c, NULL, &local_38, NULL);
	}
	else
	{
		UNKNOWN_PATH_WORK_MACRO(twp)->field_0x8 = ScanNearPath2L(UNKNOWN_PATH_WORK_MACRO(twp)->field_0x8, UNKNOWN_PATH_STEP_MACRO * 20, &local_50, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x18, UNKNOWN_PATH_WORK_MACRO(twp)->field_0x1c, NULL, &local_38, NULL);
	}
	{
		struct NJS_POINT3 local_98;
		float var32;
		float var33;
		struct NJS_POINT3 local_80;

		local_80.x = local_8c.x - local_68.x;
		local_80.y = local_8c.y - local_68.y;
		local_80.z = local_8c.z - local_68.z;
		{
			float *var27 = &local_80.x;
			float *var34 = &local_5c.x;
			float var28 = ((struct PATHCAMERAWORK *)twp->counter.ptr)->fBackPathMul;
			float var8;
			float var35;

			var8 = *var27++;
			var35 = *var34++;
			var32 = *var27++ * var28 + *var34++;
			var33 = *var27 * var28 + *var34;
			local_74.x = var8 * var28 + var35;
			local_74.y = var32;
			local_74.z = var33;
		}
		{
			float *var27 = &local_80.x;
			float *var34 = &local_38.x;
			float *var36 = &var21.x;
			float var28 = ((struct PATHCAMERAWORK *)twp->counter.ptr)->fForwardPathMul;
			float var15;
			float var35;

			var15 = *var27++;
			var35 = *var34++;
			var25 = *var27++ * var28 + *var34++;
			var26 = *var27 * var28 + *var34;
			*var36++ = var15 * var28 + var35;
			*var36++ = var25;
			*var36 = var26;
		}
		if (((struct PATHCAMERAWORK *)twp->counter.ptr)->modeflag & 1)
		{
			float var16;

			local_98 = ctwp->pos;
			var16 = njSqrt((local_5c.x - local_98.x) * (local_5c.x - local_98.x) + (local_5c.y - local_98.y) * (local_5c.y - local_98.y) + (local_5c.z - local_98.z) * (local_5c.z - local_98.z));
			if (var16 <= njSqrt((local_5c.x - local_74.x) * (local_5c.x - local_74.x) + (local_5c.y - var32) * (local_5c.y - var32) + (local_5c.z - var33) * (local_5c.z - var33)))
			{
				local_80.x = local_74.x - local_98.x;
				local_80.y = local_74.y - local_98.y;
				local_80.z = local_74.z - local_98.z;
				if (MSetPosition(&local_98, &local_80, NULL, ((struct PATHCAMERAWORK *)twp->counter.ptr)->fSonicSize))
				{
					{
						float *var9 = &ctwp->pos.x;
						float *var13 = &local_80.x;
						float *var14 = &local_74.x;

						*var14++ = *var13++ + *var9++;
						*var14++ = *var13++ + *var9++;
						*var14 = *var13 + *var9;
					}
				}
			}
		}
	}
	FUN_008a14c0(&local_74, &local_74, &ctwp->pos, ((struct PATHCAMERAWORK *)twp->counter.ptr)->fCamMovMul);
	{
		float var17 = ((struct PATHCAMERAWORK *)twp->counter.ptr)->fCamRotMul;
		struct Angle3 var18;
		long local_b4;
		float var19 = local_74.x - var21.x;
		float var20 = local_74.z - var26;
		short *var24;

		local_b4 = -ctwp->ang.y - (int)(-(atan2(var19, var20) * 65536.0) / 6.283184);
		var24 = (short *)&local_b4 + 1;
		*var24 = (int)(*var24 * var17);
		var18.y = ctwp->ang.y + local_b4;
		var19 = njSqrt(var19 * var19 + var20 * var20);
		local_b4 = -ctwp->ang.x - (int)(-(atan2(var25 - local_74.y, var19) * 65536.0) / 6.283184);
		var24 = (short *)&local_b4 + 1;
		*var24 = (int)(*var24 * var17);
		var18.x = ctwp->ang.x + local_b4;
		var18.z = 0;
		CamPathCam2Core_Pos = local_74;
		CamPathCam2Core_Angle = var18;
	}
	if (twp->wtimer >= ((struct PATHCAMERAWORK *)twp->counter.ptr)->nChangeFrame)
	{
		SetAdjustMode(((struct PATHCAMERAWORK *)twp->counter.ptr)->ucAdjustTypeAfter);
	}
	CamPathCam2Core_AliveFlag = 0;
	return var2 == 0;
}

// FOLD: the game's link folded this copy into the one of o_beach_pathcam.c (0x008014a0).
static int FUN_008014a0()
{
	if (IsCompulsionCamera() == 0)
	{
		if (IsEventCamera() != 0)
		{
			CameraReleaseEventCamera();
		}
	}
	CamPathCam2Core_AliveFlag = 0;
	return 1;
}

// FUNCTION: SADX 0x008275e0
static void ObjectCamPathCam_Exec(struct task *tp)
{
	struct taskwk *var1 = tp->twp;
	struct taskwk *var2 = playertwp[0];
	struct taskwk *var3 = camera_twp;

	if ((ssStageNumber << 8 | ssActNumber) != var1->timer.w[0])
	{
		FreeTask(tp);
		return;
	}
	if (loop_count > 0)
	{
		return;
	}
	if ((var1->btimer & 1) == 0)
	{
		if (IsCompulsionCamera() == 0 && IsEventCamera() == 0 && var1->wtimer > 20)
		{
			struct PATHCAMERAWORK *var4 = (struct PATHCAMERAWORK *)var1->counter.ptr;
			struct NJS_POINT3 var6;

			var6.x = var4->fPathCameraRangeIn;
			var6.y = var4->fPathCameraRangeIn;
			var6.z = var4->fPathCameraRangeIn;
			if ((UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18 != NULL || Paths <= 2) && FUN_008883c0(&var2->pos, (struct NJS_POINT3 *)&var1->ang, &var1->pos, &var6))
			{
				if (UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18 == NULL)
				{
					struct SPLINE_DATA spldata;
					int var7 = ((struct pathtag *)var1->value.ptr)->points - var4->nBottomPathGap - var4->nTopPathGap;
					struct NJS_POINT3 *var8;
					struct pathtbl *var9;
					float *var10;
					int var11;

					UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18 = (struct NJS_POINT3 *)MAlloc((var7 + 3) * UNKNOWN_PATH_STEP_MACRO * sizeof(struct NJS_POINT3));
					var8 = (struct NJS_POINT3 *)MAlloc(var7 * sizeof(struct NJS_POINT3));
					var9 = &((struct pathtag *)var1->value.ptr)->tblhead[((struct PATHCAMERAWORK *)var1->counter.ptr)->nBottomPathGap];
					var10 = &var8->x;
					for (var11 = 0; var11 < var7; var11++, var9++)
					{
						*var10++ = var9->xpos;
						*var10++ = var9->ypos;
						*var10++ = var9->zpos;
					}
					spldata.src = var8;
					spldata.data_size = var7;
					spldata.fmt = "FFF";
					spldata.rate = 1.0f / UNKNOWN_PATH_STEP_MACRO;
					spldata.dst = UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18;
					spldata.spline_type = 1;
					spldata.variety = 0;
					UNKNOWN_PATH_WORK_MACRO(var1)->field_0x1c = CalcSpline(&spldata) - (UNKNOWN_PATH_STEP_MACRO + 1) * 3.0;
					UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18 += UNKNOWN_PATH_STEP_MACRO + 1;
					Free(var8);
					Paths++;
				}
				else if (CameraInit(var1, var2, var3))
				{
					var1->wtimer = 0;
					var1->btimer |= 1;
				}
			}
			else if (UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18 != NULL)
			{
				Paths--;
				Free(UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18 - (UNKNOWN_PATH_STEP_MACRO + 1));
				UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18 = NULL;
				UNKNOWN_PATH_WORK_MACRO(var1)->field_0x1c = 0;
			}
		}
	}
	else
	{
		if (IsCompulsionCamera() == 0 && IsEventCamera() != 0)
		{
			if (CameraExec(var1, var2, var3) == 0)
			{
				FUN_008014a0();
				var1->wtimer = 0;
				var1->btimer &= ~1;
			}
		}
		else
		{
			FUN_008014a0();
			var1->wtimer = 0;
			var1->btimer &= ~1;
		}
	}
	if (++var1->wtimer == 0)
	{
		var1->wtimer--;
	}
}

// FOLD: the game's link folded this copy into the one of o_casino_pathcam.c (0x008883c0).
static int FUN_008883c0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3, struct NJS_POINT3 *param_4)
{
	float *var7 = &param_1->x;
	float *var8 = &param_4->x;
	float var1 = *var7++;
	float var2 = *var7++;
	float var3 = *var7;
	float var4 = *var8++;
	float var5 = *var8++;
	float var6 = *var8;

	if (var1 > param_3->x + var4)
	{
		return 0;
	}
	if (var2 > param_3->y + var5)
	{
		return 0;
	}
	if (var3 > param_3->z + var6)
	{
		return 0;
	}
	if (var1 < param_2->x - var4)
	{
		return 0;
	}
	if (var2 < param_2->y - var5)
	{
		return 0;
	}
	if (var3 < param_2->z - var6)
	{
		return 0;
	}
	return 1;
}

// FUNCTION: SADX 0x008278d0
static void SetupCamPathCam(struct task *param_1)
{
	struct taskwk *var1 = param_1->twp;
	struct NJS_POINT3 var2;

	var2.x = 0.0f;
	var2.y = 0.0f;
	var2.z = 0.0f;
	var1->wtimer = 0;
	var1->btimer = 0;
	UNKNOWN_PATH_WORK_MACRO(var1) = (struct FUN_00826b20_1 *)MAlloc(sizeof(struct FUN_00826b20_1));
	UNKNOWN_PATH_WORK_MACRO(var1)->field_0x18 = NULL;
	UNKNOWN_PATH_WORK_MACRO(var1)->field_0x1c = 0;
	UNKNOWN_PATH_WORK_MACRO(var1)->field_0x20 = 0;
	CalcPathPosRange((struct pathtag *)var1->value.ptr, ((struct PATHCAMERAWORK *)var1->counter.ptr)->nTopPathGap, ((struct PATHCAMERAWORK *)var1->counter.ptr)->nBottomPathGap, &var2, (struct NJS_POINT3 *)&var1->ang, &var1->pos);
	param_1->exec = ObjectCamPathCam_Exec;
	param_1->dest = ObjectCamPathCam_End;
}

// FUNCTION: SADX 0x00827940
void CamHw1Curve1(struct task *tp)
{
	tp->twp->counter.ptr = &pathparam_curve1;
	SetupCamPathCam(tp);
}

// FUNCTION: SADX 0x00827960
void CamHw1Tube1(struct task *tp)
{
	tp->twp->counter.ptr = &pathparam_tube1;
	SetupCamPathCam(tp);
}

// FUNCTION: SADX 0x00827980
void CamHw1Spiral1(struct task *tp)
{
	tp->twp->counter.ptr = &pathparam_spiral1;
	SetupCamPathCam(tp);
}

// FUNCTION: SADX 0x008279a0
void CamHw1Hw14(struct task *tp)
{
	tp->twp->counter.ptr = &pathparam_hw14;
	SetupCamPathCam(tp);
}

// FUNCTION: SADX 0x008279c0
void CamHw1Hw15(struct task *tp)
{
	tp->twp->counter.ptr = &pathparam_hw15;
	SetupCamPathCam(tp);
}
