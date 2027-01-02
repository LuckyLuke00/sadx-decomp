#include "decls.h"
#include "___now/___draw.h"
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

// FUNCTION: SADX 0x004cbb20
long VectorAngle(struct NJS_POINT3 *v1, struct NJS_POINT3 *v2, struct NJS_POINT3 *vn)
{
	float local_1c;
	long local_18;
	struct NJS_POINT3 ov;

	local_1c = njInnerProduct(v1, v2);
	if (local_1c <= -1.0f)
	{
		return 0x8000;
	}
	else if (local_1c >= 1.0f)
	{
		return 0;
	}
	else
	{
		local_18 = (long)(acos((double)local_1c) * 65536.0 / 6.283184);
	}
	FUN_0067e0b0(v1, v2, &ov);
	if (vn != 0 && njInnerProduct(vn, &ov) < 0.0f)
	{
		local_18 = 0x10000 - local_18;
	}
	return local_18;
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

// FUNCTION: SADX 0x004cbf50
void CalculatePlaneNormals(struct NJS_MODEL *dp)
{
	struct NJS_POINT3 local_9ci;
	struct NJS_POINT3 local_90h;
	int local_84;
	short local_80;
	unsigned short local_7cu;
	int local_78;
	unsigned short local_74;
	unsigned short local_70;
	unsigned short local_6c;
	unsigned short local_68;
	unsigned short local_64;
	struct NJS_POINT3 local_60;
	struct NJS_POINT3 local_54m;
	unsigned short local_48h;
	unsigned short local_44p;
	unsigned short local_40i;
	struct NJS_POINT3 local_3ci;
	struct NJS_POINT3 local_30p;
	int local_20g;
	struct NJS_MESHSET *local_1cp;
	short *local_18o;
	struct NJS_POINT3 *local_14s;
	unsigned short local_10l;
	struct NJS_POINT3 *local_ci;
	int local_8g;

	local_ci = dp->points;
	local_1cp = dp->meshsets;
	for (local_8g = 0; local_8g < dp->nbMeshset; local_8g++)
	{
		local_14s = local_1cp->normals;
		local_10l = local_1cp->nbMesh;
		local_18o = local_1cp->meshes;
		switch (local_1cp->type_matId & 0xc000)
		{
		case 0:
			for (local_20g = 0; local_20g < local_10l; local_20g++)
			{
				local_40i = local_18o[local_20g * 3];
				local_44p = local_18o[local_20g * 3 + 1];
				local_48h = local_18o[local_20g * 3 + 2];
				local_3ci.x = local_ci[local_44p].x - local_ci[local_40i].x;
				local_3ci.y = local_ci[local_44p].y - local_ci[local_40i].y;
				local_3ci.z = local_ci[local_44p].z - local_ci[local_40i].z;
				local_30p.x = local_ci[local_48h].x - local_ci[local_40i].x;
				local_30p.y = local_ci[local_48h].y - local_ci[local_40i].y;
				local_30p.z = local_ci[local_48h].z - local_ci[local_40i].z;
				___njUnitVector(&local_3ci);
				___njUnitVector(&local_30p);
				local_14s[local_20g].x = local_3ci.y * local_30p.z - local_3ci.z * local_30p.y;
				local_14s[local_20g].y = local_3ci.z * local_30p.x - local_3ci.x * local_30p.z;
				local_14s[local_20g].z = local_3ci.x * local_30p.y - local_3ci.y * local_30p.x;
				___njUnitVector(local_14s + local_20g);
			}
			break;
		case 0x4000:
			for (local_20g = 0; local_20g < local_10l; local_20g++)
			{
				local_64 = local_18o[(local_20g << 2)];
				local_68 = local_18o[(local_20g << 2) + 1];
				local_6c = local_18o[(local_20g << 2) + 3];
				local_60.x = local_ci[local_68].x - local_ci[local_64].x;
				local_60.y = local_ci[local_68].y - local_ci[local_64].y;
				local_60.z = local_ci[local_68].z - local_ci[local_64].z;
				local_54m.x = local_ci[local_6c].x - local_ci[local_64].x;
				local_54m.y = local_ci[local_6c].y - local_ci[local_64].y;
				local_54m.z = local_ci[local_6c].z - local_ci[local_64].z;
				___njUnitVector(&local_60);
				___njUnitVector(&local_54m);
				local_14s[local_20g].x = local_60.y * local_54m.z - local_60.z * local_54m.y;
				local_14s[local_20g].y = local_60.z * local_54m.x - local_60.x * local_54m.z;
				local_14s[local_20g].z = local_60.x * local_54m.y - local_60.y * local_54m.x;
				___njUnitVector(local_14s + local_20g);
			}
			break;
		case 0xc000:
			for (local_20g = 0; local_20g < local_10l; local_20g++)
			{
				local_80 = *local_18o;
				local_18o++;
				if ((local_80 & 0x8000) != 0)
				{
					local_84 = -1;
				}
				else
				{
					local_84 = 0;
				}
				local_80 &= 0x3fff;
				local_70 = *local_18o;
				local_18o++;
				local_74 = *local_18o;
				local_18o++;
				local_7cu = *local_18o;
				local_18o++;
				for (local_78 = 0; local_78 < local_80 - 2; local_78++)
				{
					local_9ci.x = local_ci[local_74].x - local_ci[local_70].x;
					local_9ci.y = local_ci[local_74].y - local_ci[local_70].y;
					local_9ci.z = local_ci[local_74].z - local_ci[local_70].z;
					local_90h.x = local_ci[local_7cu].x - local_ci[local_70].x;
					local_90h.y = local_ci[local_7cu].y - local_ci[local_70].y;
					local_90h.z = local_ci[local_7cu].z - local_ci[local_70].z;
					___njUnitVector(&local_9ci);
					___njUnitVector(&local_90h);
					if (local_84 >= 0)
					{
						local_14s[local_78].x = local_9ci.y * local_90h.z - local_9ci.z * local_90h.y;
						local_14s[local_78].y = local_9ci.z * local_90h.x - local_9ci.x * local_90h.z;
						local_14s[local_78].z = local_9ci.x * local_90h.y - local_9ci.y * local_90h.x;
					}
					else
					{
						local_14s[local_78].x = local_90h.y * local_9ci.z - local_90h.z * local_9ci.y;
						local_14s[local_78].y = local_90h.z * local_9ci.x - local_90h.x * local_9ci.z;
						local_14s[local_78].z = local_90h.x * local_9ci.y - local_90h.y * local_9ci.x;
					}
					___njUnitVector(local_14s + local_78);
					local_84 = ~local_84;
					local_70 = local_74;
					local_74 = local_7cu;
					local_7cu = *local_18o;
					local_18o++;
				}
				local_18o--;
			}
			break;
		default:
			return;
		}
		local_1cp++;
	}
}

// FUNCTION: SADX 0x004cc620
void CalculatePointNormals(struct NJS_MODEL *dp)
{
	int local_5c;
	short local_58p;
	unsigned short local_54i;
	unsigned short local_50k;
	unsigned short local_4cq;
	unsigned short local_48;
	unsigned short local_44;
	unsigned short local_40;
	unsigned short local_3cm;
	unsigned short local_38n;
	unsigned short local_34m;
	unsigned short local_30g;
	unsigned int local_2c;
	struct NJS_MESHSET *local_28g;
	long local_24g;
	float local_20r;
	short *local_1cm;
	unsigned int local_18;
	struct NJS_POINT3 *local_14;
	unsigned short local_10;
	unsigned int local_ci;
	struct NJS_POINT3 *local_8g;

	local_24g = dp->nbPoint;
	local_8g = dp->normals;
	for (local_ci = 0; local_ci < local_24g; local_ci++)
	{
		local_8g[local_ci].z = 0.0f;
		local_8g[local_ci].y = 0.0f;
		local_8g[local_ci].x = 0.0f;
		local_20r = 0.0f;
		local_28g = dp->meshsets;
		for (local_2c = 0; local_2c < dp->nbMeshset; local_2c++)
		{
			local_14 = local_28g->normals;
			local_10 = local_28g->nbMesh;
			local_1cm = local_28g->meshes;
			switch (local_28g->type_matId & 0xc000)
			{
			case 0:
				for (local_18 = 0; local_18 < local_10; local_18++)
				{
					local_30g = local_1cm[local_18 * 3];
					local_34m = local_1cm[local_18 * 3 + 1];
					local_38n = local_1cm[local_18 * 3 + 2];
					if (local_ci == local_30g || local_ci == local_34m || local_ci == local_38n)
					{
						local_8g[local_ci].x += local_14[local_18].x;
						local_8g[local_ci].y += local_14[local_18].y;
						local_8g[local_ci].z += local_14[local_18].z;
						local_20r += 1.0f;
					}
				}
				break;
			case 0x4000:
				for (local_18 = 0; local_18 < local_10; local_18++)
				{
					local_3cm = local_1cm[(local_18 << 2)];
					local_40 = local_1cm[(local_18 << 2) + 1];
					local_48 = local_1cm[(local_18 << 2) + 2];
					local_44 = local_1cm[(local_18 << 2) + 3];
					if (local_ci == local_3cm || local_ci == local_40 || local_ci == local_48 || local_ci == local_44)
					{
						local_8g[local_ci].x += local_14[local_18].x;
						local_8g[local_ci].y += local_14[local_18].y;
						local_8g[local_ci].z += local_14[local_18].z;
						local_20r += 1.0f;
					}
				}
				break;
			case 0xc000:
				for (local_18 = 0; local_18 < local_10; local_18++)
				{
					local_58p = *local_1cm;
					local_1cm++;
					local_58p &= 0x3fff;
					local_4cq = *local_1cm;
					local_1cm++;
					local_50k = *local_1cm;
					local_1cm++;
					local_54i = *local_1cm;
					local_1cm++;
					for (local_5c = 0; local_5c < local_58p - 2; local_5c++)
					{
						if (local_ci == local_4cq || local_ci == local_50k || local_ci == local_54i)
						{
							local_8g[local_ci].x += local_14[local_5c].x;
							local_8g[local_ci].y += local_14[local_5c].y;
							local_8g[local_ci].z += local_14[local_5c].z;
							local_20r += 1.0f;
						}
						local_4cq = local_50k;
						local_50k = local_54i;
						local_54i = *local_1cm;
						local_1cm++;
					}
					local_1cm--;
				}
				break;
			default:
				return;
			}
			local_28g++;
		}
		local_8g[local_ci].x /= local_20r;
		local_8g[local_ci].y /= local_20r;
		local_8g[local_ci].z /= local_20r;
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
	local_8g = (float)floor((double)(dividend / divisor));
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
	ang[1] = (long)(atan2((double)tvp->x, (double)-tvp->z) * 65536.0 / 6.283184);
	ang[2] = (long)(atan2((double)-tvp->y, (double)local_8) * 65536.0 / 6.283184);
	if (bvp != NULL)
	{
		local_8 = njSqrt(bvp->x * bvp->x + bvp->z * bvp->z);
		ang[1] = ang[1] - ((long)(atan2((double)bvp->x, (double)-bvp->z) * 65536.0 / 6.283184));
		ang[2] = ang[2] - ((long)(atan2((double)-bvp->y, (double)local_8) * 65536.0 / 6.283184));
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

// FUNCTION: SADX 0x004ccfc0
long MSetPositionWIgnoreAttribute(struct NJS_POINT3 *p, struct NJS_POINT3 *v, struct Angle3 *a, long attrmask, float r)
{
	float local_174l;
	int local_170i;
	long local_16ch;
	int local_168is;
	long local_164hr;
	long local_160g;
	int local_15cgj;
	struct NJS_POINT3 def;
	struct Angle3 local_14cv;
	struct task *local_140h;
	struct forcewk *local_13cw;
	float local_138;
	struct csts local_134i;
	int local_ac;
	struct _OBJ_LANDCOLL *local_a8;
	struct csts local_a4;
	unsigned short local_1ch;
	struct csts *local_18l;
	struct Angle3 local_14m;

	local_ac = 0;
	local_a8 = LandCollList;
	local_18l = &local_134i;
	local_14m.x = 0;
	local_14m.y = 0;
	local_14m.z = 0;
	local_18l->pos = *p;
	local_18l->radius = r;
	local_18l->spd = *v;
	CL_ColPolListUpNear(local_18l);
	for (local_1ch = 0; local_1ch < numLandCollList; local_1ch++)
	{
		if ((local_a8[local_1ch].slAttribute & attrmask) != 0)
		{
			continue;
		}
		if (CL_ColPolCheckTouchRe(local_18l, local_a8[local_1ch].pObject, local_a8[local_1ch].slAttribute) != 0)
		{
			local_14cv.x = 0;
			local_14cv.y = 0;
			local_14cv.z = 0;
			if (a != 0 && local_18l->normal2.y < 0.0f)
			{
				local_164hr = (long)(asin((double)local_18l->normal2.z) * 65536.0 / 6.283184);
				local_170i = -((int)(asin((double)local_18l->normal2.x) * 65536.0 / 6.283184));
				local_15cgj = 0x8000 - local_164hr & 0xffff;
				local_168is = 0x8000 - local_170i & 0xffff;
				local_160g = DiffAngle(a->x, local_15cgj);
				local_16ch = DiffAngle(a->z, local_168is);
				if (local_160g < local_16ch)
				{
					local_18l->angx = local_15cgj;
					local_18l->angz = local_170i;
				}
				else
				{
					local_18l->angx = local_164hr;
					local_18l->angz = local_168is;
				}
			}
			local_140h = local_a8[local_1ch].pTask;
			if (local_140h != 0)
			{
				local_13cw = local_140h->fwp;
				if (local_13cw != 0)
				{
					local_18l->pshbk.x += local_13cw->pos_spd.x;
					local_18l->pshbk.y += local_13cw->pos_spd.y;
					local_18l->pshbk.z += local_13cw->pos_spd.z;
					local_14cv = local_13cw->ang_spd;
				}
			}
			else
			{
				local_14cv.x = 0;
				local_14cv.y = 0;
				local_14cv.z = 0;
			}
			def.x = local_18l->pshbk.x - p->x;
			def.y = local_18l->pshbk.y - p->y;
			def.z = local_18l->pshbk.z - p->z;
			if (local_ac == 0)
			{
				local_a4 = local_134i;
				local_138 = njScalor(&def);
				local_14m = local_14cv;
			}
			else
			{
				local_174l = njScalor(&def);
				if (local_138 > local_174l)
				{
					local_a4 = local_134i;
					local_138 = local_174l;
					local_14m = local_14cv;
				}
			}
			if (njInnerProduct(&local_18l->normal2, &vG) > -0.5f)
			{
				local_ac |= 2;
			}
			else
			{
				local_ac |= 1;
			}
		}
	}
	if (local_ac != 0)
	{
		local_18l = &local_a4;
		*p = local_18l->pshbk;
		*v = local_18l->anaspdh;
		if (a != 0)
		{
			a->x = local_18l->angx + local_14m.x;
			a->y += local_14m.y;
			a->z = local_18l->angz + local_14m.z;
		}
	}
	return local_ac;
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
