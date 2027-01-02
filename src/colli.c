#include "decls.h"
#include <math.h>
extern struct CL_PolyInfo *ds_link_c_free;
struct CL_ObjInfo;
struct CL_PolyInfo;
extern struct CL_PolyInfo cl_pilistr[];
extern struct CL_ObjInfo cl_oblist[256];
extern void FUN_004f6ef0(void);
static __inline struct CL_ObjInfo *FUN_004f75d0(void);
static __inline void FUN_004f76a0(struct CL_ObjInfo *param_1);
extern struct CL_ObjInfo *ds_link_b_class_0;
extern struct CL_ObjInfo *ds_link_b_free;
extern long allobjflg;
extern int DAT_05bb00cc;
extern int DAT_05bb00d4;
void FUN_004f6f20(struct CL_PolyInfo *param_1, int param_2);
void FUN_004f6f70(struct CL_ObjInfo *param_1, int param_2);
static __inline void *dsCalcPolysort_Z(struct CL_ObjInfo *cb);

static __inline struct CL_PolyInfo *FUN_004f8070(void *param_1);

// FUNCTION: SADX 0x004f65f0
void FUN_004f65f0(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3, struct NJS_POINT3 *param_4)
{
	float *local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	float *local_14;
	float local_10;
	float local_ci;
	float *local_8g;

	local_28 = &param_1->x;
	local_8g = &param_2->x;
	local_14 = &param_3->x;
	local_18 = *local_28;
	local_28++;
	local_10 = *local_28;
	local_28++;
	local_24 = *local_28;
	local_28++;
	local_20 = *local_8g - local_18;
	local_8g++;
	local_ci = *local_8g - local_10;
	local_8g++;
	local_1c = *local_8g - local_24;
	local_8g++;
	local_18 -= *local_14;
	local_14++;
	local_10 -= *local_14;
	local_14++;
	local_24 -= *local_14;
	local_14++;
	param_4->x = local_10 * local_1c - local_24 * local_ci;
	param_4->y = local_24 * local_20 - local_18 * local_1c;
	param_4->z = local_18 * local_ci - local_10 * local_20;
}

// FUNCTION: SADX 0x004f6700
static __inline void FUN_004f6700(struct NJS_POINT3 *param_1)
{
	float local_8g;

	local_8g = sqrtf(param_1->x * param_1->x + param_1->y * param_1->y + param_1->z * param_1->z);
	if (local_8g == 0.0f)
	{
		param_1->z = 0.0f;
		param_1->y = 0.0f;
		param_1->x = 0.0f;
		return;
	}
	local_8g = 1.0f / local_8g;
	param_1->x *= local_8g;
	param_1->y *= local_8g;
	param_1->z *= local_8g;
}

// FUNCTION: SADX 0x004f67b0
static __inline void FUN_004f67b0(struct NJS_POINT3 *param_1)
{
	float local_8g;

	local_8g = sqrtf(param_1->x * param_1->x + param_1->y * param_1->y + param_1->z * param_1->z);
	if (local_8g == 0.0f)
	{
		param_1->z = 0.0f;
		param_1->x = 0.0f;
		param_1->y = 1.0f;
		return;
	}
	local_8g = 1.0f / local_8g;
	param_1->x *= local_8g;
	param_1->y *= local_8g;
	param_1->z *= local_8g;
}

// FUNCTION: SADX 0x004f6860
int FUN_004f6860(struct SVPparams *param_1)
{
	long local_28;
	short *local_24;
	struct NJS_POINT3 *local_20;
	struct NJS_POINT3 *local_1c;
	long local_18;
	short *local_14;
	struct NJS_POINT3 *local_10;
	struct NJS_POINT3 *local_ci;
	int local_8g;

	local_8g = 0;
	switch (param_1->meshset)
	{
	case 0:
	case 0x4000:
		local_14 = param_1->vertnbp;
		local_ci = param_1->tmpmdlp->points;
		local_18 = param_1->angle_nb;
		for (local_10 = param_1->vtx_pos; local_18 > 0; local_18--, local_14++, local_10++)
		{
			njCalcPoint(0, local_ci + *local_14, local_10);
		}
		param_1->vertnbp = local_14;
		break;
	case 0x8000:
	case 0xc000:
		param_1->angle_nb = *param_1->vertnbp & 0x7fff;
		if ((*param_1->vertnbp & 0x8000) != 0)
		{
			local_8g = 1;
		}
		if (param_1->angle_nb > 0x400)
		{
			param_1->angle_nb = 0x400;
		}
		param_1->vertnbp++;
		local_24 = param_1->vertnbp;
		local_1c = param_1->tmpmdlp->points;
		local_28 = param_1->angle_nb;
		for (local_20 = param_1->vtx_pos; local_28 > 0; local_28--, local_24++, local_20++)
		{
			njCalcPoint(0, local_1c + *local_24, local_20);
		}
		param_1->vertnbp = local_24;
	}
	return local_8g;
}

// FUNCTION: SADX 0x004f69f0
long CL_ColPolListUpNear(struct csts *ctp)
{
	float *local_6cj;
	float local_68k;
	float local_64v;
	float local_60m;
	float local_5c;
	float *local_58p;
	float local_54i;
	float *local_50k;
	float local_4cq;
	float local_48;
	float local_44;
	float local_40;
	float *local_3cm;
	float local_38n;
	float local_34m;
	struct CL_PolyInfo *local_30g;
	float local_2c;
	struct CL_PolyInfo *local_28g;
	float local_24g;
	int local_20r;
	struct _OBJ_LANDCOLL *local_1cm;
	int local_18;
	struct CL_ObjInfo *local_14;
	float local_10;
	struct CL_PolyInfo **local_ci;
	float local_8g;

	cl_piplistn_nmb = 0;
	local_ci = (struct CL_PolyInfo **)&cl_tpulist[0x10];
	local_8g = njScalor(&ctp->spd) + ctp->radius;
	local_10 = local_8g * local_8g;
	ListGroundForCollision(ctp->pos.x, ctp->pos.y, ctp->pos.z, ctp->radius);
	for (local_14 = ds_link_b_class_0; local_14 != 0; local_14 = local_14->next)
	{
		local_14->pni_start = 0;
		local_14->pni_nmb = 0;
		local_20r = 0;
		local_18 = numLandCollList;
		for (local_1cm = LandCollList; local_18 > 0; local_18--, local_1cm++)
		{
			if (local_1cm->pObject == local_14->objptr)
			{
				local_20r = 1;
				break;
			}
		}
		if (local_20r == 0)
		{
			continue;
		}
		local_28g = local_14->pri_start;
		local_30g = local_14->pri_end;
		local_24g = ctp->pos.z;
		local_34m = local_24g - local_14->zelen - local_8g;
		local_2c = local_24g + local_14->zelen + local_8g;
		if (local_28g != 0 && local_30g != 0 && local_28g->cz < local_34m && local_2c < local_30g->cz)
		{
			while (local_28g->cz <= local_34m)
			{
				local_28g = local_28g->next;
				if (local_28g == 0)
				{
					break;
				}
			}
		}
		if (local_28g != 0 && local_28g->cz > local_34m)
		{
			for (; local_28g != 0 && local_28g->cz < local_2c; local_28g = local_28g->next)
			{
				local_44 = (local_10 + local_28g->ndlenmax2) * 1.3f;
				local_3cm = &local_28g->cx;
				local_50k = &ctp->pos.x;
				local_38n = *local_3cm - *local_50k;
				local_50k++;
				local_3cm++;
				local_40 = local_38n * local_38n;
				if (local_40 > local_44)
				{
					continue;
				}
				local_48 = *local_3cm - *local_50k;
				local_50k++;
				local_3cm++;
				local_40 = local_48 * local_48 + local_40;
				if (local_40 > local_44)
				{
					continue;
				}
				local_4cq = *local_3cm - *local_50k;
				local_40 = local_4cq * local_4cq + local_40;
				if (local_40 > local_44)
				{
					continue;
				}
				if (local_14->pni_start == 0)
				{
					local_14->pni_start = local_ci;
				}
				local_14->pni_nmb++;
				*local_ci = local_28g;
				local_ci++;
				cl_piplistn_nmb++;
				if (cl_piplistn_nmb == 0x80)
				{
					goto LAB_004f6e35;
				}
			}
		}
		else
		{
			for (local_28g = local_30g; local_28g != 0 && local_28g->cz > local_34m; local_28g = local_28g->before)
			{
				local_60m = (local_10 + local_28g->ndlenmax2) * 1.3f;
				local_58p = &local_28g->cx;
				local_6cj = &ctp->pos.x;
				local_54i = *local_58p - *local_6cj;
				local_6cj++;
				local_58p++;
				local_5c = local_54i * local_54i;
				if (local_5c > local_60m)
				{
					continue;
				}
				local_64v = *local_58p - *local_6cj;
				local_6cj++;
				local_58p++;
				local_5c = local_64v * local_64v + local_5c;
				if (local_5c > local_60m)
				{
					continue;
				}
				local_68k = *local_58p - *local_6cj;
				local_5c = local_68k * local_68k + local_5c;
				if (local_5c > local_60m)
				{
					continue;
				}
				if (local_14->pni_start == 0)
				{
					local_14->pni_start = local_ci;
				}
				local_14->pni_nmb++;
				*local_ci = local_28g;
				local_ci++;
				cl_piplistn_nmb++;
				if (cl_piplistn_nmb == 0x80)
				{
					goto LAB_004f6e35;
				}
			}
		}
	}
LAB_004f6e35:
	return cl_piplistn_nmb;
}

// FUNCTION: SADX 0x004f6e40
long CL_ColPolListInit()
{
	struct CL_PolyInfo *local_10;
	struct CL_ObjInfo *local_ci;
	int local_8g;

	cl_piplistn_nmb = 0;
	DAT_05bb00cc = 0;
	ds_link_b_class_0 = 0;
	DAT_05bb00d4 = 0;
	local_8g = 0x100;
	for (local_ci = cl_oblist; local_8g > 0; local_8g--, local_ci++)
	{
		local_ci->objptr = 0;
	}
	local_8g = 0x4000;
	for (local_10 = cl_pilistr; local_8g > 0; local_8g--, local_10++)
	{
		local_10->ndlenmax2 = 0.0f;
	}
	FUN_004f6ef0();
	return 1;
}

// FUNCTION: SADX 0x004f6ef0
void FUN_004f6ef0(void)
{
	FUN_004f6f20(cl_pilistr, 0x4000);
	FUN_004f6f70(cl_oblist, 0x100);
}

// FUNCTION: SADX 0x004f6f20
void FUN_004f6f20(struct CL_PolyInfo *param_1, int param_2)
{
	struct CL_PolyInfo *local_8;

	ds_link_c_free = param_1;
	local_8 = param_1 + 1;
	for (; param_2 > 1; param_2--, local_8++, param_1++)
	{
		param_1->next = local_8;
	}
	param_1->next = 0;
}

// FUNCTION: SADX 0x004f6f70
void FUN_004f6f70(struct CL_ObjInfo *param_1, int param_2)
{
	struct CL_ObjInfo *local_8;

	ds_link_b_free = param_1;
	local_8 = param_1 + 1;
	for (; param_2 > 1; param_2--, param_1++, local_8++)
	{
		param_1->next = local_8;
	}
	param_1->next = 0;
	ds_link_b_class_0 = 0;
}

// FUNCTION: SADX 0x004f6fd0
void CL_ColPolListUpModeSetAll()
{
	allobjflg = 1;
}

// FUNCTION: SADX 0x004f6fe0
long CL_ColPolListUpRangeIn()
{
	struct NJS_POINT3 local_854;
	unsigned long *local_848;
	struct obj **local_844h;
	struct obj *local_840g;
	long local_83cs;
	int local_838;
	struct CL_ObjInfo *local_834;
	struct Angle3 local_830;
	int local_824;
	int local_820w;
	struct _OBJ_LANDCOLL *local_81ch;
	struct CL_ObjInfo *local_818m;
	int local_814k;
	int local_810q;
	unsigned long local_80cw[256];
	struct obj *local_404u[256];

	if (allobjflg == 0)
	{
		MakeLandCollLandEntryRangeIn();
	}
	else
	{
		MakeLandCollLandEntryALL();
		allobjflg = 0;
	}
	do
	{
		local_810q = 0;
		local_820w = (long)local_404u;
		local_824 = (long)local_80cw;
		local_814k = numLandCollList;
		if (local_814k > 0x100)
		{
			local_814k = 0x100;
		}
		for (local_81ch = LandCollList; local_814k > 0; local_814k--, local_81ch++)
		{
			if ((local_81ch->slAttribute & 0x8000000) != 0)
			{
				*(int *)local_820w = (int)local_81ch->pObject;
				local_820w += 4;
				local_810q++;
				*(int *)local_824 = local_81ch->slAttribute;
				local_824 += 4;
				continue;
			}
			if (DAT_05bb00d4 == (int)local_81ch->pObject)
			{
				DAT_05bb00d4 = 0;
				*(int *)local_820w = (int)local_81ch->pObject;
				local_820w += 4;
				local_810q++;
				*(int *)local_824 = local_81ch->slAttribute;
				local_824 += 4;
				continue;
			}
			local_830.z = 0;
			for (local_818m = ds_link_b_class_0; local_818m != 0; local_818m = local_818m->next)
			{
				if (local_818m->objptr == local_81ch->pObject)
				{
					local_830.z = 1;
					break;
				}
			}
			if (local_830.z == 0)
			{
				*(int *)local_820w = (int)local_81ch->pObject;
				local_820w += 4;
				local_810q++;
				*(int *)local_824 = local_81ch->slAttribute;
				local_824 += 4;
				if (local_810q == 0x100)
				{
					break;
				}
			}
		}
		if (local_810q == 0x100)
		{
			break;
		}
		local_818m = ds_link_b_class_0;
		while (local_818m != 0)
		{
			local_830.x = 0;
			local_814k = numLandCollList;
			for (local_81ch = LandCollList; local_814k > 0; local_814k--, local_81ch++)
			{
				if (local_818m->objptr == local_81ch->pObject)
				{
					if ((local_81ch->slAttribute & 0x8000000) != 0 || DAT_05bb00d4 == (int)local_81ch->pObject)
					{
						local_830.x = 0;
					}
					else
					{
						local_830.x = 1;
					}
					break;
				}
			}
			local_830.y = (long)local_818m->next;
			if (local_830.x == 0)
			{
				FUN_004f7640(local_818m);
			}
			local_818m = (struct CL_ObjInfo *)local_830.y;
		}
	} while (0);
	njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
	local_838 = 0x100;
	local_834 = cl_oblist;
	local_83cs = local_810q;
	local_848 = local_80cw;
	for (local_844h = local_404u; local_83cs > 0; local_83cs--, local_848++, local_844h++)
	{
		local_834 = FUN_004f75d0();
		if (local_834 == 0)
		{
			break;
		}
		FUN_004f7700();
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		local_840g = *local_844h;
		njTranslateV(0, (struct NJS_POINT3 *)local_840g->pos);
		if (local_840g->ang[2] != 0)
		{
			njRotateZ(0, (unsigned short)local_840g->ang[2]);
		}
		if (local_840g->ang[1] != 0)
		{
			njRotateY(0, (unsigned short)local_840g->ang[1]);
		}
		if (local_840g->ang[0] != 0)
		{
			njRotateX(0, (unsigned short)local_840g->ang[0]);
		}
		njScaleV(0, (struct NJS_POINT3 *)local_840g->scl);
		local_854.x = local_840g->model->center.x;
		local_854.y = local_840g->model->center.y;
		local_854.z = local_840g->model->center.z;
		njCalcPoint(0, &local_854, &local_854);
		obj_cz = local_854.z;
		local_834->cx = local_854.x;
		local_834->cy = local_854.y;
		local_834->cz = local_854.z;
		njPopMatrix(1);
		zelen = 0.0f;
		xelen = 0.0f;
		local_834->objptr = *local_844h;
		local_834->objatt = *local_848;
		local_834->pri_start = 0;
		local_834->pri_nmb = 0;
		local_834->pni_start = 0;
		local_834->pni_nmb = 0;
		CL_SeekObjectTree(*local_844h, *local_848, local_834);
		dsCalcPolysort_Z(local_834);
		local_834->zelen = zelen;
		local_834->xelen = xelen;
	}
	njPopMatrix(1);
	return 1;
}

// FUNCTION: SADX 0x004f75d0
static __inline struct CL_ObjInfo *FUN_004f75d0(void)
{
	struct CL_ObjInfo *local_8g;
	struct CL_ObjInfo *local_cg;

	local_8g = ds_link_b_free;
	local_cg = local_8g->next;
	if (local_cg == 0)
	{
		return 0;
	}
	ds_link_b_free = local_cg;
	local_cg = ds_link_b_class_0;
	local_8g->next = local_cg;
	if (local_8g->next != 0)
	{
		local_cg->before = local_8g;
	}
	ds_link_b_class_0 = local_8g;
	local_8g->before = (struct CL_ObjInfo *)~(int)&ds_link_b_class_0;
	return local_8g;
}

// FUNCTION: SADX 0x004f7640
void FUN_004f7640(struct CL_ObjInfo *param_1)
{
	struct CL_PolyInfo *local_cg;
	struct CL_PolyInfo *local_8g;

	local_cg = param_1->pri_start;
	local_8g = param_1->pri_end;
	if (local_cg != 0 && local_8g != 0)
	{
		local_8g->next = ds_link_c_free;
		ds_link_c_free = local_cg;
	}
	param_1->objptr = 0;
	FUN_004f76a0(param_1);
}

// FUNCTION: SADX 0x004f76a0
static __inline void FUN_004f76a0(struct CL_ObjInfo *param_1)
{
	struct CL_ObjInfo *iVar1;
	struct CL_ObjInfo *iVar2;
	struct CL_ObjInfo **iVar3;

	iVar1 = param_1->next;
	iVar2 = param_1->before;
	if (iVar1 != 0)
	{
		iVar1->before = iVar2;
	}
	if (((int)iVar2 & 1) != 0)
	{
		iVar3 = (struct CL_ObjInfo **)~(int)iVar2;
		*iVar3 = iVar1;
	}
	else
	{
		iVar2->next = iVar1;
	}
	param_1->next = ds_link_b_free;
	ds_link_b_free = param_1;
}

// FUNCTION: SADX 0x004f7700
void FUN_004f7700()
{
	struct CL_PolyInfo **local_cg;
	int local_8g;

	local_cg = ds_zsort_list;
	for (local_8g = 0; local_8g < 0x100; local_8g++, local_cg++)
	{
		*local_cg = 0;
	}
}

// FUNCTION: SADX 0x004f7740
static __inline void *dsCalcPolysort_Z(struct CL_ObjInfo *cb)
{
	int local_14;
	struct CL_PolyInfo *local_10;
	int local_ci;
	struct CL_PolyInfo *local_8g;

	local_14 = (long)ds_zsort_list;
	for (local_ci = 0x80; local_ci > 0; local_ci--)
	{
		local_8g = (struct CL_PolyInfo *)*(int *)local_14;
		if (local_8g != 0)
		{
			break;
		}
		local_14 += 8;
	}
	if (local_ci <= 0)
	{
		cb->pri_start = 0;
		cb->pri_end = 0;
		return 0;
	}
	cb->pri_start = local_8g;
	local_10 = (struct CL_PolyInfo *)*(int *)((char *)local_14 + 4);
	local_14 += 8;
	local_ci--;
	if (local_ci <= 0)
	{
		cb->pri_end = local_10;
		return local_8g;
	}
	for (; local_ci > 0; local_ci--)
	{
		local_8g = (struct CL_PolyInfo *)*(int *)local_14;
		if (local_8g != 0)
		{
			local_10->next = local_8g;
			local_8g->before = local_10;
			local_10 = (struct CL_PolyInfo *)*(int *)((char *)local_14 + 4);
		}
		local_14 += 8;
	}
	cb->pri_end = local_10;
	return local_8g;
}

// FUNCTION: SADX 0x004f7830
struct obj *CL_SeekObjectTree(struct obj *obp, unsigned long ulattr, struct CL_ObjInfo *oip)
{
	struct obj *local_8;

	njPushMatrix(0);
	njTranslateV(0, (struct NJS_POINT3 *)((char *)obp + 8));
	if (obp->ang[2] != 0)
	{
		njRotateZ(0, (unsigned short)obp->ang[2]);
	}
	if (obp->ang[1] != 0)
	{
		njRotateY(0, (unsigned short)obp->ang[1]);
	}
	if (obp->ang[0] != 0)
	{
		njRotateX(0, (unsigned short)obp->ang[0]);
	}
	njScaleV(0, (struct NJS_POINT3 *)((char *)obp + 0x20));
	local_8 = obp->child;
	while (local_8 != 0)
	{
		local_8 = CL_SeekObjectTree(local_8, ulattr, oip);
	}
	if (CL_ListUpPolygonsInObject(obp, ulattr, oip) == 0)
	{
		njPopMatrix(1);
		return 0;
	}
	njPopMatrix(1);
	return obp->sibling;
}

// FUNCTION: SADX 0x004f7920
long CL_ListUpPolygonsInObject(struct obj *obp, unsigned long ulattr, struct CL_ObjInfo *oip)
{
	struct NJS_MATERIAL *local_3080g;
	struct NJS_POINT3 local_307ch;
	struct NJS_POINT3 local_3070k;
	struct NJS_POINT3 local_3064i;
	struct NJS_POINT3 local_3058w;
	struct NJS_POINT3 local_304c;
	struct NJS_POINT3 local_3040m;
	void *local_3034v;
	long local_3030;
	float *local_302cr;
	int local_3028n;
	int local_3024;
	struct NJS_MESHSET *local_3020u;
	struct SVPparams svppara;
	int local_8g;

	svppara.tmpmdlp = obp->model;
	local_8g = svppara.tmpmdlp->nbMeshset;
	for (local_3020u = svppara.tmpmdlp->meshsets; local_8g > 0; local_8g--, local_3020u++)
	{
		svppara.meshset = local_3020u->type_matId & 0xc000;
		switch (svppara.meshset)
		{
		case 0:
			svppara.angle_nb = 3;
			break;
		case 0x4000:
			svppara.angle_nb = 4;
			break;
		case 0x8000:
		case 0xc000:
			break;
		default:
			continue;
		}
		local_3024 = local_3020u->nbMesh;
		for (svppara.vertnbp = local_3020u->meshes; local_3024 > 0; local_3024--)
		{
			local_3030 = SetVertex2Pos(&svppara);
			local_3028n = 0;
			for (local_302cr = &svppara.vtx_pos[0].x; local_3028n < svppara.angle_nb - 2; local_3028n++, local_302cr += 3)
			{
				local_3070k.y = *local_302cr;
				local_3058w.x = local_302cr[3];
				local_3040m.x = local_302cr[6];
				local_3040m.y = local_302cr[1];
				local_304c.x = local_302cr[4];
				local_3040m.z = local_302cr[7];
				local_3064i.y = local_302cr[2];
				local_3070k.x = local_302cr[5];
				local_3058w.z = local_302cr[8];
				local_304c.y = 0.3333f;
				local_304c.z = (local_3070k.y + local_3058w.x + local_3040m.x) * local_304c.y;
				local_3064i.z = (local_3040m.y + local_304c.x + local_3040m.z) * local_304c.y;
				local_3070k.z = (local_3064i.y + local_3070k.x + local_3058w.z) * local_304c.y;
				local_3034v = (void *)FUN_004f8010(local_3070k.z - obj_cz);
				if (local_3034v != 0)
				{
					if ((local_3028n + local_3030 & 1) == 0)
					{
						*(float *)((char *)local_3034v + 0x18) = local_3070k.y;
						*(float *)((char *)local_3034v + 0x1c) = local_3040m.y;
						*(float *)((char *)local_3034v + 0x20) = local_3064i.y;
						*(float *)((char *)local_3034v + 0x24) = local_3058w.x;
						*(float *)((char *)local_3034v + 0x28) = local_304c.x;
						*(float *)((char *)local_3034v + 0x2c) = local_3070k.x;
						*(float *)((char *)local_3034v + 0x30) = local_3040m.x;
						*(float *)((char *)local_3034v + 0x34) = local_3040m.z;
						*(float *)((char *)local_3034v + 0x38) = local_3058w.z;
					}
					else
					{
						*(float *)((char *)local_3034v + 0x18) = local_3070k.y;
						*(float *)((char *)local_3034v + 0x1c) = local_3040m.y;
						*(float *)((char *)local_3034v + 0x20) = local_3064i.y;
						*(float *)((char *)local_3034v + 0x24) = local_3040m.x;
						*(float *)((char *)local_3034v + 0x28) = local_3040m.z;
						*(float *)((char *)local_3034v + 0x2c) = local_3058w.z;
						*(float *)((char *)local_3034v + 0x30) = local_3058w.x;
						*(float *)((char *)local_3034v + 0x34) = local_304c.x;
						*(float *)((char *)local_3034v + 0x38) = local_3070k.x;
					}
					local_307ch.z = fabs(local_3070k.x - local_3064i.y);
					local_307ch.y = fabs(local_3058w.z - local_3070k.x);
					local_307ch.x = fabs(local_3064i.y - local_3058w.z);
					if (local_307ch.y > local_307ch.z)
					{
						local_307ch.z = local_307ch.y;
					}
					if (local_307ch.x > local_307ch.z)
					{
						local_307ch.z = local_307ch.x;
					}
					if (local_307ch.z > zelen)
					{
						zelen = local_307ch.z;
					}
					local_3070k.y -= local_304c.z;
					local_3040m.y -= local_3064i.z;
					local_3064i.y -= local_3070k.z;
					local_3058w.x -= local_304c.z;
					local_304c.x -= local_3064i.z;
					local_3070k.x -= local_3070k.z;
					local_3040m.x -= local_304c.z;
					local_3040m.z -= local_3064i.z;
					local_3058w.z -= local_3070k.z;
					*(float *)((char *)local_3034v + 8) = local_304c.z;
					*(float *)((char *)local_3034v + 0xc) = local_3064i.z;
					*(float *)((char *)local_3034v + 0x10) = local_3070k.z;
					local_3058w.y = local_3064i.y * local_3064i.y + (local_3040m.y * local_3040m.y + local_3070k.y * local_3070k.y);
					local_3064i.x = local_3070k.x * local_3070k.x + (local_304c.x * local_304c.x + local_3058w.x * local_3058w.x);
					if (local_3058w.y < local_3064i.x)
					{
						local_3058w.y = local_3064i.x;
					}
					local_3064i.x = local_3058w.z * local_3058w.z + (local_3040m.z * local_3040m.z + local_3040m.x * local_3040m.x);
					if (local_3058w.y < local_3064i.x)
					{
						local_3058w.y = local_3064i.x;
					}
					*(float *)((char *)local_3034v + 0x14) = local_3058w.y;
					local_3080g = obp->model->mats;
					if (local_3080g != 0)
					{
						*(int *)((char *)local_3034v + 0x3c) = local_3080g[(local_3020u->type_matId & ~0xc000)].attrflags;
					}
					else
					{
						*(int *)((char *)local_3034v + 0x3c) = 0;
					}
				}
				else
				{
					return 0;
				}
			}
		}
	}
	return 1;
}

// FUNCTION: SADX 0x004f8010
int FUN_004f8010(float param_1)
{
	int local_cg;
	struct CL_PolyInfo **local_8g;

	local_cg = (long)param_1;
	if ((local_cg = (local_cg >> 4) + 0x40) < 0)
	{
		local_cg = 0;
	}
	if (local_cg > 0x7f)
	{
		local_cg = 0x7f;
	}
	local_cg <<= 1;
	local_8g = &ds_zsort_list[local_cg];
	return (int)FUN_004f8070(local_8g);
}

// FUNCTION: SADX 0x004f8070
static __inline struct CL_PolyInfo *FUN_004f8070(void *param_1)
{
	struct CL_PolyInfo *local_cg;
	struct CL_PolyInfo *local_8g;

	local_8g = ds_link_c_free;
	local_cg = local_8g->next;
	if (local_cg == 0)
	{
		return 0;
	}
	ds_link_c_free = local_cg;
	local_cg = (struct CL_PolyInfo *)*(int *)param_1;
	local_8g->next = local_cg;
	if (local_cg != 0)
	{
		local_cg->before = local_8g;
	}
	else
	{
		*(int *)((char *)param_1 + 4) = (int)local_8g;
	}
	*(int *)param_1 = (int)local_8g;
	local_8g->before = 0;
	return local_8g;
}

// FUNCTION: SADX 0x004f80e0
long SetVertex2Pos(struct SVPparams *svpp)
{
	long local_18;
	struct NJS_POINT3 *local_14;
	long local_10;
	struct NJS_POINT3 *local_ci;
	int local_8g;

	local_8g = 0;
	switch (svpp->meshset)
	{
	case 0:
	case 0x4000:
		local_10 = svpp->angle_nb;
		for (local_ci = svpp->vtx_pos; local_10 > 0; local_10--, svpp->vertnbp++, local_ci++)
		{
			njCalcPoint(0, svpp->tmpmdlp->points + *svpp->vertnbp, local_ci);
		}
		break;
	case 0x8000:
	case 0xc000:
		svpp->angle_nb = *svpp->vertnbp & 0x7fff;
		if ((*svpp->vertnbp & 0x8000) != 0)
		{
			local_8g = 1;
		}
		if (svpp->angle_nb > 0x400)
		{
			svpp->angle_nb = 0x400;
		}
		svpp->vertnbp++;
		local_18 = svpp->angle_nb;
		for (local_14 = svpp->vtx_pos; local_18 > 0; local_18--, svpp->vertnbp++, local_14++)
		{
			njCalcPoint(0, svpp->tmpmdlp->points + *svpp->vertnbp, local_14);
		}
	}
	return local_8g;
}

// FUNCTION: SADX 0x004f8250
long CL_ColPolCheckZxNShadow(struct zxnsdwstr *znssp, struct obj *obp, unsigned long ulattr)
{
	struct NJS_POINT3 local_94n;
	float local_88;
	float local_84;
	float local_80;
	float local_7cu;
	float local_78;
	struct NJS_POINT3 *local_74;
	struct NJS_POINT3 *local_70;
	struct NJS_POINT3 *local_6c;
	float *local_68;
	struct zxnsdwstr *local_64;
	struct NJS_POINT3 local_60;
	float local_50t;
	float local_4c;
	float local_48q;
	float local_44s;
	float local_40u;
	struct NJS_POINT3 *local_3ch;
	struct NJS_POINT3 *local_38x;
	struct NJS_POINT3 *local_34g;
	float *local_30h;
	struct zxnsdwstr *local_2cm;
	int local_28k;
	struct CL_ObjInfo *local_24k;
	float local_20g;
	struct CL_PolyInfo *local_1cp;
	struct CL_PolyInfo *local_18o;
	float local_14s;
	long local_10l;
	float local_ci;
	int local_8g;

	local_8g = 0;
	znssp->zxnear.findflag = 0;
	local_28k = 0;
	for (local_24k = ds_link_b_class_0; local_24k != 0; local_24k = local_24k->next)
	{
		if (local_24k->objptr == obp)
		{
			local_28k = 1;
			break;
		}
	}
	if (local_28k == 0)
	{
		return 0;
	}
	local_18o = local_24k->pri_start;
	local_1cp = local_24k->pri_end;
	if (local_18o == 0 || local_1cp == 0)
	{
		return 0;
	}
	local_10l = local_24k->objatt;
	local_ci = znssp->pos.z;
	local_20g = local_ci - local_24k->zelen;
	local_14s = local_ci + local_24k->zelen;
	if (local_18o->cz < local_20g && local_1cp->cz > local_14s)
	{
		while (local_18o->cz <= local_20g)
		{
			local_18o = local_18o->next;
			if (local_18o == 0)
			{
				return 0;
			}
		}
	}
	if (local_18o->cz > local_20g)
	{
		while (local_18o != 0 && local_18o->cz < local_14s)
		{
			local_30h = &local_18o->cx;
			local_2cm = znssp;
			if (FUN_004f89d0(local_30h, &local_2cm->pos.x) < local_18o->ndlenmax2 + 1000.0f)
			{
				local_3ch = local_18o->vrt;
				local_38x = &local_18o->vrt[1];
				local_34g = &local_18o->vrt[2];
				do
				{
					local_44s = (local_38x->z - local_3ch->z) * (znssp->pos.x - local_3ch->x) - (local_38x->x - local_3ch->x) * (znssp->pos.z - local_3ch->z);
					local_40u = (local_34g->z - local_38x->z) * (znssp->pos.x - local_38x->x) - (local_34g->x - local_38x->x) * (znssp->pos.z - local_38x->z);
					local_48q = (local_3ch->z - local_34g->z) * (znssp->pos.x - local_34g->x) - (local_3ch->x - local_34g->x) * (znssp->pos.z - local_34g->z);
					if (local_44s * local_40u < 0.0f || local_40u * local_48q < 0.0f || local_48q * local_44s < 0.0f)
					{
						break;
					}
					FUN_004f65f0(local_3ch, local_38x, local_34g, &local_60);
					if (local_60.y * local_60.y < 0.0001f)
					{
						break;
					}
					local_4c = -(local_60.x * local_3ch->x + local_60.y * local_3ch->y + local_60.z * local_3ch->z);
					local_50t = -(local_60.z * znssp->pos.z + local_60.x * znssp->pos.x + local_4c) / local_60.y;
					if (znssp->zxnear.findflag == 0 || fabs(local_50t - znssp->pos.y) < fabs(znssp->zxnear.onpos - znssp->pos.y))
					{
						local_8g = 1;
						znssp->zxnear.findflag = 1;
						znssp->zxnear.objatt = local_10l;
						FUN_004f67b0(&local_60);
						znssp->zxnear.onpos = local_50t;
						znssp->zxnear.normal = local_60;
						znssp->zxnear.angz = -((int)(atan2((double)local_60.x, (double)local_60.y) * 65536.0 / 6.283184));
						znssp->zxnear.angx = (long)(asin((double)local_60.z) * 65536.0 / 6.283184);
					}
				} while (0);
			}
			local_18o = local_18o->next;
		}
	}
	else
	{
		while (local_18o != 0 && local_18o->cz > local_20g)
		{
			local_68 = &local_18o->cx;
			local_64 = znssp;
			if (FUN_004f89d0(local_68, &local_64->pos.x) < local_18o->ndlenmax2 + 1000.0f)
			{
				local_74 = local_18o->vrt;
				local_70 = &local_18o->vrt[1];
				local_6c = &local_18o->vrt[2];
				do
				{
					local_7cu = (local_70->z - local_74->z) * (znssp->pos.x - local_74->x) - (local_70->x - local_74->x) * (znssp->pos.z - local_74->z);
					local_78 = (local_6c->z - local_70->z) * (znssp->pos.x - local_70->x) - (local_6c->x - local_70->x) * (znssp->pos.z - local_70->z);
					local_80 = (local_74->z - local_6c->z) * (znssp->pos.x - local_6c->x) - (local_74->x - local_6c->x) * (znssp->pos.z - local_6c->z);
					if (local_7cu * local_78 < 0.0f || local_78 * local_80 < 0.0f || local_80 * local_7cu < 0.0f)
					{
						break;
					}
					FUN_004f65f0(local_74, local_70, local_6c, &local_94n);
					if (local_94n.y * local_94n.y < 0.0001f)
					{
						break;
					}
					local_84 = -(local_94n.x * local_74->x + local_94n.y * local_74->y + local_94n.z * local_74->z);
					local_88 = -(local_94n.z * znssp->pos.z + local_94n.x * znssp->pos.x + local_84) / local_94n.y;
					if (znssp->zxnear.findflag == 0 || fabs(local_88 - znssp->pos.y) < fabs(znssp->zxnear.onpos - znssp->pos.y))
					{
						local_8g = 1;
						znssp->zxnear.findflag = 1;
						znssp->zxnear.objatt = local_10l;
						FUN_004f67b0(&local_94n);
						znssp->zxnear.onpos = local_88;
						znssp->zxnear.normal = local_94n;
						znssp->zxnear.angz = -((int)(atan2((double)local_94n.x, (double)local_94n.y) * 65536.0 / 6.283184));
						znssp->zxnear.angx = (long)(asin((double)local_94n.z) * 65536.0 / 6.283184);
					}
				} while (0);
			}
			local_18o = local_18o->before;
		}
	}
	return local_8g;
}

// FUNCTION: SADX 0x004f89d0
float FUN_004f89d0(float *param_1, float *param_2)
{
	float local_8g;
	float local_cj;
	float local_10;

	local_8g = *param_1 - *param_2;
	param_2 = param_2 + 1;
	param_1 = param_1 + 1;
	local_cj = *param_1 - *param_2;
	param_2 = param_2 + 1;
	param_1 = param_1 + 1;
	local_10 = *param_1 - *param_2;
	return local_8g * local_8g + local_cj * local_cj + local_10 * local_10;
}

// FUNCTION: SADX 0x004f8a50
long CL_ColPolCheckZxShadow(struct zxsdwstr *zssp, struct obj *obp, unsigned long ulattr)
{
	struct xssunit *local_50;
	struct NJS_POINT3 op;
	float local_3cq;
	float local_38g;
	float local_34l;
	float local_30j;
	float local_2cg;
	struct NJS_POINT3 *local_28;
	struct NJS_POINT3 *local_24;
	struct NJS_POINT3 *local_20;
	int local_1c;
	struct CL_ObjInfo *local_18;
	struct CL_PolyInfo *local_14;
	long local_10;
	long local_ci;
	int local_8g;

	local_8g = 0;
	zssp->lower.findflag = 0;
	zssp->upper.findflag = 0;
	zssp->lower.onpos = zssp->pos.y + 220.0f;
	zssp->upper.onpos = zssp->pos.y - 220.0f;
	local_1c = 0;
	for (local_18 = ds_link_b_class_0; local_18 != 0; local_18 = local_18->next)
	{
		if (local_18->objptr == obp)
		{
			local_1c = 1;
			break;
		}
	}
	if (local_1c == 0)
	{
		return 0;
	}
	local_10 = local_18->pri_nmb;
	local_14 = local_18->pri_start;
	for (local_ci = local_18->objatt; local_14 != 0; local_14 = local_14->next)
	{
		if ((local_14->vrt[0].x - zssp->pos.x) * (local_14->vrt[0].x - zssp->pos.x) + (local_14->vrt[0].y - zssp->pos.y) * (local_14->vrt[0].y - zssp->pos.y) + (local_14->vrt[0].z - zssp->pos.z) * (local_14->vrt[0].z - zssp->pos.z) > 48400.0f)
		{
			continue;
		}
		local_28 = local_14->vrt;
		local_24 = &local_14->vrt[1];
		local_20 = &local_14->vrt[2];
		do
		{
			local_30j = (local_24->z - local_28->z) * (zssp->pos.x - local_28->x) - (local_24->x - local_28->x) * (zssp->pos.z - local_28->z);
			local_2cg = (local_20->z - local_24->z) * (zssp->pos.x - local_24->x) - (local_20->x - local_24->x) * (zssp->pos.z - local_24->z);
			local_34l = (local_28->z - local_20->z) * (zssp->pos.x - local_20->x) - (local_28->x - local_20->x) * (zssp->pos.z - local_20->z);
			if (local_30j * local_2cg < 0.0f || local_2cg * local_34l < 0.0f || local_34l * local_30j < 0.0f)
			{
				break;
			}
			FUN_004f65f0(local_28, local_24, local_20, &op);
			if (op.y * op.y < 0.0001f)
			{
				break;
			}
			local_38g = -(op.x * local_28->x + op.y * local_28->y + op.z * local_28->z);
			local_3cq = -(op.z * zssp->pos.z + op.x * zssp->pos.x + local_38g) / op.y;
			local_50 = 0;
			if (local_3cq < zssp->pos.y)
			{
				if (zssp->lower.findflag == 0 || local_3cq > zssp->lower.onpos)
				{
					local_50 = &zssp->lower;
				}
			}
			else if (zssp->upper.findflag == 0 || local_3cq < zssp->upper.onpos)
			{
				local_50 = &zssp->upper;
			}
			if (local_50 == 0)
			{
				break;
			}
			FUN_004f67b0(&op);
			local_8g = 1;
			local_50->findflag = 1;
			local_50->objatt = local_ci;
			local_50->onpos = local_3cq;
			local_50->normal = op;
			local_50->angz = -((int)(atan2((double)op.x, (double)op.y) * 65536.0 / 6.283184));
			local_50->angx = (long)(asin((double)op.z) * 65536.0 / 6.283184);
		} while (0);
	}
	return local_8g;
}

// FUNCTION: SADX 0x004f8e10
long CL_ColPolCheckXyYzZxShadow(struct xyyzzxsdwstr *xyzssp, struct obj *obp, unsigned long ulattr)
{
	struct xssunit *local_a0j;
	struct NJS_POINT3 local_9ci;
	float local_90h;
	float local_8cl;
	float local_88;
	float local_84;
	float local_80;
	struct xssunit *local_7cu;
	struct NJS_POINT3 local_78r;
	float local_6cn;
	float local_68k;
	float local_64v;
	float local_60m;
	float local_5c;
	struct xssunit *local_58p;
	struct NJS_POINT3 local_54i;
	float local_44;
	float local_40;
	float local_3cl;
	float local_38i;
	float local_34m;
	struct NJS_POINT3 *local_30g;
	struct NJS_POINT3 *local_2c;
	struct NJS_POINT3 *local_28g;
	int local_24g;
	struct CL_ObjInfo *local_20r;
	struct xssunit *local_1cm;
	int local_18;
	struct CL_PolyInfo *local_14;
	long local_10;
	long local_ci;
	int local_8g;

	local_8g = 0;
	local_18 = 6;
	for (local_1cm = xyzssp->hit; local_18 > 0; local_18--, local_1cm++)
	{
		local_1cm->findflag = 0;
	}
	xyzssp->hit[0].onpos = xyzssp->pos.x + 220.0f;
	xyzssp->hit[1].onpos = xyzssp->pos.x - 220.0f;
	xyzssp->hit[2].onpos = xyzssp->pos.y + 220.0f;
	xyzssp->hit[3].onpos = xyzssp->pos.y - 220.0f;
	xyzssp->hit[4].onpos = xyzssp->pos.z + 220.0f;
	xyzssp->hit[5].onpos = xyzssp->pos.z - 220.0f;
	local_24g = 0;
	for (local_20r = ds_link_b_class_0; local_20r != 0; local_20r = local_20r->next)
	{
		if (local_20r->objptr == obp)
		{
			local_24g = 1;
			break;
		}
	}
	if (local_24g == 0)
	{
		return 0;
	}
	local_10 = local_20r->pri_nmb;
	local_14 = local_20r->pri_start;
	for (local_ci = local_20r->objatt; local_14 != 0; local_14 = local_14->next)
	{
		if ((local_14->vrt[0].x - xyzssp->pos.x) * (local_14->vrt[0].x - xyzssp->pos.x) + (local_14->vrt[0].y - xyzssp->pos.y) * (local_14->vrt[0].y - xyzssp->pos.y) + (local_14->vrt[0].z - xyzssp->pos.z) * (local_14->vrt[0].z - xyzssp->pos.z) > 48400.0f)
		{
			continue;
		}
		local_30g = local_14->vrt;
		local_2c = &local_14->vrt[1];
		local_28g = &local_14->vrt[2];
		do
		{
			local_38i = (local_2c->x - local_30g->x) * (xyzssp->pos.y - local_30g->y) - (local_2c->y - local_30g->y) * (xyzssp->pos.x - local_30g->x);
			local_34m = (local_28g->x - local_2c->x) * (xyzssp->pos.y - local_2c->y) - (local_28g->y - local_2c->y) * (xyzssp->pos.x - local_2c->x);
			local_3cl = (local_30g->x - local_28g->x) * (xyzssp->pos.y - local_28g->y) - (local_30g->y - local_28g->y) * (xyzssp->pos.x - local_28g->x);
			if (local_38i * local_34m < 0.0f || local_34m * local_3cl < 0.0f || local_3cl * local_38i < 0.0f)
			{
				break;
			}
			FUN_004f65f0(local_30g, local_2c, local_28g, &local_54i);
			local_40 = -(local_54i.x * local_30g->x + local_54i.y * local_30g->y + local_54i.z * local_30g->z);
			if (local_54i.z * local_54i.z < 0.0001f)
			{
				break;
			}
			else
			{
				local_44 = -(local_54i.x * xyzssp->pos.x + local_54i.y * xyzssp->pos.y + local_40) / local_54i.z;
			}
			local_58p = 0;
			if (local_44 < xyzssp->pos.z)
			{
				if (xyzssp->hit[4].findflag == 0 || local_44 > xyzssp->hit[4].onpos)
				{
					local_58p = &xyzssp->hit[4];
				}
			}
			else if (xyzssp->hit[5].findflag == 0 || local_44 < xyzssp->hit[5].onpos)
			{
				local_58p = &xyzssp->hit[5];
			}
			if (local_58p == 0)
			{
				break;
			}
			FUN_004f67b0(&local_54i);
			local_8g = 1;
			local_58p->findflag = 1;
			local_58p->objatt = local_ci;
			local_58p->onpos = local_44;
			local_58p->normal = local_54i;
			local_58p->angz = -((int)(atan2((double)local_54i.x, (double)local_54i.y) * 65536.0 / 6.283184));
			local_58p->angx = (long)(asin((double)local_54i.z) * 65536.0 / 6.283184);
		} while (0);
		do
		{
			local_60m = (local_2c->y - local_30g->y) * (xyzssp->pos.z - local_30g->z) - (local_2c->z - local_30g->z) * (xyzssp->pos.y - local_30g->y);
			local_5c = (local_28g->y - local_2c->y) * (xyzssp->pos.z - local_2c->z) - (local_28g->z - local_2c->z) * (xyzssp->pos.y - local_2c->y);
			local_64v = (local_30g->y - local_28g->y) * (xyzssp->pos.z - local_28g->z) - (local_30g->z - local_28g->z) * (xyzssp->pos.y - local_28g->y);
			if (local_60m * local_5c < 0.0f || local_5c * local_64v < 0.0f || local_64v * local_60m < 0.0f)
			{
				break;
			}
			FUN_004f65f0(local_30g, local_2c, local_28g, &local_78r);
			local_68k = -(local_78r.x * local_30g->x + local_78r.y * local_30g->y + local_78r.z * local_30g->z);
			if (local_78r.x * local_78r.x < 0.0001f)
			{
				break;
			}
			else
			{
				local_6cn = -(local_78r.y * xyzssp->pos.y + local_78r.z * xyzssp->pos.z + local_68k) / local_78r.x;
			}
			local_7cu = 0;
			if (local_6cn < xyzssp->pos.x)
			{
				if (xyzssp->hit[0].findflag == 0 || local_6cn > xyzssp->hit[0].onpos)
				{
					local_7cu = xyzssp->hit;
				}
			}
			else if (xyzssp->hit[1].findflag == 0 || local_6cn < xyzssp->hit[1].onpos)
			{
				local_7cu = &xyzssp->hit[1];
			}
			if (local_7cu == 0)
			{
				break;
			}
			FUN_004f67b0(&local_78r);
			local_8g = 1;
			local_7cu->findflag = 1;
			local_7cu->objatt = local_ci;
			local_7cu->onpos = local_6cn;
			local_7cu->normal = local_78r;
			local_7cu->angz = -((int)(atan2((double)local_78r.x, (double)local_78r.y) * 65536.0 / 6.283184));
			local_7cu->angx = (long)(asin((double)local_78r.z) * 65536.0 / 6.283184);
		} while (0);
		do
		{
			local_84 = (local_2c->z - local_30g->z) * (xyzssp->pos.x - local_30g->x) - (local_2c->x - local_30g->x) * (xyzssp->pos.z - local_30g->z);
			local_80 = (local_28g->z - local_2c->z) * (xyzssp->pos.x - local_2c->x) - (local_28g->x - local_2c->x) * (xyzssp->pos.z - local_2c->z);
			local_88 = (local_30g->z - local_28g->z) * (xyzssp->pos.x - local_28g->x) - (local_30g->x - local_28g->x) * (xyzssp->pos.z - local_28g->z);
			if (local_84 * local_80 < 0.0f || local_80 * local_88 < 0.0f || local_88 * local_84 < 0.0f)
			{
				break;
			}
			FUN_004f65f0(local_30g, local_2c, local_28g, &local_9ci);
			local_8cl = -(local_9ci.x * local_30g->x + local_9ci.y * local_30g->y + local_9ci.z * local_30g->z);
			if (local_9ci.y * local_9ci.y < 0.0001f)
			{
				break;
			}
			else
			{
				local_90h = -(local_9ci.z * xyzssp->pos.z + local_9ci.x * xyzssp->pos.x + local_8cl) / local_9ci.y;
			}
			local_a0j = 0;
			if (local_90h < xyzssp->pos.y)
			{
				if (xyzssp->hit[2].findflag == 0 || local_90h > xyzssp->hit[2].onpos)
				{
					local_a0j = &xyzssp->hit[2];
				}
			}
			else if (xyzssp->hit[3].findflag == 0 || local_90h < xyzssp->hit[3].onpos)
			{
				local_a0j = &xyzssp->hit[3];
			}
			if (local_a0j == 0)
			{
				break;
			}
			FUN_004f67b0(&local_9ci);
			local_8g = 1;
			local_a0j->findflag = 1;
			local_a0j->objatt = local_ci;
			local_a0j->onpos = local_90h;
			local_a0j->normal = local_9ci;
			local_a0j->angz = -((int)(atan2((double)local_9ci.x, (double)local_9ci.y) * 65536.0 / 6.283184));
			local_a0j->angx = (long)(asin((double)local_9ci.z) * 65536.0 / 6.283184);
		} while (0);
	}
	return local_8g;
}

// FUNCTION: SADX 0x004f9790
long CL_ColPolCheckTouchRe(struct csts *ctp, struct obj *chkobj, unsigned long ulattr)
{
	float local_17cm;
	int local_178i;
	struct coliparapool *local_174l;
	struct coliparapool *local_170i;
	int local_16ch;
	int local_168o;
	float local_164j;
	long local_160p;
	struct NJS_POINT3 local_15cr;
	struct NJS_POINT3 local_150y;
	struct coliparapool cpp;
	struct NJS_POINT3 local_ech;
	struct NJS_POINT3 local_e0l;
	int local_d4i;
	struct NJS_POINT3 local_d0m;
	struct NJS_POINT3 local_c4z;
	float local_b8;
	struct Angle3 local_b4;
	float local_a8i;
	float local_a4z;
	float local_a0g;
	float local_9cl;
	float local_98m;
	float *local_94p;
	float local_90l;
	float *local_8cq;
	float local_88p;
	float *local_84h;
	float local_80n;
	float local_7co;
	struct NJS_POINT3 local_78h;
	struct NJS_POINT3 local_6cl;
	unsigned int local_60;
	float local_5cm;
	struct NJS_POINT3 local_58g;
	struct NJS_POINT3 local_4cj;
	struct NJS_POINT3 local_40h;
	struct NJS_POINT3 local_34h;
	int local_24k;
	struct CL_ObjInfo *local_20g;
	struct obj *local_1cp;
	struct tpolyunit *local_18o;
	float local_14s;
	long local_10l;
	float local_ci;
	struct CL_PolyInfo **local_8g;

	if (ctp->radius <= 0.0f)
	{
		return 0;
	}
	DAT_05bb00cc = 0;
	local_14s = njScalor(&ctp->spd);
	local_ci = ctp->radius * 0.5f;
	local_18o = cl_tpulist;
	local_1cp = chkobj;
	local_24k = 0;
	for (local_20g = ds_link_b_class_0; local_20g != 0; local_20g = local_20g->next)
	{
		if (local_20g->objptr == local_1cp)
		{
			local_24k = 1;
			break;
		}
	}
	if (local_24k == 0)
	{
		return 0;
	}
	local_10l = local_20g->pni_nmb;
	for (local_8g = local_20g->pni_start; local_10l > 0; local_10l--, local_8g++)
	{
		local_58g.z = 0.0f;
		local_58g.y = local_58g.z;
		local_58g.x = local_58g.y;
		local_8cq = &(*local_8g)->vrt[0].x;
		local_84h = &(*local_8g)->vrt[1].x;
		local_94p = &(*local_8g)->vrt[2].x;
		local_98m = *local_8cq;
		local_8cq++;
		local_7co = *local_8cq;
		local_8cq++;
		local_90l = *local_8cq;
		local_8cq++;
		local_8cq -= 3;
		local_88p = *local_84h;
		local_84h++;
		local_80n = *local_84h;
		local_84h++;
		local_9cl = *local_84h;
		local_84h++;
		local_84h -= 3;
		local_88p -= local_98m;
		local_80n -= local_7co;
		local_9cl -= local_90l;
		local_84h = &local_4cj.x;
		local_84h += 3;
		local_84h--;
		*local_84h = local_9cl;
		local_84h--;
		*local_84h = local_80n;
		local_84h--;
		*local_84h = local_88p;
		local_88p = *local_94p;
		local_94p++;
		local_80n = *local_94p;
		local_94p++;
		local_9cl = *local_94p;
		local_94p++;
		local_94p -= 3;
		local_88p -= local_98m;
		local_80n -= local_7co;
		local_9cl -= local_90l;
		local_94p = &local_40h.x;
		local_94p += 3;
		local_94p--;
		*local_94p = local_9cl;
		local_94p--;
		*local_94p = local_80n;
		local_94p--;
		*local_94p = local_88p;
		local_78h.x = ctp->pos.x - local_98m;
		local_78h.y = ctp->pos.y - local_7co;
		local_78h.z = ctp->pos.z - local_90l;
		local_34h = ctp->spd;
		local_a8i = (local_58g.x + local_4cj.x + local_40h.x) / 3.0f;
		local_a4z = (local_58g.y + local_4cj.y + local_40h.y) / 3.0f;
		local_a0g = (local_58g.z + local_4cj.z + local_40h.z) / 3.0f;
		local_58g.x -= local_a8i;
		local_58g.y -= local_a4z;
		local_58g.z -= local_a0g;
		local_4cj.x -= local_a8i;
		local_4cj.y -= local_a4z;
		local_4cj.z -= local_a0g;
		local_40h.x -= local_a8i;
		local_40h.y -= local_a4z;
		local_40h.z -= local_a0g;
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		FUN_0067d2d0(0, 1.04f, 1.04f, 1.04f);
		njCalcPoint(0, &local_58g, &local_58g);
		njCalcPoint(0, &local_4cj, &local_4cj);
		njCalcPoint(0, &local_40h, &local_40h);
		local_58g.x += local_a8i;
		local_58g.y += local_a4z;
		local_58g.z += local_a0g;
		local_4cj.x += local_a8i;
		local_4cj.y += local_a4z;
		local_4cj.z += local_a0g;
		local_40h.x += local_a8i;
		local_40h.y += local_a4z;
		local_40h.z += local_a0g;
		njPopMatrix(1);
		njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
		FUN_004f65f0(&local_58g, &local_4cj, &local_40h, &local_6cl);
		FUN_004f67b0(&local_6cl);
		PGetAngleXZFromNormal(local_6cl.x, local_6cl.y, local_6cl.z, &local_b4.z, &local_b4.y);
		if (-local_b4.z != 0)
		{
			njRotateX(0, (unsigned short)-local_b4.z);
		}
		if (-local_b4.y != 0)
		{
			njRotateZ(0, (unsigned short)-local_b4.y);
		}
		njCalcPoint(0, &local_4cj, &local_4cj);
		njCalcPoint(0, &local_40h, &local_40h);
		njCalcPoint(0, &local_78h, &local_78h);
		njCalcPoint(0, &local_34h, &local_34h);
		local_5cm = ctp->radius;
		if ((local_60 = (*local_8g)->polatflg & 0x800000) != 0 && local_78h.y < 0.0f)
		{
			local_5cm *= -1.0f;
		}
		local_b4.x = 0;
		local_d0m = local_34h;
		FUN_004f6700(&local_d0m);
		local_d0m.x *= local_ci;
		local_d0m.y *= local_ci;
		local_d0m.z *= local_ci;
		local_c4z = local_78h;
		for (local_b8 = 0.0f; ; local_c4z.x += local_d0m.x, local_c4z.y += local_d0m.y, local_c4z.z += local_d0m.z, local_b8 += local_ci)
		{
			local_d4i = 1;
			if (local_b8 >= local_14s)
			{
				local_c4z = local_78h;
				local_c4z.x = local_78h.x + local_34h.x;
				local_c4z.y = local_78h.y + local_34h.y;
				local_c4z.z = local_78h.z + local_34h.z;
				local_d4i = 0;
			}
			if ((float)fabsf((double)local_c4z.y) <= ctp->radius)
			{
				local_e0l.z = (local_4cj.z - local_58g.z) * (local_c4z.x - local_58g.x) - (local_4cj.x - local_58g.x) * (local_c4z.z - local_58g.z);
				local_e0l.x = (local_40h.z - local_4cj.z) * (local_c4z.x - local_4cj.x) - (local_40h.x - local_4cj.x) * (local_c4z.z - local_4cj.z);
				local_e0l.y = (local_58g.z - local_40h.z) * (local_c4z.x - local_40h.x) - (local_58g.x - local_40h.x) * (local_c4z.z - local_40h.z);
				if (local_e0l.z * local_e0l.x >= 0.0f && local_e0l.x * local_e0l.y >= 0.0f && local_e0l.y * local_e0l.z >= 0.0f)
				{
					local_b4.x = 1;
					break;
				}
			}
			if (local_d4i == 0)
			{
				break;
			}
		}
		if (local_b4.x != 0)
		{
			cpp.distchk = local_78h.y;
			cpp.distnxt = local_78h.y + local_34h.y;
			cpp.paras.normal = local_6cl;
			if (local_60 != 0)
			{
				if (local_78h.y >= 0.0f)
				{
					cpp.paras.normal2 = local_6cl;
				}
				else
				{
					cpp.paras.normal2.x = -local_6cl.x;
					cpp.paras.normal2.y = -local_6cl.y;
					cpp.paras.normal2.z = -local_6cl.z;
				}
			}
			else
			{
				cpp.paras.normal2 = local_6cl;
			}
			cpp.paras.angz = -((int)(atan2((double)cpp.paras.normal2.x, (double)cpp.paras.normal2.y) * 65536.0 / 6.283184));
			cpp.paras.angx = (long)(asin((double)cpp.paras.normal2.z) * 65536.0 / 6.283184);
			njInvertMatrix(0);
			local_ech.x = local_78h.x;
			local_ech.y = 0.0f;
			local_ech.z = local_78h.z;
			njCalcPoint(0, &local_ech, &local_150y);
			cpp.paras.onpoly.x = local_150y.x + (*local_8g)->vrt[0].x;
			cpp.paras.onpoly.y = local_150y.y + (*local_8g)->vrt[0].y;
			cpp.paras.onpoly.z = local_150y.z + (*local_8g)->vrt[0].z;
			local_ech.y = local_5cm;
			njCalcPoint(0, &local_ech, &local_150y);
			cpp.paras.pshbk.x = local_150y.x + (*local_8g)->vrt[0].x;
			cpp.paras.pshbk.y = local_150y.y + (*local_8g)->vrt[0].y;
			cpp.paras.pshbk.z = local_150y.z + (*local_8g)->vrt[0].z;
			local_15cr = local_34h;
			if (local_60 != 0)
			{
				if (local_78h.y * local_34h.y < 0.0f)
				{
					local_15cr.y = -local_34h.y;
				}
			}
			else if (local_5cm * local_34h.y < 0.0f)
			{
				local_15cr.y = -local_34h.y;
			}
			local_15cr.x = local_34h.x;
			local_15cr.y = 0.0f;
			local_15cr.z = local_34h.z;
			njCalcPoint(0, &local_15cr, &local_150y);
			cpp.paras.anaspdh = local_150y;
			local_15cr.x = 0.0f;
			local_15cr.y = local_34h.y;
			local_15cr.z = 0.0f;
			njCalcPoint(0, &local_15cr, &local_150y);
			cpp.paras.anaspdv = local_150y;
			local_18o->pi = **local_8g;
			local_18o->cpp = cpp;
			local_18o++;
			DAT_05bb00cc++;
			if (DAT_05bb00cc == 0x10)
			{
				break;
			}
		}
		njPopMatrix(1);
	}
	if (DAT_05bb00cc < 1)
	{
		return 0;
	}
	local_160p = 0;
	local_164j = cl_tpulist[0].cpp.distnxt;
	local_168o = 1;
	for (local_18o = &cl_tpulist[1]; local_168o < DAT_05bb00cc; local_168o++, local_18o++)
	{
		if (local_18o->cpp.distnxt < local_164j)
		{
			local_164j = local_18o->cpp.distnxt;
			local_160p = local_168o;
		}
	}
	local_16ch = DAT_05bb00cc;
	local_18o = cl_tpulist;
	for (local_170i = colihitdat; local_16ch > 0; local_16ch--, local_18o++, local_170i++)
	{
		*local_170i = local_18o->cpp;
	}
	ctp->find_count = DAT_05bb00cc;
	ctp->selected_nmb = (short)local_160p;
	local_174l = &cl_tpulist[local_160p].cpp;
	ctp->angx = local_174l->paras.angx;
	ctp->angz = local_174l->paras.angz;
	ctp->normal = local_174l->paras.normal;
	ctp->normal2 = local_174l->paras.normal2;
	ctp->anaspdh = local_174l->paras.anaspdh;
	ctp->anaspdv = local_174l->paras.anaspdv;
	if (DAT_05bb00cc == 1)
	{
		ctp->onpoly = local_174l->paras.onpoly;
		ctp->pshbk = local_174l->paras.pshbk;
	}
	else
	{
		local_18o = cl_tpulist;
		ctp->onpoly = local_18o->cpp.paras.onpoly;
		ctp->pshbk = local_18o->cpp.paras.pshbk;
		local_18o++;
		for (local_178i = DAT_05bb00cc - 1; local_178i > 0; local_178i--, local_18o++)
		{
			ctp->onpoly.x += local_18o->cpp.paras.onpoly.x;
			ctp->onpoly.y += local_18o->cpp.paras.onpoly.y;
			ctp->onpoly.z += local_18o->cpp.paras.onpoly.z;
			ctp->pshbk.x += local_18o->cpp.paras.pshbk.x;
			ctp->pshbk.y += local_18o->cpp.paras.pshbk.y;
			ctp->pshbk.z += local_18o->cpp.paras.pshbk.z;
		}
		local_17cm = 1.0f / DAT_05bb00cc;
		ctp->onpoly.x *= local_17cm;
		ctp->onpoly.y *= local_17cm;
		ctp->onpoly.z *= local_17cm;
		ctp->pshbk.x *= local_17cm;
		ctp->pshbk.y *= local_17cm;
		ctp->pshbk.z *= local_17cm;
	}
	return 1;
}

// FUNCTION: SADX 0x004fa6e0
long CL_ColPolBeamHit(struct beamhitstr *bhsp)
{
	struct NJS_POINT3 local_d8k;
	float local_ccn;
	struct NJS_POINT3 local_c8;
	struct NJS_POINT3 local_bco;
	struct NJS_POINT3 local_b0g;
	float local_a4y;
	struct NJS_POINT3 local_a0t;
	struct NJS_POINT3 local_94w;
	struct NJS_POINT3 local_88g;
	struct NJS_POINT3 local_7cz;
	struct NJS_POINT3 local_70;
	struct NJS_POINT3 local_64s;
	struct NJS_POINT3 local_58p;
	struct NJS_POINT3 local_4cq;
	struct NJS_POINT3 local_40;
	float *local_30g;
	float *local_2c;
	float *local_28g;
	int local_24g;
	struct CL_ObjInfo *local_20r;
	struct CL_PolyInfo *local_1cm;
	long local_18;
	int local_14;
	float local_10;
	struct _OBJ_LANDCOLL *local_ci;
	int local_8g;

	local_8g = 0;
	bhsp->hitinfo.findflag = 0;
	if (bhsp->reach < 0.01f || bhsp->reach > 400.0f)
	{
		bhsp->reach = 400.0f;
	}
	local_10 = bhsp->reach + 220.0f;
	local_10 *= local_10;
	ListGroundForCollision(bhsp->pos.x, bhsp->pos.y, bhsp->pos.z, bhsp->reach);
	local_14 = numLandCollList;
	for (local_ci = LandCollList; local_14 > 0; local_14--, local_ci++)
	{
		local_24g = 0;
		for (local_20r = ds_link_b_class_0; local_20r != 0; local_20r = local_20r->next)
		{
			if (local_20r->objptr == local_ci->pObject)
			{
				local_24g = 1;
				break;
			}
		}
		if (local_24g == 0)
		{
			continue;
		}
		local_18 = local_20r->pri_nmb;
		for (local_1cm = local_20r->pri_start; local_1cm != 0; local_1cm = local_1cm->next)
		{
			local_30g = &local_1cm->vrt[0].x;
			local_2c = &local_1cm->vrt[1].x;
			local_28g = &local_1cm->vrt[2].x;
			local_4cq.x = *local_30g - bhsp->pos.x;
			local_4cq.y = local_30g[1] - bhsp->pos.y;
			local_4cq.z = local_30g[2] - bhsp->pos.z;
			local_40.x = *local_2c - bhsp->pos.x;
			local_40.y = local_2c[1] - bhsp->pos.y;
			local_40.z = local_2c[2] - bhsp->pos.z;
			local_58p.x = *local_28g - bhsp->pos.x;
			local_58p.y = local_28g[1] - bhsp->pos.y;
			local_58p.z = local_28g[2] - bhsp->pos.z;
			if (local_4cq.x * bhsp->vec.x + local_4cq.y * bhsp->vec.y + local_4cq.z * bhsp->vec.z < 0.0f && local_40.x * bhsp->vec.x + local_40.y * bhsp->vec.y + local_40.z * bhsp->vec.z < 0.0f && local_58p.x * bhsp->vec.x + local_58p.y * bhsp->vec.y + local_58p.z * bhsp->vec.z < 0.0f)
			{
				continue;
			}
			local_7cz.z = 0.0f;
			local_7cz.y = local_7cz.z;
			local_7cz.x = local_7cz.y;
			local_70 = *(struct NJS_POINT3 *)local_2c;
			local_64s = *(struct NJS_POINT3 *)local_28g;
			local_70.x -= *local_30g;
			local_64s.x -= *local_30g;
			local_70.y -= local_30g[1];
			local_64s.y -= local_30g[1];
			local_70.z -= local_30g[2];
			local_64s.z -= local_30g[2];
			local_88g.x = bhsp->pos.x - *local_30g;
			local_88g.y = bhsp->pos.y - local_30g[1];
			local_88g.z = bhsp->pos.z - local_30g[2];
			local_a0t = bhsp->vec;
			FUN_004f65f0(&local_7cz, &local_70, &local_64s, &local_94w);
			if ((local_1cm->polatflg & 0x800000) == 0 && local_94w.x * local_a0t.x + local_94w.y * local_a0t.y + local_94w.z * local_a0t.z > -0.01f)
			{
				continue;
			}
			FUN_004f67b0(&local_94w);
			local_a4y = local_94w.x * local_88g.x + local_94w.y * local_88g.y + local_94w.z * local_88g.z;
			local_a4y *= local_a4y;
			if (local_a4y > local_10)
			{
				continue;
			}
			njPushMatrix((NJS_MATRIX *)_nj_unit_matrix_);
			do
			{
				if ((unsigned short)-((int)(acos((double)local_94w.y) * 65536.0 / 6.283184)) != 0)
				{
					njRotateX(0, (unsigned short)-((int)(acos((double)local_94w.y) * 65536.0 / 6.283184)));
				}
				if ((unsigned short)-((int)(atan2((double)local_94w.x, (double)local_94w.z) * 65536.0 / 6.283184)) != 0)
				{
					njRotateY(0, (unsigned short)-((int)(atan2((double)local_94w.x, (double)local_94w.z) * 65536.0 / 6.283184)));
				}
				njCalcPoint(0, &local_70, &local_b0g);
				local_70 = local_b0g;
				njCalcPoint(0, &local_64s, &local_b0g);
				local_64s = local_b0g;
				njCalcPoint(0, &local_88g, &local_b0g);
				local_88g = local_b0g;
				njCalcPoint(0, &local_a0t, &local_b0g);
				local_a0t = local_b0g;
				if (local_88g.y >= 0.0f)
				{
					if (local_a0t.y > -0.01f)
					{
						break;
					}
				}
				else if (local_a0t.y < 0.01f)
				{
					break;
				}
				local_bco.x = -(local_a0t.x * local_88g.y / local_a0t.y) + local_88g.x;
				local_bco.z = -(local_a0t.z * local_88g.y / local_a0t.y) + local_88g.z;
				local_bco.y = 0.0f;
				local_c8.z = (local_70.z - local_7cz.z) * (local_bco.x - local_7cz.x) - (local_70.x - local_7cz.x) * (local_bco.z - local_7cz.z);
				local_c8.x = (local_64s.z - local_70.z) * (local_bco.x - local_70.x) - (local_64s.x - local_70.x) * (local_bco.z - local_70.z);
				local_c8.y = (local_7cz.z - local_64s.z) * (local_bco.x - local_64s.x) - (local_7cz.x - local_64s.x) * (local_bco.z - local_64s.z);
				if (local_c8.z * local_c8.x < 0.0f || local_c8.x * local_c8.y < 0.0f || local_c8.y * local_c8.z < 0.0f)
				{
					break;
				}
				local_ccn = njSqrt((local_88g.x - local_bco.x) * (local_88g.x - local_bco.x) + (local_88g.y - local_bco.y) * (local_88g.y - local_bco.y) + (local_88g.z - local_bco.z) * (local_88g.z - local_bco.z));
				if (local_ccn > bhsp->reach)
				{
					break;
				}
				njInvertMatrix(0);
				njCalcPoint(0, &local_bco, &local_d8k);
				local_bco.x = local_d8k.x + *local_30g;
				local_bco.y = local_d8k.y + local_30g[1];
				local_bco.z = local_d8k.z + local_30g[2];
				if (local_8g == 0 || bhsp->dist > local_ccn)
				{
					local_8g = 1;
					bhsp->dist = local_ccn;
					bhsp->hitpos = local_bco;
					bhsp->hitinfo.findflag = 1;
					bhsp->hitinfo.objatt = local_ci->slAttribute;
					bhsp->hitinfo.angx = (long)(asin((double)local_94w.z) * 65536.0 / 6.283184);
					bhsp->hitinfo.angz = -((int)(atan2((double)local_94w.x, (double)local_94w.y) * 65536.0 / 6.283184));
					bhsp->hitinfo.normal = local_94w;
					local_10 = bhsp->reach + 220.0f;
					local_10 *= local_10;
				}
			} while (0);
			njPopMatrix(1);
		}
	}
	return local_8g;
}

// STUB: SADX 0x004fafe0
long CL_ColPolCFPolygon(struct zxsdwstr *zss, float rad)
{
	return (long)0;
}

// FUNCTION: SADX 0x004fb150
void FUN_004fb150(struct NJS_POINT3 *param_1, struct NJS_POINT3 *param_2, struct NJS_POINT3 *param_3, struct NJS_POINT3 *param_4)
{
	float *local_28;
	float local_24;
	float local_20;
	float local_1c;
	float local_18;
	float *local_14;
	float *local_10;
	float local_ci;
	float local_8g;

	local_14 = &param_1->x;
	local_10 = &param_2->x;
	local_28 = &param_3->x;
	local_18 = *local_14;
	local_14++;
	local_ci = *local_14;
	local_14++;
	local_24 = *local_14;
	local_14++;
	local_20 = *local_10 - local_18;
	local_10++;
	local_8g = *local_10 - local_ci;
	local_10++;
	local_1c = *local_10 - local_24;
	local_10++;
	local_18 -= *local_28;
	local_28++;
	local_ci -= *local_28;
	local_28++;
	local_24 -= *local_28;
	local_28++;
	param_4->x = local_ci * local_1c - local_24 * local_8g;
	param_4->y = local_24 * local_20 - local_18 * local_1c;
	param_4->z = local_18 * local_8g - local_ci * local_20;
}

// FUNCTION: SADX 0x004fb260
float DistanceP2SegL(struct NJS_POINT3 *p, struct NJS_POINT3 *sl0, struct NJS_POINT3 *sl1, struct NJS_POINT3 *cp)
{
	float local_2cg;
	float local_28;
	struct NJS_LINE ln;
	float local_8g;

	if (GetInnerProduct(sl0, sl1, p) < 0.0f)
	{
		if (cp != 0)
		{
			*cp = *sl0;
		}
		return njSqrt((p->x - sl0->x) * (p->x - sl0->x) + (p->y - sl0->y) * (p->y - sl0->y) + (p->z - sl0->z) * (p->z - sl0->z));
	}
	if (GetInnerProduct(sl1, sl0, p) < 0.0f)
	{
		if (cp != 0)
		{
			*cp = *sl1;
		}
		return njSqrt((p->x - sl1->x) * (p->x - sl1->x) + (p->y - sl1->y) * (p->y - sl1->y) + (p->z - sl1->z) * (p->z - sl1->z));
	}
	local_2cg = sl0->x;
	local_28 = sl0->y;
	local_8g = sl0->z;
	ln.px = local_2cg;
	ln.py = local_28;
	ln.pz = local_8g;
	ln.vx = sl1->x - local_2cg;
	ln.vy = sl1->y - local_28;
	ln.vz = sl1->z - local_8g;
	return njDistanceP2L(p, &ln, cp);
}

// FUNCTION: SADX 0x004fb430
__inline float GetInnerProduct(struct NJS_POINT3 *p0, struct NJS_POINT3 *p1, struct NJS_POINT3 *p2)
{
	struct NJS_POINT3 v0;
	struct NJS_POINT3 v1;

	v0.x = p1->x - p0->x;
	v0.y = p1->y - p0->y;
	v0.z = p1->z - p0->z;
	v1.x = p2->x - p0->x;
	v1.y = p2->y - p0->y;
	v1.z = p2->z - p0->z;
	return njInnerProduct(&v0, &v1);
}

// FUNCTION: SADX 0x004fba70
void FUN_004fba70(float *param_1, float *param_2, float *param_3)
{
	param_3[0] = param_1[1] * param_2[2] - param_1[2] * param_2[1];
	param_3[1] = param_1[2] * param_2[0] - param_1[0] * param_2[2];
	param_3[2] = param_1[0] * param_2[1] - param_1[1] * param_2[0];
}

// FUNCTION: SADX 0x004fbad0
void GetAngleZXV(const struct NJS_POINT3 *vec, long *ang_x, long *ang_z)
{
	*ang_z = -(long)(atan2((double)vec->x, (double)vec->y) * 65536.0 / 6.283184);
	*ang_x = (long)(atan2((double)vec->z, (double)njSqrt(vec->x * vec->x + vec->y * vec->y)) * 65536.0 / 6.283184);
	return;
}

// FUNCTION: SADX 0x004fbb70
int FUN_004fbb70(struct SVPparams *param_1)
{
	long local_28;
	short *local_24;
	struct NJS_POINT3 *local_20;
	struct NJS_POINT3 *local_1c;
	long local_18;
	short *local_14;
	struct NJS_POINT3 *local_10;
	struct NJS_POINT3 *local_ci;
	int local_8g;

	local_8g = 0;
	switch (param_1->meshset)
	{
	case 0:
	case 0x4000:
		local_14 = param_1->vertnbp;
		local_ci = param_1->tmpmdlp->points;
		local_18 = param_1->angle_nb;
		for (local_10 = param_1->vtx_pos; local_18 > 0; local_18--, local_14++, local_10++)
		{
			*local_10 = local_ci[*local_14];
		}
		param_1->vertnbp = local_14;
		break;
	case 0x8000:
	case 0xc000:
		param_1->angle_nb = *param_1->vertnbp & 0x7fff;
		if ((*param_1->vertnbp & 0x8000) != 0)
		{
			local_8g = 1;
		}
		if (param_1->angle_nb > 0x400)
		{
			param_1->angle_nb = 0x400;
		}
		param_1->vertnbp++;
		local_24 = param_1->vertnbp;
		local_1c = param_1->tmpmdlp->points;
		local_28 = param_1->angle_nb;
		for (local_20 = param_1->vtx_pos; local_28 > 0; local_28--, local_24++, local_20++)
		{
			*local_20 = local_1c[*local_24];
		}
		param_1->vertnbp = local_24;
	}
	return local_8g;
}

// FUNCTION: SADX 0x004fbd10
int FUN_004fbd10(struct SVPparams *param_1, struct obj *param_2)
{
	float *local_48;
	struct NJS_POINT3 *local_44;
	float local_40;
	long local_3cl;
	short *local_38i;
	float *local_34m;
	float local_30g;
	float local_2c;
	float *local_28g;
	struct NJS_POINT3 *local_24g;
	float local_20r;
	long local_1cm;
	short *local_18;
	float *local_14;
	float local_10;
	float local_ci;
	int local_8g;

	local_8g = 0;
	switch (param_1->meshset)
	{
	case 0:
	case 0x4000:
		local_10 = param_2->pos[0];
		local_ci = param_2->pos[1];
		local_20r = param_2->pos[2];
		local_18 = param_1->vertnbp;
		local_24g = param_1->tmpmdlp->points;
		local_1cm = param_1->angle_nb;
		for (local_14 = &param_1->vtx_pos[0].x; local_1cm > 0; local_1cm--, local_18++, local_14 += 3)
		{
			local_28g = &(local_24g + *local_18)->x;
			*local_14 = *local_28g + local_10;
			local_28g++;
			local_14[1] = *local_28g + local_ci;
			local_28g++;
			local_14[2] = *local_28g + local_20r;
			local_28g++;
		}
		param_1->vertnbp = local_18;
		break;
	case 0x8000:
	case 0xc000:
		param_1->angle_nb = *param_1->vertnbp & 0x7fff;
		if ((*param_1->vertnbp & 0x8000) != 0)
		{
			local_8g = 1;
		}
		if (param_1->angle_nb > 0x400)
		{
			param_1->angle_nb = 0x400;
		}
		param_1->vertnbp++;
		local_30g = param_2->pos[0];
		local_2c = param_2->pos[1];
		local_40 = param_2->pos[2];
		local_38i = param_1->vertnbp;
		local_44 = param_1->tmpmdlp->points;
		local_3cl = param_1->angle_nb;
		for (local_34m = &param_1->vtx_pos[0].x; local_3cl > 0; local_3cl--, local_38i++, local_34m += 3)
		{
			local_48 = &(local_44 + *local_38i)->x;
			*local_34m = *local_48 + local_30g;
			local_48++;
			local_34m[1] = *local_48 + local_2c;
			local_48++;
			local_34m[2] = *local_48 + local_40;
			local_48++;
		}
		param_1->vertnbp = local_38i;
	}
	return local_8g;
}

// FUNCTION: SADX 0x004fc6b0
long GetZxShadowOnFDPolygon(struct zxsdwstr *carry, struct obj *object)
{
	struct xssunit *local_3094p;
	struct NJS_POINT3 op;
	float local_3084i;
	float local_3080u;
	float local_307ch;
	float local_3078k;
	float local_3074z;
	float *local_3070k;
	float *local_306ck;
	float *local_3068i;
	int local_3064p;
	int local_3060g;
	float *local_305cu;
	struct NJS_MODEL *local_3058m;
	struct NJS_MODEL tmpmdl;
	int local_3028n;
	struct SVPparams svppara;
	float *local_10l;
	int local_ci;
	float *local_8g;

	local_ci = 0;
	carry->lower.findflag = 0;
	carry->upper.findflag = 0;
	local_3058m = object->model;
	tmpmdl = *local_3058m;
	svppara.tmpmdlp = &tmpmdl;
	njPushMatrix(0);
	njUnitMatrix(0);
	if ((object->evalflags & 1) == 0)
	{
		njTranslateV(0, (struct NJS_POINT3 *)object->pos);
	}
	if ((object->evalflags & 2) == 0)
	{
		if (object->ang[2] != 0)
		{
			njRotateZ(0, (unsigned short)object->ang[2]);
		}
		if (object->ang[1] != 0)
		{
			njRotateY(0, (unsigned short)object->ang[1]);
		}
		if (object->ang[0] != 0)
		{
			njRotateX(0, (unsigned short)object->ang[0]);
		}
	}
	if ((object->evalflags & 4) == 0)
	{
		njScaleV(0, (struct NJS_POINT3 *)object->scl);
	}
	for (; tmpmdl.nbMeshset != 0; tmpmdl.meshsets++, tmpmdl.nbMeshset--)
	{
		svppara.meshset = tmpmdl.meshsets->type_matId & 0xc000;
		switch (svppara.meshset)
		{
		case 0:
			svppara.angle_nb = 3;
			break;
		case 0x4000:
			svppara.angle_nb = 4;
			break;
		case 0x8000:
		case 0xc000:
			break;
		default:
			return 0;
		}
		local_3028n = tmpmdl.meshsets->nbMesh;
		for (svppara.vertnbp = tmpmdl.meshsets->meshes; local_3028n != 0; local_3028n--)
		{
			if ((object->evalflags & 7) == 7)
			{
				local_3064p = FUN_004fbb70(&svppara);
			}
			else if ((object->evalflags & 6) == 6)
			{
				local_3064p = FUN_004fbd10(&svppara, object);
			}
			else
			{
				local_3064p = FUN_004f6860(&svppara);
			}
			local_3060g = 0;
			local_10l = &svppara.vtx_pos[0].x;
			local_8g = &svppara.vtx_pos[1].x;
			for (local_305cu = &svppara.vtx_pos[2].x; local_3060g < svppara.angle_nb - 2; local_3060g++, local_10l = local_8g, local_8g = local_305cu, local_305cu += 3)
			{
				if ((local_3060g + local_3064p & 1) == 0)
				{
					local_3070k = local_10l;
					local_306ck = local_8g;
					local_3068i = local_305cu;
				}
				else
				{
					local_3070k = local_10l;
					local_306ck = local_305cu;
					local_3068i = local_8g;
				}
				do
				{
					local_3078k = (local_306ck[2] - local_3070k[2]) * (carry->pos.x - *local_3070k) - (*local_306ck - *local_3070k) * (carry->pos.z - local_3070k[2]);
					local_3074z = (local_3068i[2] - local_306ck[2]) * (carry->pos.x - *local_306ck) - (*local_3068i - *local_306ck) * (carry->pos.z - local_306ck[2]);
					local_307ch = (local_3070k[2] - local_3068i[2]) * (carry->pos.x - *local_3068i) - (*local_3070k - *local_3068i) * (carry->pos.z - local_3068i[2]);
					if (local_3078k * local_3074z < 0.0f || local_3074z * local_307ch < 0.0f || local_307ch * local_3078k < 0.0f)
					{
						break;
					}
					FUN_004f65f0((struct NJS_POINT3 *)local_3070k, (struct NJS_POINT3 *)local_306ck, (struct NJS_POINT3 *)local_3068i, &op);
					local_3080u = -(op.x * *local_3070k + op.y * local_3070k[1] + op.z * local_3070k[2]);
					if (op.y * op.y < 0.0001f)
					{
						break;
					}
					else
					{
						local_3084i = -(op.z * carry->pos.z + op.x * carry->pos.x + local_3080u) / op.y;
					}
					local_3094p = 0;
					if (local_3084i < carry->pos.y)
					{
						if (carry->lower.findflag == 0 || local_3084i > carry->lower.onpos)
						{
							local_3094p = &carry->lower;
						}
					}
					else if (carry->upper.findflag == 0 || local_3084i < carry->upper.onpos)
					{
						local_3094p = &carry->upper;
					}
					if (local_3094p == 0)
					{
						break;
					}
					FUN_004f67b0(&op);
					local_ci = 1;
					local_3094p->findflag = 1;
					local_3094p->onpos = local_3084i;
					local_3094p->normal = op;
					local_3094p->angz = -((int)(atan2((double)op.x, (double)op.y) * 65536.0 / 6.283184));
					local_3094p->angx = (long)(asin((double)op.z) * 65536.0 / 6.283184);
				} while (0);
			}
		}
	}
	njPopMatrix(1);
	return local_ci;
}

// FUNCTION: SADX 0x004fcd10
void RemoveObjInfo(struct obj *pObject)
{
	struct CL_ObjInfo *local_8;

	for (local_8 = ds_link_b_class_0; local_8 != 0; local_8 = local_8->next)
	{
		if (local_8->objptr == pObject)
		{
			local_8->objptr = 0;
			return;
		}
	}
}
