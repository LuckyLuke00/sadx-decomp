#include "decls.h"
void FUN_005720e0(struct obj *param_1, float param_2);
void FUN_005720e0(struct obj *param_1, float param_2);
extern int loop_count;
void FUN_00572100(struct NJS_TEXLIST *param_1);
void FUN_00573040(const struct Angle3 *param_1);
void FUN_008c2030(const struct Angle3 *param_1);
void FUN_00571b20(const struct Angle3 *param_1);

// FUNCTION: SADX 0x00571ac0
void MirenObjInitCharColli(struct task *task_p, const struct ObjectInfo *objInfo_p, const struct ObjCmnInfo *cmnInfo_p)
{
	CCL_Init(task_p, *(struct CCL_INFO **)objInfo_p, (long)(*(struct CCL_INFO **)((char *)objInfo_p + 4)), cmnInfo_p->id);
}

// FUNCTION: SADX 0x00571af0
void MirenObjRotateCharColliObject(const struct Angle3 *ang_p)
{
	FUN_00573040(ang_p);
	FUN_008c2030(ang_p);
	FUN_00571b20(ang_p);
}

// FUNCTION: SADX 0x00571b20
void FUN_00571b20(const struct Angle3 *param_1)
{
	if (param_1->y != 0)
	{
		njRotateY(0, (Uint16)param_1->y);
	}
	return;
}

// FUNCTION: SADX 0x00571b40
void MirenObjDrawCharColliObjectNoScale(struct obj *obj_p, struct taskwk *taskWk_p, struct NJS_TEXLIST *texList_p)
{
	if (loop_count != 0)
	{
		return;
	}
	njPushMatrix(0);
	njTranslateV(0, &taskWk_p->pos);
	MirenObjRotateCharColliObject(&taskWk_p->ang);
	FUN_00572100(texList_p);
	___dsDrawObject(obj_p);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00571ba0
struct obj *MirenObjAllocMobileLandObject(const struct obj *orgObj_p)
{
	struct obj *local_8;

	local_8 = GetMobileLandObject();
	if (local_8 != 0)
	{
		local_8->evalflags = orgObj_p->evalflags & 0xfffffffc;
		local_8->model = orgObj_p->model;
		local_8->child = orgObj_p->child;
		local_8->sibling = orgObj_p->sibling;
		FUN_005720e0((struct obj *)((char *)local_8 + 0x20), 1.0f);
	}
	return local_8;
}

// FUNCTION: SADX 0x00571c00
void MirenObjSetObjectMatrix(struct obj *obj_p, const struct taskwk *taskWk_p, float scale)
{
	FUN_00572080(obj_p->pos, (float *)&taskWk_p->pos);
	FUN_005720b0((int *)obj_p->ang, (int *)&taskWk_p->ang);
	FUN_005720e0((struct obj *)obj_p->scl, scale);
}

// FUNCTION: SADX 0x00571c50
void MirenObjClearForceWork(struct forcewk *forceWk_p)
{
	static const struct NJS_POINT3 posSpd = { 0.0f, 0.0f, 0.0f };
	// GLOBAL: SADX 0x00962c74
	static const struct Angle3 angSpd = { 0, 0, 0 };

	forceWk_p->ang_spd = angSpd;
	forceWk_p->pos_spd = posSpd;
}

// STUB: SADX 0x00571ca0
void MirenObjEntryMobileLandObject(struct task *task_p, struct obj *obj_p, long attr, float scale)
{
}

// FUNCTION: SADX 0x00571d40
long MirenObjCheckCollisionP(struct taskwk *taskWk_p, float dist)
{
	long local_8;

	local_8 = (CheckCollisionP(&taskWk_p->pos, dist) != 0);
	if (local_8 != 0)
	{
		taskWk_p->flag = taskWk_p->flag | 0x100;
	}
	else
	{
		taskWk_p->flag = taskWk_p->flag & ~0x100;
	}
	return local_8;
}

// FUNCTION: SADX 0x00571da0
void MirenObjDrawMobileLandObject(struct obj *obj_p, struct taskwk *taskWk_p, float scale, struct NJS_TEXLIST *texList_p)
{
	if (loop_count != 0)
	{
		return;
	}
	njPushMatrix(0);
	njTranslateV(0, &taskWk_p->pos);
	MirenObjRotateMobileLandObject(&taskWk_p->ang);
	FUN_005723e0(scale);
	FUN_00572100(texList_p);
	___dsDrawObject(obj_p);
	njPopMatrix(1);
}

// FUNCTION: SADX 0x00571e10
void MirenObjFreeMobileLandObject(struct task *task_p, struct obj *obj_p)
{
	if (obj_p != NULL)
	{
		WithdrawCollisionEntry(task_p, obj_p);
		ReleaseMobileLandObject(obj_p);
	}
}

// FUNCTION: SADX 0x00572100
void FUN_00572100(struct NJS_TEXLIST *param_1)
{
	if (param_1 == 0)
	{
		SetObjectTexture();
	}
	else
	{
		___njSetTexture(param_1);
	}
}
