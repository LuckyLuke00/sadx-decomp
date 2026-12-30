#include "decls.h"
extern "C" double atan2(double v, double u);
char *FUN_004cdab0(char *param_1, unsigned int param_2);
char *FUN_004cdaf0(char *param_1, unsigned int param_2);
char *FUN_004cdb40(char *param_1, unsigned int param_2);
static struct obj *SearchTheObjectForTheObject(struct obj *pobj, struct obj *obj, long *pnum);
extern float matrix_buf[32][16];
struct obj *scanObjectSub(float (**mbp)[16], struct obj *obj, float (*m)[16]);
extern unsigned long _nj_control_3d_flag_;
extern unsigned long _control_3d_flag_;
extern unsigned long _nj_constant_attr_and_;
extern unsigned long _nj_constant_attr_or_;
extern unsigned long _constant_attr_or_;
extern unsigned long _constant_attr_and_;
extern "C" double floor(double param_1);

// FUNCTION: SADX 0x004cb9c0
long AdjustAngle(long ang0, long ang1, long dang)
{
	short local_8;
	ang0 &= 0xffff;
	ang1 &= 0xffff;
	local_8 = (short)(ang1 - ang0);
	if (local_8 <= dang && local_8 >= -dang)
	{
		return ang1;
	}
	if (local_8 & 0x8000)
	{
		local_8 = (short)(ang0 - dang);
	}
	else
	{
		local_8 = (short)(ang0 + dang);
	}
	return local_8 & 0xffff;
}

// FUNCTION: SADX 0x004cba30
long SubAngle(long ang0, long ang1)
{
	ang0 &= 0xffff;
	ang1 &= 0xffff;
	short local_8 = (short)(ang1 - ang0);
	return (long)local_8;
}

// FUNCTION: SADX 0x004cba60
long DiffAngle(long ang0, long ang1)
{
	ang0 &= 0xffff;
	ang1 &= 0xffff;
	short local_8 = (short)(ang1 - ang0);
	if (local_8 < 0)
	{
		local_8 = -local_8;
	}
	return local_8 & 0xffff;
}

// FUNCTION: SADX 0x004cbab0
long CreateNinjaAngle(long ang0, long ang1)
{
	long local_8;

	local_8 = SubAngle(ang0, ang1);
	if (local_8 > 0)
	{
		local_8 = ang1;
		while (ang0 > local_8)
		{
			local_8 += 0x10000;
		}
	}
	else if (local_8 < 0)
	{
		local_8 = ang1;
		while (ang0 < local_8)
		{
			local_8 -= 0x10000;
		}
	}
	else
	{
		local_8 = ang0;
	}
	return local_8;
}

// STUB: SADX 0x004cbb20
long VectorAngle(struct NJS_POINT3 *v1, struct NJS_POINT3 *v2, struct NJS_POINT3 *vn)
{
	return (long)0;
}

// STUB: SADX 0x004cbbf0
int FrameIn(struct taskwk *twp)
{
	return (int)0;
}

// FUNCTION: SADX 0x004cbd30
void InterpolateModel(struct NJS_MODEL *op, struct NJS_MODEL *np, struct NJS_MODEL *dp, float rate)
{
	long local_14;
	struct NJS_POINT3 *local_ci;
	struct NJS_POINT3 *local_10;
	struct NJS_POINT3 *local_8g;
	local_14 = op->nbPoint;
	local_ci = op->points;
	local_10 = np->points;
	local_8g = dp->points;
	InterpolatePointAsSin(local_ci, local_10, local_8g, rate, local_14);
	CalculatePlaneNormals(dp);
	CalculatePointNormals(dp);
}

// FUNCTION: SADX 0x004cbda0
void InterpolatePointAsLiner(struct NJS_POINT3 *opp, struct NJS_POINT3 *npp, struct NJS_POINT3 *dpp, float rate, unsigned long nbPoint)
{
	float local_cg;
	unsigned int local_8g;

	local_cg = 1.0f - rate;
	for (local_8g = 0; local_8g < (int)nbPoint; local_8g++)
	{
		dpp[local_8g].x = opp[local_8g].x * local_cg + npp[local_8g].x * rate;
		dpp[local_8g].y = opp[local_8g].y * local_cg + npp[local_8g].y * rate;
		dpp[local_8g].z = opp[local_8g].z * local_cg + npp[local_8g].z * rate;
	}
}

// FUNCTION: SADX 0x004cbe70
void InterpolatePointAsSin(struct NJS_POINT3 *opp, struct NJS_POINT3 *npp, struct NJS_POINT3 *dpp, float ang, unsigned long nbPoint)
{
	float local_ci;
	float local_10;
	unsigned int local_8g;

	local_10 = njSin((int)(16384.0f * ang));
	local_ci = 1.0f - local_10;
	for (local_8g = 0; local_8g < (int)nbPoint; local_8g++)
	{
		dpp[local_8g].x = opp[local_8g].x * local_ci + npp[local_8g].x * local_10;
		dpp[local_8g].y = opp[local_8g].y * local_ci + npp[local_8g].y * local_10;
		dpp[local_8g].z = opp[local_8g].z * local_ci + npp[local_8g].z * local_10;
	}
}

// FUNCTION: SADX 0x004ccaf0
long SearchTheObjectTreeForTheObject(struct obj *pobj, struct obj *obj)
{
	long num = 0;
	struct obj *local_cg = pobj;
	local_cg = SearchTheObjectForTheObject(local_cg, obj, &num);
	if (local_cg == 0)
	{
		return -1;
	}
	else
	{
		return num;
	}
}

// FUNCTION: SADX 0x004ccb30
static struct obj *SearchTheObjectForTheObject(struct obj *pobj, struct obj *obj, long *pnum)
{
	struct obj *local_8;

	if (pobj == obj)
	{
		return obj;
	}
	*pnum = *pnum + 1;
	local_8 = pobj->child;
	if (local_8 != (struct obj *)0x0)
	{
		local_8 = SearchTheObjectForTheObject(local_8, obj, pnum);
		if (local_8 == obj)
		{
			return obj;
		}
	}
	local_8 = pobj->sibling;
	if (local_8 != (struct obj *)0x0)
	{
		pobj = pobj->sibling;
		local_8 = SearchTheObjectForTheObject(local_8, obj, pnum);
		if (local_8 == obj)
		{
			return obj;
		}
	}
	return (struct obj *)0x0;
}

// FUNCTION: SADX 0x004ccbd0
float GetFloatMod(float dividend, float divisor)
{
	float local_8g;
	float local_cj;
	if (divisor == 0.0f)
	{
		return 0.0f;
	}
	local_8g = (float)floor(dividend / divisor);
	local_cj = dividend - local_8g * divisor;
	return local_cj;
}

// FUNCTION: SADX 0x004ccc20
void FUN_004ccc20(int param_1, int param_2)
{
	int local_8;
	local_8 = 0;
	if (param_2 != 0)
	{
		*(int *)((char *)param_2 + local_8 * 4) = param_1;
	}
	FUN_004ccc60(param_2, &local_8);
}

// FUNCTION: SADX 0x004ccc60
int FUN_004ccc60(int param_1, int *param_2)
{
	int *local_8g;
	int local_cg;

	local_8g = *(int **)((char *)param_1 + *(int *)param_2 * 4);
	*param_2 = *param_2 + 1;
	local_cg = *(int *)((char *)local_8g + 0x2c);
	if (local_cg != 0)
	{
		if (param_1 != 0)
		{
			*(int *)((char *)param_1 + *(int *)param_2 * 4) = local_cg;
		}
		FUN_004ccc60(param_1, param_2);
	}
	local_cg = *(int *)((char *)local_8g + 0x30);
	if (local_cg != 0)
	{
		if (param_1 != 0)
		{
			*(int *)((char *)param_1 + *(int *)param_2 * 4) = local_cg;
		}
		FUN_004ccc60(param_1, param_2);
	}
	return *param_2;
}

// FUNCTION: SADX 0x004cccf0
void GetZYAngleForTheTargetPoint(struct NJS_POINT3 *tvp, struct NJS_POINT3 *bvp, long *ang)
{
	float local_8;

	local_8 = njSqrt(tvp->x * tvp->x + tvp->z * tvp->z);
	ang[1] = (long)(atan2(tvp->x, -tvp->z) * 65536.0 / 6.283184);
	ang[2] = (long)(atan2(-tvp->y, local_8) * 65536.0 / 6.283184);
	if (bvp != NULL)
	{
		local_8 = njSqrt(bvp->x * bvp->x + bvp->z * bvp->z);
		ang[1] = ang[1] - ((long)(atan2(bvp->x, -bvp->z) * 65536.0 / 6.283184));
		ang[2] = ang[2] - ((long)(atan2(-bvp->y, local_8) * 65536.0 / 6.283184));
	}
}

// FUNCTION: SADX 0x004cce50
void SaveConstantAttr()
{
	_constant_attr_and_ = _nj_constant_attr_and_;
	_constant_attr_or_ = _nj_constant_attr_or_;
}

// FUNCTION: SADX 0x004cce70
void LoadConstantAttr()
{
	_nj_constant_attr_and_ = _constant_attr_and_;
	_nj_constant_attr_or_ = _constant_attr_or_ | 0x800000;
}

// FUNCTION: SADX 0x004ccea0
void OnConstantAttr(unsigned long soc_and, unsigned long soc_or)
{
	_nj_constant_attr_and_ = _nj_constant_attr_and_ | soc_and;
	_nj_constant_attr_or_ = soc_or | 0x800000 | _nj_constant_attr_or_;
}

// FUNCTION: SADX 0x004cced0
void OffConstantAttr(unsigned long soc_and, unsigned long soc_or)
{
	_nj_constant_attr_and_ &= ~(int)soc_and;
	_nj_constant_attr_or_ &= ~(int)soc_or;
}

// FUNCTION: SADX 0x004ccf00
void SaveControl3D()
{
	_control_3d_flag_ = _nj_control_3d_flag_;
}

// FUNCTION: SADX 0x004ccf10
void LoadControl3D()
{
	_nj_control_3d_flag_ = _control_3d_flag_;
}

// FUNCTION: SADX 0x004ccf20
void OnControl3D(unsigned long flag)
{
	_nj_control_3d_flag_ |= flag;
}

// FUNCTION: SADX 0x004ccf40
void OffControl3D(unsigned long flag)
{
	_nj_control_3d_flag_ &= ~(int)flag;
}

// FUNCTION: SADX 0x004ccf60
long MSetPosition(struct NJS_POINT3 *p, struct NJS_POINT3 *v, struct Angle3 *a, float r)
{
	return MSetPositionWIgnoreAttribute(p, v, a, 0, r) != 0;
}

// FUNCTION: SADX 0x004ccf90
long MSetPositionIgnoreAttribute(struct NJS_POINT3 *p, struct NJS_POINT3 *v, struct Angle3 *a, long attrmask, float r)
{
	return (MSetPositionWIgnoreAttribute(p, v, a, attrmask, r) != 0);
}

// FUNCTION: SADX 0x004cd480
void setObjFlags(struct obj **obj, unsigned long flag)
{
	while (*obj != 0)
	{
		(*obj)->evalflags |= flag;
		obj++;
	}
}

// FUNCTION: SADX 0x004cd4b0
void clrObjFlags(struct obj **obj, unsigned long flag)
{
	while (*obj != 0)
	{
		(*obj)->evalflags &= ~flag;
		obj++;
	}
}

// STUB: SADX 0x004cd4e0
struct obj *scanObjectSub(float (**mbp)[16], struct obj *obj, float (*m)[16])
{
	return (struct obj *)0;
}

// FUNCTION: SADX 0x004cd600
float (*getObjectMatrix(float (*mat)[16], struct obj *obj, int num))[16]
{
	float tmp[16];
	float (*mbp)[16];

	if (mat == 0)
	{
		njGetMatrix(&tmp);
	}
	else
	{
		njSetMatrix(&tmp, (NJS_MATRIX *)mat);
	}
	mbp = matrix_buf;
	scanObjectSub(&mbp, obj, &tmp);
	return &matrix_buf[num];
}

// FUNCTION: SADX 0x004cd670
void getObjectMatrixBuf(float (*mat)[16], int num)
{
	njSetMatrix((NJS_MATRIX *)mat, &matrix_buf[num]);
}

// FUNCTION: SADX 0x004cd690
void initSpriteSub(struct NJS_SPRITE *sp, const struct NJS_TEXLIST *list, const struct NJS_TEXANIM *anim)
{
	sp->tlist = (struct NJS_TEXLIST *)list;
	sp->tanim = (struct NJS_TEXANIM *)anim;
	sp->ang = 0;
	sp->sx = 1.0f;
	sp->sy = 1.0f;
	sp->p.x = 0.0f;
	sp->p.y = 0.0f;
	sp->p.z = 0.0f;
}

// STUB: SADX 0x004cd6e0
int VSPrintf(char *s, const char *format, char *arg)
{
	return (int)0;
}

// FUNCTION: SADX 0x004cdab0
char *FUN_004cdab0(char *param_1, unsigned int param_2)
{
	do
	{
		param_1--;
		*param_1 = (char)((param_2 % 10) + 0x30);
		param_2 = param_2 / 10;
	}
	while (param_2 != 0);
	return param_1;
}

// FUNCTION: SADX 0x004cdaf0
char *FUN_004cdaf0(char *param_1, unsigned int param_2)
{
	int local_8;
	do
	{
		local_8 = param_2 & 0xf;
		param_1--;
		*param_1 = (local_8 < 10 ? 0x30 : 0x57) + local_8;
		param_2 >>= 4;
	}
	while (param_2 != 0);
	return param_1;
}

// FUNCTION: SADX 0x004cdb40
char *FUN_004cdb40(char *param_1, unsigned int param_2)
{
	int local_8;
	do
	{
		local_8 = param_2 & 0xf;
		param_1--;
		*param_1 = (local_8 < 10 ? 0x30 : 0x37) + local_8;
		param_2 >>= 4;
	}
	while (param_2 != 0);
	return param_1;
}

// FUNCTION: SADX 0x004cdb90
int SPrintf(char *s, const char *format, ...)
{
	char *args;
	args = (char *)(&format) + 4;
	int local_cg = VSPrintf(s, format, args);
	args = 0;
	return local_cg;
}

// FUNCTION: SADX 0x004cdbd0
float AdjustFloat(float f0, float f1, float df)
{
	float local_8;

	if (f0 > f1)
	{
		local_8 = f0 - df;
		if (local_8 < f1)
		{
			local_8 = f1;
		}
	}
	else if (f0 < f1)
	{
		local_8 = f0 + df;
		if (local_8 > f1)
		{
			local_8 = f1;
		}
	}
	else
	{
		local_8 = f0;
	}
	return local_8;
}
